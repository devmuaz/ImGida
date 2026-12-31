#include <ImGida/Motion.hpp>
#include <ImGida/Theme.hpp>
#include <algorithm>

namespace ImGida {
    float Ease(float t, Easing curve) noexcept {
        t = std::clamp(t, 0.f, 1.f);
        switch (curve) {
        case Easing::EaseIn:
            return t * t;
        case Easing::EaseOut:
            return t * (2 - t);
        case Easing::EaseInOut:
            return t < .5f ? 2 * t * t : 1 - 2 * (1 - t) * (1 - t);
        default:
            return t;
        }
    }

    float Animate(std::string_view id, float target, std::chrono::milliseconds duration, Easing curve) {
        const char* start = id.empty() ? "" : id.data();
        ImGui::PushID(start, start + id.size());
        auto& store = *ImGui::GetStateStorage();
        const auto fromKey = ImGui::GetID("##motion-from"), toKey = ImGui::GetID("##motion-target");
        const auto timeKey = ImGui::GetID("##motion-progress"), frameKey = ImGui::GetID("##motion-frame");
        ImGui::PopID();
        const int frame = ImGui::GetFrameCount(), last = store.GetInt(frameKey, -1);
        const bool snap =
            !CurrentTheme().motion.enabled || duration.count() <= 0 || last < frame - 1 || last == -1;
        float from = store.GetFloat(fromKey, target), to = store.GetFloat(toKey, target);
        float progress = store.GetFloat(timeKey, 1.f);
        if (snap) {
            from = to = target;
            progress = 1;
        } else {
            if (target != to) {
                from += (to - from) * Ease(progress, curve);
                to = target;
                progress = 0;
            }
            if (frame != last)
                progress = std::min(
                    1.f, progress + ImGui::GetIO().DeltaTime * 1000.f / static_cast<float>(duration.count())
                );
        }
        store.SetFloat(fromKey, from);
        store.SetFloat(toKey, to);
        store.SetFloat(timeKey, progress);
        store.SetInt(frameKey, frame);
        return progress >= 1 ? target : from + (to - from) * Ease(progress, curve);
    }

    float Animate(std::string_view id, float target) {
        const auto& motion = CurrentTheme().motion;
        return Animate(id, target, motion.normal, motion.easing);
    }

    Color Animate(std::string_view id, Color target, std::chrono::milliseconds duration, Easing curve) {
        const char* start = id.empty() ? "" : id.data();
        ImGui::PushID(start, start + id.size());
        const Color color{Animate("r", target.x, duration, curve), Animate("g", target.y, duration, curve),
                          Animate("b", target.z, duration, curve), Animate("a", target.w, duration, curve)};
        ImGui::PopID();
        return color;
    }

    Color Animate(std::string_view id, Color target) {
        const auto& motion = CurrentTheme().motion;
        return Animate(id, target, motion.normal, motion.easing);
    }
} // namespace ImGida
