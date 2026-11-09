// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Combat/CXCombatCommandMenuWidget.h"

#include "Character/Combat/CXCombatCharacterPlayer.h"
#include "Foundation/GameplayData/Types/CXSkillTypes.h"

#include <Components/TextBlock.h>
#include <CommonAnimatedSwitcher.h>
#include <Animation/WidgetAnimation.h>

#include UE_INLINE_GENERATED_CPP_BY_NAME(CXCombatCommandMenuWidget)

void UCXCombatCommandMenuWidget::SetCommandMenu(ECommandMenuState InMenuState, const ACXCombatCharacterPlayer* InCommandCharacter, bool bInOpening)
{
	// 열릴 때 또는 패널이 바뀔 때만 재생. 보이는 중 같은 상태가 다시 오면 재생하지 않음
	const bool bShouldPlayAnimation = bInOpening || InMenuState != LastMenuState;
	LastMenuState = InMenuState;

	switch (InMenuState)
	{
	case ECommandMenuState::ActionMenu:
		MenuSwitcher->SetActiveWidget(ActionPanel);
		break;

	case ECommandMenuState::SkillMenu:
		RefreshSkillNames(InCommandCharacter);
		MenuSwitcher->SetActiveWidget(SkillPanel);
		break;

	case ECommandMenuState::ItemMenu:
		MenuSwitcher->SetActiveWidget(ItemPanel);
		break;

	default:
		// TargetSelect에서는 메뉴가 표시되지 않음
		break;
	}

	if (bShouldPlayAnimation)
	{
		PlayPanelAnimation(InMenuState);
	}
}

void UCXCombatCommandMenuWidget::PlayPanelAnimation(ECommandMenuState InMenuState)
{
	UWidgetAnimation* PanelAnimation = nullptr;

	switch (InMenuState)
	{
	case ECommandMenuState::ActionMenu:
		PanelAnimation = ActionPanelAnim;
		break;

	case ECommandMenuState::SkillMenu:
		PanelAnimation = SkillPanelAnim;
		break;

	case ECommandMenuState::ItemMenu:
		PanelAnimation = ItemPanelAnim;
		break;

	default:
		break;
	}

	if (PanelAnimation)
	{
		// 재생 중이어도 처음부터 다시 재생
		PlayAnimation(PanelAnimation);
	}
}

void UCXCombatCommandMenuWidget::RefreshSkillNames(const ACXCombatCharacterPlayer* InCommandCharacter)
{
	UTextBlock* const SkillTexts[] = { Skill1Text.Get(), Skill2Text.Get(), Skill3Text.Get() };

	for (int32 SlotIndex = 0; SlotIndex < UE_ARRAY_COUNT(SkillTexts); ++SlotIndex)
	{
		const FCXSkillRow* SkillRow = IsValid(InCommandCharacter) ? InCommandCharacter->GetSkillRowForSlot(SlotIndex) : nullptr;

		SkillTexts[SlotIndex]->SetText(SkillRow ? SkillRow->DisplayName : FText::GetEmpty());
	}
}
