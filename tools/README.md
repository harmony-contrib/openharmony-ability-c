# Maintaining the C plugin contracts

Consumers build the checked-in C sources directly. These tools are maintainer-only and never
run during CMake configuration or application startup.

`contract-inventory` parses each Rust plugin's source modules with `syn`, excludes test modules,
and records N-API object fields, explicit JS field names, named typeName macros, plugin mode,
context declarations and bridge calls. `generate-plugins.py` resolves the small set of typed
helper routes and writes public C types, recursive codecs, route facades and reverse handlers.
It fails on unknown type shapes or unresolved action types. The reviewed normalized inventory
is checked in as `plugin-contracts.json`; it is metadata, not a runtime JSON bridge.

```sh
mkdir -p build
source scripts/sdk.sh
SDK_NATIVE="$(find_ohos_native_sdk)"
cargo run --manifest-path tools/contract-inventory/Cargo.toml \
  --target-dir build/contract-inventory-target -- ../openharmony-activity \
  > build/contract-inventory-ast.json
python3 tools/generate-plugins.py build/contract-inventory-ast.json \
  --clang-format "$SDK_NATIVE/llvm/bin/clang-format"
python3 tools/generate-plugins.py build/contract-inventory-ast.json \
  --clang-format "$SDK_NATIVE/llvm/bin/clang-format" --check
scripts/test-plugins.sh --asan
```

Use the same paired Rust/ArkTS revision as the C contract change. Review requests, responses,
reverse callbacks, mode, contexts and native lifecycle hooks together. The generator's explicit
route overrides cover inferred Rust helper calls; verify these against the real ArkTS action
handlers when changing a plugin. Generated headers are C99/C++ compatible; compile all plugins
and a trimmed selection. Add negative/ownership tests for new data shapes. Device checks remain
necessary for actual system services; Node doubles verify ABI and memory behavior only.

See the [development guide](../docs/development.md) / [开发指南](../docs/development.zh-CN.md) for the build matrix, contribution rules and validation limits.
