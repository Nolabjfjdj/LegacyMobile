#import <Foundation/Foundation.h>

@interface LegacyEngineBridge : NSObject
+ (NSString *)runCoreSmokeTest;
+ (nullable NSData *)prepareLegacyVertexData:(NSData *)legacyData
                                    quadList:(BOOL)quadList;
@end
