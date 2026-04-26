// SpartaGameState.cpp

#include "SpartaGameState.h"
#include "SpartaGameInstance.h"
#include "SpartaPlayerController.h"
#include "SpawnVolume.h"
#include "CoinItem.h"
#include "Kismet/GameplayStatics.h"
#include "Components/TextBlock.h"
#include "Blueprint/UserWidget.h"

// 게임 정보
ASpartaGameState::ASpartaGameState()
{
    Score = 0;
    SpawnedCoinCount = 0;
    CollectedCoinCount = 0;
    LevelDuration = 10.0f;
    ItemToSpawn = 0;
    CurrentWaveIndex = 0;
    MaxWaves = 3;
    CurrentLevelIndex = 0;
    MaxLevels = 3;
}

// ======================================== // 

// 게임 시작
void ASpartaGameState::BeginPlay()
{
    Super::BeginPlay();

    StartLevel();

    GetWorldTimerManager().SetTimer(
        HUDUpdateTimerHandle,
        this,
        &ASpartaGameState::UpdateHUD,
        0.1f,
        true
    );
}

// ======================================== // 

// 현재 레벨에서 획득한 Score로 반환
int32 ASpartaGameState::GetScore() const
{
    return Score;
}

// ======================================== // 

// 획득한 코인 계산
void ASpartaGameState::AddScore(int32 Amount)
{
    if (UGameInstance* GameInstance = GetGameInstance())
    {
        USpartaGameInstance* SpartaGameInstance = Cast<USpartaGameInstance>(GameInstance);
        if (SpartaGameInstance)
        {
            SpartaGameInstance->AddToScore(Amount);
        }
    }
}

// ======================================== // 

void ASpartaGameState::StartWave()
{
    TArray<AActor*> FoundVolumes;
    UGameplayStatics::GetAllActorsOfClass(GetWorld(), ASpawnVolume::StaticClass(), FoundVolumes);

    if (CurrentWaveIndex == 1)
    {
        LevelDuration = 60.0f;
        ItemToSpawn = 40;

        for (int32 i = 0; i < ItemToSpawn; i++)
        {
            if (FoundVolumes.Num() > 0)
            {
                ASpawnVolume* SpawnVolume = Cast<ASpawnVolume>(FoundVolumes[0]);
                if (SpawnVolume)
                {
                    AActor* SpawnedActor = SpawnVolume->SpawnRandomItem();
                    if (SpawnedActor && SpawnedActor->IsA(ACoinItem::StaticClass()))
                    {
                        SpawnedCoinCount++;
                    }
                }
            }
        }
    }
    else if (CurrentWaveIndex == 2)
    {
        LevelDuration = 50.0f;
        ItemToSpawn = 50;

        for (int32 i = 0; i < ItemToSpawn; i++)
        {
            if (FoundVolumes.Num() > 0)
            {
                ASpawnVolume* SpawnVolume = Cast<ASpawnVolume>(FoundVolumes[0]);
                if (SpawnVolume)
                {
                    AActor* SpawnedActor = SpawnVolume->SpawnRandomItem();
                    if (SpawnedActor && SpawnedActor->IsA(ACoinItem::StaticClass()))
                    {
                        SpawnedCoinCount++;
                    }
                }
            }
        }
    }
    else if (CurrentWaveIndex == 3)
    {
        LevelDuration = 40.0f;
        ItemToSpawn = 60;

        for (int32 i = 0; i < ItemToSpawn; i++)
        {
            if (FoundVolumes.Num() > 0)
            {
                ASpawnVolume* SpawnVolume = Cast<ASpawnVolume>(FoundVolumes[0]);
                if (SpawnVolume)
                {
                    AActor* SpawnedActor = SpawnVolume->SpawnRandomItem();
                    if (SpawnedActor && SpawnedActor->IsA(ACoinItem::StaticClass()))
                    {
                        SpawnedCoinCount++;
                    }
                }
            }
        }
    }


    GetWorldTimerManager().SetTimer(
        LevelTimerHandle,
        this,
        &ASpartaGameState::OnWaveTimeUp,
        LevelDuration,
        false
    );
}

// 레벨 시작
void ASpartaGameState::StartLevel()
{
    if (APlayerController* PlayerController = GetWorld()->GetFirstPlayerController())
    {
        if (ASpartaPlayerController* SpartaPlayerController = Cast<ASpartaPlayerController>(PlayerController))
        {
            SpartaPlayerController->ShowGameHUD();
        }
    }

    if (UGameInstance* GameInstance = GetGameInstance())
    {
        USpartaGameInstance* SpartaGameInstance = Cast<USpartaGameInstance>(GameInstance);
        if (SpartaGameInstance)
        {
            CurrentLevelIndex = SpartaGameInstance->CurrentLevelIndex;
        }
    }

    SpawnedCoinCount = 0;
    CollectedCoinCount = 0;   

    CurrentWaveIndex = 1;

    StartWave();
}

// ======================================== // 

void ASpartaGameState::OnWaveTimeUp()
{
    EndWave();
}

// 레벨 시간 오버
void ASpartaGameState::OnLevelTimeUp()
{
    EndLevel();
}

// 코인을 획득했을때
void ASpartaGameState::OnCoinCollected()
{
    CollectedCoinCount++;
    UE_LOG(LogTemp, Warning,
        TEXT("획득한 코인 : %d / %d"),
        CollectedCoinCount,
        SpawnedCoinCount
    );
    if (SpawnedCoinCount > 0 && CollectedCoinCount >= SpawnedCoinCount)
    {
        EndWave();
    }
}

// ======================================== // 

void ASpartaGameState::EndWave()
{
    GetWorldTimerManager().ClearTimer(LevelTimerHandle);
    {   // 현재 월드 내에 존재하는 모든 액터를 찾기 위한 배열 정의
        TArray<AActor*> Actors;
        // BaseItem 클래스를 상속받은 모든 액터를 찾아서 Actors 배열에 저장
        UGameplayStatics::GetAllActorsOfClass(GetWorld(), ABaseItem::StaticClass(), Actors);

        // 찾은 모든 액터를 순회
        for (AActor* Item : Actors)
        {   // AActor를 ABaseItem으로 캐스팅
            if (ABaseItem* BaseItem = Cast<ABaseItem>(Item))
            {   // 액터들에 설정되어 있는 파티클 삭제 타이머를 제거
                BaseItem->ClearTimer();
                BaseItem->Destroy();
            }
        }
    }

    CurrentWaveIndex++;

    if (CurrentWaveIndex <= MaxWaves)
    {
        StartWave();
    }
    else
    {
        EndLevel();
    }

}

// 레벨 종료
void ASpartaGameState::EndLevel()
{
    GetWorldTimerManager().ClearTimer(LevelTimerHandle);
    {   // 현재 월드 내에 존재하는 모든 액터를 찾기 위한 배열 정의
        TArray<AActor*> Actors;
        // BaseItem 클래스를 상속받은 모든 액터를 찾아서 Actors 배열에 저장
        UGameplayStatics::GetAllActorsOfClass(GetWorld(), ABaseItem::StaticClass(), Actors);

        // 찾은 모든 액터를 순회
        for (AActor* Item : Actors)
        {   // AActor를 ABaseItem으로 캐스팅
            if (ABaseItem* BaseItem = Cast<ABaseItem>(Item))
            {   // 액터들에 설정되어 있는 파티클 삭제 타이머를 제거
                BaseItem->ClearTimer();
                BaseItem->Destroy();
            }
        }
    }

    if (UGameInstance* GameInstance = GetGameInstance())
    {
        USpartaGameInstance* SpartaGameInstance = Cast<USpartaGameInstance>(GameInstance);
        if (SpartaGameInstance)
        {
            AddScore(Score);
            CurrentLevelIndex++;
            SpartaGameInstance->CurrentLevelIndex = CurrentLevelIndex;

            if (CurrentLevelIndex >= MaxLevels)
            {
                OnGameOver();
                return;
            }

            if (LevelMapNames.IsValidIndex(CurrentLevelIndex))
            {
                UGameplayStatics::OpenLevel(GetWorld(), LevelMapNames[CurrentLevelIndex]);
            }
            else
            {
                OnGameOver();
            }
        }
    }
}

// ======================================== // 

// 게임 종료 후 메뉴
void ASpartaGameState::OnGameOver()
{
    if (APlayerController* PlayerController = GetWorld()->GetFirstPlayerController())
    {
        if (ASpartaPlayerController* SpartaPlayerController = Cast<ASpartaPlayerController>(PlayerController))
        {
            SpartaPlayerController->SetPause(true);
            SpartaPlayerController->ShowMainMenu(true);
        }
    }

}

// ======================================== // 

// UI 불러오기 (HUD)
void ASpartaGameState::UpdateHUD()
{   
    if (APlayerController* PlayerController = GetWorld()->GetFirstPlayerController())
    {
        if (ASpartaPlayerController* SpartaPlayerController = Cast<ASpartaPlayerController>(PlayerController))
        {
            if (UUserWidget* HUDWidget = SpartaPlayerController->GetHUDWidget())
            {
                if (UTextBlock* TimeText = Cast<UTextBlock>(HUDWidget->GetWidgetFromName(TEXT("TimeValue"))))
                {
                    float RemainingTime = GetWorldTimerManager().GetTimerRemaining(LevelTimerHandle);
                    RemainingTime = FMath::Max(0.0f, RemainingTime);

                    TimeText->SetText(FText::FromString(FString::Printf(TEXT("Time: %.1f"), RemainingTime)));
                }

                if (UTextBlock* ScoreText = Cast<UTextBlock>(HUDWidget->GetWidgetFromName(TEXT("ScoreValue"))))
                {
                    if (UGameInstance* GameInstance = GetGameInstance())
                    {
                        USpartaGameInstance* SpartaGameInstance = Cast<USpartaGameInstance>(GameInstance);
                        if (SpartaGameInstance)
                        {
                            ScoreText->SetText(FText::FromString(FString::Printf(TEXT("Score: %d"), SpartaGameInstance->TotalScore)));
                        }
                    }
                }

                if (UTextBlock* LevelIndexText = Cast<UTextBlock>(HUDWidget->GetWidgetFromName(TEXT("Level"))))
                {
                    LevelIndexText->SetText(FText::FromString(FString::Printf(TEXT("Level: %d"), CurrentLevelIndex + 1)));
                }
            }
        }
    }
}

