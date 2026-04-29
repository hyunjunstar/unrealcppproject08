// SpartaGameState.h

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameState.h"
#include "SpartaGameState.generated.h"

class UParticleSystemComponent; // 파티클 컴포넌트 클래스 전방 선언

UCLASS()
class SPARTA_API ASpartaGameState : public AGameState
{
    GENERATED_BODY()

public:
    ASpartaGameState();

    virtual void BeginPlay() override;

    // 현재 점수 반환
    UFUNCTION(BlueprintPure, Category = "Score")
    int32 GetScore() const;

    // 점수 추가
    UFUNCTION(BlueprintCallable, Category = "Score")
    void AddScore(int32 Amount);

    // 게임 오버 메뉴 출력
    UFUNCTION(BlueprintCallable, Category = "Level")
    void OnGameOver();

    // 레벨 시작
    void StartLevel();

    // 레벨 시간 종료 처리
    void OnLevelTimeUp();

    // 코인 획득 처리
    void OnCoinCollected();

    // 레벨 종료 및 다음 레벨 이동
    void EndLevel();

    // HUD 갱신
    void UpdateHUD();

    // 웨이브 시작
    void StartWave();

    // 웨이브 시간 종료 처리
    void OnWaveTimeUp();

    // 웨이브 종료 및 다음 웨이브 이동
    void EndWave();

    // 파티클 등록
    void RegisterParticle(UParticleSystemComponent* Particle);

public:
    // 현재 레벨 점수
    UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Score")
    int32 Score;

    // 현재 웨이브에서 생성된 코인 수
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Coin")
    int32 SpawnedCoinCount;

    // 현재 웨이브에서 획득한 코인 수
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Coin")
    int32 CollectedCoinCount;

    // 현재 웨이브 제한 시간
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Level")
    float LevelDuration;

    // 현재 레벨 인덱스
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Level")
    int32 CurrentLevelIndex;

    // 전체 레벨
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Level")
    int32 MaxLevels;

    // 레벨 이동에 사용할 맵 이름 배열
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Level")
    TArray<FName> LevelMapNames;

    // 현재 웨이브 인덱스
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Wave")
    int32 CurrentWaveIndex;

    // 한 레벨의 최대 웨이브 수
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Wave")
    int32 MaxWaves;

protected:
    // 현재 웨이브에서 스폰할 아이템 수
    int32 ItemToSpawn;

    // 웨이브 제한 시간 타이머
    FTimerHandle LevelTimerHandle;

    // HUD 갱신 타이머
    FTimerHandle HUDUpdateTimerHandle;

    // 생성된 파티클 목록을 가져옴
    TArray<TWeakObjectPtr<UParticleSystemComponent>> ActiveParticles;

    // 등록된 파티클 제거
    void ClearActiveParticles();

    // 레벨에 따라 아이템 난이도 조절
    void ApplyItemDifficulty(AActor* SpawnedActor);
};