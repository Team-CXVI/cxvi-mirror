// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonUserWidget.h"
#include "Foundation/Combat/CXCombatTypes.h"

#include "CXCombatCommandMenuWidget.generated.h"

class ACXCombatCharacterPlayer;
class UTextBlock;
class UWidget;
class UCommonAnimatedSwitcher;
class UWidgetAnimation;

/**
 * 전투 Command Menu 화면 (WBP_CombatCommandMenu의 부모, UCXCombatCommandMenuComponent가 표시)
 * - 메뉴 상태에 맞는 패널로 전환하고 스킬 이름을 채움
 * - 메뉴가 열릴 때(첫 오픈 / 타겟 선택 취소 후 복귀)와 패널이 바뀔 때 해당 패널의 애니메이션 재생
 *   애니메이션은 WBP의 Animations에 패널별로 만들고 이름을 맞춤 (없으면 재생하지 않음)
 * - 입력은 처리하지 않음. 메뉴 조작은 ACXCommandCharacter의 Enhanced Input과 MenuState가 담당
 */
UCLASS(Abstract)
class CXVI_API UCXCombatCommandMenuWidget : public UCommonUserWidget
{
	GENERATED_BODY()

public:
	// bInOpening : 메뉴가 숨겨져 있다가 이번에 표시되면 true
	void SetCommandMenu(ECommandMenuState InMenuState, const ACXCombatCharacterPlayer* InCommandCharacter, bool bInOpening);

private:
	void RefreshSkillNames(const ACXCombatCharacterPlayer* InCommandCharacter);

	void PlayPanelAnimation(ECommandMenuState InMenuState);

private:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCommonAnimatedSwitcher> MenuSwitcher;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UWidget> ActionPanel;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UWidget> SkillPanel;

	// TODO : 전투 아이템 기능(alpha/feature/combat-item)이 머지되면 아이템 목록 표시
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UWidget> ItemPanel;

	// TODO : 스킬 설명 받기 수정
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> Skill1Text;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> Skill2Text;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> Skill3Text;

	// 패널별 표시 애니메이션 (WBP Animations 이름과 같아야 함)
	UPROPERTY(Transient, meta = (BindWidgetAnimOptional))
	TObjectPtr<UWidgetAnimation> ActionPanelAnim;

	UPROPERTY(Transient, meta = (BindWidgetAnimOptional))
	TObjectPtr<UWidgetAnimation> SkillPanelAnim;

	UPROPERTY(Transient, meta = (BindWidgetAnimOptional))
	TObjectPtr<UWidgetAnimation> ItemPanelAnim;

	// 마지막으로 표시한 메뉴 상태 (패널 전환 판단용)
	ECommandMenuState LastMenuState = ECommandMenuState::ActionMenu;
};
