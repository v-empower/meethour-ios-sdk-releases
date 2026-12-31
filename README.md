# Meet Hour iOS SDK releases

---
id: dev-guide-ios-sdk
title: Meet Hour iOS SDK
---

This repository contains the binaries for the **[Meet Hour]() iOS SDK**. Each
release is tagged in this repository and is composed of 6 frameworks:

- `MeetHourSDK.xcframework` — the SDK itself
- `MeetHourSDKModules.xcframework` — the third-party React Native modules the
  SDK needs but deliberately does not link
- `WebRTC.xcframework`
- `React.xcframework`, `hermesvm.xcframework`,
  `ReactNativeDependencies.xcframework` — the React Native runtime

**Which of those you embed depends on what kind of app you have.** Getting this
wrong is the most common integration failure:

| Your app | Use | Embeds |
| --- | --- | --- |
| Objective-C, Swift, Flutter | `MeetHourSDK/Native` (the default) | all 6 |
| React Native | `MeetHourSDK/ReactNative` | MeetHourSDK + WebRTC only |

A React Native app already ships React Native and its own copies of
async-storage, svg, webview, screens, reanimated and the rest. Embedding the
`Native` subspec there puts a second copy of every one of those Objective-C
classes in one process, which the runtime reports as

```
objc: Class <X> is implemented in both ... and ...
      One of the duplicates must be removed or renamed.
```

and which crashes once instances start crossing between the two copies. The
`ReactNative` subspec exists to prevent exactly that: it ships the SDK alone and
lets your app provide everything else.

It is **strongly advised** to use the provided WebRTC framework and not
replace it with any other build, since the provided one is known to work
with the SDK.

## Using the SDK via Swift Package Manager (SPM)

Consumers then use File → Add Package Dependencies with https://github.com/v-empower/meethour-ios-sdk-releases, Pick 
1. MeetHourSDK-Native (For ObjC/Swift/Flutter projects)
2. MeetHourSDK-ReactNative.(For React Native project.)

## Using the SDK via Cocoapods

The recommended way for using the SDK is by using [CocoaPods](https://cocoapods.org/pods/MeetHourSDK). In order to
do so, add the `MeetHourSDK` dependency to your existing `Podfile` or create
a new one following this example:

For an Objective-C, Swift or Flutter app:

```ruby
platform :ios, '15.1'

target 'MeetHourSDKTest' do
    pod 'MeetHourSDK', '~> 5.0.32'

    post_install do |installer|
        installer.pods_project.targets.each do |target|
            target.build_configurations.each do |config|
                config.build_settings['ENABLE_BITCODE'] = 'NO'
            end
        end
    end
end
```

For a React Native app, ask for the `ReactNative` subspec explicitly — plain
`pod 'MeetHourSDK'` resolves to `Native`, which is the wrong half (see the table
above):

```ruby
pod 'MeetHourSDK/ReactNative', '~> 5.0.32'
```

Most React Native apps get this transitively instead, by depending on
[`react-native-meet-hour-sdk`](https://www.npmjs.com/package/react-native-meet-hour-sdk),
whose podspec already pins `MeetHourSDK/ReactNative`. That package also declares
the modules the SDK expects the host to provide as `peerDependencies`, so
`npm install` puts them in place; if any are missing, the components they back
render as `<UnimplementedView>`.

The `ReactNative` subspec runs on your app's React Native: 0.84 and 0.85
(Expo SDK 56). Up to 5.0.31 it needed exactly 0.84.1; on 0.85 the app
stopped at launch with `Symbol not found: __ZN8facebook5react12EventEmitter…`
in `MeetHourSDK`.

Replace `MeetHourSDKTest` with your project and target names.

`MeetHourSDK.framework` is built with a deployment target of iOS 15.1
(`React.framework` needs 15.0), so your app needs iOS 15.1 or later.

Bitcode is not supported, so turn it off for your project.

The SDK uses Swift code, so make sure you select `Always Embed Swift Standard Libraries`
in your project.

Since the SDK requests camera and microphone access, make sure to include the
required entries for `NSCameraUsageDescription` and `NSMicrophoneUsageDescription`
in your `Info.plist` file.

No Google Mobile Ads entries are needed. Up to 5.0.31 the SDK linked Google
Mobile Ads and stopped the app at launch without a `GADApplicationIdentifier` in
`Info.plist`; from 5.0.32 it doesn't, so remove `GADApplicationIdentifier` and
`SKAdNetworkItems` unless your app shows AdMob ads itself.

In order for app to properly work in the background, select the "audio" and "voip"
background modes.

Last, since the SDK shows and hides the status bar based on the conference state,
you may want to set `UIViewControllerBasedStatusBarAppearance` to `NO` in your
`Info.plist` file.


# POD INSTALL
```
pod install
```

## Screen sharing on iOS

Apple only allows an app to share its screen through a *Broadcast Upload
Extension* that lives inside the app. The SDK ships that extension's code, so
you don't write any:

1. In Xcode, add a target of type **Broadcast Upload Extension** to your app
   (File > New > Target). Delete the `SampleHandler` source file Xcode creates.
2. Add the SDK's extension code to **that extension target only**:
   - CocoaPods:
     ```ruby
     target 'MyBroadcastExtension' do
       pod 'MeetHourSDK/BroadcastExtension'
     end
     ```
   - Swift Package Manager: add the `MeetHourBroadcastExtension` product to the
     extension target.
3. Create an **App Group** and enable it for both the app and the extension.
4. In the **extension's** `Info.plist`:
   - set `NSExtension` > `NSExtensionPrincipalClass` to `MHBroadcastSampleHandler`
   - add `RTCAppGroupIdentifier` = your app group, e.g. `group.com.example.myapp`
5. In the **app's** `Info.plist`:
   - add `RTCAppGroupIdentifier` = the same app group
   - add `RTCScreenSharingExtension` = the extension's bundle identifier

That's all. Users can then share their screen and, when they tick
**Share your device's audio**, the sound other apps are playing (for example a
YouTube video). The audio option only appears for apps whose extension uses
`MHBroadcastSampleHandler`; apps with an older, self-written extension keep
sharing the screen as before, without it. New screen-sharing features arrive with
SDK updates; the extension never needs changing again.

## API

The API is documented [here](API.md).

## Issues

Please report all issues related to this SDK to the [Meet Hour]() repository.

[CocoaPods]: https://cocoapods.org/pods/MeetHourSDK
[DownloadSDK]: https://github.com/v-empower/MeetHour-MobileSDKs
