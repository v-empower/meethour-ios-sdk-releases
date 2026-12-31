/*
 * Copyright @ 2019-present Meet Hour, LLC
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#import <Foundation/Foundation.h>

#import "MeetHourUserInfo.h"


@interface MeetHourConferenceOptionsBuilder : NSObject

/**
 * Server where the conference should take place.
 */
@property (nonatomic, copy, nullable) NSURL *serverURL;
/**
 * Room name.
 */
@property (nonatomic, copy, nullable) NSString *room;
/**
 * Conference subject.
 */
@property (nonatomic, copy, nullable) NSString *subject;
/**
 * JWT token used for authentication.
 */
@property (nonatomic, copy, nullable) NSString *token;

/**
 * PCode value used for passing password of conference dynamically.
 */
@property (nonatomic, copy, nullable) NSString *pcode;

/**
 * Color scheme override, see:
 * https://github.com/jitsi/jitsi-meet/blob/master/react/features/base/color-scheme/defaultScheme.js
 */
@property (nonatomic, copy, nullable) NSDictionary *colorScheme;

/**
 * Feature flags. See: https://github.com/jitsi/jitsi-meet/blob/master/react/features/base/flags/constants.js
 */
@property (nonatomic, readonly, nonnull) NSDictionary *featureFlags;

/**
 * Set to YES to join the conference with audio / video muted or to start in audio
 * only mode respectively.
 */
@property (nonatomic) BOOL audioOnly;
@property (nonatomic) BOOL audioMuted;
@property (nonatomic) BOOL videoMuted;

/*
* To Skip the Prejoin page in Mobile. Set to false if you want to skip the prejoin.
*/
@property (nonatomic) BOOL prejoinPageEnabled;

/*
* To set up branded url
*/
@property (nonatomic, copy, nullable) NSString *brandedURLForInvite;

/*
* To disable Invite Functions in Mobile. Set to true if you want to disable the invite function.
*/
@property (nonatomic) BOOL disableInviteFunctions;

/**
 * Set to YES to enable the welcome page. Typically SDK users won't need this enabled
 * since the host application decides which meeting to join.
 */
@property (nonatomic) BOOL welcomePageEnabled;

/**
 * Information about the local user. It will be used in absence of a token.
 */
@property (nonatomic, nullable) MeetHourUserInfo *userInfo;

- (void)setFeatureFlag:(NSString *_Nonnull)flag withBoolean:(BOOL)value;
- (void)setFeatureFlag:(NSString *_Nonnull)flag withValue:(id _Nonnull)value;

/**
 * Interface config overrides, passed to the meeting like the
 * #interfaceConfig.KEY=value part of a meeting link. The app takes
 * DISABLE_TOURS (YES: no guided tours or "Take a tour" buttons),
 * DISABLE_THEME_MODE (YES: no light / dark switcher, always light),
 * DEFAULT_THEME_MODE (@"light", @"dark" or @"system": the mode until the user
 * picks one), DISABLE_HOST_CONTROLS (YES: no Host Controls), DISABLE_NOTES
 * (YES: no meeting Notes) and DISABLE_LANGUAGE (YES: no language picker; the
 * language stays as it is). The meeting token's interfaceconfigoverwrite comes
 * after them.
 */
@property (nonatomic, readonly, nonnull) NSDictionary *interfaceConfigOverrides;

- (void)setInterfaceConfigOverride:(NSString *_Nonnull)key withBoolean:(BOOL)value;
- (void)setInterfaceConfigOverride:(NSString *_Nonnull)key withValue:(id _Nonnull)value;

/**
 * Config overrides, passed to the meeting like the #config.KEY=value part of a
 * meeting link, so they go through the same whitelist
 * (react/features/base/config/configWhitelist.js). Values are booleans,
 * numbers, strings, arrays or dictionaries. The typed options of this builder
 * (audioMuted, prejoinPageEnabled, subject, ...) are applied after them.
 */
@property (nonatomic, readonly, nonnull) NSDictionary *configOverrides;

- (void)setConfigOverride:(NSString *_Nonnull)key withBoolean:(BOOL)value;
- (void)setConfigOverride:(NSString *_Nonnull)key withValue:(id _Nonnull)value;

/**
 * The toolbar buttons, in order: config.toolbarButtons (for example
 * @[@"microphone", @"camera", @"chat", @"hangup"]). Same as
 * setConfigOverride:@"toolbarButtons" withValue:buttons.
 */
- (void)setToolbarButtons:(NSArray<NSString *> *_Nonnull)buttons;

/**
 * CallKit call handle, to be used when implementing incoming calls.
 */
@property (nonatomic, copy, nullable) NSString *callHandle;

/**
 * CallKit call UUID, to be used when implementing incoming calls.
 */
@property (nonatomic, copy, nullable) NSUUID *callUUID;

@end

@interface MeetHourConferenceOptions : NSObject

@property (nonatomic, copy, nullable, readonly) NSURL *serverURL;

@property (nonatomic, copy, nullable, readonly) NSString *room;
@property (nonatomic, copy, nullable, readonly) NSString *subject;
@property (nonatomic, copy, nullable, readonly) NSString *token;
@property (nonatomic, copy, nullable, readonly) NSString *pcode;

@property (nonatomic, copy, nullable) NSDictionary *colorScheme;
@property (nonatomic, readonly, nonnull) NSDictionary *featureFlags;

@property (nonatomic, readonly) BOOL audioOnly;
@property (nonatomic, readonly) BOOL audioMuted;
@property (nonatomic, readonly) BOOL videoMuted;

@property (nonatomic, readonly) BOOL prejoinPageEnabled;

@property (nonatomic, readonly) NSString * _Nullable brandedURLForInvite;

@property (nonatomic, readonly) BOOL disableInviteFunctions;

@property (nonatomic, readonly) BOOL welcomePageEnabled;

@property (nonatomic, nullable) MeetHourUserInfo *userInfo;

@property (nonatomic, copy, nullable, readonly) NSString *callHandle;
@property (nonatomic, copy, nullable, readonly) NSUUID *callUUID;

+ (instancetype _Nonnull)fromBuilder:(void (^_Nonnull)(MeetHourConferenceOptionsBuilder *_Nonnull))initBlock;
- (instancetype _Nonnull)init NS_UNAVAILABLE;

@end
