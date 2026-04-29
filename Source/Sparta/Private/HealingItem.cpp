// HealingItem.cpp

#include "HealingItem.h"
#include "SpartaCharacter.h"


// 회복 아이템 기본값 설정
AHealingItem::AHealingItem()
{
    HealAmount = 20.0f;
    ItemType = "Healing";
}

// ======================================== //

// 레벨에 따라 회복량 조정
void AHealingItem::ApplyLevelDifficulty(int32 LevelIndex)
{
    // 레벨이 올라갈수록 회복량 감소, 최소 10 유지
    HealAmount = FMath::Max(10, 30 - LevelIndex * 5);
}

// ======================================== //

// 플레이어가 회복 아이템을 획득했을 때 호출
void AHealingItem::ActivateItem(AActor* Activator)
{
    // 부모 클래스의 공통 효과 실행
    // 파티클, 사운드 재생 및 아이템 제거 처리
    Super::ActivateItem(Activator);

    // 획득한 액터가 플레이어인지 확인
    if (Activator && Activator->ActorHasTag("Player"))
    {
        // 플레이어 캐릭터로 캐스팅
        if (ASpartaCharacter* PlayerCharacter = Cast<ASpartaCharacter>(Activator))
        {
            // 체력 회복 적용
            PlayerCharacter->AddHealth(HealAmount);
        }

        // 아이템 제거
        DestroyItem();
    }
}