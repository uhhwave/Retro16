#import <CoreGraphics/CoreGraphics.h>
#import <Foundation/Foundation.h>

@interface RetroGrade : NSObject

/// Grades an encoded photo (HEIC or JPEG) into a 2016-style JPEG, preserving EXIF/TIFF/GPS.
/// Returns nil on failure.
+ (NSData *)jpegDataFromImageData:(NSData *)data
                         strength:(double)strength
                           warmth:(double)warmth
                            grain:(double)grain
                          quality:(double)quality;

/// Grades a CGImageRef in place (returns a new +0 autoreleased CGImageRef).
+ (CGImageRef)gradedCGImage:(CGImageRef)image
                   strength:(double)strength
                     warmth:(double)warmth
                      grain:(double)grain;

@end
