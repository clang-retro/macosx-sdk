/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/AE/AERegistry*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __AEREGISTRY__
#define __AEREGISTRY__

#if defined(__has_include) && __has_include(<CarbonCore/CarbonCore.h>)
#include <CarbonCore/CarbonCore.h>
#else
#include <CoreServices/CoreServices.h>
#endif
#include <AvailabilityMacros.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k


enum {
    cAEList = 'list',
    cApplication = 'capp',
    cArc = 'carc',
    cBoolean = 'bool',
    cCell = 'ccel',
    cChar = 'cha ',
    cColorTable = 'clrt',
    cColumn = 'ccol',
    cDocument = 'docu',
    cDrawingArea = 'cdrw',
    cEnumeration = 'enum',
    cFile = 'file',
    cFixed = 'fixd',
    cFixedPoint = 'fpnt',
    cFixedRectangle = 'frct',
    cGraphicLine = 'glin',
    cGraphicObject = 'cgob',
    cGraphicShape = 'cgsh',
    cGraphicText = 'cgtx',
    cGroupedGraphic = 'cpic',
    cInsertionLoc = 'insl',
    cInsertionPoint = 'cins',
    cIntlText = 'itxt',
    cIntlWritingCode = 'intl',
    cItem = 'citm',
    cLine = 'clin',
    cLongDateTime = 'ldt ',
    cLongFixed = 'lfxd',
    cLongFixedPoint = 'lfpt',
    cLongFixedRectangle = 'lfrc',
    cLongInteger = 'long',
    cLongPoint = 'lpnt',
    cLongRectangle = 'lrct',
    cMachineLoc = 'mLoc',
    cMenu = 'cmnu',
    cMenuItem = 'cmen',
    cObject = 'cobj',
    cObjectSpecifier = 'obj ',
    cOpenableObject = 'coob',
    cOval = 'covl',
    cParagraph = 'cpar',
    cPICT = 'PICT',
    cPixel = 'cpxl',
    cPixelMap = 'cpix',
    cPolygon = 'cpgn',
    cProperty = 'prop',
    cQDPoint = 'QDpt',
    cQDRectangle = 'qdrt',
    cRectangle = 'crec',
    cRGBColor = 'cRGB',
    cRotation = 'trot',
    cRoundedRectangle = 'crrc',
    cRow = 'crow',
    cSelection = 'csel',
    cShortInteger = 'shor',
    cTable = 'ctbl',
    cText = 'ctxt',
    cTextFlow = 'cflo',
    cTextStyles = 'tsty',
    cType = 'type',
    cVersion = 'vers',
    cWindow = 'cwin',
    cWord = 'cwor',
};

enum {
    pBestType = 'pbst',
    pBounds = 'pbnd',
    pClass = 'pcls',
    pClipboard = 'pcli',
    pColor = 'colr',
    pContents = 'pcnt',
    pDefaultType = 'deft',
    pFont = 'font',
    pHasCloseBox = 'hclb',
    pHasTitleBar = 'ptit',
    pIndex = 'pidx',
    pIsFloating = 'isfl',
    pIsFrontProcess = 'pisf',
    pIsModal = 'pmod',
    pIsModified = 'imod',
    pIsResizable = 'prsz',
    pIsStationeryPad = 'pspd',
    pIsZoomable = 'iszm',
    pIsZoomed = 'pzum',
    pName = 'pnam',
    pPointSize = 'ptsz',
    pScriptTag = 'psct',
    pSelection = 'sele',
    pTextStyles = 'txst',
    pUserSelection = 'pusl',
    pVersion = 'vers',
    pVisible = 'pvis',
};

enum {
    kAERequiredSuite = 'reqd',
    kAEMiscStandards = 'misc',
    kAETextSuite = 'TEXT',
    kAETableSuite = 'tbls',
    kAEQDrawSuite = 'qdrw',
    kAEActivate = 'actv',
    kAEClone = 'clon',
    kAEClose = 'clos',
    kAECountElements = 'cnte',
    kAECreateElement = 'crel',
    kAEDelete = 'delo',
    kAEDoObjectsExist = 'doex',
    kAEGetClassInfo = 'qobj',
    kAEGetData = 'getd',
    kAEGetDataSize = 'dsiz',
    kAEGetEventInfo = 'gtei',
    kAEMove = 'move',
    kAEOpen = 'odoc',
    kAEPrint = 'pdoc',
    kAESave = 'save',
    kAESetData = 'setd',
    kAEQuit = 'quit',
    kAEReopenApplication = 'rapp',
    kAEShowPreferences = 'pref',
    kAEApplicationDied = 'obit',
    kAEUndo = 'undo',
    kAERedo = 'redo',
    kAECut = 'cut ',
    kAECopy = 'copy',
    kAEPaste = 'past',
    kAESelect = 'slct',
    kAERevert = 'rvrt',
    kAEMakeObjectsVisible = 'mvis',
    kAEDoScript = 'dosc',
    kAEYes = 'yes ',
    kAENo = 'no  ',
    kAEAsk = 'ask ',
};

enum {
    typeUnicodeText = 'utxt',
    typeStyledUnicodeText = 'sutx',
    typeUTF8Text = 'utf8',
    typeEncodedString = 'encs',
    typeCString = 'cstr',
    typePString = 'pstr',
    typeUTF16ExternalRepresentation = 'ut16',
    typeStyledText = 'STXT',
    typeIntlText = 'itxt',
    typeIntlWritingCode = 'intl',
    typeTextStyles = 'tsty',
    typeScrapStyles = 'styl',
    typeLongDateTime = 'ldt ',
    typeQDPoint = 'QDpt',
    typeFixedPoint = 'fpnt',
    typeFixedRectangle = 'frct',
    typeLongPoint = 'lpnt',
    typeLongRectangle = 'lrct',
    typeLongFixed = 'lfxd',
    typeLongFixedPoint = 'lfpt',
    typeLongFixedRectangle = 'lfrc',
    typeRGBColor = 'cRGB',
    typeColorTable = 'clrt',
    typePixelMap = 'cpix',
    typePict = 'PICT',
    typeTIFF = 'TIFF',
    typeJPEG = 'JPEG',
    typeGIF = 'GIFf',
    typeVersion = 'vers',
    typeElemInfo = 'elin',
    typeEventInfo = 'evin',
    typeParamInfo = 'pmin',
    typePropInfo = 'pinf',
    typeSuiteInfo = 'suin',
};

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __AEREGISTRY__ */
