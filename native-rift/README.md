# MEMENTO native RIFT reminders

A C11 projection kernel with a Swift 6 typed facade for the deterministic reminder rules in `rift/notifications.rpr`.

The caller injects `nowMS` and `horizonMS`. The module does not read a wall clock, poll, schedule notifications, send push messages or access a network. It preserves RIFT's active/undated filtering, upcoming and overdue phases, and priority bands (critical at 9+, high at 7+, otherwise normal). Horizon addition saturates instead of wrapping at `UInt64.max`.

Run `swift test --package-path native-rift` from the repository root. These finite checks validate implementation behavior, not the correctness of every RIFT application workflow.