// SPDX-License-Identifier: MIT
// Optional in-room text/voice event relay for Luxon Server.
//
// This extension operates at the application-defined Realtime RaiseEvent layer.
// It does not implement Photon Chat or Photon Voice's separate wire protocols.

#include <luxon/server/game.hpp>
#include <luxon/server/game_plugin_base.hpp>
#include <luxon/server/game_plugin_registry.hpp>

#include <chrono>
#include <cstdint>
#include <deque>
#include <unordered_map>

namespace server::game_plugins {
namespace {
constexpr uint8_t kChatEventCode = 210;
constexpr uint8_t kVoiceEventCode = 211;

using Clock = std::chrono::steady_clock;
using TimePoint = Clock::time_point;

struct RateWindow {
    std::deque<TimePoint> timestamps;

    bool allow(TimePoint now, std::chrono::milliseconds window, size_t maximum) {
        while (!timestamps.empty() && now - timestamps.front() >= window)
            timestamps.pop_front();

        if (timestamps.size() >= maximum)
            return false;

        timestamps.push_back(now);
        return true;
    }
};
} // namespace

class LuxonVoiceChatPlugin final : public PluginBase {
public:
    using PluginBase::PluginBase;

    Awaitable<Result> OnRaiseEvent(luxon::ser::OperationRequestMessage&, OnRaiseEventCallInfo& info) override {
        if (!info.raiser || !info.raiser->is_valid())
            lco_return Result::Fail;

        const int32_t actor_id = info.raiser->actor_id;
        const TimePoint now = Clock::now();
        Event& event = info.event;

        if (event.code == kChatEventCode) {
            // Reliable ordered delivery for text messages.
            if (!chat_windows_[actor_id].allow(now, std::chrono::seconds(10), 20)) {
                log_->warn("Chat rate limit exceeded by actor {} in game {}", actor_id, game_->id);
                lco_return Result::Fail;
            }

            event.delivery_mode = enet::EnetDeliveryMode::Reliable;
            event.channel = 0;
            lco_return Result::Continue;
        }

        if (event.code == kVoiceEventCode) {
            // Unreliable delivery avoids retransmitting stale voice frames.
            // A 20 ms Opus sender typically emits 50 frames/s; this ceiling
            // permits short bursts while bounding per-actor event volume.
            if (!voice_windows_[actor_id].allow(now, std::chrono::seconds(1), 80)) {
                log_->warn("Voice rate limit exceeded by actor {} in game {}", actor_id, game_->id);
                lco_return Result::Fail;
            }

            event.delivery_mode = enet::EnetDeliveryMode::Unreliable;
            event.channel = 0;
            lco_return Result::Continue;
        }

        lco_return Result::Continue;
    }

    Awaitable<Result> OnLeave(luxon::ser::OperationRequestMessage&, OnLeaveGameCallInfo& info) override {
        if (info.leaver) {
            chat_windows_.erase(info.leaver->actor_id);
            voice_windows_.erase(info.leaver->actor_id);
        }
        lco_return Result::Continue;
    }

private:
    std::unordered_map<int32_t, RateWindow> chat_windows_;
    std::unordered_map<int32_t, RateWindow> voice_windows_;
};

LN_REGISTER_GAME_PLUGIN("luxon-voice-chat", LuxonVoiceChatPlugin)

} // namespace server::game_plugins
