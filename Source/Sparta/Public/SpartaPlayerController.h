// SpartaPlayerController.h

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "SpartaPlayerController.generated.h"

class UInputMappingContext; // IMC 관련 전방 선언
class UInputAction; // IA 관련 전방 선언
class USpartaHUDWidget; // HUDWidget 클래스 전방 선언
class USpartaMainMenuWidget; // 메인메뉴Widget 클래스 전방 선언

UCLASS()
class SPARTA_API ASpartaPlayerController : public APlayerController
{
    GENERATED_BODY()

public:
    ASpartaPlayerController();

    // 에디터 입력 매핑 컨텍스트
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
    UInputMappingContext* InputMappingContext;

    // 이동 입력 액션
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
    UInputAction* MoveAction;

    // 점프 입력 액션
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
    UInputAction* JumpAction;

    // 시점 회전 입력 액션
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
    UInputAction* LookAction;

    // 달리기 입력 액션
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
    UInputAction* SprintAction;

    // HUD 위젯 블루프린트 클래스
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HUD")
    TSubclassOf<USpartaHUDWidget> HUDWidgetClass;

    // 실제 생성된 HUD 위젯 인스턴스
    UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "HUD")
    USpartaHUDWidget* HUDWidgetInstance;

    // HUD 위젯 반환
    UFUNCTION(BlueprintPure, Category = "HUD")
    USpartaHUDWidget* GetHUDWidget() const;

    // 메인 메뉴 위젯 블루프린트 클래스
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Menu")
    TSubclassOf<USpartaMainMenuWidget> MainMenuWidgetClass;

    // 실제 생성된 메인 메뉴 위젯 인스턴스
    UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Menu")
    USpartaMainMenuWidget* MainMenuWidgetInstance;

    // 게임 HUD 표시
    UFUNCTION(BlueprintCallable, Category = "Menu")
    void ShowGameHUD();

    // 메인 메뉴 또는 게임오버 메뉴 표시
    UFUNCTION(BlueprintCallable, Category = "Menu")
    void ShowMainMenu(bool bIsRestart);

    // 게임 시작 또는 재시작
    UFUNCTION(BlueprintCallable, Category = "Menu")
    void StartGame();

    // 메인 메뉴 맵으로 이동
    UFUNCTION(BlueprintCallable, Category = "Menu")
    void ReturnToMainMenu();

    // 게임 종료
    UFUNCTION(BlueprintCallable, Category = "Menu")
    void QuitGame();

protected:
    // 게임 시작 시 입력 매핑 및 메뉴 표시 처리
    virtual void BeginPlay() override;
};
