/*
 * ICScannerFunctionalUnits.h: the functional units of a scanner
 * (flatbed, transparency units and document feeder), their features,
 * and their types, units, bit depths and document types.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Image Capture Core documentation.
 */
#ifndef _IMAGECAPTURECORE_ICSCANNERFUNCTIONALUNITS_H
#define _IMAGECAPTURECORE_ICSCANNERFUNCTIONALUNITS_H

#import <Foundation/Foundation.h>
#import <ApplicationServices/ApplicationServices.h>
#import <ImageCaptureCore/ICCommonConstants.h>

/* The types of features. */
enum {
	ICScannerFeatureTypeEnumeration = 0,
	ICScannerFeatureTypeRange       = 1,
	ICScannerFeatureTypeBoolean     = 2,
	ICScannerFeatureTypeTemplate    = 3
};
typedef NSUInteger ICScannerFeatureType;

/* A feature of a scanner. */
@interface ICScannerFeature : NSObject {
@private
	id _retro_ICScannerFeature_reserved[1];
}
/* The type, the internal name, the name for the user and the tooltip. */
@property(readonly) ICScannerFeatureType type;
@property(readonly) NSString *internalName;
@property(readonly) NSString *humanReadableName;
@property(readonly) NSString *tooltip;
@end

/* A feature with a list of values. */
@interface ICScannerFeatureEnumeration : ICScannerFeature {
@private
	id _retro_ICScannerFeatureEnumeration_reserved[1];
}
/* The current value, the default value and the values. */
@property(assign) id currentValue;
@property(readonly) id defaultValue;
@property(readonly) NSArray *values;
/* The labels of the values and their tooltips. */
@property(readonly) NSArray *menuItemLabels;
@property(readonly) NSArray *menuItemLabelsTooltips;
@end

/* A feature with a range of values. */
@interface ICScannerFeatureRange : ICScannerFeature {
@private
	id _retro_ICScannerFeatureRange_reserved[1];
}
/* The current value, the default value, the limits and the step. */
@property(assign) CGFloat currentValue;
@property(readonly) CGFloat defaultValue;
@property(readonly) CGFloat minValue;
@property(readonly) CGFloat maxValue;
@property(readonly) CGFloat stepSize;
@end

/* A feature that is on or off. */
@interface ICScannerFeatureBoolean : ICScannerFeature {
@private
	id _retro_ICScannerFeatureBoolean_reserved[1];
}
/* The value. */
@property(assign) BOOL value;
@end

/* A feature that is a template of the scan area. */
@interface ICScannerFeatureTemplate : ICScannerFeature {
@private
	id _retro_ICScannerFeatureTemplate_reserved[1];
}
/* The targets of the template (NSValue values with rectangles). */
@property(readonly) NSArray *targets;
@end

/* The types of functional units. */
enum {
	ICScannerFunctionalUnitTypeFlatbed              = 0,
	ICScannerFunctionalUnitTypePositiveTransparency = 1,
	ICScannerFunctionalUnitTypeNegativeTransparency = 2,
	ICScannerFunctionalUnitTypeDocumentFeeder       = 3
};
typedef NSUInteger ICScannerFunctionalUnitType;

/* The units of measurement. */
enum {
	ICScannerMeasurementUnitInches      = 0,
	ICScannerMeasurementUnitCentimeters = 1,
	ICScannerMeasurementUnitPicas       = 2,
	ICScannerMeasurementUnitPoints      = 3,
	ICScannerMeasurementUnitTwips       = 4,
	ICScannerMeasurementUnitPixels      = 5
};
typedef NSUInteger ICScannerMeasurementUnit;

/* The bit depths of a channel. */
enum {
	ICScannerBitDepth1Bit  = 1,
	ICScannerBitDepth8Bits = 8,
	ICScannerBitDepth16Bits = 16
};
typedef NSUInteger ICScannerBitDepth;

/* The orders of the color data. */
enum {
	ICScannerColorDataFormatTypeChunky = 0,
	ICScannerColorDataFormatTypePlanar = 1
};
typedef NSUInteger ICScannerColorDataFormatType;

/* The types of the pixel data. */
enum {
	ICScannerPixelDataTypeBW      = 0,
	ICScannerPixelDataTypeGray    = 1,
	ICScannerPixelDataTypeRGB     = 2,
	ICScannerPixelDataTypePalette = 3,
	ICScannerPixelDataTypeCMY     = 4,
	ICScannerPixelDataTypeCMYK    = 5,
	ICScannerPixelDataTypeYUV     = 6,
	ICScannerPixelDataTypeYUVK    = 7,
	ICScannerPixelDataTypeCIEXYZ  = 8
};
typedef NSUInteger ICScannerPixelDataType;

/* The document types (paper sizes). */
enum {
	ICScannerDocumentTypeDefault      = 0,
	ICScannerDocumentTypeA4           = 1,
	ICScannerDocumentTypeB5           = 2,
	ICScannerDocumentTypeUSLetter     = 3,
	ICScannerDocumentTypeUSLegal      = 4,
	ICScannerDocumentTypeA5           = 5,
	ICScannerDocumentTypeISOB4        = 6,
	ICScannerDocumentTypeISOB6        = 7,
	ICScannerDocumentTypeUSLedger     = 9,
	ICScannerDocumentTypeUSExecutive  = 10,
	ICScannerDocumentTypeA3           = 11,
	ICScannerDocumentTypeISOB3        = 12,
	ICScannerDocumentTypeA6           = 13,
	ICScannerDocumentTypeC4           = 14,
	ICScannerDocumentTypeC5           = 15,
	ICScannerDocumentTypeC6           = 16,
	ICScannerDocumentType4A0          = 17,
	ICScannerDocumentType2A0          = 18,
	ICScannerDocumentTypeA0           = 19,
	ICScannerDocumentTypeA1           = 20,
	ICScannerDocumentTypeA2           = 21,
	ICScannerDocumentTypeA7           = 22,
	ICScannerDocumentTypeA8           = 23,
	ICScannerDocumentTypeA9           = 24,
	ICScannerDocumentType10           = 25,
	ICScannerDocumentTypeISOB0        = 26,
	ICScannerDocumentTypeISOB1        = 27,
	ICScannerDocumentTypeISOB2        = 28,
	ICScannerDocumentTypeISOB5        = 29,
	ICScannerDocumentTypeISOB7        = 30,
	ICScannerDocumentTypeISOB8        = 31,
	ICScannerDocumentTypeISOB9        = 32,
	ICScannerDocumentTypeISOB10       = 33,
	ICScannerDocumentTypeJISB0        = 34,
	ICScannerDocumentTypeJISB1        = 35,
	ICScannerDocumentTypeJISB2        = 36,
	ICScannerDocumentTypeJISB3        = 37,
	ICScannerDocumentTypeJISB4        = 38,
	ICScannerDocumentTypeJISB6        = 39,
	ICScannerDocumentTypeJISB7        = 40,
	ICScannerDocumentTypeJISB8        = 41,
	ICScannerDocumentTypeJISB9        = 42,
	ICScannerDocumentTypeJISB10       = 43,
	ICScannerDocumentTypeC0           = 44,
	ICScannerDocumentTypeC1           = 45,
	ICScannerDocumentTypeC2           = 46,
	ICScannerDocumentTypeC3           = 47,
	ICScannerDocumentTypeC7           = 48,
	ICScannerDocumentTypeC8           = 49,
	ICScannerDocumentTypeC9           = 50,
	ICScannerDocumentTypeC10          = 51,
	ICScannerDocumentTypeUSStatement  = 52,
	ICScannerDocumentTypeBusinessCard = 53,
	/* Photographic print sizes. */
	ICScannerDocumentTypeE            = 60,
	ICScannerDocumentType3R           = 61,
	ICScannerDocumentType4R           = 62,
	ICScannerDocumentType5R           = 63,
	ICScannerDocumentType6R           = 64,
	ICScannerDocumentType8R           = 65,
	ICScannerDocumentTypeS8R          = 66,
	ICScannerDocumentType10R          = 67,
	ICScannerDocumentTypeS10R         = 68,
	ICScannerDocumentType11R          = 69,
	ICScannerDocumentType12R          = 70,
	ICScannerDocumentTypeS12R         = 71
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	,
	/* Film sizes. */
	ICScannerDocumentType110          = 72,
	ICScannerDocumentTypeAPSH         = 73,
	ICScannerDocumentTypeAPSC         = 74,
	ICScannerDocumentTypeAPSP         = 75,
	ICScannerDocumentType135          = 76,
	ICScannerDocumentTypeMF           = 77,
	ICScannerDocumentTypeLF           = 78
#endif
};
typedef NSUInteger ICScannerDocumentType;

/* The state of a functional unit. */
enum {
	ICScannerFunctionalUnitStateReady                  = (1 << 0),
	ICScannerFunctionalUnitStateScanInProgress         = (1 << 1),
	ICScannerFunctionalUnitStateOverviewScanInProgress = (1 << 2)
};
typedef unsigned int ICScannerFunctionalUnitState;

/* A functional unit of a scanner. */
@interface ICScannerFunctionalUnit : NSObject {
@private
	id _retro_ICScannerFunctionalUnit_reserved[1];
}
/* The type of the unit. */
@property(readonly) ICScannerFunctionalUnitType type;
/* The type of the pixel data. */
@property(assign) ICScannerPixelDataType pixelDataType;
/* The bit depths, and the bit depth to use. */
@property(readonly) NSIndexSet *supportedBitDepths;
@property(assign) ICScannerBitDepth bitDepth;
/* The units of measurement, and the unit to use. */
@property(readonly) NSIndexSet *supportedMeasurementUnits;
@property(assign) ICScannerMeasurementUnit measurementUnit;
/* The resolutions, and the resolution to use. */
@property(readonly) NSIndexSet *supportedResolutions;
@property(readonly) NSIndexSet *preferredResolutions;
@property(assign) NSUInteger resolution;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The native resolutions of the unit. */
@property(readonly) NSUInteger nativeXResolution;
@property(readonly) NSUInteger nativeYResolution;
#endif
/* The scale factors, and the scale factor to use. */
@property(readonly) NSIndexSet *supportedScaleFactors;
@property(readonly) NSIndexSet *preferredScaleFactors;
@property(assign) NSUInteger scaleFactor;
/* The templates and the features of the vendor. */
@property(readonly) NSArray *templates;
@property(readonly) NSArray *vendorFeatures;
/* The size of the scan surface, the area to scan and its orientation. */
@property(readonly) NSSize physicalSize;
@property(assign) NSRect scanArea;
@property(assign) ICEXIFOrientationType scanAreaOrientation;
/* The threshold of black and white scans. */
@property(readonly) BOOL acceptsThresholdForBlackAndWhiteScanning;
@property(assign) BOOL usesThresholdForBlackAndWhiteScanning;
@property(readonly) unsigned char defaultThresholdForBlackAndWhiteScanning;
@property(assign) unsigned char thresholdForBlackAndWhiteScanning;
/* The state of the unit and of its scans. */
@property(readonly) ICScannerFunctionalUnitState state;
@property(readonly) BOOL scanInProgress;
@property(readonly) CGFloat scanProgressPercentDone;
/* The overview scan. */
@property(readonly) BOOL canPerformOverviewScan;
@property(readonly) BOOL overviewScanInProgress;
@property(readonly) CGImageRef overviewImage;
@property(assign) NSUInteger overviewResolution;
@end

/* A flatbed. */
@interface ICScannerFunctionalUnitFlatbed : ICScannerFunctionalUnit {
@private
	id _retro_ICScannerFunctionalUnitFlatbed_reserved[1];
}
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The document types, the type to use and its size. */
@property(readonly) NSIndexSet *supportedDocumentTypes;
@property(assign) ICScannerDocumentType documentType;
@property(readonly) NSSize documentSize;
#endif
@end

/* A unit for positive transparencies. */
@interface ICScannerFunctionalUnitPositiveTransparency : ICScannerFunctionalUnit {
@private
	id _retro_ICScannerFunctionalUnitPositiveTransparency_reserved[1];
}
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The document types, the type to use and its size. */
@property(readonly) NSIndexSet *supportedDocumentTypes;
@property(assign) ICScannerDocumentType documentType;
@property(readonly) NSSize documentSize;
#endif
@end

/* A unit for negative transparencies. */
@interface ICScannerFunctionalUnitNegativeTransparency : ICScannerFunctionalUnit {
@private
	id _retro_ICScannerFunctionalUnitNegativeTransparency_reserved[1];
}
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The document types, the type to use and its size. */
@property(readonly) NSIndexSet *supportedDocumentTypes;
@property(assign) ICScannerDocumentType documentType;
@property(readonly) NSSize documentSize;
#endif
@end

/* A document feeder. */
@interface ICScannerFunctionalUnitDocumentFeeder : ICScannerFunctionalUnit {
@private
	id _retro_ICScannerFunctionalUnitDocumentFeeder_reserved[1];
}
/* The document types, the type to use and its size. */
@property(readonly) NSIndexSet *supportedDocumentTypes;
@property(assign) ICScannerDocumentType documentType;
@property(readonly) NSSize documentSize;
/* Duplex scans. */
@property(readonly) BOOL supportsDuplexScanning;
@property(assign) BOOL duplexScanningEnabled;
/* Tell if a document is in the feeder. */
@property(readonly) BOOL documentLoaded;
/* The orientations of the odd and the even pages. */
@property(assign) ICEXIFOrientationType oddPageOrientation;
@property(assign) ICEXIFOrientationType evenPageOrientation;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* Tell if the feeder gives the pages in reverse order. */
@property(readonly) BOOL reverseFeederPageOrder;
#endif
@end

#endif /* _IMAGECAPTURECORE_ICSCANNERFUNCTIONALUNITS_H */
