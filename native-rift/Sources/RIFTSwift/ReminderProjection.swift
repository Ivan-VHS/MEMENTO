import Foundation
import RIFTCore

public enum StickerStatus: Equatable, Sendable { case active, archived, crystallized }

public struct StickerReminder: Sendable {
    public let id: String
    public let title: String
    public let priority: UInt32
    public let dueEpochMS: UInt64
    public let revision: UInt32
    public let status: StickerStatus

    public init(
        id: String,
        title: String,
        priority: UInt32,
        dueEpochMS: UInt64,
        revision: UInt32 = 1,
        status: StickerStatus = .active
    ) {
        self.id = id
        self.title = title
        self.priority = priority
        self.dueEpochMS = dueEpochMS
        self.revision = revision
        self.status = status
    }
}

public enum ReminderPhase: String, Sendable { case upcoming, overdue }
public enum ReminderUrgency: String, Sendable { case scheduled, normal, high, critical }

public struct ReminderNotification: Sendable, Equatable {
    public let eventID: String
    public let stickerID: String
    public let title: String
    public let message: String
    public let phase: ReminderPhase
    public let urgency: ReminderUrgency
    public let priority: UInt32
    public let dueEpochMS: UInt64
    public let overdueMS: UInt64
    public let remainingMS: UInt64
    public let computedAtMS: UInt64
}

public enum ReminderProjectionError: Error, Equatable {
    case emptyID
    case duplicateID(String)
    case invalidPriority(String)
    case invalidRevision(String)
    case nativeProjectionRejected
}

public enum ReminderProjection {
    /// Convert the versioned C ABI enum explicitly; unknown values must not become an upcoming reminder.
    static func phase(fromNativeValue value: UInt8) throws -> ReminderPhase {
        switch value {
        case 0: return .upcoming
        case 1: return .overdue
        default: throw ReminderProjectionError.nativeProjectionRejected
        }
    }

    static func urgency(fromNativeValue value: UInt8) throws -> ReminderUrgency {
        switch value {
        case 0: return .scheduled
        case 1: return .normal
        case 2: return .high
        case 3: return .critical
        default: throw ReminderProjectionError.nativeProjectionRejected
        }
    }

    /// Pure projection. `nowMS` is provided by the caller; this module never reads a clock or schedules work.
    public static func compute(
        _ stickers: [StickerReminder],
        nowMS: UInt64,
        horizonMS: UInt64
    ) throws -> [ReminderNotification] {
        var seen = Set<String>()
        var result: [ReminderNotification] = []

        for sticker in stickers {
            guard !sticker.id.trimmingCharacters(in: .whitespacesAndNewlines).isEmpty else {
                throw ReminderProjectionError.emptyID
            }
            guard seen.insert(sticker.id).inserted else {
                throw ReminderProjectionError.duplicateID(sticker.id)
            }
            guard sticker.priority <= 10 else {
                throw ReminderProjectionError.invalidPriority(sticker.id)
            }
            guard sticker.revision > 0 else {
                throw ReminderProjectionError.invalidRevision(sticker.id)
            }

            var native = RiftReminderProjection()
            var input = RiftReminderInput(
                due_epoch_ms: sticker.dueEpochMS,
                now_ms: nowMS,
                horizon_ms: horizonMS,
                priority: sticker.priority,
                active: sticker.status == .active ? 1 : 0
            )
            let status = rift_notification_project(&input, &native)
            guard status >= 0 else { throw ReminderProjectionError.nativeProjectionRejected }
            guard status == 1 else { continue }

            let phase = try phase(fromNativeValue: native.phase)
            let urgency = try urgency(fromNativeValue: native.urgency)
            let message = phase == .overdue
                ? "Overdue: \(sticker.title)"
                : "Due soon: \(sticker.title)"
            let phaseName = phase.rawValue

            result.append(ReminderNotification(
                eventID: "rift.notification.v1:\(sticker.id):r\(sticker.revision):\(phaseName)",
                stickerID: sticker.id,
                title: sticker.title,
                message: message,
                phase: phase,
                urgency: urgency,
                priority: sticker.priority,
                dueEpochMS: native.due_epoch_ms,
                overdueMS: native.overdue_ms,
                remainingMS: native.remaining_ms,
                computedAtMS: native.computed_at_ms
            ))
        }

        return result
    }
}
