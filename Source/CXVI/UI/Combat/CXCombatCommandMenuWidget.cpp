// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Combat/CXCombatCommandMenuWidget.h"

#include "Character/Combat/CXCombatCharacterPlayer.h"
#include "Foundation/GameplayData/Types/CXSkillTypes.h"

#include <Components/TextBlock.h>
#include <CommonAnimatedSwitcher.h>

#include UE_INLINE_GENERATED_CPP_BY_NAME(CXCombatCommandMenuWidget)

void UCXCombatCommandMenuWidget::SetCommandMenu(ECommandMenuState InMenuState, const ACXCombatCharacterPlayer* InCommandCharacter)
{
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
