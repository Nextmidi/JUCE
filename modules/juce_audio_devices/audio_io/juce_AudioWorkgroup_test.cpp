/*
  ==============================================================================

   This file is part of the JUCE framework.
   Copyright (c) Raw Material Software Limited

   JUCE is an open source framework subject to commercial or open source
   licensing.

   By downloading, installing, or using the JUCE framework, or combining the
   JUCE framework with any other source code, object code, content or any other
   copyrightable work, you agree to the terms of the JUCE End User Licence
   Agreement, and all incorporated terms including the JUCE Privacy Policy and
   the JUCE Website Terms of Service, as applicable, which will bind you. If you
   do not agree to the terms of these agreements, we will not license the JUCE
   framework to you, and you must discontinue the installation or download
   process and cease use of the JUCE framework.

   JUCE End User Licence Agreement: https://juce.com/legal/juce-8-licence/
   JUCE Privacy Policy: https://juce.com/juce-privacy-policy
   JUCE Website Terms of Service: https://juce.com/juce-website-terms-of-service/

   Or:

   You may also use this code under the terms of the AGPLv3:
   https://www.gnu.org/licenses/agpl-3.0.en.html

   THE JUCE FRAMEWORK IS PROVIDED "AS IS" WITHOUT ANY WARRANTY, AND ALL
   WARRANTIES, WHETHER EXPRESSED OR IMPLIED, INCLUDING WARRANTY OF
   MERCHANTABILITY OR FITNESS FOR A PARTICULAR PURPOSE, ARE DISCLAIMED.

  ==============================================================================
*/

#if JUCE_MAC && JUCE_AUDIOWORKGROUP_TYPES_AVAILABLE
 #include <AudioToolbox/AudioWorkInterval.h>
 #include <mach/mach.h>
#endif

namespace juce
{

struct AudioWorkgroupTests final : public UnitTest
{
    AudioWorkgroupTests() : UnitTest ("AudioWorkgroup native ports", UnitTestCategories::audio) {}

    void runTest() override
    {
        beginTest ("Empty workgroups and zero ports remain disengaged");
        expect (AudioWorkgroup{}.copyNativePort() == 0);
        expect (! static_cast<bool> (AudioWorkgroup::fromNativePort (0)));

       #if JUCE_MAC && JUCE_AUDIOWORKGROUP_TYPES_AVAILABLE
        if (@available (macOS 11.0, *))
        {
            beginTest ("Imported workgroups survive release of the port and original workgroup");
            auto nativeWorkgroup = AudioWorkIntervalCreate ("JUCE native port test", OS_CLOCK_MACH_ABSOLUTE_TIME, nullptr);
            expect (nativeWorkgroup != nullptr);

            if (nativeWorkgroup == nullptr)
                return;

            auto original = makeRealAudioWorkgroup (nativeWorkgroup);
            os_release (nativeWorkgroup);
            const auto port = original.copyNativePort();
            expect (port != 0);

            if (port == 0)
                return;

            auto imported = AudioWorkgroup::fromNativePort (port);
            expectEquals (mach_port_deallocate (mach_task_self(), port), KERN_SUCCESS);
            expect (static_cast<bool> (imported));
            original.reset();

            WorkgroupToken token;
            imported.join (token);
            expect (static_cast<bool> (token));
            token.reset();
            expect (! static_cast<bool> (token));
        }
       #else
        beginTest ("Unsupported platforms reject native ports");
        expect (! static_cast<bool> (AudioWorkgroup::fromNativePort (1)));
       #endif
    }
};

static AudioWorkgroupTests audioWorkgroupTests;

} // namespace juce
