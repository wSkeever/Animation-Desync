#include "RE/Skyrim.h"
#include "SKSE/SKSE.h"
using namespace RE;

namespace AnimationDesync {
    void DesyncAnimations() {
        TESDataHandler* dataHandler = TESDataHandler::GetSingleton();
        if (!dataHandler) {
            return;
        }
        std::vector<RE::TESForm*> forms;
        auto append = [&](auto&& array) {
            for (auto* form : array) {
                if (form) {
                    forms.push_back(form);
                }
            }
        };
        append(dataHandler->GetFormArray<RE::ScrollItem>());
        append(dataHandler->GetFormArray<RE::TESObjectACTI>());
        append(dataHandler->GetFormArray<RE::BGSTalkingActivator>());
        append(dataHandler->GetFormArray<RE::TESObjectARMO>());
        append(dataHandler->GetFormArray<RE::TESObjectBOOK>());
        append(dataHandler->GetFormArray<RE::TESObjectCONT>());
        append(dataHandler->GetFormArray<RE::TESObjectDOOR>());
        append(dataHandler->GetFormArray<RE::IngredientItem>());
        append(dataHandler->GetFormArray<RE::TESObjectLIGH>());
        append(dataHandler->GetFormArray<RE::TESObjectMISC>());
        append(dataHandler->GetFormArray<RE::TESObjectSTAT>());
        append(dataHandler->GetFormArray<RE::BGSMovableStatic>());
        append(dataHandler->GetFormArray<RE::TESObjectTREE>());
        append(dataHandler->GetFormArray<RE::TESFlora>());
        append(dataHandler->GetFormArray<RE::TESFurniture>());
        append(dataHandler->GetFormArray<RE::TESObjectWEAP>());
        append(dataHandler->GetFormArray<RE::TESAmmo>());
        append(dataHandler->GetFormArray<RE::TESNPC>());
        append(dataHandler->GetFormArray<RE::TESKey>());
        append(dataHandler->GetFormArray<RE::AlchemyItem>());
        append(dataHandler->GetFormArray<RE::BGSProjectile>());
        append(dataHandler->GetFormArray<RE::BGSHazard>());
        append(dataHandler->GetFormArray<RE::TESSoulGem>());
        append(dataHandler->GetFormArray<RE::TESObjectANIO>());
        append(dataHandler->GetFormArray<RE::BGSArtObject>());
        for (auto* form : forms) {
            if (form) {
                form->formFlags |= RE::TESForm::RecordFlags::kRandomAnim;
            }
        }
    }

    SKSEPluginLoad(const SKSE::LoadInterface* skse) {
        SKSE::Init(skse);
        SKSE::GetMessagingInterface()->RegisterListener([](SKSE::MessagingInterface::Message* message) {
            if (message->type == SKSE::MessagingInterface::kDataLoaded) {
                DesyncAnimations();
            }
        });

        return true;
    }
}