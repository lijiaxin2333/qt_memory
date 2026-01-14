//
//  demoApp.swift
//  demo
//
//  Created by jason li  on 2026/1/13.
//

import SwiftUI
import QTCommon

@main
struct demoApp: App {
    var body: some Scene {
        WindowGroup {
            ContentView()
                .task {
                    // QT SDK 配置
                    QTMobClick.setAutoPageEnabled(true)
                    QTMobClick.setAutoEventEnabled(true)
                    QTConfigure.setSDKMonitorEnable(true)
                    QTConfigure.setLogEnabled(true)
                    // 开启曝光统计
                    QTConfigure.setAutoExposureEnabled(true, showMonitorVerboseLog: false)
                    QTConfigure.setCustomDomain("xxx", standbyDomain: nil)
                    
                    // 使用配置文件中的 AppKey 初始化
                    QTConfigure.initWithAppkey("xxx", channel: "App Store")
                }
        }
    }
}
