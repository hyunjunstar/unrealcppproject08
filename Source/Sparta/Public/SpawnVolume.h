// SpawnVolume.h

#pragma once

#include "CoreMinimal.h"
// 아이템 데이터 테이블 구조체 인클루드
#include "ItemSpawnRow.h"
#include "GameFramework/Actor.h"
#include "SpawnVolume.generated.h"

class UBoxComponent;

UCLASS()
class SPARTA_API ASpawnVolume : public AActor
{
	GENERATED_BODY()
	
public:	
	ASpawnVolume();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Spawning")
    USceneComponent* SceneComp;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Spawning")
    UBoxComponent* SpawningBox;

    // 아이템 데이터 테이블 
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spawning")
    UDataTable* ItemDataTable;

    // 데이터 테이블의 확률 기반으로 랜덤 아이템을 스폰하는 함수
    UFUNCTION(BlueprintCallable, Category = "Spawning")
    AActor* SpawnRandomItem();

    // 데이터 테이블에서 확률 계산을 통해 하나의 아이템 Row(줄)를 선택하는 함수
    // 누적 확률 방식으로 랜덤 선택
    FItemSpawnRow* GetRandomItem() const;

    AActor* SpawnItem(TSubclassOf<AActor> ItemClass);
    FVector GetRandomPointInVolume() const;
};
