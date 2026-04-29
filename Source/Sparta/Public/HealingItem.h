// HealingItem.h

#pragma once

#include "CoreMinimal.h"
#include "BaseItem.h"
#include "HealingItem.generated.h"

UCLASS()
class SPARTA_API AHealingItem : public ABaseItem
{
    GENERATED_BODY()

public:
    AHealingItem();

    // 레벨에 따라 회복량 조정
    void ApplyLevelDifficulty(int32 LevelIndex);

protected:
    // 회복량
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Healing")
    int32 HealAmount;

    // 플레이어가 아이템을 획득했을 때 회복 효과 실행
    virtual void ActivateItem(AActor* Activator) override;
};
