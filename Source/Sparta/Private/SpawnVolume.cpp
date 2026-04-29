// SpawnVolume.cpp

#include "SpawnVolume.h"
#include "Components/BoxComponent.h"

// 스폰 볼륨 컴포넌트 초기화
ASpawnVolume::ASpawnVolume()
{
    // 매 프레임 Tick이 필요 없으므로 비활성화
    PrimaryActorTick.bCanEverTick = false;

    // 루트 컴포넌트 생성
    SceneComp = CreateDefaultSubobject<USceneComponent>(TEXT("SceneComponent"));
    SetRootComponent(SceneComp);

    // 아이템 스폰 범위로 사용할 박스 컴포넌트 생성
    SpawningBox = CreateDefaultSubobject<UBoxComponent>(TEXT("Spawning Box"));
    SpawningBox->SetupAttachment(SceneComp);

    // 데이터 테이블 기본값 초기화
    ItemDataTable = nullptr;
}

// ======================================== //

// 데이터 테이블 확률에 따라 랜덤 아이템 스폰
AActor* ASpawnVolume::SpawnRandomItem()
{
    // 확률 계산으로 선택된 데이터 Row 가져오기
    if (FItemSpawnRow* SelectedRow = GetRandomItem())
    {
        // Row에 저장된 아이템 클래스 가져오기
        if (UClass* ActualClass = SelectedRow->ItemClass.Get())
        {
            // 선택된 아이템을 실제로 월드에 스폰
            return SpawnItem(ActualClass);
        }
    }

    // 실패 시 nullptr 반환
    return nullptr;
}

// ======================================== //

// 데이터 테이블에서 확률 기반으로 아이템 Row 선택
FItemSpawnRow* ASpawnVolume::GetRandomItem() const
{
    // DataTable이 있어야 실행(없으면 바로 종료)
    if (!ItemDataTable) return nullptr;

    // 모든 Row를 저장할 배열
    TArray<FItemSpawnRow*> AllRows;

    // GetAllRows에 필요한 컨텍스트 문자열
    static const FString ContextString(TEXT("ItemSpawnContext"));

    // 데이터 테이블의 모든 Row 가져오기
    ItemDataTable->GetAllRows(ContextString, AllRows);

    // 데이터가 없으면 종료
    if (AllRows.IsEmpty()) return nullptr;

    // 전체 확률 합산용 변수
    float TotalChance = 0.0f;

    // 모든 아이템의 스폰 확률 합산
    for (const FItemSpawnRow* Row : AllRows)
    {
        // 아이템 목록이 유효한지 확인
        if (Row)
        {
            // 아이템들의 확률을 더해서 총합 계산
            TotalChance += Row->Spawnchance;
        }
    }

    // 0 ~ 전체 확률 사이 랜덤값 생성
    const float RandValue = FMath::FRandRange(0.0f, TotalChance);

    // 누적 확률 계산용 변수
    float AccumulateChance = 0.0f;

    // 누적 확률 방식으로 선택된 Row 찾기
    for (FItemSpawnRow* Row : AllRows)
    {
        // 현재 Row의 확률을 누적
        AccumulateChance += Row->Spawnchance;

        // 랜덤 값이 현재 누적 확률 구간에 포함되면 해당 아이템 선택
        if (RandValue <= AccumulateChance)
        {
            // 선택된 아이템을 반환
            return Row;
        }
    }

    // 선택 실패 시 nullptr 반환
    return nullptr;
}

// ======================================== //

// SpawningBox 내부의 랜덤 위치 반환
FVector ASpawnVolume::GetRandomPointInVolume() const
{
    // 박스의 실제 크기 가져오기
    FVector BoxExtent = SpawningBox->GetScaledBoxExtent();

    // 박스의 월드 위치 가져오기
    FVector BoxOrigin = SpawningBox->GetComponentLocation();

    // 박스 범위 안에서 랜덤 좌표 생성
    return BoxOrigin + FVector(
        FMath::FRandRange(-BoxExtent.X, BoxExtent.X),
        FMath::FRandRange(-BoxExtent.Y, BoxExtent.Y),
        FMath::FRandRange(-BoxExtent.Z, BoxExtent.Z)
    );
}

// ======================================== //

// 전달받은 아이템 클래스를 월드에 스폰
AActor* ASpawnVolume::SpawnItem(TSubclassOf<AActor> ItemClass)
{
    // 클래스가 없으면 스폰하지 않음
    if (!ItemClass) return nullptr;

    // 랜덤 위치에 아이템 액터 생성
    AActor* SpawnedActor = GetWorld()->SpawnActor<AActor>(
        ItemClass,
        GetRandomPointInVolume(),
        FRotator::ZeroRotator
    );

    // 생성된 액터 반환
    return SpawnedActor;
}