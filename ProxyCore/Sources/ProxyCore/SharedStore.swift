import Foundation

public struct SharedStore: Sendable {
    public static let appGroupID = "group.app.proxyapp.client"

    public let root: URL

    public init(root: URL) {
        self.root = root
    }

    public static func appGroup() throws -> SharedStore {
        guard let url = FileManager.default.containerURL(forSecurityApplicationGroupIdentifier: appGroupID) else {
            throw SharedStoreError.appGroupUnavailable
        }
        return SharedStore(root: url)
    }

    public static func fallback() -> SharedStore {
        let root = FileManager.default.urls(for: .applicationSupportDirectory, in: .userDomainMask)[0]
            .appendingPathComponent("ProxyApp", isDirectory: true)
        return SharedStore(root: root)
    }

    public static func resolved() -> SharedStore {
        (try? appGroup()) ?? fallback()
    }

    public func writeConfig(_ text: String) throws {
        try prepare()
        try text.write(to: configURL, atomically: true, encoding: .utf8)
    }

    public func readConfig() throws -> String {
        try String(contentsOf: configURL, encoding: .utf8)
    }

    public func writeRuntime(_ state: RuntimeState) throws {
        try prepare()
        let data = try JSONEncoder().encode(state)
        try data.write(to: runtimeURL, options: .atomic)
    }

    public func readRuntime() throws -> RuntimeState {
        let data = try Data(contentsOf: runtimeURL)
        return try JSONDecoder().decode(RuntimeState.self, from: data)
    }

    public func writeNodes(_ data: Data) throws {
        try prepare()
        try data.write(to: nodesURL, options: .atomic)
    }

    public func readNodes() throws -> Data {
        try Data(contentsOf: nodesURL)
    }

    public func writeCatalog(_ catalog: NodeCatalog) throws {
        try writeNodes(try JSONEncoder().encode(catalog))
    }

    public func readCatalog() throws -> NodeCatalog {
        guard FileManager.default.fileExists(atPath: nodesURL.path) else {
            return NodeCatalog()
        }
        return try JSONDecoder().decode(NodeCatalog.self, from: readNodes())
    }

    public func writeSubscriptions(_ data: Data) throws {
        try prepare()
        try data.write(to: subscriptionsURL, options: .atomic)
    }

    public func readSubscriptions() throws -> Data {
        try Data(contentsOf: subscriptionsURL)
    }

    public var scriptsDirectory: URL {
        root.appendingPathComponent("scripts", isDirectory: true)
    }

    private var configURL: URL { root.appendingPathComponent("current.conf") }
    private var runtimeURL: URL { root.appendingPathComponent("runtime.json") }
    private var nodesURL: URL { root.appendingPathComponent("nodes.json") }
    private var subscriptionsURL: URL { root.appendingPathComponent("subscriptions.json") }

    private func prepare() throws {
        try FileManager.default.createDirectory(at: root, withIntermediateDirectories: true)
        try FileManager.default.createDirectory(at: scriptsDirectory, withIntermediateDirectories: true)
    }
}

public enum SharedStoreError: Error, Equatable {
    case appGroupUnavailable
}
