// ItemSpawnRow.h

#pragma once

#include "CoreMinimal.h"
// Data Table에서 Row로 사용하기 위한 FTableRowBase 정의
#include "Engine/DataTable.h"
#include "ItemSpawnRow.generated.h"

// DataTable에서 사용할 Row 구조체이며, 
// FTableRowBase를 상속해야 DataTable로 사용 가능
USTRUCT(BlueprintType)
struct FItemSpawnRow : public FTableRowBase
{
    GENERATED_BODY()

public:
    // 아이템 이름
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FName ItemName;

    // 하드 레퍼런스 : TSubclassOf
    // - 클래스가 메모리에 바로 로드(빠르게 사용 가능, 소규모 프로젝트)
    // 소프트 레퍼런스 : TSoftClassPtr
    // - 경로만 저장하고 필요할 때 로드(메모리 절약, 대규모 프로젝트)
    // - 안전하게 사용이 가능

    // 스폰할 아이템 클래스(AActor를 상속한 클래스만 가능)
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    TSubclassOf<AActor> ItemClass;

    // 스폰될 아이템 확률
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float Spawnchance;
};
