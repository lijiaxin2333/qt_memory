//
//  MobClick.h
//  Analytics
//
//  Copyright (C) 2010-2017 Umeng.com . All rights reserved.

#import <UIKit/UIKit.h>
#import <Foundation/Foundation.h>
@class QTExposureData;

typedef void (^QTShareResultHandler)(id __nullable result, NSError *__nullable error);

@interface QTMobClick : NSObject

#pragma mark basics

///---------------------------------------------------------------------------------------
/// @name  设置
///---------------------------------------------------------------------------------------



#pragma mark event logs
///---------------------------------------------------------------------------------------
/// @name  页面计时
///---------------------------------------------------------------------------------------

/** 手动页面时长统计, 记录某个页面展示的时长.
 @param pageName 统计的页面名称.
 @param seconds 单位为秒，int型.
 */
+ (void)logPageView:(NSString *_Nonnull)pageName seconds:(int)seconds;

/** 自动页面时长统计, 开始记录某个页面展示时长.
 使用方法：必须配对调用beginLogPageView:和endLogPageView:两个函数来完成自动统计，若只调用某一个函数不会生成有效数据。
 在该页面展示时调用beginLogPageView:，当退出该页面时调用endLogPageView:
 @param pageName 统计的页面名称.
 */
+ (void)beginLogPageView:(NSString *_Nonnull)pageName;

/** 自动页面时长统计, 结束记录某个页面展示时长.
 使用方法：必须配对调用beginLogPageView:和endLogPageView:两个函数来完成自动统计，若只调用某一个函数不会生成有效数据。
 在该页面展示时调用beginLogPageView:，当退出该页面时调用endLogPageView:
 @param pageName 统计的页面名称.
 */
+ (void)endLogPageView:(NSString *_Nonnull)pageName;


///---------------------------------------------------------------------------------------
/// @name  事件统计
///---------------------------------------------------------------------------------------

/** 自定义事件,数量统计.
 @param  eventId 网站上注册的事件Id.
 */
+ (void)event:( NSString *_Nonnull) eventId;

/** 自定义事件,数量统计.
 使用前，请先到友盟App管理后台的设置->编辑自定义事件 中添加相应的事件ID，然后在工程中传入相应的事件ID
 */
+ (void)event:(NSString *_Nonnull)eventId attributes:(NSDictionary *_Nullable)attributes;

/**
    flutter 全埋点点击事件协议透传原生iOS通道
 */
+ (void)event:(NSString* _Nonnull)eventId autoTrackProperties:(NSDictionary * _Nullable)mAutoTrackProperties customProperties:(NSDictionary* _Nullable)mCustomProperties;

+ (void)event:(NSString *_Nonnull)eventId attributes:(NSDictionary *_Nullable)attributes counter:(int)number;

/** 自定义事件,时长统计.*/
+ (void)event:(NSString *_Nonnull)eventId durations:(int)millisecond;

/** 自定义事件,时长统计.
 使用前，请先到友盟App管理后台的设置->编辑自定义事件 中添加相应的事件ID，然后在工程中传入相应的事件ID.
 */
+ (void)event:(NSString *_Nonnull)eventId attributes:(NSDictionary *_Nullable)attributes durations:(int)millisecond;

/** 自定义事件,自定义事件页面信息 */
+ (void)event:(NSString *_Nonnull)eventId pageName:(NSString *_Nonnull)pageName;

/** 自定义事件,自定义事件页面信息*/
+ (void)event:(NSString *_Nonnull)eventId pageName:(NSString *_Nonnull)pageName attributes:(NSDictionary *_Nullable)attributes;

/** 自定义事件,自定义事件页面信息 */
+ (void)event:(NSString *_Nonnull)eventId attributes:(NSDictionary *_Nullable)attributes counter:(int)number pageName:(NSString *_Nonnull)pageName;

+ (void)reportUserEmail:(NSString*_Nonnull)userEmail andUserMobile:(NSString*_Nonnull)userMobile;

#pragma mark - user methods

+ (void)profileSignInWithPUID:(NSString *_Nonnull)puid;
/** active user sign-in.
 使用sign-In函数后，如果结束该PUID的统计，需要调用sign-Off函数
 @param puid : user's ID
 @param provider : 不能以下划线"_"开头，使用大写字母和数字标识; 如果是上市公司，建议使用股票代码。
 */
+ (void)profileSignInWithPUID:(NSString *_Nonnull)puid provider:(NSString *_Nonnull)provider;

/** active user sign-off.
 停止sign-in PUID的统计
 */
+ (void)profileSignOff;

///---------------------------------------------------------------------------------------
/// @name 地理位置设置
/// 需要链接 CoreLocation.framework 并且 #import <CoreLocation/CoreLocation.h>
///---------------------------------------------------------------------------------------

/** 设置经纬度信息
 @param latitude 纬度.
 @param longitude 经度.
 */
+ (void)setLatitude:(double)latitude longitude:(double)longitude;

///---------------------------------------------------------------------------------------
/// @name Utility函数
///---------------------------------------------------------------------------------------

/** 判断设备是否越狱，依据是否存在apt和Cydia.app
 */
+ (BOOL)isJailbroken;

/** 判断App是否被破解
 */
+ (BOOL)isPirated;

/** 设置 app secret
 @param secret string
 */
+ (void)setSecret:(NSString *_Nonnull)secret;
/**
 * 设置关注事件是否首次触发,只关注eventList前五个合法eventID.只要已经保存五个,此接口无效
 */
+(void)setFirstLaunchEvent:(NSArray *_Nonnull)eventList;

/** 设置是否自动采集页面, 默认NO(不自动采集).
 @param value 设置为YES, umeng SDK 会将自动采集页面信息
 */
+ (void)setAutoPageEnabled:(BOOL)value;

/**
 * 设置超级事件属性 键值对 会覆盖同名的key
 */
+(void) registerSuperProperty:(NSDictionary *_Nonnull)property;

/**
 *
 * 删除指定超级事件属性
 @param propertyName string
 */
+(void) unregisterSuperProperty:(NSString *_Nonnull)propertyName;

/**
 *
 * 获取指定超级事件属性
 * @param propertyName string
 * @return string
 */
+(NSString *_Nullable)getSuperProperty:(NSString *_Nonnull)propertyName;

/**
 * 获取超级事件所有属性；如果不存在，则返回空。
 */
+(NSDictionary *_Nonnull)getSuperProperties;

/**
 *清空所有超级事件属性。
 */
+(void)clearSuperProperties;


/**
 * 设置超级事件属性 键值对 会覆盖同名的key
 */
+(void)registerGlobalProperty:(NSDictionary * _Nonnull)property;

/**
 *
 * 获取指定超级事件属性值
 @param propertyName string
 */
+(NSString *_Nullable) getGlobalProperty:(NSString *_Nonnull)propertyName;

/**
 *
 * 删除指定超级事件属性
 @param propertyName string
 */
+(void) unregisterGlobalProperty:(NSString *_Nonnull)propertyName;

/**
 * 获取超级事件所有属性；如果不存在，则返回空。
 */
+(NSDictionary *_Nullable)getGlobalProperties;

/**
 *清空所有超级事件属性。
 */
+(void)clearGlobalProperties;

/**
 *集成测试。
 */
+ (BOOL)handleUrl:(NSURL *_Nonnull)url;


/** 设置是否自动采集点击事件, 默认NO(不自动采集).
 @param value 设置为YES, umeng SDK 会将自动采集点击事件
 */
+ (void)setAutoEventEnabled:(BOOL)value;

/*
 * 分享参数化 获取API
 * @param url, 分享页面的url，必须传入
 * @param params 可能的分享参数，可以为null
 * {
 *   @"title": 分享标题, //可为null,最大长度 4*1024
 *   @"shareId": 来源分享Id, //可为 null
 *   @"campaign": 分享活动, //可为 null,最大长度 4*1024
 *   ... 待扩展
 * }
 * @param timeout 请求超时时间，单位秒，有效值范围：0~10（包含0和10），如果传入0，则使用sdk内部默认值3秒
 * @param shareResultHandler 结果回调对象，必须传入，不能为null
 */

+(void)requestShareParams:(nonnull NSString *)url
                   params:(nonnull NSDictionary *)params
                  timeout:(int)timeout
       shareResultHandler:(nonnull QTShareResultHandler)shareResultHandler;

/*
 * 来源分享参数获取 API
 * return @{ @"$$_ref_share_id": @"xxxxx", @"$$_ref_share_url": @"xxxxx"}
 **/

+(nonnull NSDictionary *)getRefShareParams;

//添加曝光视图
+ (void)addViewForExposure:(UIView *_Nullable)view withData:(QTExposureData *_Nullable)data;

//移除曝光视图
+ (void)removeViewForExposure:(UIView *_Nullable)view withExposureIdentifier:(nullable NSString *)identifier;

+(NSString *_Nullable)getPUID;

/**
 * 设置AB属性 键值对 先清空原有的AB属性，再把本次的设置进去
 */
+(void)resetABTestProperty:(NSArray *_Nonnull)abProperty;


@end


