import SwiftUI

@main
struct ProxyAppApp: App {
    @StateObject private var model = AppModel()

    var body: some Scene {
        WindowGroup {
            RootTabView()
                .environmentObject(model)
                .task { await model.bootstrap() }
        }
    }
}

struct RootTabView: View {
    var body: some View {
        TabView {
            ConnectView()
                .tabItem { Label("连接", systemImage: "bolt.horizontal.circle") }
            NodesView()
                .tabItem { Label("节点", systemImage: "server.rack") }
            ConfigView()
                .tabItem { Label("配置", systemImage: "doc.text") }
            MoreView()
                .tabItem { Label("更多", systemImage: "ellipsis.circle") }
        }
    }
}
