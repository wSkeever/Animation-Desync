#include "RE/Skyrim.h"
#include "SKSE/SKSE.h"
using namespace RE;

namespace AnimationDesync {
    SKSEPluginLoad(const SKSE::LoadInterface* skse) {
        SKSE::Init(skse);
        SKSE::AllocTrampoline(14);
        SKSE::GetMessagingInterface()->RegisterListener([](SKSE::MessagingInterface::Message* message) {
            if (message->type == SKSE::MessagingInterface::kDataLoaded) {
            }
        });

        return true;
    }
}