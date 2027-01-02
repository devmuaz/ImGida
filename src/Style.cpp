#include <ImGida/Theme.hpp>
#include "detail/Primitives.hpp"

#include <algorithm>
#include <cassert>

namespace ImGida {
    namespace {
        thread_local const StyleScope* activeStyle = nullptr;
        thread_local const ComponentScope* activeComponent = nullptr;

        template <typename T> void MergeValue(std::optional<T>& value, const std::optional<T>& next) {
            if (next)
                value = next;
        }

        void MergeState(StateStyle& dst, const StateStyle& src) {
            MergeValue(dst.background, src.background);
            MergeValue(dst.foreground, src.foreground);
            MergeValue(dst.border, src.border);
            MergeValue(dst.opacity, src.opacity);
        }
    } // namespace

    void Style::Merge(const Style& src) {
        MergeValue(width, src.width);
        MergeValue(height, src.height);
        MergeValue(radius, src.radius);
        MergeValue(padding, src.padding);
        MergeValue(gap, src.gap);
        MergeValue(borderWidth, src.borderWidth);
        MergeValue(fontSize, src.fontSize);
        MergeValue(iconSize, src.iconSize);
        if (src.font)
            font = src.font;
        MergeValue(animated, src.animated);
        MergeValue(background, src.background);
        MergeValue(foreground, src.foreground);
        MergeValue(border, src.border);
        MergeValue(opacity, src.opacity);
        MergeState(normal, {src.background, src.foreground, src.border, src.opacity});
        MergeState(normal, src.normal);
        MergeState(hovered, src.hovered);
        MergeState(pressed, src.pressed);
        MergeState(focused, src.focused);
        MergeState(selected, src.selected);
        MergeState(invalid, src.invalid);
        MergeState(busy, src.busy);
        MergeState(disabled, src.disabled);
    }

    StateStyle Style::Resolve(const Interaction& state) const {
        StateStyle result{background, foreground, border, opacity};
        MergeState(result, normal);
        if (state.selected)
            MergeState(result, selected);
        if (state.focused)
            MergeState(result, focused);
        if (state.hovered)
            MergeState(result, hovered);
        if (state.pressed)
            MergeState(result, pressed);
        if (state.invalid)
            MergeState(result, invalid);
        if (state.busy)
            MergeState(result, busy);
        if (state.disabled)
            MergeState(result, disabled);
        return result;
    }

    Style& ComponentStyles::operator[](Component component) {
        if (!m_Table)
            m_Table = std::make_shared<Table>();
        else if (m_Table.use_count() > 1)
            m_Table = std::make_shared<Table>(*m_Table);
        return (*m_Table)[component];
    }

    const Style* ComponentStyles::Find(Component component) const {
        if (!m_Table)
            return nullptr;
        const auto found = m_Table->find(component);
        return found == m_Table->end() ? nullptr : &found->second;
    }

    StyleScope::StyleScope(const Style& style) : StyleScope(Component::All, style) {
    }

    StyleScope::StyleScope(Component target, const Style& style)
        : m_Style(style), m_Target(target), m_Context(ImGui::GetCurrentContext()), m_Previous(activeStyle) {
        activeStyle = this;
    }

    StyleScope::~StyleScope() {
        assert(activeStyle == this);
        activeStyle = m_Previous;
    }

    void StyleScope::Apply(Component target, Style& style) const {
        if (m_Previous)
            m_Previous->Apply(target, style);
        if (m_Context == ImGui::GetCurrentContext() && (m_Target == target || m_Target == Component::All))
            style.Merge(m_Style);
    }

    const Theme& CurrentTheme() noexcept {
        return Detail::ThemeSelection::Current().theme;
    }

    float CurrentScale() noexcept {
        return Detail::ThemeSelection::Current().scale;
    }

    const Style& CurrentStyle() noexcept {
        for (auto* scope = activeComponent; scope; scope = scope->m_Previous)
            if (scope->m_Context == ImGui::GetCurrentContext() && &scope->m_Theme == &CurrentTheme())
                return scope->m_Style;
        return CurrentTheme().style;
    }

    ComponentScope::ComponentScope(Component component, const Style& local, bool layout)
        : m_Item(layout), m_Previous(activeComponent), m_Context(ImGui::GetCurrentContext()),
          m_Base(m_Previous && &m_Previous->m_Theme == &CurrentTheme() ? m_Previous->m_Base : CurrentTheme()),
          m_Scale(CurrentScale()), m_Style(m_Base.style), m_Theme(m_Base), m_Scope(m_Theme, m_Scale) {
        activeComponent = this;
        if (const auto* defaults = m_Base.components.Find(Component::All))
            m_Style.Merge(*defaults);
        if (const auto* defaults = m_Base.components.Find(component))
            m_Style.Merge(*defaults);
        if (activeStyle)
            activeStyle->Apply(component, m_Style);
        m_Style.Merge(local);

        auto& t = m_Theme;
        auto& metrics = t.metrics;
        const auto& s = m_Style;
        // Field measurement and painting both enter this scope. Apply the same preset
        // as labeled buttons without changing surrounding text or multiline output.
        const bool field = component == Component::Input || component == Component::InputGroup ||
                           component == Component::SearchField || component == Component::NumberInput ||
                           component == Component::Select || component == Component::Combobox ||
                           component == Component::Tabs || component == Component::PasswordField;
        if (field && t.controlSize != Size::Standard) {
            metrics.radius = Detail::ButtonRadius(t.controlSize, metrics.radius);
            metrics.iconSize *= Detail::ButtonIconSize(t.controlSize, false) / 16.f;
        }
        auto assign = [](float& field, std::optional<float> value) {
            if (value)
                field = std::max(0.f, *value);
        };
        for (auto* preset : {&metrics.extraSmall, &metrics.compact, &metrics.standard, &metrics.large,
                             &metrics.comfortable}) {
            assign(preset->height, s.height);
            if (s.padding) {
                preset->paddingX = std::max(0.f, s.padding->x);
                preset->paddingY = std::max(0.f, s.padding->y);
            }
        }
        if (s.padding)
            metrics.fieldPaddingY = std::max(0.f, s.padding->y);
        assign(metrics.gap, s.gap);
        assign(metrics.fieldGap, s.gap);
        assign(metrics.checkboxGap, s.gap);
        assign(metrics.switchGap, s.gap);
        assign(metrics.popupRadius, s.radius);
        assign(metrics.radius, s.radius);
        assign(metrics.checkboxRadius, s.radius);
        assign(metrics.borderWidth, s.borderWidth);
        assign(metrics.iconSize, s.iconSize);
        if (s.animated)
            t.motion.enabled = t.motion.enabled && *s.animated;
        auto color = [&](ImGuiCol key, Color value) {
            ImGui::PushStyleColor(key, value);
            ++m_Colors;
        };
        const auto normal = s.Resolve({});
        if (normal.background) {
            t.inputFill = t.surface = t.neutral.resting.background = *normal.background;
            if (component != Component::Progress)
                t.accent.resting.background = *normal.background;
            color(ImGuiCol_FrameBg, *normal.background);
        }
        if (normal.foreground) {
            t.text = t.accent.resting.foreground = t.neutral.resting.foreground = *normal.foreground;
            color(ImGuiCol_Text, t.text);
        }
        if (normal.border) {
            t.border = t.inputBorder = *normal.border;
            color(ImGuiCol_Border, t.border);
        }
        if (s.hovered.background)
            t.menuHighlight = t.accent.hovered = t.neutral.hovered = *s.hovered.background;
        if (s.pressed.background)
            t.accent.pressed = t.neutral.pressed = *s.pressed.background;
        if (s.disabled.foreground)
            t.disabled.foreground = *s.disabled.foreground;
        if (s.disabled.background)
            t.disabled.background = *s.disabled.background;
        if (s.focused.border)
            t.focus = t.inputFocusBorder = *s.focused.border;
        if (s.invalid.border)
            t.destructive = *s.invalid.border;
        m_ParentAlpha = ImGui::GetStyle().Alpha;
        // A global opacity is one inherited value even through several nested layouts.
        if (m_Previous && m_Previous->m_Context == m_Context && m_Previous->m_Alpha == m_ParentAlpha &&
            normal.opacity && normal.opacity == m_Previous->m_Style.Resolve({}).opacity)
            m_ParentAlpha = m_Previous->m_ParentAlpha;
        m_Alpha = m_ParentAlpha * std::clamp(normal.opacity.value_or(1.f), 0.f, 1.f);
        if (m_Alpha != ImGui::GetStyle().Alpha) {
            ImGui::PushStyleVar(ImGuiStyleVar_Alpha, m_Alpha);
            ++m_Vars;
        }
        if (s.font)
            t.mediumFont = s.font;
        const auto& body = t.typography.body;
        const bool inherited = m_Previous && m_Previous->m_Context == m_Context &&
                               &m_Previous->m_Base == &m_Base && m_Previous->m_Scale == m_Scale;
        const float preset = field ? Detail::ButtonFontSize(t.controlSize) : 0.f;
        const float size = s.fontSize.value_or(preset > 0 ? preset : inherited ? 0.f : body.size);
        ImFont* font = s.font ? s.font : inherited ? nullptr : body.font;
        if (font || size > 0) {
            const auto& host = ImGui::GetStyle();
            const float factor = std::max(.001f, host.FontScaleMain * host.FontScaleDpi);
            ImGui::PushFont(font, std::max(0.f, size) * m_Scale / factor);
            m_Font = true;
        }
    }

    Detail::StateOpacity::StateOpacity(const StateStyle& state) {
        if (!state.opacity || !activeComponent || activeComponent->m_Context != ImGui::GetCurrentContext())
            return;
        const auto& scope = *activeComponent;
        if (state.opacity == scope.m_Style.Resolve({}).opacity)
            return;
        const float modifier = scope.m_Alpha > 0 ? ImGui::GetStyle().Alpha / scope.m_Alpha : 1.f;
        ImGui::PushStyleVar(
            ImGuiStyleVar_Alpha, scope.m_ParentAlpha * modifier * std::clamp(*state.opacity, 0.f, 1.f)
        );
        m_Pushed = true;
    }

    Detail::StateOpacity::~StateOpacity() {
        if (m_Pushed)
            ImGui::PopStyleVar();
    }

    float Detail::RoleSize(TextStyle role) {
        if (CurrentStyle().fontSize || role.size <= 0)
            return 0;
        const auto& style = ImGui::GetStyle();
        return role.size * CurrentScale() / std::max(.001f, style.FontScaleMain * style.FontScaleDpi);
    }

    ComponentScope::~ComponentScope() {
        assert(activeComponent == this);
        if (m_Font)
            ImGui::PopFont();
        ImGui::PopStyleVar(m_Vars);
        ImGui::PopStyleColor(m_Colors);
        activeComponent = m_Previous;
    }
} // namespace ImGida
