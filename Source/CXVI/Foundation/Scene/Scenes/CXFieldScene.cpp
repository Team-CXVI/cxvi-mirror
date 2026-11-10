// Fill out your copyright notice in the Description page of Project Settings.


#include "CXFieldScene.h"
#include "CXVI/Foundation/Scene/Scenes/CXCombatScene.h"
#include "CXVI/Character/Field/CXFieldEnemy.h"
#include "CXVI/Foundation/Field/FieldEnemySpawning/CXFieldEnemySubsystem.h"
#include "CXVI/Foundation/Field/FieldEnemySpawning/CXFieldEnemySpawner.h"
#include "Foundation/Scene/CXSceneSubsystem.h"
#include "Tags/CXGameplayTags.h"
#include "UI/CXActivatableWidget.h"
#include "UI/CXUIManagerSubsystem.h"
#include "UI/CXUISettings.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(CXFieldScene)

void UCXFieldScene::OnResume(const FCXSceneContext& InContext)
{
	Super::OnResume(InContext);

	const FCXCombatResult* Result = InContext.GetPayload<FCXCombatResult>();

	if (nullptr == Result)
	{
		return;
	}

	// 스포너와 관계없이 표시해야 하므로 필드 적 처리보다 먼저 확인
	if (Result->bVictory && Result->bBossDefeated)
	{
		ShowGameClearScreen();
	}

	UWorld* World = GetWorld();
	UCXFieldEnemySubsystem* EnemySubsystem = IsValid(World) ? World->GetSubsystem<UCXFieldEnemySubsystem>() : nullptr;
	if (!IsValid(EnemySubsystem))
	{
		return;
	}

	const FName SpawnId = EnemySubsystem->GetSpawnedId();
	EnemySubsystem->SetSpawnedId(NAME_None);

	if (!Result->bVictory || SpawnId.IsNone())
	{
		return;
	}

	ACXFieldEnemySpawner* Spawner = EnemySubsystem->FindSpawner(SpawnId);
	ACXFieldEnemy* Enemy = IsValid(Spawner) ? Spawner->GetSpawnedEnemy() : nullptr;
	if (IsValid(Enemy))
	{
		Enemy->Defeat();
	}
}

void UCXFieldScene::OnSuspend()
{
	Super::OnSuspend();
}

void UCXFieldScene::OnExit()
{
	Super::OnExit();
}

void UCXFieldScene::SetupSceneInput()
{
	Super::SetupSceneInput();
}

void UCXFieldScene::ShowGameClearScreen()
{
	UCXUIManagerSubsystem* UIManager = UCXUIManagerSubsystem::TryGet(this);
	if (nullptr == UIManager)
	{
		return;
	}

	const TSubclassOf<UCXActivatableWidget> WidgetClass = GetDefault<UCXUISettings>()->GameClearClass.LoadSynchronous();
	if (nullptr == WidgetClass)
	{
		UE_LOG(LogCXScene, Warning, TEXT("FieldScene : 클리어 화면 클래스가 지정되지 않았습니다. (Project Settings > Game > CXVI UI)"));
		return;
	}

	UIManager->PushWidgetToLayer<UCXActivatableWidget>(CXVIGameplayTags::UI_Layer_GameMenu, WidgetClass);
}