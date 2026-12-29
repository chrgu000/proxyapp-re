import SwiftUI
import WidgetKit
import ProxyCore

struct RuntimeEntry: TimelineEntry {
    let date: Date
    let state: RuntimeState
}

struct RuntimeProvider: TimelineProvider {
    func placeholder(in context: Context) -> RuntimeEntry {
        RuntimeEntry(date: Date(), state: RuntimeState(connected: false, nodeName: nil, lastError: nil))
    }

    func getSnapshot(in context: Context, completion: @escaping (RuntimeEntry) -> Void) {
        completion(currentEntry())
    }

    func getTimeline(in context: Context, completion: @escaping (Timeline<RuntimeEntry>) -> Void) {
        completion(Timeline(entries: [currentEntry()], policy: .after(Date().addingTimeInterval(60))))
    }

    private func currentEntry() -> RuntimeEntry {
        let state = (try? SharedStore.resolved().readRuntime()) ?? RuntimeState(connected: false, nodeName: nil, lastError: nil)
        return RuntimeEntry(date: Date(), state: state)
    }
}

struct ProxyWidgetView: View {
    var entry: RuntimeEntry

    var body: some View {
        VStack(alignment: .leading) {
            Text(entry.state.connected ? "已连接" : "未连接")
                .font(.headline)
            Text(entry.state.nodeName ?? "未选择节点")
                .font(.caption)
        }
        .padding()
    }
}

@main
struct ProxyWidget: Widget {
    var body: some WidgetConfiguration {
        StaticConfiguration(kind: "ProxyWidget", provider: RuntimeProvider()) { entry in
            ProxyWidgetView(entry: entry)
        }
        .configurationDisplayName("ProxyApp")
        .description("显示连接状态和当前节点")
    }
}
