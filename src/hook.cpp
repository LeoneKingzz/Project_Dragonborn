#include "hook.h"

namespace hooks
{
	class OurEventSink :
	    public RE::BSTEventSink<RE::TESTrackedStatsEvent>
	{
		OurEventSink() = default;
		OurEventSink(const OurEventSink&) = delete;
		OurEventSink(OurEventSink&&) = delete;
		OurEventSink& operator=(const OurEventSink&) = delete;
		OurEventSink& operator=(OurEventSink&&) = delete;

	public:
		static OurEventSink* GetSingleton()
		{
			static OurEventSink singleton;
			return &singleton;
		}

		RE::BSEventNotifyControl ProcessEvent(const RE::TESTrackedStatsEvent *event, RE::BSTEventSource<RE::TESTrackedStatsEvent> *)
		{
			if (!event || event->stat.empty())
			{
				return RE::BSEventNotifyControl::kContinue;
			}

			if (event->stat == "Dragon Souls Collected")
			{
				logger::info("Dragon Soul Event Recieved");

				const auto player = RE::PlayerCharacter::GetSingleton();

				player->AsActorValueOwner()->ModActorValue(RE::ActorValue::kHealth, 10.0f);
				player->AsActorValueOwner()->ModActorValue(RE::ActorValue::kStamina, 10.0f);
				player->AsActorValueOwner()->ModActorValue(RE::ActorValue::kMagicka, 10.0f);

				player->AsActorValueOwner()->RestoreActorValue(RE::ACTOR_VALUE_MODIFIER::kDamage, RE::ActorValue::kHealth, player->AsActorValueOwner()->GetPermanentActorValue(RE::ActorValue::kHealth));
				player->AsActorValueOwner()->RestoreActorValue(RE::ACTOR_VALUE_MODIFIER::kDamage, RE::ActorValue::kStamina, player->AsActorValueOwner()->GetPermanentActorValue(RE::ActorValue::kStamina));
				player->AsActorValueOwner()->RestoreActorValue(RE::ACTOR_VALUE_MODIFIER::kDamage, RE::ActorValue::kMagicka, player->AsActorValueOwner()->GetPermanentActorValue(RE::ActorValue::kMagicka));

				RE::DebugNotification("The dragon soul strengthens your vital essence.");
			}

			return RE::BSEventNotifyControl::kContinue;
		}
	};

	void OnMeleeHitHook::install(){

		auto eventSink = OurEventSink::GetSingleton();
		auto* eventSourceHolder = RE::ScriptEventSourceHolder::GetSingleton();
		eventSourceHolder->AddEventSink<RE::TESTrackedStatsEvent>(eventSink);
	}

}
