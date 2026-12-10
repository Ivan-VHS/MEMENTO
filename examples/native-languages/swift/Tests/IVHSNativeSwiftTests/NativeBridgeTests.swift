import XCTest
@testable import IVHSNativeSwift

final class NativeBridgeTests: XCTestCase {
    func testCheckedAddition() {
        XCTAssertEqual(NativeBridge.checkedAdd(19, 23), 42)
    }

    func testOverflowIsRejected() {
        XCTAssertNil(NativeBridge.checkedAdd(Int32.max, 1))
    }

    func testCheckedSubtraction() {
        XCTAssertEqual(NativeBridge.checkedSubtract(19, 23), -4)
        XCTAssertEqual(NativeBridge.checkedSubtract(-19, -23), 4)
        XCTAssertNil(NativeBridge.checkedSubtract(Int32.min, 1))
        XCTAssertNil(NativeBridge.checkedSubtract(Int32.max, -1))
    }

    func testCheckedMultiplication() {
        XCTAssertEqual(NativeBridge.checkedMultiply(-7, 6), -42)
        XCTAssertEqual(NativeBridge.checkedMultiply(-7, -6), 42)
        XCTAssertEqual(NativeBridge.checkedMultiply(Int32.min, 1), Int32.min)
        XCTAssertNil(NativeBridge.checkedMultiply(Int32.max, 2))
        XCTAssertNil(NativeBridge.checkedMultiply(Int32.min, -1))
    }
}
