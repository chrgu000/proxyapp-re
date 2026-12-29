import Foundation

public struct RuntimeState: Codable, Equatable, Sendable {
    public var connected: Bool
    public var nodeName: String?
    public var lastError: String?

    public init(connected: Bool, nodeName: String?, lastError: String?) {
        self.connected = connected
        self.nodeName = nodeName
        self.lastError = lastError
    }
}
