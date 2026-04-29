// BaseItem.h

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ItemInterface.h"
#include "BaseItem.generated.h"

class USphereComponent; // 충돌 감지용 Sphere 컴포넌트 전방 선언
class UParticleSystemComponent; // 파티클 컴포넌트 전방 선언

UCLASS()
class SPARTA_API ABaseItem : public AActor, public IItemInterface
{
    GENERATED_BODY()

public:
    ABaseItem();

    // 파티클 삭제 타이머 정리
    void ClearTimer();

protected:
    // 아이템 종류 구분용 이름
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
    FName ItemType;

    // 아이템의 루트 씬 컴포넌트
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Item|Component")
    USceneComponent* Scene;

    // 플레이어와의 Overlap 감지용 충돌 컴포넌트
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Item|Component")
    USphereComponent* Collision;

    // 아이템 외형 표시용 스태틱 메시
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Item|Component")
    UStaticMeshComponent* StaticMesh;

    // 아이템 획득 시 재생할 파티클
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item|Effects")
    UParticleSystem* PickupParticle;

    // 아이템 획득 시 재생할 사운드
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item|Effects")
    USoundBase* PickupSound;

    // 파티클 삭제 타이머 핸들
    FTimerHandle DestroyParticleTimerHandle;

    // 아이템과 다른 액터가 겹치기 시작했을 때 호출
    virtual void OnItemOverlap(
        UPrimitiveComponent* OverlappedComp,
        AActor* OtherActor,
        UPrimitiveComponent* OtherComp,
        int32 OtherBodyIndex,
        bool bFromSweep,
        const FHitResult& SweepResult) override;

    // 아이템과 다른 액터의 겹침이 끝났을 때 호출
    virtual void OnItemEndOverlap(
        UPrimitiveComponent* OverlappedComp,
        AActor* OtherActor,
        UPrimitiveComponent* OtherComp,
        int32 OtherBodyIndex) override;

    // 아이템 효과 실행
    virtual void ActivateItem(AActor* Activator) override;

    // 아이템 타입 반환
    virtual FName GetItemType() const override;

    // 아이템 액터 제거
    void DestroyItem();

    // 생성된 파티클 제거
    void DestroyParticle(UParticleSystemComponent* Particle);
};
