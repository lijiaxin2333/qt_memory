//
//  ContentView.swift
//  demo
//
//  Created by jason li  on 2026/1/13.
//

import SwiftUI
import QTCommon


struct ContentView: View {
    @State var text: String = ""
    var body: some View {
        VStack {
            TextField(text: $text) {
                Text("hi")
            }
            Text("Hello, world!")
        }
        .padding()

    }
       
}

#Preview {
    ContentView()
}
