// SPDX-License-Identifier: MIT OR Apache-2.0
//! Maintainer-only source inventory. Building the C libraries never runs this tool.
use quote::ToTokens;
use serde::Serialize;
use std::{
    collections::BTreeMap,
    error::Error,
    fs,
    path::{Path, PathBuf},
};
use syn::{
    ext::IdentExt,
    visit::{self, Visit},
    Expr, Fields, GenericArgument, ImplItem, ItemImpl, ItemMacro, ItemStruct, Lit,
};

#[derive(Serialize)]
struct Field {
    name: String,
    js_name: String,
    rust_type: String,
}
#[derive(Serialize)]
struct Object {
    fields: Vec<Field>,
}
#[derive(Serialize)]
struct Call {
    method: String,
    action: String,
    types: Vec<String>,
}
#[derive(Default, Serialize)]
struct Plugin {
    name: String,
    id: Option<String>,
    mode: Option<String>,
    requires: Vec<String>,
    objects: BTreeMap<String, Object>,
    type_names: BTreeMap<String, String>,
    calls: Vec<Call>,
}
impl Plugin {
    fn camel(name: &str) -> String {
        let mut upper = false;
        name.chars()
            .filter_map(|c| {
                if c == '_' {
                    upper = true;
                    None
                } else if upper {
                    upper = false;
                    Some(c.to_ascii_uppercase())
                } else {
                    Some(c)
                }
            })
            .collect()
    }
    fn string(expr: &Expr) -> Option<String> {
        if let Expr::Lit(value) = expr {
            if let Lit::Str(text) = &value.lit {
                return Some(text.value());
            }
        }
        None
    }
}
impl<'ast> Visit<'ast> for Plugin {
    fn visit_item_mod(&mut self, item: &'ast syn::ItemMod) {
        if item.attrs.iter().any(|a| {
            a.path().is_ident("cfg")
                && matches!(&a.meta, syn::Meta::List(list) if list.tokens.to_string() == "test")
        }) {
            return;
        }
        visit::visit_item_mod(self, item);
    }
    fn visit_item_struct(&mut self, item: &'ast ItemStruct) {
        let is_object = item.attrs.iter().any(|a| {
            a.path().is_ident("napi")
                && matches!(&a.meta, syn::Meta::List(list) if list.tokens.to_string() == "object")
        });
        if !is_object {
            return;
        }
        let Fields::Named(named) = &item.fields else {
            return;
        };
        let fields = named
            .named
            .iter()
            .map(|field| {
                let name = field
                    .ident
                    .as_ref()
                    .expect("named field")
                    .unraw()
                    .to_string();
                let mut js_name = Self::camel(&name);
                for attr in &field.attrs {
                    if attr.path().is_ident("napi") {
                        attr.parse_nested_meta(|meta| {
                            if meta.path.is_ident("js_name") {
                                js_name = meta.value()?.parse::<syn::LitStr>()?.value();
                            }
                            Ok(())
                        })
                        .expect("valid napi field attributes");
                    }
                }
                Field {
                    name,
                    js_name,
                    rust_type: field.ty.to_token_stream().to_string().replace(' ', ""),
                }
            })
            .collect();
        assert!(
            self.objects
                .insert(item.ident.to_string(), Object { fields })
                .is_none(),
            "duplicate object"
        );
    }
    fn visit_item_macro(&mut self, item: &'ast ItemMacro) {
        if item.mac.path.is_ident("impl_bridge_napi_type") {
            use syn::parse::Parser;
            let values = syn::punctuated::Punctuated::<Expr, syn::Token![,]>::parse_terminated
                .parse2(item.mac.tokens.clone())
                .expect("bridge type arguments");
            if let (Some(Expr::Path(name)), Some(value)) = (values.first(), values.iter().nth(1)) {
                self.type_names.insert(
                    name.path.to_token_stream().to_string(),
                    Self::string(value).expect("literal typeName"),
                );
            }
        }
    }
    fn visit_item_impl(&mut self, item: &'ast ItemImpl) {
        if item.trait_.as_ref().is_some_and(|(_, path, _)| {
            path.segments
                .last()
                .is_some_and(|s| s.ident == "BridgePlugin")
        }) {
            for member in &item.items {
                match member {
                    ImplItem::Const(value) if value.ident == "ID" => {
                        self.id = Self::string(&value.expr)
                    }
                    ImplItem::Type(value) if value.ident == "Mode" => {
                        self.mode = Some(value.ty.to_token_stream().to_string())
                    }
                    ImplItem::Const(value) if value.ident == "REQUIRED_CONTEXTS" => {
                        if let Expr::Reference(reference) = &value.expr {
                            if let Expr::Array(array) = reference.expr.as_ref() {
                                self.requires = array
                                    .elems
                                    .iter()
                                    .map(|v| match v {
                                        Expr::Path(p) => {
                                            p.path.segments.last().unwrap().ident.to_string()
                                        }
                                        _ => panic!("unexpected context declaration"),
                                    })
                                    .collect();
                            }
                        }
                    }
                    _ => {}
                }
            }
        }
        visit::visit_item_impl(self, item);
    }
    fn visit_expr_method_call(&mut self, call: &'ast syn::ExprMethodCall) {
        if let Some(action) = call.args.first().and_then(Self::string) {
            let method = call.method.to_string();
            if [
                "call",
                "call_async",
                "call_sync",
                "call_sync_from_worker",
                "window_command",
                "window_state",
                "controller_command",
                "acknowledge",
                "string_value",
                "call_with_options",
            ]
            .contains(&method.as_str())
            {
                let types = call
                    .turbofish
                    .as_ref()
                    .map(|args| {
                        args.args
                            .iter()
                            .filter_map(|a| match a {
                                GenericArgument::Type(p) => {
                                    Some(p.to_token_stream().to_string().replace(' ', ""))
                                }
                                _ => None,
                            })
                            .collect()
                    })
                    .unwrap_or_default();
                self.calls.push(Call {
                    method,
                    action,
                    types,
                });
            }
        }
        visit::visit_expr_method_call(self, call);
    }
}
struct Inventory {
    root: PathBuf,
}
impl Inventory {
    fn sources(&self, directory: &Path, output: &mut Vec<PathBuf>) -> Result<(), Box<dyn Error>> {
        for entry in fs::read_dir(directory)? {
            let entry = entry?;
            if entry.file_type()?.is_dir() {
                self.sources(&entry.path(), output)?;
            } else if entry
                .path()
                .extension()
                .is_some_and(|extension| extension == "rs")
            {
                output.push(entry.path());
            }
        }
        Ok(())
    }
    fn read(&self) -> Result<Vec<Plugin>, Box<dyn Error>> {
        let mut plugins = Vec::new();
        let mut directories =
            fs::read_dir(self.root.join("crates"))?.collect::<Result<Vec<_>, _>>()?;
        directories.sort_by_key(|entry| entry.file_name());
        for directory in directories {
            let file_name = directory.file_name();
            let Some(name) = file_name.to_str().and_then(|s| s.strip_prefix("plugin-")) else {
                continue;
            };
            let mut plugin = Plugin {
                name: name.into(),
                ..Plugin::default()
            };
            let mut paths = Vec::new();
            self.sources(&directory.path().join("src"), &mut paths)?;
            paths.sort();
            for path in paths {
                plugin.visit_file(&syn::parse_file(&fs::read_to_string(path)?)?);
            }
            plugins.push(plugin);
        }
        Ok(plugins)
    }
}
fn main() -> Result<(), Box<dyn Error>> {
    let root = std::env::args_os()
        .nth(1)
        .ok_or("usage: inventory <openharmony-activity>")?;
    let inventory = Inventory {
        root: PathBuf::from(root).canonicalize()?,
    };
    serde_json::to_writer_pretty(std::io::stdout().lock(), &inventory.read()?)?;
    Ok(())
}
