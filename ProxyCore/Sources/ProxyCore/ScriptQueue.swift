import Foundation
import JavaScriptCore

public struct ScriptResult: Equatable, Sendable {
    public var name: String
    public var output: String?
    public var error: String?

    public init(name: String, output: String?, error: String?) {
        self.name = name
        self.output = output
        self.error = error
    }
}

public actor ScriptQueue {
    public init() {}

    public func enqueue(name: String, source: String) -> ScriptResult {
        evaluate(name: name, source: source)
    }

    private func evaluate(name: String, source: String) -> ScriptResult {
        guard let context = JSContext() else {
            return ScriptResult(name: name, output: nil, error: "无法创建脚本上下文")
        }
        var captured: String?
        context.exceptionHandler = { _, exception in
            captured = exception?.toString()
        }
        let value = context.evaluateScript(source)
        if let captured {
            return ScriptResult(name: name, output: nil, error: captured)
        }
        if let exception = context.exception {
            return ScriptResult(name: name, output: nil, error: exception.toString())
        }
        return ScriptResult(name: name, output: value?.toString(), error: nil)
    }
}
