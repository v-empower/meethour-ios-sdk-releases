# Changelog

## 5.0.32 - 2026-12-31

- React Native apps (`MeetHourSDK/ReactNative`): the SDK runs on React Native 0.84 and 0.85 (Expo SDK 56),
  not only 0.84.1. 5.0.31 stopped at launch on 0.85 and later (`Symbol not found:
  facebook::react::EventEmitter::EventEmitter(...)`): those symbols came from Google Mobile Ads' views, the only
  components with React Native C++ in the framework.
- Google Mobile Ads is not part of the SDK any more, so `Info.plist` needs no `GADApplicationIdentifier` (5.0.31 and
  older stopped the app at launch without it).
- `MeetHourSDK.framework` no longer carries a second copy of classes a React Native app generates itself:
  `RCTAppDependencyProvider`, `RCTThirdPartyComponentsProvider`, `RCTModuleProviders` and the other generated providers
  are renamed `MH…`, and each framework links only the generated specs of the modules it contains. Objective-C, Swift
  and Flutter apps no longer get every `Native*SpecBase` in both `MeetHourSDK` and `MeetHourSDKModules`.
- React Native apps: the meeting registers the app's own Fabric components (its generated
  `RCTThirdPartyComponentsProvider`), not the list the SDK was built with, so apps with other versions of
  react-native-screens, -svg, ... (Expo SDK 56) don't crash when the meeting opens.
- `react-native-add-calendar-event` is in `MeetHourSDK.framework` itself (it was a module the host app had to provide).
- New options: `setConfigOverride:withValue:` (sent like `#config.KEY=value`, through the meeting's config whitelist)
  and `setToolbarButtons:`.
- "Go back" before the meeting connects (pre-join, "This meeting link doesn't work") now sends `conferenceTerminated`
  instead of leaving the view on the loading screen.
- Built with Xcode 27.3; minimum iOS 15.1.
- Swift Package Manager: the `MeetHourSDK-ReactNative` product compiles (its source declared `enum
  MeetHourSDK-ReactNativePackage`, which is not a Swift name; now `MeetHourSDKReactNativePackage`).
