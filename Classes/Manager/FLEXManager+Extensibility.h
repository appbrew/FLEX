//
//  FLEXManager+Extensibility.h
//  FLEX
//
//  Created by Tanner on 2/2/20.
//  Copyright © 2020 FLEX Team. All rights reserved.
//

#import "FLEXManager.h"
#import "FLEXGlobalsEntry.h"

NS_ASSUME_NONNULL_BEGIN

@interface FLEXManager (Extensibility)

#pragma mark - Globals Screen Entries

/// Adds an entry at the top of the list of Global State items.
/// Call this method before this view controller is displayed.
/// @param entryName The string to be displayed in the cell.
/// @param objectFutureBlock When you tap on the row, information about the object returned
/// by this block will be displayed. Passing a block that returns an object allows you to display
/// information about an object whose actual pointer may change at runtime (e.g. +currentUser)
/// @note This method must be called from the main thread.
/// The objectFutureBlock will be invoked from the main thread and may return nil.
/// @note The passed block will be copied and retain for the duration of the application,
/// you may want to use __weak references.
- (void)registerGlobalEntryWithName:(NSString *)entryName objectFutureBlock:(id (^)(void))objectFutureBlock;

/// Adds an entry at the top of the list of Global State items.
/// Call this method before this view controller is displayed.
/// @param entryName The string to be displayed in the cell.
/// @param viewControllerFutureBlock When you tap on the row, view controller returned
/// by this block will be pushed on the navigation controller stack.
/// @note This method must be called from the main thread.
/// The viewControllerFutureBlock will be invoked from the main thread and may not return nil.
/// @note The passed block will be copied and retain for the duration of the application,
/// you may want to use __weak references as needed.
- (void)registerGlobalEntryWithName:(NSString *)entryName
          viewControllerFutureBlock:(UIViewController * (^)(void))viewControllerFutureBlock;

/// Adds an entry at the top of the list of Global State items.
/// @param entryName The string to be displayed in the cell.
/// @param rowSelectedAction When you tap on the row, this block will be invoked
/// with the host table view view controller. Use it to deselect the row or present an alert.
/// @note This method must be called from the main thread.
/// The rowSelectedAction will be invoked from the main thread.
/// @note The passed block will be copied and retain for the duration of the application,
/// you may want to use __weak references as needed.
- (void)registerGlobalEntryWithName:(NSString *)entryName action:(FLEXGlobalsEntryRowAction)rowSelectedAction;

/// Removes all registered global entries.
- (void)clearGlobalEntries;

#pragma mark - Editing

/// Enable displaying ivar names for custom struct types
+ (void)registerFieldNames:(NSArray<NSString *> *)names forTypeEncoding:(NSString *)typeEncoding;

#pragma mark - View Skipping

/// A predicate block that returns YES if the given view should be excluded
/// from FLEX's tap-to-select view picking. Use this to filter out overlay
/// views, system containers, or any views you don't want selectable.
///
/// Example — exclude views whose class name contains certain substrings:
/// @code
/// [FLEXManager setSkippedViewPredicate:^BOOL(UIView *view) {
///     NSString *className = NSStringFromClass([view class]);
///     return [className containsString:@"FloatingBarHostingView"]
///         || [className containsString:@"_UITabBarContainerView"];
/// }];
/// @endcode
typedef BOOL(^FLEXViewFilterPredicate)(UIView *view);

/// Set a predicate that determines which views are excluded from tap-to-select.
/// The predicate is called for each candidate view; return YES to exclude it.
+ (void)setSkippedViewPredicate:(nullable FLEXViewFilterPredicate)predicate;

/// Returns the current skipped-view predicate, or nil if none is set.
+ (nullable FLEXViewFilterPredicate)skippedViewPredicate;

@end

NS_ASSUME_NONNULL_END
