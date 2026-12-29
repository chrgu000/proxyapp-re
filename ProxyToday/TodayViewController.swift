import UIKit
import NotificationCenter
import ProxyCore

final class TodayViewController: UIViewController, NCWidgetProviding {
    private let label = UILabel()

    override func viewDidLoad() {
        super.viewDidLoad()
        label.numberOfLines = 0
        label.translatesAutoresizingMaskIntoConstraints = false
        view.addSubview(label)
        NSLayoutConstraint.activate([
            label.leadingAnchor.constraint(equalTo: view.leadingAnchor, constant: 12),
            label.trailingAnchor.constraint(equalTo: view.trailingAnchor, constant: -12),
            label.centerYAnchor.constraint(equalTo: view.centerYAnchor)
        ])
        reload()
    }

    func widgetPerformUpdate(completionHandler: @escaping (NCUpdateResult) -> Void) {
        reload()
        completionHandler(.newData)
    }

    private func reload() {
        let state = (try? SharedStore.resolved().readRuntime()) ?? RuntimeState(connected: false, nodeName: nil, lastError: nil)
        label.text = "\(state.connected ? "已连接" : "未连接") · \(state.nodeName ?? "未选择节点")"
    }
}
