#pragma once

#include <ImGida/Theme.hpp>

namespace ImGida::Tests {
    void LayoutInteractions();
    void CustomizationInteractions();
    void PatternsInteractions();
    // Component tests
    void AlertInteractions(float scale);
    void AlertDialogInteractions(const Theme& theme, float scale);
    void AttachmentInteractions(float scale);
    void AvatarInteractions(float scale);
    void BadgeInteractions(float scale);
    void BadgeLink(float scale);
    void BreadcrumbInteractions(float scale);
    void ButtonExamples(float scale);
    void ButtonCorners(const Theme& theme, float scale);
    void ButtonGroupLayout(float scale);
    void MixedButtonGroup(float scale);
    void ButtonGroupInteractions(float scale);
    void ButtonGroupActions(float scale);
    void CheckboxInteractions(const Theme& theme, float scale);
    void ComboboxInteractions(float scale);
    void ComboboxDescriptions(float scale);
    void Chips();
    void CommandInteractions(float scale);
    void ContextPlacement(float scale);
    void ContextInteractions(float scale, float width);
    void DataTableInteractions(float scale);
    void DataTableMenus(float scale);
    void DialogLayout(float scale);
    void DialogCloseControls();
    void DialogOptionsInteractions(const Theme& theme, float scale);
    void Menus();
    void DropdownInteractions(float scale);
    void DropdownChoices(float scale);
    void DropdownPlacement(float scale);
    void EmptyInteractions(float scale);
    void FieldInteractions(float scale);
    void FieldGroupLayout(float scale);
    void HoverCardInteractions(float scale);
    void Icons();
    void InputStates(const Theme& theme, float scale);
    void InputFocus();
    void BoundedInput();
    void InputGroupStates(const Theme& theme, float scale);
    void InputGroupCustomSlots(const Theme& theme, float scale);
    void CopyFieldInteractions(const Theme& theme, float scale);
    void OTPEditing(float scale);
    void ItemInteractions(float scale);
    void ItemMenu();
    void KbdInteractions(float scale);
    void LabelInteractions();
    void MarkerInteractions(float scale);
    void MenubarInteractions(float scale);
    void PopoverInteractions(float scale);
    void ProgressLayout(float scale);
    void RadioGroupInteractions(float scale);
    void Groups();
    void SelectInteractions(float scale);
    void SelectTypeahead();
    void SeparatorLayout(const Theme& theme, float scale);
    void SpinnerExamples(float scale);
    void SwitchInteractions(const Theme& theme, float scale);
    void TableInteractions(float scale);
    void TreeTableInteractions(float scale);
    void TableWrapping(float scale);
    void TabsInteractions(const Theme& theme, float scale);
    void TextareaStates(const Theme& theme, float scale);
    void ThemeScopes();
    void ToggleInteractions(const Theme& theme, float scale);
    void ToggleGroupInteractions(const Theme& theme, float scale);
    void TooltipInteractions(float scale);
    void PassiveTooltips(float scale);

    // Integration tests
    void Editors();
    void Filtering(bool combo);
    void FocusAppearance(const Theme& theme);
    void ImGuiInterop();
    void NativePopupAnchors(float scale);
    void InputGroupPopover(float scale);
    void InputGroupDropdown(float scale);
    void Modals();
    void SelectAndPreview();
    void ShimmerText(float scale);
} // namespace ImGida::Tests
