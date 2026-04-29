// SpartaMainMenuWidget.cpp

#include "SpartaMainMenuWidget.h"
#include "Components/TextBlock.h"
#include "Components/Button.h"

void USpartaMainMenuWidget::SetupMenu(bool bIsRestart, int32 TotalScore)
{
    if (StartButtonText)
    {
        StartButtonText->SetText(FText::FromString(bIsRestart ? TEXT("Restart") : TEXT("Start")));
    }

    if (GameOverText)
    {
        GameOverText->SetVisibility(bIsRestart ? ESlateVisibility::Visible : ESlateVisibility::Hidden);
    }

    if (TotalScoreText)
    {
        TotalScoreText->SetVisibility(bIsRestart ? ESlateVisibility::Visible : ESlateVisibility::Hidden);

        if (bIsRestart)
        {
            TotalScoreText->SetText(FText::FromString(
                FString::Printf(TEXT("Total Score: %d"), TotalScore)
            ));
        }
    }

    if (MainMenuButton)
    {
        MainMenuButton->SetVisibility(bIsRestart ? ESlateVisibility::Visible : ESlateVisibility::Hidden);
    }
}