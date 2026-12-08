import XCTest
@testable import MementoRiftBridge

final class RepoBridgeTests: XCTestCase {
    func testStickerEnvelopeBounds() {
        XCTAssertTrue(MementoRiftBridge.isValidStickerEnvelope(id: "s-1", title: "Review", body: "", type: 0, priority: 5, status: 0))
        XCTAssertFalse(MementoRiftBridge.isValidStickerEnvelope(id: "s-2", title: "", body: "body", type: 0, priority: 1, status: 0))
        XCTAssertFalse(MementoRiftBridge.isValidStickerEnvelope(id: "s-3", title: "Task", body: "body", type: 3, priority: 1, status: 0))
        XCTAssertFalse(MementoRiftBridge.isValidStickerEnvelope(id: "s-4", title: "Task", body: "body", type: 1, priority: 11, status: 0))
    }
}
