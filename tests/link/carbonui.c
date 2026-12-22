/*
 * carbonui.c: include the Carbon umbrella header and call functions of
 * HIToolbox (Carbon Events, the Window Manager, the Menu Manager, the
 * Control Manager, the Dialog Manager, the Scrap Manager and Appearance),
 * so that the program links against the stubs of the Carbon framework.
 * It uses only functions of Mac OS X 10.0, so that it links for each
 * release. The HIView, HIShape and HIToolbar calls of 10.2 are only for
 * a deployment target of 10.2 or later.
 */
#include <Carbon/Carbon.h>

/* Count the events that the handler receives. */
static int events;

/* Count an event and give it to the next handler. */
static OSStatus count_event(EventHandlerCallRef call, EventRef event, void *data)
{
	(void)data;
	events++;
	return CallNextEventHandler(call, event);
}

/* Return 0 when every call gives the expected result. */
int main(void)
{
	static const EventTypeSpec spec = {kEventClassCommand, kEventCommandProcess};
	EventHandlerUPP upp;
	EventHandlerRef handler;
	EventRef event;
	WindowRef window;
	ControlRef button;
	MenuRef menu;
	ScrapRef scrap;
	TXNFeatureBits txnFeatures;
	UInt32 itemCount;
	SInt32 metric;
	Rect r = {100, 100, 300, 400};

	if (GetCurrentEventLoop() == NULL || GetMainEventLoop() == NULL)
		return 1;
	upp = NewEventHandlerUPP(count_event);
	if (InstallEventHandler(GetApplicationEventTarget(), upp, 1, &spec, NULL, &handler) != noErr)
		return 2;
	if (CreateEvent(NULL, kEventClassCommand, kEventCommandProcess, GetCurrentEventTime(),
	                kEventAttributeNone, &event) != noErr)
		return 3;
	if (GetEventClass(event) != kEventClassCommand)
		return 4;
	ReleaseEvent(event);
	RemoveEventHandler(handler);
	DisposeEventHandlerUPP(upp);

	if (CreateNewWindow(kDocumentWindowClass, kWindowStandardDocumentAttributes, &r,
	                    &window) != noErr)
		return 5;
	SetWindowTitleWithCFString(window, CFSTR("carbonui"));
	SetRect(&r, 20, 20, 100, 40);
	if (CreatePushButtonControl(window, &r, CFSTR("OK"), &button) != noErr)
		return 6;
	if (IsWindowVisible(window))
		return 7;
	DisposeWindow(window);

	if (CreateNewMenu(128, 0, &menu) != noErr)
		return 8;
	AppendMenuItemTextWithCFString(menu, CFSTR("Item"), 0, kHICommandOK, NULL);
	if (CountMenuItems(menu) != 1)
		return 9;
	/* The x86_64 libraries of Mac OS X 10.6 do not have the functions in
	 * "#if !__LP64__" in this program. */
#if !__LP64__
	DisposeMenu(menu);

	if (GetCurrentScrap(&scrap) != noErr)
		return 10;
#else
	CFRelease(menu);
	(void)scrap;
#endif
	if (GetThemeMetric(kThemeMetricScrollBarWidth, &metric) != noErr)
		return 11;
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1020
	{
		HIRect hr = {{0, 0}, {10, 10}};
		HIShapeRef shape = HIShapeCreateWithRect(&hr);
		HIToolbarRef toolbar;

		if (shape == NULL || HIShapeIsEmpty(shape))
			return 12;
		CFRelease(shape);
		if (HIToolbarCreate(CFSTR("org.clang-retro.carbonui"), kHIToolbarNoAttributes,
		                    &toolbar) != noErr)
			return 13;
		CFRelease(toolbar);
	}
#endif
#if !__LP64__
	if (TXNVersionInformation(&txnFeatures) == 0)
		return 14;
#else
	(void)txnFeatures;
#endif
	if (GetDataBrowserItemCount(NULL, kDataBrowserNoItem, false, kDataBrowserItemAnyState,
	                            &itemCount) == noErr)
		return 15;
	{
		UInt32 urlVersion;
#if !__LP64__
		/* The 64-bit SDK does not have the Color Picker. */
		RGBColor rgb = {0xFFFF, 0, 0};
		HSVColor hsv;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 101500
		/* macOS 10.15 does not have URL Access. */
		if (URLGetURLAccessVersion(&urlVersion) != noErr)
			return 18;
#else
		(void)urlVersion;
#endif
#if !__LP64__
		if (SndSoundManagerVersion().majorRev == 0)
			return 19;
		SysBeep(1);
#endif
		if (OSADispose(NULL, kOSANullScript) == noErr)
			events++;
		if (SRIdle() == noErr)
			events++;
#if !__LP64__
		if (PMSessionEndPage(NULL) == noErr)
			events++;
#if MAC_OS_X_VERSION_MIN_REQUIRED < 1080
		/* 10.8 hides HTML Rendering from programs for 10.8 and later. */
		HRScreenConfigurationChanged();
#endif
		RGB2HSV(&rgb, &hsv);
#endif
		if (AHGotoMainTOC(kAHApplicationHelpTOC) == noErr)
			events++;
	}
#if !__LP64__
	{
		TypeSelectRecord tsr;

		TypeSelectClear(&tsr);
	}
#endif
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1020
	{
#if !__LP64__
		/* The 64-bit SDK does not have Navigation Services. */
		NavDialogCreationOptions navOptions;
		CFIndex layouts;

		if (NavGetDefaultDialogCreationOptions(&navOptions) != noErr)
			return 16;
		if (KLGetKeyboardLayoutCount(&layouts) != noErr)
			return 17;
#endif
		if (FPIsFontPanelVisible())
			events++;
	}
#endif
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1030
	if (InkUserWritingMode() == kInkWriteAnywhere)
		events++;
#endif
	return events;
}
