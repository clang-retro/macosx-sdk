/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * A small I/O Kit driver: it checks that the C++ headers of
 * Kernel.framework compile for a kernel extension.
 */
#include <IOKit/IOService.h>
#include <IOKit/IOLib.h>
#include <IOKit/IOWorkLoop.h>
#include <IOKit/IOTimerEventSource.h>
#include <IOKit/IOBufferMemoryDescriptor.h>
#include <IOKit/IOUserClient.h>
#include <IOKit/pwr_mgt/RootDomain.h>
#include <libkern/c++/OSContainers.h>
#include <libkern/OSAtomic.h>

class org_clangretro_TestDriver : public IOService
{
    OSDeclareDefaultStructors(org_clangretro_TestDriver)

    IOWorkLoop *workLoop;
    IOTimerEventSource *timer;
    SInt32 ticks;

    static void timerFired(OSObject *owner, IOTimerEventSource *sender);

public:
    virtual bool start(IOService *provider);
    virtual void stop(IOService *provider);
};

OSDefineMetaClassAndStructors(org_clangretro_TestDriver, IOService)

void org_clangretro_TestDriver::timerFired(OSObject *owner, IOTimerEventSource *sender)
{
    org_clangretro_TestDriver *me = OSDynamicCast(org_clangretro_TestDriver, owner);
    if (me != NULL && OSIncrementAtomic(&me->ticks) < 10)
        sender->setTimeoutMS(100);
}

bool org_clangretro_TestDriver::start(IOService *provider)
{
    if (!IOService::start(provider))
        return false;
    workLoop = getWorkLoop();
    timer = IOTimerEventSource::timerEventSource(this, timerFired);
    if (workLoop == NULL || timer == NULL || workLoop->addEventSource(timer) != kIOReturnSuccess)
        return false;
    timer->setTimeoutMS(100);

    OSDictionary *dict = OSDictionary::withCapacity(2);
    OSNumber *num = OSNumber::withNumber(42ULL, 32);
    if (dict != NULL && num != NULL) {
        dict->setObject("Answer", num);
        setProperty("TestValues", dict);
    }
    if (num != NULL)
        num->release();
    if (dict != NULL)
        dict->release();

    IOBufferMemoryDescriptor *buf =
        IOBufferMemoryDescriptor::withCapacity(page_size, kIODirectionInOut);
    if (buf != NULL) {
        bzero(buf->getBytesNoCopy(), buf->getLength());
        buf->release();
    }
    IOLog("%s: started on %s\n", getName(), provider->getName());
    registerService();
    return true;
}

void org_clangretro_TestDriver::stop(IOService *provider)
{
    if (timer != NULL) {
        timer->cancelTimeout();
        workLoop->removeEventSource(timer);
        timer->release();
        timer = NULL;
    }
    IOService::stop(provider);
}
