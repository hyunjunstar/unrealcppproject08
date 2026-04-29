// MineItem.h

#pragma once

#include "CoreMinimal.h"
#include "BaseItem.h"
#include "MineItem.generated.h"

UCLASS()
class SPARTA_API AMineItem : public ABaseItem
{
    GENERATED_BODY()

public:
    AMineItem();

    // 레벨에 따라 폭발 시간과 데미지 조정
    void ApplyLevelDifficulty(int32 LevelIndex);

protected:
    // 폭발 범위를 감지하는 충돌 컴포넌트
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Item|Component")
    USphereComponent* ExplosionCollision;

    // 폭발 시 재생할 파티클
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item|Effects")
    UParticleSystem* ExplosionParticle;

    // 폭발 시 재생할 사운드
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item|Effects")
    USoundBase* ExplosionSound;

    // 지뢰가 발동된 후 폭발까지 걸리는 시간
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mine")
    float ExplosionDelay;

    // 폭발 데미지를 적용할 범위
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mine")
    float ExplosionRadius;

    // 플레이어에게 줄 폭발 데미지
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mine")
    int ExplosionDamage;

    // 이미 발동된 지뢰인지 확인하는 변수
    bool bHasExploded;

    // 폭발 타이머 핸들
    FTimerHandle ExplosionTimerHandle;

    // 플레이어가 지뢰와 충돌했을 때 발동
    virtual void ActivateItem(AActor* Activator) override;

    // 실제 폭발 처리 함수
    void Explode();
};
