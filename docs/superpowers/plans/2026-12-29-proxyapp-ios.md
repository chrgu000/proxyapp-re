# ProxyApp iOS Client Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Build an original iOS proxy client with a SwiftUI app, shared `ProxyCore`, Packet Tunnel skeleton, and control-plane extensions, verified on the simulator.

**Architecture:** The user edits original INI config and a node list. `ProxyCore` validates and compiles them into sing-box JSON. The app and extensions share files through an App Group. The tunnel target compiles even when `Libbox.xcframework` is absent and reports a visible error.

**Tech Stack:** Swift 6, SwiftUI, XCTest, XcodeGen, NetworkExtension, WidgetKit, App Intents, JavaScriptCore, sing-box Libbox (optional at build time).

## Global Constraints

- Original implementation only: do not translate `pseudocode/`, and do not copy another app's UI, class names, or config text.
- Minimum iOS 16. UI language is Simplified Chinese.
- Bundle IDs: `app.proxyapp.client`, `app.proxyapp.client.tunnel`. App Group: `group.app.proxyapp.client`.
- Protocols: HTTP, SOCKS5, Shadowsocks, VMess, Trojan, VLESS, Hysteria2.
- `[Rewrites]` is parsed and saved, never executed.
- Simulator is the acceptance target. Tunnel start may fail if the error is visible.
- Embedding Libbox implies GPL-3.0-or-later for distribution.
- TDD for `ProxyCore` behavior. Frequent commits.

## File Structure

- Create: `project.yml` — XcodeGen spec for all targets
- Create: `ProxyCore/Package.swift`
- Create: `ProxyCore/Sources/ProxyCore/*.swift`
- Create: `ProxyCore/Tests/ProxyCoreTests/*.swift`
- Create: `ProxyApp/`, `PacketTunnel/`, `ProxyWidget/`, `ProxyToday/`, `ProxyIntents/`, `ProxyShortcuts/`
- Create: `Resources/default.conf`
- Modify: `docs/superpowers/specs/2026-12-29-proxyapp-ios-design.md` — mark spec approved

---

### Task 1: ProxyCore package and shared store

**Files:**
- Create: `ProxyCore/Package.swift`
- Create: `ProxyCore/Sources/ProxyCore/SharedStore.swift`
- Create: `ProxyCore/Sources/ProxyCore/RuntimeState.swift`
- Test: `ProxyCore/Tests/ProxyCoreTests/SharedStoreTests.swift`

**Interfaces:**
- Produces: `SharedStore(root:)`, `SharedStore.writeConfig(_:)`, `SharedStore.readConfig()`, `SharedStore.writeRuntime(_:)`, `SharedStore.readRuntime()`, `RuntimeState`

- [ ] **Step 1: Write the failing test**

```swift
func testRoundTripConfigAndRuntime() throws {
    let root = FileManager.default.temporaryDirectory.appendingPathComponent(UUID().uuidString)
    let store = SharedStore(root: root)
    try store.writeConfig("[Settings]\nbypass-system-proxy = true\n")
    XCTAssertEqual(try store.readConfig(), "[Settings]\nbypass-system-proxy = true\n")
    let state = RuntimeState(connected: false, nodeName: nil, lastError: "当前环境不能建立 Packet Tunnel")
    try store.writeRuntime(state)
    XCTAssertEqual(try store.readRuntime(), state)
}
```

- [ ] **Step 2: Run test to verify it fails**

Run: `swift test --package-path ProxyCore --filter SharedStoreTests`
Expected: FAIL because `SharedStore` is missing

- [ ] **Step 3: Write minimal implementation**

`SharedStore` writes `current.conf` and `runtime.json` under `root`, creating the directory if needed.

- [ ] **Step 4: Run test to verify it passes**

Run: `swift test --package-path ProxyCore --filter SharedStoreTests`
Expected: PASS

- [ ] **Step 5: Commit**

```bash
git add ProxyCore
git commit -m "Add ProxyCore shared store"
```

---

### Task 2: INI parser, hosts, rewrites, rule matcher

**Files:**
- Create: `ProxyCore/Sources/ProxyCore/ConfigDocument.swift`
- Create: `ProxyCore/Sources/ProxyCore/ConfigParser.swift`
- Create: `ProxyCore/Sources/ProxyCore/RuleMatcher.swift`
- Test: `ProxyCore/Tests/ProxyCoreTests/ConfigParserTests.swift`
- Test: `ProxyCore/Tests/ProxyCoreTests/RuleMatcherTests.swift`

**Interfaces:**
- Consumes: none
- Produces: `ConfigParser.parse(_:) throws -> ConfigDocument`, `RuleMatcher.decide(host:ip:rules:) -> RoutePolicy`, `ConfigError.line`

- [ ] **Step 1: Write the failing tests**

```swift
func testParsesFourSectionsAndRejectsUnknownPolicy() {
    let text = """
    [Settings]
    bypass-system-proxy = true
    [Routing]
    DOMAIN-SUFFIX,example.com,DIRECT
    FINAL,PROXY
    [Hosts]
    localhost=127.0.0.1
    [Rewrites]
    ^http://a.test http://b.test 302
    """
    let doc = try! ConfigParser.parse(text)
    XCTAssertEqual(doc.hosts["localhost"], "127.0.0.1")
    XCTAssertEqual(doc.rewrites.count, 1)
    XCTAssertThrowsError(try ConfigParser.parse("[Routing]\nDOMAIN,a.com,BLOCK\n"))
}

func testFirstMatchAndLogicalAnd() {
    let rules = try! ConfigParser.parse("""
    [Settings]
    [Routing]
    AND,((DOMAIN,blocked.test),(DEST-PORT,443)),REJECT
    DOMAIN-SUFFIX,example.com,DIRECT
    FINAL,PROXY
    [Hosts]
    [Rewrites]
    """).rules
    XCTAssertEqual(RuleMatcher.decide(host: "blocked.test", port: 443, ip: nil, rules: rules), .reject)
    XCTAssertEqual(RuleMatcher.decide(host: "www.example.com", port: 80, ip: nil, rules: rules), .direct)
    XCTAssertEqual(RuleMatcher.decide(host: "other.test", port: 80, ip: nil, rules: rules), .proxy)
}
```

- [ ] **Step 2: Run tests to verify they fail**

Run: `swift test --package-path ProxyCore --filter ConfigParserTests --filter RuleMatcherTests`
Expected: FAIL because parser and matcher are missing

- [ ] **Step 3: Write minimal implementation**

Parse the four sections. Reject unknown policy with the source line number. Match rules in order. `GEOIP` requires a two-letter country code. Missing `FINAL` defaults to `PROXY`. Rewrites are stored only.

- [ ] **Step 4: Run tests to verify they pass**

Run: `swift test --package-path ProxyCore`
Expected: PASS

- [ ] **Step 5: Commit**

```bash
git add ProxyCore
git commit -m "Parse INI config and match routing rules"
```

---

### Task 3: Nodes, share links, subscriptions, compiler

**Files:**
- Create: `ProxyCore/Sources/ProxyCore/ProxyNode.swift`
- Create: `ProxyCore/Sources/ProxyCore/ShareLinkParser.swift`
- Create: `ProxyCore/Sources/ProxyCore/SubscriptionValidator.swift`
- Create: `ProxyCore/Sources/ProxyCore/SingBoxCompiler.swift`
- Test: `ProxyCore/Tests/ProxyCoreTests/ShareLinkParserTests.swift`
- Test: `ProxyCore/Tests/ProxyCoreTests/SubscriptionValidatorTests.swift`
- Test: `ProxyCore/Tests/ProxyCoreTests/SingBoxCompilerTests.swift`

**Interfaces:**
- Consumes: `ConfigParser.parse`, `ConfigDocument`
- Produces: `ShareLinkParser.parse(_:) throws -> ProxyNode`, `SubscriptionValidator.validate(_:) throws -> SubscriptionPayload`, `SingBoxCompiler.compile(document:node:) throws -> Data`

- [ ] **Step 1: Write the failing tests**

```swift
func testParsesSocksAndHy2Links() throws {
    let socks = try ShareLinkParser.parse("socks5://127.0.0.1:1080#local")
    XCTAssertEqual(socks.kind, .socks5)
    let hy2 = try ShareLinkParser.parse("hy2://secret@example.com:443#edge")
    XCTAssertEqual(hy2.kind, .hysteria2)
}

func testRejectsInvalidSubscriptionWithoutPayload() {
    XCTAssertThrowsError(try SubscriptionValidator.validate("not a config"))
}

func testCompilerOmitsRewritesAndMapsSelectedNode() throws {
    let doc = try ConfigParser.parse("[Settings]\ndns-server = system\n[Routing]\nFINAL,PROXY\n[Hosts]\nlocalhost=127.0.0.1\n[Rewrites]\n^http://a.test http://b.test 302\n")
    let node = ProxyNode(id: "1", name: "local", kind: .socks5, host: "127.0.0.1", port: 1080, fields: [:], weight: 1, latencyMS: nil)
    let data = try SingBoxCompiler.compile(document: doc, node: node)
    let json = String(data: data, encoding: .utf8)!
    XCTAssertTrue(json.contains("socks"))
    XCTAssertFalse(json.contains("a.test"))
}
```

- [ ] **Step 2: Run tests to verify they fail**

Run: `swift test --package-path ProxyCore --filter ShareLinkParserTests --filter SubscriptionValidatorTests --filter SingBoxCompilerTests`
Expected: FAIL because the new types are missing

- [ ] **Step 3: Write minimal implementation**

Support schemes `http`, `socks`, `socks5`, `ss`, `vmess`, `trojan`, `vless`, `hysteria2`, `hy2`. Subscription accepts valid INI or one share link per line. Compiler emits sing-box JSON for DNS, hosts, ordered rules, and the selected outbound. Rewrites are omitted.

- [ ] **Step 4: Run tests to verify they pass**

Run: `swift test --package-path ProxyCore`
Expected: PASS

- [ ] **Step 5: Commit**

```bash
git add ProxyCore
git commit -m "Add node import, subscription validation, and sing-box compiler"
```

---

### Task 4: Script queue

**Files:**
- Create: `ProxyCore/Sources/ProxyCore/ScriptQueue.swift`
- Test: `ProxyCore/Tests/ProxyCoreTests/ScriptQueueTests.swift`

**Interfaces:**
- Produces: `ScriptQueue.enqueue(name:source:) async -> ScriptResult`, serial execution, cancel support

- [ ] **Step 1: Write the failing test**

```swift
func testScriptsRunSeriallyAndFailureDoesNotStopQueue() async {
    let queue = ScriptQueue()
    async let first = queue.enqueue(name: "a", source: "1+1")
    async let second = queue.enqueue(name: "b", source: "throw new Error('boom')")
    let results = await [first, second]
    XCTAssertEqual(results[0].output, "2")
    XCTAssertNotNil(results[1].error)
}
```

- [ ] **Step 2: Run test to verify it fails**

Run: `swift test --package-path ProxyCore --filter ScriptQueueTests`
Expected: FAIL because `ScriptQueue` is missing

- [ ] **Step 3: Write minimal implementation**

Use one serial dispatch queue and JavaScriptCore. A thrown script error becomes `ScriptResult.error`.

- [ ] **Step 4: Run test to verify it passes**

Run: `swift test --package-path ProxyCore --filter ScriptQueueTests`
Expected: PASS

- [ ] **Step 5: Commit**

```bash
git add ProxyCore
git commit -m "Add serial JavaScript script queue"
```

---

### Task 5: Xcode project and SwiftUI app

**Files:**
- Create: `project.yml`
- Create: `Resources/default.conf`
- Create: `ProxyApp/ProxyAppApp.swift`
- Create: `ProxyApp/AppModel.swift`
- Create: `ProxyApp/ConnectView.swift`
- Create: `ProxyApp/NodesView.swift`
- Create: `ProxyApp/ConfigView.swift`
- Create: `ProxyApp/MoreView.swift`
- Create: `ProxyApp/Info.plist`
- Create: `ProxyApp/ProxyApp.entitlements`

**Interfaces:**
- Consumes: `SharedStore`, `ConfigParser`, `ShareLinkParser`, `SubscriptionValidator`, `RuleMatcher`
- Produces: four-tab app that can add nodes, edit config, and save a subscription URL

- [ ] **Step 1: Add default config and generate the project**

`Resources/default.conf` contains the four sections and `FINAL,PROXY`. `project.yml` defines `ProxyApp` plus extension targets, iOS 16, and the App Group entitlement.

- [ ] **Step 2: Implement the four tabs in Simplified Chinese**

连接 shows the toggle, current node, config name, and last error. 节点 can add, import, delete, ping, and sort by latency or weight. 配置 edits and saves INI after validation. 更多 saves subscription URL, lists scripts, and shows logs. Register a `BGTaskScheduler` refresh that only re-fetches subscriptions and writes shared files.

- [ ] **Step 3: Build for simulator**

Run: `xcodegen generate && xcodebuild -scheme ProxyApp -destination 'platform=iOS Simulator,name=iPhone 27.2' -quiet build`
Expected: BUILD SUCCEEDED

- [ ] **Step 4: Commit**

```bash
git add project.yml Resources ProxyApp ProxyApp.xcodeproj
git commit -m "Add SwiftUI app shell and four main tabs"
```

---

### Task 6: Packet Tunnel skeleton

**Files:**
- Create: `PacketTunnel/PacketTunnelProvider.swift`
- Create: `PacketTunnel/Info.plist`
- Create: `PacketTunnel/PacketTunnel.entitlements`

**Interfaces:**
- Consumes: `SharedStore`, `ConfigParser`, `SingBoxCompiler`
- Produces: compilable `NEPacketTunnelProvider` that writes `runtime.json`

- [ ] **Step 1: Implement start/stop**

On start, read shared config and selected node, compile sing-box JSON, then start Libbox if the framework is linked. If Libbox is missing, write `核心未接入`. If the environment cannot create a tunnel, write `当前环境不能建立 Packet Tunnel`.

- [ ] **Step 2: Build the tunnel target**

Run: `xcodebuild -scheme PacketTunnel -destination 'platform=iOS Simulator,name=iPhone 27.2' -quiet build`
Expected: BUILD SUCCEEDED

- [ ] **Step 3: Commit**

```bash
git add PacketTunnel project.yml ProxyApp.xcodeproj
git commit -m "Add Packet Tunnel skeleton with visible startup errors"
```

---

### Task 7: Widget, Today, Intents, Shortcuts

**Files:**
- Create: `ProxyWidget/ProxyWidget.swift`
- Create: `ProxyToday/TodayViewController.swift`
- Create: `ProxyIntents/IntentHandler.swift`
- Create: `ProxyShortcuts/ProxyShortcuts.swift`
- Create: matching `Info.plist` and entitlements files

**Interfaces:**
- Consumes: `SharedStore.readRuntime()`
- Produces: control-plane extensions that show status and can request connect, disconnect, or subscription update

- [ ] **Step 1: Implement the four control-plane targets**

Each target reads `runtime.json`. None of them compile routes or start Libbox.

- [ ] **Step 2: Build the app scheme**

Run: `xcodebuild -scheme ProxyApp -destination 'platform=iOS Simulator,name=iPhone 27.2' -quiet build`
Expected: BUILD SUCCEEDED

- [ ] **Step 3: Commit**

```bash
git add ProxyWidget ProxyToday ProxyIntents ProxyShortcuts project.yml ProxyApp.xcodeproj
git commit -m "Add widget, Today, intents, and shortcuts targets"
```

---

### Task 8: Simulator verification and GitHub update

**Files:**
- Modify: `docs/superpowers/specs/2026-12-29-proxyapp-ios-design.md`

- [ ] **Step 1: Run unit tests and full build**

Run: `swift test --package-path ProxyCore`
Expected: PASS

Run: `xcodebuild -scheme ProxyApp -destination 'platform=iOS Simulator,name=iPhone 27.2' -quiet build`
Expected: BUILD SUCCEEDED

- [ ] **Step 2: Launch the app on the booted simulator and exercise the four tabs**

Install and launch `app.proxyapp.client`. Open 连接, 节点, 配置, 更多. Add a SOCKS5 node, save config, save a subscription URL.

- [ ] **Step 3: Commit remaining files, push, update the PR**

```bash
git add -A
git commit -m "Verify simulator build and document first-version status"
git push -u origin cursor/proxyapp-ios-design-bc4f
```
