// BaseItem.cpp

#include "BaseItem.h"
#include "Components/SphereComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Particles/ParticleSystemComponent.h"
#include "TimerManager.h"
#include "SpartaGameState.h"

// 아이템 기본 컴포넌트와 Overlap 이벤트 설정
ABaseItem::ABaseItem()
{
    PrimaryActorTick.bCanEverTick = false;

    // 루트 컴포넌트 생성 및 설정
    Scene = CreateDefaultSubobject<USceneComponent>(TEXT("Scene"));
    SetRootComponent(Scene);

    // 충돌 컴포넌트 생성 및 설정
    Collision = CreateDefaultSubobject<USphereComponent>(TEXT("Collision"));

    // 충돌은 막지 않고 Overlap만 감지
    Collision->SetCollisionProfileName(TEXT("OverlapAllDynamic"));

    // 루트 컴포넌트로 설정
    Collision->SetupAttachment(Scene);

    // 스태틱 메시 컴포넌트 생성 및 설정
    StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
    StaticMesh->SetupAttachment(Collision);
    StaticMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    // 메시가 불필요하게 충돌을 막지 않도록 하기 위해, 별도로 NoCollision 등으로 설정할 수 있음.

    // Overlap 이벤트 바인딩
    Collision->OnComponentBeginOverlap.AddDynamic(this, &ABaseItem::OnItemOverlap);
    Collision->OnComponentEndOverlap.AddDynamic(this, &ABaseItem::OnItemEndOverlap);

}

// ======================================== //

// 아이템과 다른 액터가 겹쳤을 때 호출
void ABaseItem::OnItemOverlap(
    UPrimitiveComponent* OverlappedComp,
    AActor* OtherActor,
    UPrimitiveComponent* OtherComp,
    int32 OtherBodyIndex,
    bool bFromSweep,
    const FHitResult& SweepResult)
{
    // OtherActor가 플레이어인지 확인 ("Player" 태그 활용)
    if (OtherActor && OtherActor->ActorHasTag("Player"))
    {
        // 화면에 디버그 메시지 출력
        GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Green, FString::Printf(TEXT("Overlap!!!")));
        
        // 아이템 사용 (획득) 로직 호출
        ActivateItem(OtherActor);
    }
}

// ======================================== //

// Overlap 종료 시 호출, 현재는 별도 기능 없음
void ABaseItem::OnItemEndOverlap(
    UPrimitiveComponent* OverlappedComp,
    AActor* OtherActor,
    UPrimitiveComponent* OtherComp,
    int32 OtherBodyIndex)
{
}

// ======================================== //

// 아이템 능력 실행
void ABaseItem::ActivateItem(AActor* Activator)
{
    // 획득 파티클이 있으면 생성
    if (PickupParticle)
    {
        UParticleSystemComponent* Particle = UGameplayStatics::SpawnEmitterAtLocation(
            GetWorld(),
            PickupParticle,
            GetActorLocation(),
            GetActorRotation(),
            false
        );

        // 파티클 생성 성공 시
        if (Particle)
        {
            // GameState에 파티클 등록
            if (ASpartaGameState* SpartaGameState = GetWorld()->GetGameState<ASpartaGameState>())
            {
                SpartaGameState->RegisterParticle(Particle);
            }

            // 파티클 안전 참조용 Weak Pointer 생성
            TWeakObjectPtr<UParticleSystemComponent> WeakParticle = Particle;

            // 지역 타이머 핸들 생성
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
    }

    // 획득 사운드가 있으면 재생
    if (PickupSound)
    {
        UGameplayStatics::PlaySoundAtLocation(
            GetWorld(),
            PickupSound,
            GetActorLocation()
        );
    }

    // 아이템 액터 제거
    DestroyItem();
}

// ======================================== //

// 아이템 타입 반환
FName ABaseItem::GetItemType() const
{
    return ItemType;
}

// ======================================== //

// 아이템 액터 제거
void ABaseItem::DestroyItem()
{
    Destroy();
}

// ======================================== //

// 파티클 제거 함수
void ABaseItem::DestroyParticle(UParticleSystemComponent* Particle)
{
    // 기존 파티클 타이머 정리
    ClearTimer();

    // 파티클이 유효하면 제거
    if (IsValid(Particle))
    {
        Particle->DestroyComponent();
    }
}

// ======================================== //

// 파티클 삭제 타이머 정리
void ABaseItem::ClearTimer()
{   
    // 월드가 유효하면 타이머 제거
    if (GetWorld())
    {
        GetWorld()->GetTimerManager().ClearTimer(DestroyParticleTimerHandle);
    }
}
