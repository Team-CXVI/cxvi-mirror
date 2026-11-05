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

/**
 * 전투 Command Menu 화면 (WBP_CombatCommandMenu의 부모, UCXCombatCommandMenuComponent가 표시)
 * - 메뉴 상태에 맞는 패널로 전환하고 스킬 이름을 채움
 * - 입력은 처리하지 않음. 메뉴 조작은 ACXCommandCharacter의 Enhanced Input과 MenuState가 담당
 */
UCLASS(Abstract)
class CXVI_API UCXCombatCommandMenuWidget : public UCommonUserWidget
{
	GENERATED_BODY()
	
public:
	void SetCommandMenu(ECommandMenuState InMenuState, const ACXCombatCharacterPlayer* InCommandCharacter);

private:
	void RefreshSkillNames(const ACXCombatCharacterPlayer* InCommandCharacter);
	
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
};
