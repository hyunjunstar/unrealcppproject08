// SpartaMainMenuWidget.h

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "SpartaMainMenuWidget.generated.h"

class UTextBlock;
class UButton;

UCLASS()
class SPARTA_API USpartaMainMenuWidget : public UUserWidget
{
    GENERATED_BODY()

public:
    void SetupMenu(bool bIsRestart, int32 TotalScore);

protected:
    UPROPERTY(BlueprintReadOnly, meta = (BindWidget), Category = "Menu")
    UTextBlock* StartButtonText;

    UPROPERTY(BlueprintReadOnly, meta = (BindWidget), Category = "Menu")
    UTextBlock* GameOverText;

    UPROPERTY(BlueprintReadOnly, meta = (BindWidget), Category = "Menu")
    UTextBlock* TotalScoreText;

    UPROPERTY(BlueprintReadOnly, meta = (BindWidget), Category = "Menu")
    UButton* MainMenuButton;
};