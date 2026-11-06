#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "GameplayTagContainer.h"

#include "CXItemTypes.generated.h"

class UTexture2D;

/*
* 아이템 기본 정보 테이블 Row
* RowName = ItemId
*/
USTRUCT(BlueprintType)
struct CXVI_API FCXItemRow : public FTableRowBase
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item")
	FText DisplayName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item")
	TSoftObjectPtr<UTexture2D> Icon;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item", meta = (Categories = "Item.Type"))
	FGameplayTag ItemType;

	// 0번은 강화 레벨 1. 회복량의 단위는 아이템 효과 종류에 따라 해석한다.
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Recovery")
	TArray<float> RecoveryValues;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item", meta = (MultiLine = "true"))
	FText Description;
};