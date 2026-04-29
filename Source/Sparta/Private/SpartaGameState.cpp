// SpartaGameState.cpp

#include "SpartaGameState.h"
#include "SpartaGameInstance.h"
#include "SpartaPlayerController.h"
#include "SpawnVolume.h"
#include "BaseItem.h"
#include "CoinItem.h"
#include "MineItem.h"
#include "HealingItem.h"
#include "SpartaHUDWidget.h"
#include "SpartaCharacter.h"
#include "Kismet/GameplayStatics.h"
#include "Particles/ParticleSystemComponent.h"

// 게임 정보
ASpartaGameState::ASpartaGameState()
{
    Score = 0;
    
    LevelDuration = 0;
    ItemToSpawn = 0;

    CurrentWaveIndex = 0;
    MaxWaves = 3;
    
    CurrentLevelIndex = 0;
    MaxLevels = 3;
}

// ======================================== // 

// 게임 시작 시 레벨 시작 및 HUD 갱신 타이머 실행
void ASpartaGameState::BeginPlay()
{
    Super::BeginPlay();

    // 현재 레벨 시작
    StartLevel();

    // HUD를 0.1초마다 갱신
    GetWorldTimerManager().SetTimer(
        HUDUpdateTimerHandle,
        this,
        &ASpartaGameState::UpdateHUD,
        0.1f,
        true
    );
}

// ======================================== // 

// 현재 점수 반환
int32 ASpartaGameState::GetScore() const
{
    return Score;
}

// ======================================== // 

// GameInstance에 점수 누적
void ASpartaGameState::AddScore(int32 Amount)
{
    // 현재 GameInstance 정보 가져오기
    if (UGameInstance* GameInstance = GetGameInstance())
    {
        // 프로젝트 전용 GameInstance로 캐스팅
        if (USpartaGameInstance* SpartaGameInstance = Cast<USpartaGameInstance>(GameInstance))
        {
            // 총점수에 점수 누적
            SpartaGameInstance->AddToScore(Amount);
        }
    }
}

// ======================================== // 

// 레벨 시작 HUD 표시, 현재 레벨 인덱스 불러오기, 1웨이브 시작
void ASpartaGameState::StartLevel()
{
    // 플레이어 컨트롤러 가져오기
    if (APlayerController* PlayerController = GetWorld()->GetFirstPlayerController())
    {
        // 프로젝트 전용 PlayerController로 캐스팅
        if (ASpartaPlayerController* SpartaPlayerController = Cast<ASpartaPlayerController>(PlayerController))
        {
            // 게임 HUD 표시
            SpartaPlayerController->ShowGameHUD();
        }
    }

    // GameInstance에서 현재 레벨 인덱스 가져오기
    if (UGameInstance* GameInstance = GetGameInstance())
    {
        if (USpartaGameInstance* SpartaGameInstance = Cast<USpartaGameInstance>(GameInstance))
        {
            CurrentLevelIndex = SpartaGameInstance->CurrentLevelIndex;
        }
    }

    // 레벨 시작 시 코인 카운트 초기화
    SpawnedCoinCount = 0;
    CollectedCoinCount = 0;

    // 1웨이브부터 시작
    CurrentWaveIndex = 1;

    // 첫 웨이브 시작
    StartWave();
}

// ======================================== // 

// 웨이브 시작: 웨이브별 시간과 아이템 수 설정 후 아이템 스폰
void ASpartaGameState::StartWave()
{
    // 월드에 배치된 SpawnVolume 검색
    TArray<AActor*> FoundVolumes;
    UGameplayStatics::GetAllActorsOfClass(GetWorld(), ASpawnVolume::StaticClass(), FoundVolumes);

    // 웨이브마다 코인 카운트 초기화
    SpawnedCoinCount = 0;
    CollectedCoinCount = 0;

    // 1웨이브 설정
    if (CurrentWaveIndex == 1)
    {
        // 화면에 웨이브 시작 메시지 출력
        if (GEngine)
        {
            GEngine->AddOnScreenDebugMessage(
                -1,
                2.0f,
                FColor::Green,
                FString::Printf(TEXT("Wave %d 시작"), CurrentWaveIndex)
            );
        }

        // 제한 시간, 아이템 개수 설정
        LevelDuration = 40.0f;
        ItemToSpawn = 40;

        // 설정된 개수만큼 아이템 스폰
        for (int32 i = 0; i < ItemToSpawn; i++)
        {
            // SpawnVolume이 존재하는지 확인
            if (FoundVolumes.Num() > 0)
            {
                // 첫 번째 SpawnVolume 사용
                ASpawnVolume* SpawnVolume = Cast<ASpawnVolume>(FoundVolumes[0]);
                if (SpawnVolume)
                {
                    // 랜덤 아이템 스폰
                    AActor* SpawnedActor = SpawnVolume->SpawnRandomItem();

                    // 스폰된 아이템에 레벨 난이도 적용
                    ApplyItemDifficulty(SpawnedActor);

                    // 스폰된 아이템이 코인이면 코인 수 증가
                    if (SpawnedActor && SpawnedActor->IsA(ACoinItem::StaticClass()))
                    {
                        SpawnedCoinCount++;
                    }
                }
            }
        }
    }

    // 2웨이브 설정
    else if (CurrentWaveIndex == 2)
    {
        if (GEngine)
        {
            GEngine->AddOnScreenDebugMessage(
                -1,
                2.0f,
                FColor::Green,
                FString::Printf(TEXT("Wave %d 시작"), CurrentWaveIndex)
            );
        }

        LevelDuration = 35.0f;
        ItemToSpawn = 45;

        for (int32 i = 0; i < ItemToSpawn; i++)
        {
            if (FoundVolumes.Num() > 0)
            {
                ASpawnVolume* SpawnVolume = Cast<ASpawnVolume>(FoundVolumes[0]);
                if (SpawnVolume)
                {
                    AActor* SpawnedActor = SpawnVolume->SpawnRandomItem();

                    ApplyItemDifficulty(SpawnedActor);

                    if (SpawnedActor && SpawnedActor->IsA(ACoinItem::StaticClass()))
                    {
                        SpawnedCoinCount++;
                    }
                }
            }
        }
    }

    // 3웨이브 설정
    else if (CurrentWaveIndex == 3)
    {
        if (GEngine)
        {
            GEngine->AddOnScreenDebugMessage(
                -1,
                2.0f,
                FColor::Green,
                FString::Printf(TEXT("Wave %d 시작"), CurrentWaveIndex)
            );
        }

        LevelDuration = 30.0f;
        ItemToSpawn = 50;

        for (int32 i = 0; i < ItemToSpawn; i++)
        {
            if (FoundVolumes.Num() > 0)
            {
                ASpawnVolume* SpawnVolume = Cast<ASpawnVolume>(FoundVolumes[0]);
                if (SpawnVolume)
                {
                    AActor* SpawnedActor = SpawnVolume->SpawnRandomItem();

                    ApplyItemDifficulty(SpawnedActor);

                    if (SpawnedActor && SpawnedActor->IsA(ACoinItem::StaticClass()))
                    {
                        SpawnedCoinCount++;
                    }
                }
            }
        }
    }

    // 웨이브 제한 시간 타이머 설정
    GetWorldTimerManager().SetTimer(
        LevelTimerHandle,
        this,
        &ASpartaGameState::OnWaveTimeUp,
        LevelDuration,
        false
    );
}

// ======================================== // 

// 웨이브 시간이 끝났을 때 호출
void ASpartaGameState::OnWaveTimeUp()
{
    // 웨이브 종료
    EndWave();
}

// ======================================== // 

// 레벨 시간이 끝났을 때 호출
void ASpartaGameState::OnLevelTimeUp()
{
    // 레벨 종료
    EndLevel();
}

// ======================================== // 

// 코인 획득 시 획득 수를 증가시키고, 모두 획득하면 웨이브 종료
void ASpartaGameState::OnCoinCollected()
{
    // 획득한 코인 수 증가
    CollectedCoinCount++;

    // 현재 코인 획득 상황 로그 출력
    UE_LOG(LogTemp, Warning,
        TEXT("획득한 코인 : %d / %d"),
        CollectedCoinCount,
        SpawnedCoinCount
    );

    // 모든 코인을 획득하면 웨이브 종료
    if (SpawnedCoinCount > 0 && CollectedCoinCount >= SpawnedCoinCount)
    {
        EndWave();
    }
}

// ======================================== // 

// 웨이브 종료 남은 파티클/아이템 정리 후 다음 웨이브 또는 레벨 종료
void ASpartaGameState::EndWave()
{
    // 남아있는 파티클 제거
    ClearActiveParticles();

    // 웨이브 타이머 정리
    GetWorldTimerManager().ClearTimer(LevelTimerHandle);

    // 월드에 남아있는 모든 BaseItem 검색
    TArray<AActor*> Actors;
    UGameplayStatics::GetAllActorsOfClass(GetWorld(), ABaseItem::StaticClass(), Actors);

    // 남은 아이템 제거
    for (AActor* Item : Actors)
    {
        if (ABaseItem* BaseItem = Cast<ABaseItem>(Item))
        {
            BaseItem->Destroy();
        }
    }

    // 다음 웨이브로 이동
    CurrentWaveIndex++;

    // 남은 웨이브가 있으면 다음 웨이브 시작
    if (CurrentWaveIndex <= MaxWaves)
    {
        StartWave();
    }
    // 모든 웨이브가 끝나면 레벨 종료
    else
    {
        EndLevel();
    }

}

// ======================================== // 

// 레벨 종료 남은 오브젝트 정리 후 다음 레벨 이동 또는 게임오버
void ASpartaGameState::EndLevel()
{
    // 남아있는 파티클 제거
    ClearActiveParticles();

    // 웨이브 타이머 정리
    GetWorldTimerManager().ClearTimer(LevelTimerHandle);

    // 월드에 남아있는 모든 BaseItem 검색
    TArray<AActor*> Actors;
    UGameplayStatics::GetAllActorsOfClass(GetWorld(), ABaseItem::StaticClass(), Actors);

    // 남은 아이템 제거
    for (AActor* Item : Actors)
    {
        if (ABaseItem* BaseItem = Cast<ABaseItem>(Item))
        {
            // 아이템 내부 타이머 정리
            BaseItem->ClearTimer();

            // 아이템 제거
            BaseItem->Destroy();
        }
    }

    // GameInstance 가져오기
    if (UGameInstance* GameInstance = GetGameInstance())
    {
        // 프로젝트 전용 GameInstance로 캐스팅
        USpartaGameInstance* SpartaGameInstance = Cast<USpartaGameInstance>(GameInstance);
        if (SpartaGameInstance)
        {
            // 현재 레벨 점수 반영
            AddScore(Score);

            // 다음 레벨 인덱스로 증가
            CurrentLevelIndex++;
            SpartaGameInstance->CurrentLevelIndex = CurrentLevelIndex;

            // 최대 레벨을 넘으면 게임오버
            if (CurrentLevelIndex >= MaxLevels)
            {
                OnGameOver();
                return;
            }

            // 다음 레벨 맵이 존재하면 이동
            if (LevelMapNames.IsValidIndex(CurrentLevelIndex))
            {
                UGameplayStatics::OpenLevel(GetWorld(), LevelMapNames[CurrentLevelIndex]);
            }
            // 맵 이름이 없으면 게임오버
            else
            {
                OnGameOver();
            }
        }
    }
}

// ======================================== // 

// 생성된 파티클을 GameState에 등록
void ASpartaGameState::RegisterParticle(UParticleSystemComponent* Particle)
{
    // 유효한 파티클만 배열에 저장
    if (Particle)
    {
        ActiveParticles.Add(Particle);
    }
}

// ======================================== // 

// 웨이브, 레벨 전환 시 남아있는 파티클 제거
void ASpartaGameState::ClearActiveParticles()
{
    // 등록된 파티클 순회
    for (TWeakObjectPtr<UParticleSystemComponent>& WeakParticle : ActiveParticles)
    {
        // 아직 살아있는 파티클만 제거
        if (WeakParticle.IsValid())
        {
            WeakParticle->DeactivateSystem();
            WeakParticle->DestroyComponent();
        }
    }

    // 배열 비우기
    ActiveParticles.Empty();
}

// ======================================== // 

// 레벨에 따라 아이템 난이도 조정
void ASpartaGameState::ApplyItemDifficulty(AActor* SpawnedActor)
{
    // 스폰 실패 시 종료
    if (!SpawnedActor)
    {
        return;
    }

    // 지뢰 아이템이면 폭발 시간/데미지 조정
    if (AMineItem* MineItem = Cast<AMineItem>(SpawnedActor))
    {
        MineItem->ApplyLevelDifficulty(CurrentLevelIndex);
    }

    // 회복 아이템이면 회복량 조정
    if (AHealingItem* HealingItem = Cast<AHealingItem>(SpawnedActor))
    {
        HealingItem->ApplyLevelDifficulty(CurrentLevelIndex);
    }
}

// ======================================== // 

// 게임 종료 후 메뉴 표시
void ASpartaGameState::OnGameOver()
{
    // 첫 번째 플레이어 컨트롤러 가져오기
    if (APlayerController* PlayerController = GetWorld()->GetFirstPlayerController())
    {
        // 프로젝트 전용 PlayerController로 캐스팅
        if (ASpartaPlayerController* SpartaPlayerController = Cast<ASpartaPlayerController>(PlayerController))
        {
            // 게임 일시정지
            SpartaPlayerController->SetPause(true);

            // 게임오버 메뉴 표시
            SpartaPlayerController->ShowMainMenu(true);
        }
    }

}

// ======================================== // 

// HUD에 시간, 점수, 레벨, 웨이브, 체력 정보 전달
void ASpartaGameState::UpdateHUD()
{   
    // 첫 번째 플레이어 컨트롤러 가져오기
    APlayerController* PlayerController = GetWorld()->GetFirstPlayerController();

    // 프로젝트 전용 PlayerController로 캐스팅
    ASpartaPlayerController* SpartaPlayerController = Cast<ASpartaPlayerController>(PlayerController);

    // 캐스팅 실패 시 종료
    if (!SpartaPlayerController)
    {
        return;
    }

    // HUD 위젯 가져오기
    USpartaHUDWidget* HUDWidget = SpartaPlayerController->GetHUDWidget();

    // HUD가 없으면 종료
    if (!HUDWidget)
    {
        return;
    }

    // 총점 기본값
    int32 TotalScore = 0;

    // GameInstance에서 총점 가져오기
    if (USpartaGameInstance* SpartaGameInstance = Cast<USpartaGameInstance>(GetGameInstance()))
    {
        TotalScore = SpartaGameInstance->TotalScore;
    }

    // 남은 시간 계산
    float RemainingTime = GetWorldTimerManager().GetTimerRemaining(LevelTimerHandle);
    RemainingTime = FMath::Max(0.0f, RemainingTime);

    // 체력 기본값
    float Health = 0.0f;
    float MaxHealth = 100.0f;

    // 플레이어 캐릭터 가져오기
    if (ASpartaCharacter* PlayerCharacter = Cast<ASpartaCharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(), 0)))
    {
        Health = PlayerCharacter->GetHealth();
        MaxHealth = PlayerCharacter->GetMaxHealth();
    }

    // HUD 위젯에 표시할 값 전달
    HUDWidget->UpdateHUD(
        RemainingTime,
        TotalScore,
        CurrentLevelIndex,
        CurrentWaveIndex,
        Health,
        MaxHealth
    );
}

