// Fill out your copyright notice in the Description page of Project Settings.

#include "CXVictoryStage.h"
#include "Camera/CameraComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Animation/AnimationAsset.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/Pawn.h"
#include "Kismet/GameplayStatics.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(CXVictoryStage)

ACXVictoryStage::ACXVictoryStage()
{
	PrimaryActorTick.bCanEverTick = false;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);

	StageCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("StageCamera"));
	StageCamera->SetupAttachment(Root);

	DancerA = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("DancerA"));
	DancerA->SetupAttachment(Root);

	DancerB = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("DancerB"));
	DancerB->SetupAttachment(Root);

	BossDancer = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("BossDancer"));
	BossDancer->SetupAttachment(Root);

	// 춤추는 메시는 연출용이라 충돌 없음
	for (USkeletalMeshComponent* Mesh : { DancerA.Get(), DancerB.Get(), BossDancer.Get() })
	{
		Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}
}

void ACXVictoryStage::BeginPlay()
{
	Super::BeginPlay();

	// 에디터에서는 위치를 잡도록 보이고, 게임에서는 Play 전까지 숨긴다
	DancerA->SetHiddenInGame(true);
	DancerB->SetHiddenInGame(true);
	BossDancer->SetHiddenInGame(true);
}

void ACXVictoryStage::Play()
{
	if (bPlaying)
	{
		return;
	}
	bPlaying = true;

	StartDance(DancerA, DanceA);
	StartDance(DancerB, DanceB);
	StartDance(BossDancer, BossDance);

	APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0);
	if (!IsValid(PC))
	{
		return;
	}

	// 필드 플레이어는 숨기고 조작을 막는다
	if (APawn* Pawn = PC->GetPawn())
	{
		Pawn->SetActorHiddenInGame(true);
		Pawn->DisableInput(PC);
	}
	PC->SetIgnoreMoveInput(true);
	PC->SetIgnoreLookInput(true);

	PC->SetViewTargetWithBlend(this, CameraBlendTime);
}

void ACXVictoryStage::StartDance(USkeletalMeshComponent* InMesh, UAnimationAsset* InDance) const
{
	if (!IsValid(InMesh))
	{
		return;
	}

	InMesh->SetHiddenInGame(false);

	if (IsValid(InDance))
	{
		InMesh->PlayAnimation(InDance, true);
	}
}
