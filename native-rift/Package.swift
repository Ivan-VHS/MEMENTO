// swift-tools-version: 6.0
import PackageDescription
let package = Package(name: "MEMENTONativeRIFT", products: [.library(name: "RIFTSwift", targets: ["RIFTSwift"])], targets: [
 .target(name: "RIFTCore", path: "Sources/RIFTCore", publicHeadersPath: "include", cSettings: [.unsafeFlags(["-std=c11"])]),
 .target(name: "RIFTSwift", dependencies: ["RIFTCore"], path: "Sources/RIFTSwift"),
 .testTarget(name: "RIFTSwiftTests", dependencies: ["RIFTSwift"], path: "Tests/RIFTSwiftTests")
])