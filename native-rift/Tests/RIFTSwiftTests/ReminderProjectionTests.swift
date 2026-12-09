import XCTest
@testable import RIFTSwift

final class ReminderProjectionTests: XCTestCase {
    func testUpcomingBoundaryAndStableIdentity() throws {
        let sticker = StickerReminder(id: "s1", title: "Review release", priority: 8, dueEpochMS: 1_050, revision: 3)
        let items = try ReminderProjection.compute([sticker], nowMS: 1_000, horizonMS: 50)
        XCTAssertEqual(items.count, 1)
        XCTAssertEqual(items[0].phase, .upcoming)
        XCTAssertEqual(items[0].urgency, .scheduled)
        XCTAssertEqual(items[0].remainingMS, 50)
        XCTAssertEqual(items[0].eventID, "rift.notification.v1:s1:r3:upcoming")
    }

    func testOverduePriorityMapping() throws {
        let items = try ReminderProjection.compute([
            StickerReminder(id: "critical", title: "Urgent", priority: 9, dueEpochMS: 900),
            StickerReminder(id: "high", title: "High", priority: 7, dueEpochMS: 950),
            StickerReminder(id: "normal", title: "Normal", priority: 2, dueEpochMS: 990)
        ], nowMS: 1_000, horizonMS: 0)
        XCTAssertEqual(items.map(\.urgency), [.critical, .high, .normal])
        XCTAssertEqual(items[0].overdueMS, 100)
    }

    func testArchivedAndUndatedStickersAreExcluded() throws {
        let items = try ReminderProjection.compute([
            StickerReminder(id: "archived", title: "Archived", priority: 1, dueEpochMS: 900, status: .archived),
            StickerReminder(id: "none", title: "No due date", priority: 1, dueEpochMS: 0)
        ], nowMS: 1_000, horizonMS: 100)
        XCTAssertTrue(items.isEmpty)
    }

    func testHorizonAdditionSaturatesAtUInt64Maximum() throws {
        let now = UInt64.max - 5
        let items = try ReminderProjection.compute([
            StickerReminder(id: "edge", title: "Edge", priority: 3, dueEpochMS: UInt64.max)
        ], nowMS: now, horizonMS: 10)
        XCTAssertEqual(items.first?.remainingMS, 5)
    }

    func testDuplicateIDsAreRejected() {
        let duplicate = [
            StickerReminder(id: "same", title: "One", priority: 1, dueEpochMS: 10),
            StickerReminder(id: "same", title: "Two", priority: 2, dueEpochMS: 20)
        ]
        XCTAssertThrowsError(try ReminderProjection.compute(duplicate, nowMS: 0, horizonMS: 30))
    }

    func testUnknownNativePhaseIsRejected() {
        XCTAssertThrowsError(try ReminderProjection.phase(fromNativeValue: 2)) {
            XCTAssertEqual($0 as? ReminderProjectionError, .nativeProjectionRejected)
        }
    }

    func testUnknownNativeUrgencyIsRejected() {
        XCTAssertThrowsError(try ReminderProjection.urgency(fromNativeValue: 4)) {
            XCTAssertEqual($0 as? ReminderProjectionError, .nativeProjectionRejected)
        }
    }
}
