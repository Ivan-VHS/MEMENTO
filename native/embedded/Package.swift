// swift-tools-version: 5.9
import PackageDescription

let package = Package(
    name: "MementoRiftBridge",
    products: [.library(name: "MementoRiftBridge", targets: ["MementoRiftBridge"])],
    targets: [
        .target(name: "RepoBridgeC", path: "Sources/RepoBridgeC", publicHeadersPath: "include"),
        .target(name: "MementoRiftBridge", dependencies: ["RepoBridgeC"], path: "Sources/RepoBridgeSwift"),
        .testTarget(name: "RepoBridgeTests", dependencies: ["MementoRiftBridge"], path: "Tests/RepoBridgeTests")
    ]
)
