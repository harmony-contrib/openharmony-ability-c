# 贡献指南

[English](CONTRIBUTING.md) | 简体中文

先阅读[开发指南](docs/development.zh-CN.md)，了解环境、源码职责、契约生成和验证。
接入问题按[使用指南](docs/usage.zh-CN.md)复现。报告问题时提供 SDK/设备版本、选中插件、
匹配的 ArkTS 提交、复现步骤和真实错误，不包含签名凭据或个人数据。

修改时保持 core 独立，使用具名 N-API 契约，worker 只持有 native 数据，并说明所有权和销毁行为。
先同步 Rust/ArkTS 定义，再生成 C facade。中英文文档同步更新，执行与变更匹配的检查，
如实记录设备限制；不执行模拟器 Vulkan/SDL GPU 测试。

本项目自有贡献遵循 [MIT](LICENSE-MIT) 或 [Apache-2.0](LICENSE-APACHE)，由接收方任选。
保留上游 notice，引入外部代码或资源时更新[第三方说明](THIRD_PARTY_NOTICES.md)。
