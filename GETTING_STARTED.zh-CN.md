# MEMENTO — 入门指南

本指南介绍本地任务、备忘录、提醒以及 RIFT 契约。

## 1. MEMENTO 建模什么

MEMENTO 将任务、备忘录和提醒建模为类型化、带版本的记录，称为 sticker。仓库包含 Reaper 参考运行时示例、C11 原生 RIFT 库和 Qt 桌面应用。状态持久化与恢复都是显式且有界的；不要假定存在云同步或后台提醒投递。

核心 sticker schema 为 memento.rift.sticker.v1；workspace 状态使用 memento.rift.state.v2。

## 2. 理解 sticker 结构

一条记录包含稳定 ID、类型、标题和正文、优先级、时间戳、标签、状态及修订号。允许的状态为 active、archived 和 crystallized。常规生命周期转换包括：

- active → archived
- archived → active
- active → crystallized
- archived → crystallized

在正常生命周期 API 中，crystallized 是终态。未知 schema 版本和无效记录会被拒绝，而不会被静默规范化。

## 3. 安装 Reaper 参考运行时

需要 Python 3.10+ 和 Reaper reference runtime。

~~~sh
python -m pip install git+https://github.com/Ivan-VHS/Reaper.git
~~~

先检查示例，不执行：

~~~sh
python -m reaper --check rift/main.rpr
~~~

指定本地 Capsule 目录运行：

~~~sh
python -m reaper --capsule-root .memento/capsules rift/main.rpr
~~~

已检查的示例使用固定时间戳。宿主必须显式注入可信的当前时间；源代码不会自动读取系统时钟。

## 4. 验证参考契约

~~~sh
python -m reaper --check rift/main.rpr
python -m reaper tests/rift_contract_checks.rpr
python -m reaper --capsule-root .memento/test-capsules tests/rift_capsule_checks.rpr
~~~

## 5. 构建原生 RIFT 库

需要 CMake 3.16+ 和 C11 编译器。

~~~sh
cmake -S native/rift -B build/rift -DBUILD_TESTING=ON
cmake --build build/rift --parallel
ctest --test-dir build/rift --output-on-failure
~~~

原生 C 测试只验证对应原生实现，并不证明它与 Reaper 参考运行时的完整值模型完全一致。

## 6. 启动桌面应用

Qt 6 桌面应用的构建说明位于根 README。可按以下方式本地构建：

~~~sh
cmake -S apps/desktop -B build/desktop
cmake --build build/desktop --config Release
~~~

请参阅 [RIFT v2 架构](docs/RIFT_V2.md)、[RIFT v1 契约](docs/RIFT_V1.md)、[文档索引](docs/README.md)和 [MORA 集成契约](integrations/mora/README.md)。

## 首次贡献检查清单

保持时间显式注入、记录有界、修订语义明确和 fail-closed 恢复行为。修改持久化或生命周期前，应为无效 schema 和过期状态增加测试。
