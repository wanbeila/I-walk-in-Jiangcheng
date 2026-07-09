#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "IIPedestrianCharacter.generated.h"

UENUM(BlueprintType)
enum class EPedestrianState : uint8
{
	Idle,
	Walking,
	Waiting,
	Crossing
};

UCLASS()
class IWALKINJIANGCHENG_API AIIPedestrianCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AIIPedestrianCharacter();

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

public:
	UFUNCTION(BlueprintCallable, Category = "Pedestrian")
	void SetWalkPath(class USplineComponent* Path);

	UFUNCTION(BlueprintCallable, Category = "Pedestrian")
	void StartWalking();

	UFUNCTION(BlueprintCallable, Category = "Pedestrian")
	void StopAndWait();

	UFUNCTION(BlueprintCallable, Category = "Pedestrian")
	void RandomIdle();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pedestrian")
	float WalkSpeed = 100.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pedestrian")
	float MaxIdleTime = 5.f;

	UPROPERTY(BlueprintReadOnly, Category = "Pedestrian")
	EPedestrianState CurrentState = EPedestrianState::Idle;

	UPROPERTY(BlueprintReadOnly, Category = "Pedestrian")
	float CurrentSplineDistance = 0.f;

protected:
	UPROPERTY()
	TWeakObjectPtr<USplineComponent> WalkSpline;

	float SplineLength = 0.f;
	float IdleTimer = 0.f;

	UFUNCTION()
	void UpdateWalking(float DeltaTime);

	UFUNCTION()
	void UpdateIdle(float DeltaTime);
};
