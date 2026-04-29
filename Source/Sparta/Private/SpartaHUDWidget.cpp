// SpartaHUDWidget.cpp

#include "SpartaHUDWidget.h"
#include "Components/TextBlock.h"
#include "Components/ProgressBar.h"

// HUD에 표시할 값들을 갱신하는 함수
void USpartaHUDWidget::UpdateHUD(
    float RemainingTime,
    int32 TotalScore,
    int32 LevelIndex,
    int32 WaveIndex,
    float Health,
    float MaxHealth
)
{
    // 남은 시간 텍스트 갱신
    if (TimeValue)
    {
        TimeValue->SetText(FText::FromString(FString::Printf(TEXT("Time: %.1f"), RemainingTime)));
    }

    // 점수 텍스트 갱신
    if (ScoreValue)
    {
        ScoreValue->SetText(FText::FromString(FString::Printf(TEXT("Score: %d"), TotalScore)));
    }

    // 레벨 텍스트 갱신
    // LevelIndex는 0부터 시작하므로 화면에는 +1해서 표시
    if (Level)
    {
        Level->SetText(FText::FromString(FString::Printf(TEXT("Level: %d"), LevelIndex + 1)));
    }

    // 웨이브 텍스트 갱신
    if (Wave)
    {
        Wave->SetText(FText::FromString(FString::Printf(TEXT("Wave: %d"), WaveIndex)));
    }

    // 체력 수치 텍스트 갱신
    if (HealthValue)
    {
        HealthValue->SetText(FText::FromString(FString::Printf(TEXT("HP: %.0f / %.0f"), Health, MaxHealth)));
    }

    // 체력바 비율 갱신
    if (HealthBar)
    {
        // 최대 체력이 0보다 클 때만 비율 계산
        const float HealthPercent = MaxHealth > 0.0f ? Health / MaxHealth : 0.0f;

        // ProgressBar는 0.0 ~ 1.0 비율로 표시
        HealthBar->SetPercent(HealthPercent);
    }
}