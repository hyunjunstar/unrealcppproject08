// MineItem.cpp


#include "MineItem.h"
#include "Components/SphereComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Particles/ParticleSystemComponent.h"
#include "TimerManager.h"
#include "SpartaGameState.h"

// 지뢰 기본값과 폭발 범위 컴포넌트 설정
AMineItem::AMineItem()
{
    // 기본 폭발 대기 시간
    ExplosionDelay = 3.0f;

    // 기본 폭발 범위
    ExplosionRadius = 300.0f;

    // 기본 폭발 데미지
    ExplosionDamage = 30.0f;

    // 아이템 타입 설정
    ItemType = "Mine";

    // 지뢰 발동 여부 초기화
    bHasExploded = false;

    // 폭발 범위 감지용 컴포넌트 생성
    ExplosionCollision = CreateDefaultSubobject<USphereComponent>(TEXT("ExplosionCollision"));
    // 폭발 범위 설정
    ExplosionCollision->InitSphereRadius(ExplosionRadius);
    // Overlap 감지용 충돌 프로파일 설정
    ExplosionCollision->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
    // Scene 컴포넌트에 부착
    ExplosionCollision->SetupAttachment(Scene);
}

// ======================================== //

// 레벨에 따라 지뢰 난이도 조정
void AMineItem::ApplyLevelDifficulty(int32 LevelIndex)
{
    // 레벨이 오를수록 폭발 시간이 짧아짐, 최소 0.5초 유지
    ExplosionDelay = FMath::Max(0.5f, 1.5f - LevelIndex * 0.5f);

    // 레벨이 오를수록 데미지 증가
    ExplosionDamage = 30 + LevelIndex * 10;
}

// ======================================== //

// 플레이어가 지뢰에 닿았을 때 호출
void AMineItem::ActivateItem(AActor* Activator)
{
    // 이미 발동된 지뢰면 중복 실행 방지
    if (bHasExploded) return;

    // 지뢰 발동 상태로 변경
    bHasExploded = true;

    // 기본 충돌을 꺼서 중복 Overlap 방지
    if (Collision)
    {
        Collision->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    }

    // 일정 시간 후 폭발 실행
    GetWorld()->GetTimerManager().SetTimer(
        ExplosionTimerHandle,
        this,
        &AMineItem::Explode,
        ExplosionDelay,
        false
    );

    // 지뢰 발동 사운드 재생
    if (PickupSound)
    {
        UGameplayStatics::PlaySoundAtLocation(
            GetWorld(),
            PickupSound,
            GetActorLocation()
        );
    }
}

// ======================================== //

// 지뢰 폭발 처리
void AMineItem::Explode()
{
    // 생성된 폭발 파티클 저장용
    UParticleSystemComponent* Particle = nullptr;

    // 폭발 파티클 생성
    if (ExplosionParticle)
    {
        Particle = UGameplayStatics::SpawnEmitterAtLocation(
            GetWorld(),
            ExplosionParticle,
            GetActorLocation(),
            GetActorRotation(),
            false
        );
    }

    // 폭발 사운드 재생
    if (ExplosionSound)
    {
        UGameplayStatics::PlaySoundAtLocation(
            GetWorld(),
            ExplosionSound,
            GetActorLocation()
        );
    }

    // 폭발 범위 안에 있는 액터 배열
    TArray<AActor*> OverlappingActors;

    // 폭발 범위에 겹쳐 있는 액터 가져오기
    ExplosionCollision->GetOverlappingActors(OverlappingActors);

    // 겹쳐 있는 액터 순회
    for (AActor* Actor : OverlappingActors)
    {
        // 플레이어 태그가 있는 액터만 데미지 적용
        if (Actor && Actor->ActorHasTag("Player"))
        {
            UGameplayStatics::ApplyDamage(
                Actor,
                ExplosionDamage,
                nullptr,
                this,
                UDamageType::StaticClass()
            );
        }
    }

    // 파티클이 생성되었을 경우
    if (Particle)
    {
        // GameState에 파티클 등록
        if (ASpartaGameState* SpartaGameState = GetWorld()->GetGameState<ASpartaGameState>())
        {
            SpartaGameState->RegisterParticle(Particle);
        }

        // 파티클 안전 참조용 Weak Pointer
        TWeakObjectPtr<UParticleSystemComponent> WeakParticle = Particle;

        // 파티클 삭제용 지역 타이머
        FTimerHandle LocalParticleTimerHandle;

        // 2초 뒤 파티클 제거
        GetWorld()->GetTimerManager().SetTimer(
            LocalParticleTimerHandle,
            FTimerDelegate::CreateLambda([WeakParticle]()
                {
                    // 파티클이 아직 유효하면 제거
                    if (WeakParticle.IsValid())
                    {
                        WeakParticle->DeactivateSystem();
                        WeakParticle->DestroyComponent();
                    }
                }),
            2.0f,
            false
        );
    }

    // 폭발 후 지뢰 제거
    DestroyItem();
}
