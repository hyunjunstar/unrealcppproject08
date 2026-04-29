// SpartaHUDWidget.h

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "SpartaHUDWidget.generated.h"

class UTextBlock;   // HUD에 표시할 텍스트 위젯 전방 선언
class UProgressBar; // 체력바 표시용 ProgressBar 전방 선언

UCLASS()
class SPARTA_API USpartaHUDWidget : public UUserWidget
{
	GENERATED_BODY()

public:
    // GameState에서 전달받은 값으로 HUD를 갱신
    void UpdateHUD(
        float RemainingTime,
        int32 TotalScore,
        int32 LevelIndex,
        int32 WaveIndex,
        float Health,
        float MaxHealth
    );

protected:
    // 남은 시간 표시 텍스트
    UPROPERTY(meta = (BindWidget))
    UTextBlock* TimeValue;

    // 점수 표시 텍스트
    UPROPERTY(meta = (BindWidget))
    UTextBlock* ScoreValue;

    // 현재 레벨 표시 텍스트
    UPROPERTY(meta = (BindWidget))
    UTextBlock* Level;

    // 현재 웨이브 표시 텍스트
    UPROPERTY(meta = (BindWidget))
    UTextBlock* Wave;

    // 체력 수치 표시 텍스트
    UPROPERTY(meta = (BindWidget))
    UTextBlock* HealthValue;

    // 체력 비율 표시 바
    UPROPERTY(meta = (BindWidget))
    UProgressBar* HealthBar;
};
