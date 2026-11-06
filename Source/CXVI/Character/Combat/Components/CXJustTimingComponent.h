// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "CXJustTimingComponent.generated.h"

class UAnimMontage;
class USkeletalMeshComponent;
enum class ECXJustTimingEvent : uint8;

// 판정구간 하나의 실행 상태
struct FCXJustTimingWindow
{
	TWeakObjectPtr<USkeletalMeshComponent> Mesh;
	TWeakObjectPtr<UAnimMontage> Montage;

	int32 CurrentHitNumber = INDEX_NONE;

	float StartPosition = 0.f;
	float Duration = 0.f;
	float SuccessStartRatio = 0.f;
	float SuccessEndRatio = 1.f;

	bool bActive = true;
	bool bInputUsed = false;
	bool bSuccess = false;
};

/**
 * 저스트 타이밍 판정 (전투 플레이어 캐릭터에 부착)
 * - 판정 구간 = 몽타주의 CX Just Timing Window 노티파이 스테이트 (BeginWindow / EndWindow)
 * - 진행도 = (몽타주 위치 - 구간 시작) / 구간 길이, 성공 범위 안에서 입력하면 성공
 * - 구간 시작 / 결과 / 취소를 Message.Combat.JustTiming 으로 알림 (UI는 이 메시지 + GetWindowProgress로 표시)
 */
UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class CXVI_API UCXJustTimingComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UCXJustTimingComponent();

	void BeginWindow(
		USkeletalMeshComponent* InMesh,
		UAnimMontage* InMontage,
		int32 InHitNumber,
		int32 InTimingIndex,
		float InStartPosition,
		float InDuration,
		float InSuccessStartRatio,
		float InSuccessEndRatio);

	void EndWindow(int32 InHitNumber, int32 InTimingIndex);

	void HandleInput();

	// 해당 타격의 결과를 가져오고 기록에서 제거
	bool ConsumeSuccess(int32 InHitNumber, int32 RequiredCount = 1);

	// 공격 시작 종료 중단 시 초기화
	void ResetTiming();

	// 구간 진행도 (0 ~ 1). 구간 기록이 없거나 몽타주가 재생 중이 아니면 false
	bool GetWindowProgress(int32 InHitNumber, int32 InTimingIndex, float& OutProgress) const;

private:
	// 구간의 몽타주 현재 위치. 몽타주가 재생 중이 아니면 false
	bool GetMontagePosition(const FCXJustTimingWindow& InWindow, float& OutPosition) const;

	void BroadcastTimingMessage(ECXJustTimingEvent InEvent, const FIntPoint& InKey, const FCXJustTimingWindow& InWindow, float InProgress);

private:
	// x = 타격번호, y= 판정번호
	TMap<FIntPoint, FCXJustTimingWindow> Windows;


};