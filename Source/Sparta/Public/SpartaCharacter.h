// SpartaCharacter.h

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "SpartaCharacter.generated.h"

// 전방 선언
class USpringArmComponent; // 스프링 암 관련 클래스
class UCameraComponent; // 카메라 관련 클래스
class UWidgetComponent;
struct FInputActionValue;

UCLASS()
class SPARTA_API ASpartaCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    ASpartaCharacter();

    // 스프링 암 컴포넌트 생성
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
    USpringArmComponent* SpringArmComp;
    // 카메라 컴포넌트 생성
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
    UCameraComponent* CameraComp;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "UI")
    UWidgetComponent* OverHeadWidget;


    UFUNCTION(BlueprintPure, Category = "Health")
    float GetHealth() const;

    UFUNCTION(BlueprintCallable, Category = "Health")
    void AddHealth(float Amount);


protected:
    void BeginPlay() override;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Health")
    float MaxHealth;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Health")
    float Health;

    virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
    virtual float TakeDamage(
        float DamageAmount,
        struct FDamageEvent const& DamageEvent,
        AController* EventInstigator,
        // 데미지를 입히는 오브젝트
        AActor* DamageCauser) override;

    // Enhanced Input에서 액션 값은 FInputActionValue로 전달됨
    UFUNCTION()
    void Move(const FInputActionValue& value);
    UFUNCTION()
    void StartJump(const FInputActionValue& value);
    UFUNCTION()
    void StopJump(const FInputActionValue& value);
    UFUNCTION()
    void Look(const FInputActionValue& value);
    UFUNCTION()
    void StartSprint(const FInputActionValue& value);
    UFUNCTION()
    void StopSprint(const FInputActionValue& value);
    UFUNCTION()
    void OnDeath();

    void UpdateOverHeadHP();

private:
    float NormalSpeed; // 기본 걷기 속도
    float SprintSpeedMultiplier;  // "기본 속도" 대비 몇 배로 빠르게 달릴지 결정
    float SprintSpeed; 	// 실제 스프린트 속도
};
