// SpartaPlayerController.cpp

#include "SpartaPlayerController.h"
#include "EnhancedInputSubsystems.h"
#include "SpartaHUDWidget.h"
#include "SpartaMainMenuWidget.h"
#include "SpartaGameState.h"
#include "Components/TextBlock.h"
#include "SpartaGameInstance.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"

// 포인터 변수 기본값 초기화
ASpartaPlayerController::ASpartaPlayerController()
    : InputMappingContext(nullptr),
    MoveAction(nullptr),
    JumpAction(nullptr),
    LookAction(nullptr),
    SprintAction(nullptr),
    HUDWidgetClass(nullptr),
    HUDWidgetInstance(nullptr),
    MainMenuWidgetClass(nullptr),
    MainMenuWidgetInstance(nullptr)
    // 아직 에디터에서 값이 할당되지 않아서
    // 이상한 값이 들어갈 수도 있으니 기본값을 nullptr로 초기화
{
}

// ======================================== //

// 게임 시작 시 입력 매핑과 메뉴 표시 처리
void ASpartaPlayerController::BeginPlay()
{
    Super::BeginPlay();

    // 현재 PlayerController에 연결된 Local Player 객체를 가져옴    
    if (ULocalPlayer* LocalPlayer = GetLocalPlayer())
    {
        // Local Player에서 Enhanced Input Subsystem 가져오ㅁ
        if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
            LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
        {
            // 입력 매핑 컨텍스트가 있으면 적용
            if (InputMappingContext)
            {
                // Subsystem을 통해 IMC를 활성화(입력 매핑 적용)
                // 0은 가장 높은 우선순위(Priority)
                Subsystem->AddMappingContext(InputMappingContext, 0);
            }
        }
    }

    // 현재 맵 이름 확인
    FString CurrentMapName = GetWorld()->GetMapName();

    // 메뉴 레벨이면 메인 메뉴 표시
    if (CurrentMapName.Contains("MenuLevel"))
    {
        ShowMainMenu(false);
    }
}

// ======================================== //

// 메인 메뉴 또는 게임오버 메뉴 표시
void ASpartaPlayerController::ShowMainMenu(bool bIsRestart)
{
    // 기존 HUD 제거
    if (HUDWidgetInstance)
    {
        HUDWidgetInstance->RemoveFromParent();
        HUDWidgetInstance = nullptr;
    }

    // 기존 메뉴 제거
    if (MainMenuWidgetInstance)
    {
        MainMenuWidgetInstance->RemoveFromParent();
        MainMenuWidgetInstance = nullptr;
    }

    // 메뉴 위젯 클래스가 설정되어 있으면 생성
    if (MainMenuWidgetClass)
    {
        MainMenuWidgetInstance = CreateWidget<USpartaMainMenuWidget>(this, MainMenuWidgetClass);
        if (MainMenuWidgetInstance)
        {
            // 메뉴를 화면에 추가
            MainMenuWidgetInstance->AddToViewport();

            // 마우스 커서 표시 및 UI 입력 모드 설정
            bShowMouseCursor = true;
            SetInputMode(FInputModeUIOnly());

            // 총점수 기본값
            int32 TotalScore = 0;

            // GameInstance에서 총점 가져오기
            if (USpartaGameInstance* SpartaGameInstance = Cast<USpartaGameInstance>(UGameplayStatics::GetGameInstance(this)))
            {
                TotalScore = SpartaGameInstance->TotalScore;
            }

            // 메뉴 상태 설정
            MainMenuWidgetInstance->SetupMenu(bIsRestart, TotalScore);
        }
    }
}

// ======================================== //

// 게임 HUD 표시
void ASpartaPlayerController::ShowGameHUD()
{
    // 기존 HUD 제거
    if (HUDWidgetInstance)
    {
        HUDWidgetInstance->RemoveFromParent();
        HUDWidgetInstance = nullptr;
    }

    // 기존 메뉴 제거
    if (MainMenuWidgetInstance)
    {
        MainMenuWidgetInstance->RemoveFromParent();
        MainMenuWidgetInstance = nullptr;
    }

    // HUD 위젯 클래스가 설정되어 있으면 생성
    if (HUDWidgetClass)
    {
        HUDWidgetInstance = CreateWidget<USpartaHUDWidget>(this, HUDWidgetClass);
        if (HUDWidgetInstance)
        {
            // HUD를 화면에 추가
            HUDWidgetInstance->AddToViewport();

            // 마우스 커서 숨김 및 게임 입력 모드 설정
            bShowMouseCursor = false;
            SetInputMode(FInputModeGameOnly());
        }

        // HUD 생성 직후 한 번 갱신
        ASpartaGameState* SpartaGameState = GetWorld() ? GetWorld()->GetGameState<ASpartaGameState>() : nullptr;
        if (SpartaGameState)
        {
            SpartaGameState->UpdateHUD();
        }
    }
}

// ======================================== //

// 게임 시작 또는 재시작
void ASpartaPlayerController::StartGame()
{
    // GameInstance 점수와 레벨 인덱스 초기화
    if (USpartaGameInstance* SpartaGameInstance = Cast<USpartaGameInstance>(UGameplayStatics::GetGameInstance(this)))
    {
        SpartaGameInstance->CurrentLevelIndex = 0;
        SpartaGameInstance->TotalScore = 0;
    }

    // 첫 번째 레벨로 이동
    UGameplayStatics::OpenLevel(GetWorld(), FName("Level1"));

    // 일시정지 해제
    SetPause(false);
}

// ======================================== //

// HUD 위젯 인스턴스 반환
USpartaHUDWidget* ASpartaPlayerController::GetHUDWidget() const
{
    return HUDWidgetInstance;
}

// ======================================== //

// 메인 메뉴 맵으로 이동
void ASpartaPlayerController::ReturnToMainMenu()
{
    UGameplayStatics::OpenLevel(GetWorld(), FName("MenuLevel"));
}

// ======================================== //

// 게임 종료
void ASpartaPlayerController::QuitGame()
{
    UKismetSystemLibrary::QuitGame(this, this, EQuitPreference::Quit, false);
}