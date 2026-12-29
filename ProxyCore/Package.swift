// swift-tools-version: 5.9
import PackageDescription

let package = Package(
    name: "ProxyCore",
    platforms: [
        .iOS(.v16),
        .macOS(.v13)
    ],
    products: [
        .library(name: "ProxyCore", targets: ["ProxyCore"])
    ],
    targets: [
        .target(name: "ProxyCore"),
        .testTarget(name: "ProxyCoreTests", dependencies: ["ProxyCore"])
    ]
)
