# Contributing

English | [简体中文](CONTRIBUTING.zh-CN.md)

Start with the [development guide](docs/development.md), which covers setup, source ownership,
contract generation and verification. Use the [usage guide](docs/usage.md) to reproduce an
integration issue. Include the SDK/device versions, selected plugins, matching ArkTS revision,
reproduction steps and actual error when reporting a bug. Omit signing material and personal data.

For changes, keep the core independent of concrete plugins, use named N-API contracts and native
worker data, and document ownership and teardown. Update paired Rust/ArkTS definitions before
regenerating C facades. Keep English and Chinese documentation aligned. Run checks appropriate
to the change and record device limitations honestly; Vulkan/SDL GPU emulator tests are excluded.

Project-owned contributions follow [MIT](LICENSE-MIT) or [Apache-2.0](LICENSE-APACHE), at the
recipient's option. Preserve upstream notices and update [third-party notices](THIRD_PARTY_NOTICES.md)
when adding code or assets from other projects.
