// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CXVI/Character/Combat/CXCombatCharacterBase.h"
#include "Foundation/Combat/CXCombatTypes.h"
#include "CXCombatCharacterEnemy.generated.h"

class UCXEnemyDefinition;

/**
 * 
 */
UCLASS()
class CXVI_API ACXCombatCharacterEnemy : public ACXCombatCharacterBase
{
	GENERATED_BODY()

public:
	ACXCombatCharacterEnemy();

	void SetInitialAttributes(const FCXInitialAttributes& InAttributes) { InitialAttributes = InAttributes; }

	void SetIsBoss(bool bInIsBoss) { bIsBoss = bInIsBoss; }
	void SetEnemyDisplayName(const FText& InDisplayName) { EnemyDisplayName = InDisplayName; }

	FORCEINLINE bool IsBoss() const { return bIsBoss; }
	FORCEINLINE const FText& GetEnemyDisplayName() const { return EnemyDisplayName; }

protected:
	virtual void PostInitializeComponents() override;

	virtual void SelectTargetPhase() override;


	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Attribute")
	TObjectPtr<class UCXCombatEnemyAttributeSet> AttributeSet;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Focus")
	TObjectPtr<class USceneComponent> EnemyTargetFocusPoint;

private:
	FCXInitialAttributes InitialAttributes;

	// 보스는 머리 위 HpBar 대신 전투 HUD의 보스 HP UI로 표시
	bool bIsBoss = false;

	FText EnemyDisplayName;
};
