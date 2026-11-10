// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CXVictoryStage.generated.h"

class UCameraComponent;
class USkeletalMeshComponent;
class UAnimationAsset;

/**
 * 보스 처치 후 승리 춤 무대.
 * - 레벨에 하나 배치하고, 카메라와 춤출 메시 3개(파티원 2 + 보스)의 위치를 뷰포트에서 잡는다.
 * - 메시와 춤 애니는 BP에서 지정한다. 평소에는 메시를 숨겨 둔다.
 * - Play()가 불리면 메시를 보이고 춤을 반복 재생, 필드 플레이어를 숨기고 카메라를 무대 카메라로 넘긴다.
 */
UCLASS()
class CXVI_API ACXVictoryStage : public AActor
{
	GENERATED_BODY()

public:
	ACXVictoryStage();

	UFUNCTION(BlueprintCallable, Category = "CXVI|Field|Victory")
	void Play();

protected:
	virtual void BeginPlay() override;

private:
	void StartDance(USkeletalMeshComponent* InMesh, UAnimationAsset* InDance) const;

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Victory")
	TObjectPtr<USceneComponent> Root;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Victory")
	TObjectPtr<UCameraComponent> StageCamera;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Victory")
	TObjectPtr<USkeletalMeshComponent> DancerA;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Victory")
	TObjectPtr<USkeletalMeshComponent> DancerB;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Victory")
	TObjectPtr<USkeletalMeshComponent> BossDancer;

	UPROPERTY(EditAnywhere, Category = "Victory")
	TObjectPtr<UAnimationAsset> DanceA;

	UPROPERTY(EditAnywhere, Category = "Victory")
	TObjectPtr<UAnimationAsset> DanceB;

	UPROPERTY(EditAnywhere, Category = "Victory")
	TObjectPtr<UAnimationAsset> BossDance;

	// 필드 카메라에서 무대 카메라로 넘어가는 시간(초)
	UPROPERTY(EditAnywhere, Category = "Victory", meta = (ClampMin = "0.0"))
	float CameraBlendTime = 1.0f;

private:
	bool bPlaying = false;
};
