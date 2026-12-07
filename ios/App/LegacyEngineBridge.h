#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

typedef NS_ENUM(NSInteger, LegacyPrimitiveType) {
    LegacyPrimitiveTypeTriangleList = 0,
    LegacyPrimitiveTypeTriangleStrip = 1,
    LegacyPrimitiveTypeTriangleFan = 2,
    LegacyPrimitiveTypeQuadList = 3,
    LegacyPrimitiveTypeLineList = 4,
    LegacyPrimitiveTypeLineStrip = 5
};

typedef BOOL (^LegacyRenderBatchHandler)(NSData *legacyData, LegacyPrimitiveType primitive);
typedef void (^LegacyMatrixHandler)(NSData *modelView, NSData *projection);

@interface LegacyEngineBridge : NSObject
+ (void)setRenderBatchHandler:(nullable LegacyRenderBatchHandler)handler;
+ (void)setMatrixHandler:(nullable LegacyMatrixHandler)handler;
+ (NSString *)runCoreSmokeTest;
+ (nullable NSData *)prepareLegacyVertexData:(NSData *)legacyData
                                   primitive:(LegacyPrimitiveType)primitive
                            preparedPrimitive:(LegacyPrimitiveType * _Nullable)preparedPrimitive;
@end

NS_ASSUME_NONNULL_END
