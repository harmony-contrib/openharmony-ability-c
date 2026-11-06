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

The current inventory was refreshed from the working tree of
`/Volumes/PSSD/code/ohos-rs/openharmony-activity` (base revision `d4123bf`).
`c-native-contracts.json` preserves the structured ArkTS-only menu/statusbar models
and routes (`set-menubar-items`, `popup-items`, `add-items`, `update-menu-items`).
Review these against `MenuPlugin.ets` and `StatusbarPlugin.ets` alongside the Rust
inventory; they must not disappear when Rust uses its JSON convenience routes.

Accessibility subscription readiness and reduced-motion notifications are reverse
contracts; observation and stop-observation are outbound helper routes. The C
handler for `subscriptions-ready` supplies the active screen-reader/motion IDs.
The clipboard checkout now exposes native storage rather than the old bridge
read/write routes. New app-control restart models have an `AppControl` C prefix
to avoid colliding with process models; their wire type names remain unchanged.
The optional audio bridge is built as `openharmony::plugin_audio` and uses
`oh_ability_audio_plugin.h`; `oh_ability_audio.h` belongs to the core PCM output API.

`DEVECO_STUDIO_HOME=/Applications/DevEco-Studio.app/Contents` is supported by SDK
discovery. Host tests resolve Node's actual executable before preloading ASan, so
version-manager launchers do not discard `DYLD_INSERT_LIBRARIES`.
