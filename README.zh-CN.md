# MEMENTO

![MEMENTO — Ivan-VHS portfolio hero](docs/uiux/hero.svg)

**IVAN-VHS / IMPERIAL NOIR & GLASS.** 本项目采用统一的作品集视觉外壳，同时保留 MEMENTO 的本地优先记录模型、生命周期语义与恢复边界。[作品集品牌规范](https://github.com/Ivan-VHS/Reaper/blob/main/docs/IVAN_VHS_PORTFOLIO_BRAND_STANDARD_V1.md)。

![Ivan-VHS](assets/ivan-vhs-brand.svg)

**基于 RIFT 的本地优先任务与上下文契约系统。**

MEMENTO 将任务、备忘录和提醒建模为类型化、带版本的记录。实现重点在于有界状态、确定性投影、显式持久化和安全恢复。仓库当前提供数据契约、参考运行时示例和 C11 原生库；基础 runtime 并不包含生产级桌面应用。

[![RIFT verification](https://github.com/Ivan-VHS/MEMENTO/actions/workflows/rift.yml/badge.svg?branch=main)](https://github.com/Ivan-VHS/MEMENTO/actions/workflows/rift.yml)
[![Native function access](https://github.com/Ivan-VHS/MEMENTO/actions/workflows/function-access-c.yml/badge.svg?branch=main)](https://github.com/Ivan-VHS/MEMENTO/actions/workflows/function-access-c.yml)

## 桌面应用

[**下载 MEMENTO RIFT Workbench — Windows x64**](https://github.com/Ivan-VHS/MEMENTO/releases)

Qt 6 桌面应用通过 C11 原生 RIFT API 创建和编辑任务、备忘录及提醒记录，保存本地 Capsule/RIFT workspace，支持生命周期转换，并投影即将到期的记录。版本标签（v*）会将 MEMENTO-Desktop-windows-x64.zip 附加到 GitHub Release。它仍是宿主应用，不是内核会话，也不是云同步客户端。

本地构建需要 CMake 3.21+、Qt 6 Widgets 和 C11/C++17 工具链：

~~~sh
cmake -S apps/desktop -B build/desktop
cmake --build build/desktop --config Release
~~~

## RIFT 记录模型

RIFT sticker 是类型化数据契约，而不是无结构的便笺。当前 sticker schema 为 memento.rift.sticker.v1；workspace 状态使用 memento.rift.state.v2。

| 字段 | 契约 |
|---|---|
| id | 稳定且非空的标识符，最多 128 个字符 |
| type | task、memo 或 alert |
| title, body | 有界文本；title 必填 |
| priority | 0 到 10 的整数 |
| created_ms, updated_ms | 有限非负 epoch 毫秒；更新时间不得早于创建时间 |
| due_epoch_ms | 非负毫秒；零表示没有截止时间 |
| tags | 最多 32 个唯一且非空的值 |
| status | active、archived 或 crystallized |
| revision | 正整数，每次替换递增一次 |

高级记录还可以包含类型化触发器、有限布局坐标、质量、半衰期和生命周期时间戳。构造函数和状态边界会验证字段类型及其关系。

## Workspace 状态与生命周期

workspace 快照包含 sticker 记录、图关系、本地 outbox、单调递增的修订号、显式同步时间、有界领域历史和 Capsule 快照元数据。

领域历史最多保留 32 个事件。它与 Capsule Store 的不可变快照历史不同。未知 schema 版本、格式错误的记录和无效图关系都会被拒绝，而不会被静默规范化。

支持的常规生命周期转换：

- active → archived
- archived → active
- active → crystallized
- archived → crystallized

在常规生命周期 API 中，crystallization 是终态。Undo 会恢复完整快照；如果当前状态已不再匹配记录的 after-state，则会拒绝过期恢复。

## 确定性通知投影

~~~text
stickers + now_ms + horizon_ms
                |
                v
        deterministic projection
                |
                v
       rift.notification.v1 records
~~~

宿主提供 now_ms 和非负 horizon_ms。该投影不会读取隐藏的系统时钟，不会在后台轮询，不会访问网络、发送 push 通知或调用平台通知 API。去重和投递由单独的 host adapter 负责。

## 查询、持久化与恢复

当前契约包括：

- 按标签、类型、状态和优先级范围精确过滤。
- 对标题/正文进行不区分大小写的搜索，且不修改源记录。
- 带修订元数据的原子 Capsule 快照。
- 基于完整快照的防过期 undo/redo。
- 容量满时采用 fail-closed 行为的有界幂等 outbox 记录。
- 面向未来宿主界面的 memento.mora.layout.v1 布局契约。

MORA 面板集成已有规范，但尚未启用。它是 adapter 契约，不是正在运行的桌面 shell 或原生 launcher。

## 运行 Reaper 参考运行时示例

**要求：**Python 3.10 或更高版本以及 Reaper reference runtime。

从仓库安装 Reaper：

~~~sh
python -m pip install git+https://github.com/Ivan-VHS/Reaper.git
~~~

检查入口：

~~~sh
python -m reaper --check rift/main.rpr
~~~

使用明确的本地 Capsule 目录运行确定性示例：

~~~sh
python -m reaper --capsule-root .memento/capsules rift/main.rpr
~~~

仓库示例使用固定时间戳。生产宿主必须显式注入可信的 epoch 毫秒时间值；源代码不会隐式读取系统时钟。

## 验证参考契约

~~~sh
python -m reaper --check rift/main.rpr
python -m reaper tests/rift_contract_checks.rpr
python -m reaper --capsule-root .memento/test-capsules tests/rift_capsule_checks.rpr
~~~

## 构建 C11 原生库

原生 RIFT 库及其测试属于独立实现层。需要 CMake 3.16+ 和 C11 编译器。

~~~sh
cmake -S native/rift -B build/rift -DBUILD_TESTING=ON
cmake --build build/rift --parallel
ctest --test-dir build/rift --output-on-failure
~~~

原生 C 测试并不能证明它与完整的 Reaper 参考运行时值模型完全一致。

## Schema 与架构

| Schema | 用途 |
|---|---|
| memento.rift.sticker.v1 | 类型化 sticker |
| memento.rift.state.v2 | workspace 状态 |
| memento.rift.history.v1 | 有界 before/after 历史 |
| rift.notification.v1 | 确定性通知投影 |
| memento.mora.layout.v1 | 未来 MORA 布局契约 |

~~~text
typed sticker records
        |
        v
validated workspace state
   |        |        |
 queries notifications history
   |        |        |
   +--------+--------+
            v
     Capsule snapshots
            |
            v
     stale-safe recovery
~~~

## 文档与许可证

- [文档索引](docs/README.md) — 主题目录、实现状态和契约。
- [文档压缩与完整性标准](docs/DOCUMENTATION_COMPRESSION_STANDARD.md) — 文档维护时保持内容完整的规则。
- [RIFT v2 架构](docs/RIFT_V2.md)
- [RIFT v1 契约](docs/RIFT_V1.md)
- [MORA 集成契约](integrations/mora/README.md)
- [RIFT 源码入口](rift/main.rpr)

请保持时间显式注入、状态有界和 fail-closed 行为。再分发条件请参阅 [LICENSE](LICENSE)。

## 共享视觉系统

本仓库使用 [IVHS Triad 22 色彩系统](design-system/IVHS_COLOR_SYSTEM_V1.md)。验证规范的 22 色 token 契约：

~~~sh
python design-system/validate_palette.py
~~~

## Ivan-VHS 品牌标准

本仓库遵循 [Ivan-VHS 品牌标准](https://github.com/Ivan-VHS/Reaper/blob/main/docs/IVAN_VHS_BRAND_STANDARD_V1.md)中的统一出版方标识规范。产品身份、范围和技术成熟度始终优先。

## 新手资源

- [入门指南](GETTING_STARTED.zh-CN.md)
- [常见问题](FAQ.zh-CN.md)
