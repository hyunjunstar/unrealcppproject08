// SpawnVolume.h

#pragma once

#include "CoreMinimal.h"
// 아이템 데이터 테이블 구조체 인클루드
#include "ItemSpawnRow.h"
#include "GameFramework/Actor.h"
#include "SpawnVolume.generated.h"

class UBoxComponent;    // 박스 충돌 컴포넌트 클래스 전방 선언

UCLASS()
class SPARTA_API ASpawnVolume : public AActor
{
	GENERATED_BODY()
	
public:	
	ASpawnVolume();

    // 스폰 볼륨의 루트 컴포넌트
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Spawning")
    USceneComponent* SceneComp;

    // 아이템이 생성될 범위를 나타내는 박스 컴포넌트
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Spawning")
    UBoxComponent* SpawningBox;

    // 아이템 클래스와 스폰 확률을 저장한 데이터 테이블
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spawning")
    UDataTable* ItemDataTable;

    // 데이터 테이블의 확률을 기준으로 랜덤 아이템을 스폰
    UFUNCTION(BlueprintCallable, Category = "Spawning")
    AActor* SpawnRandomItem();

    // 데이터 테이블에서 확률 계산으로 스폰할 아이템 Row 선택
    FItemSpawnRow* GetRandomItem() const;

    // 전달받은 아이템 클래스를 실제 월드에 생성
    AActor* SpawnItem(TSubclassOf<AActor> ItemClass);

    // SpawningBox 내부의 랜덤 위치 반환
    FVector GetRandomPointInVolume() const;
};
