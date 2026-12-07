#import <Foundation/Foundation.h>

typedef NS_ENUM(NSInteger, LegacyPrimitiveType) {
    LegacyPrimitiveTypeTriangleList = 0,
    LegacyPrimitiveTypeTriangleStrip = 1,
    LegacyPrimitiveTypeTriangleFan = 2,
    LegacyPrimitiveTypeQuadList = 3,
    LegacyPrimitiveTypeLineList = 4,
    LegacyPrimitiveTypeLineStrip = 5
};

@interface LegacyEngineBridge : NSObject
+ (NSString *)runCoreSmokeTest;
+ (nullable NSData *)prepareLegacyVertexData:(NSData *)legacyData
                                   primitive:(LegacyPrimitiveType)primitive
                            preparedPrimitive:(LegacyPrimitiveType *)preparedPrimitive;
@end
