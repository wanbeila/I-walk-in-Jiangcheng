#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "IJPlayerCharacter.generated.h"

UCLASS()
class IWALKINJIANGCHENG_API AIJPlayerCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AIJPlayerCharacter();

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

public:
	UFUNCTION(BlueprintCallable, Category = "Interaction")
	void Interact();

	UFUNCTION(BlueprintCallable, Category = "Interaction")
	void ExitVehicle();

	UFUNCTION(BlueprintCallable, Category = "Movement")
	void StartSprint();

	UFUNCTION(BlueprintCallable, Category = "Movement")
	void StopSprint();

	UFUNCTION(BlueprintCallable, Category = "Camera")
	void TurnCamera(float Value);

	UFUNCTION(BlueprintCallable, Category = "Camera")
	void LookUpCamera(float Value);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	class USpringArmComponent* CameraBoom;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	class UCameraComponent* FollowCamera;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Interaction")
	class UVehicleEnterExitComponent* VehicleEnterExitComp;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float WalkSpeed = 300.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float SprintSpeed = 600.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera")
	float CameraSensitivity = 1.0f;

	UFUNCTION(BlueprintPure, Category = "State")
	bool IsInVehicle() const;

	UPROPERTY(BlueprintReadOnly, Category = "State")
	bool bIsSprinting = false;

protected:
	UFUNCTION()
	void MoveForward(float Value);

	UFUNCTION()
	void MoveRight(float Value);
};
