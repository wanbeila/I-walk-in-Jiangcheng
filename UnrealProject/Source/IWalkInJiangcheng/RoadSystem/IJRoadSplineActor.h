#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "IJRoadSplineActor.generated.h"

UENUM(BlueprintType)
enum class ERoadType : uint8
{
	TwoLane,
	FourLane,
	Riverside,
	OldTown
};

USTRUCT(BlueprintType)
struct FStreetPropSpawnRule
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<AActor> PropClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float SpawnInterval = 30.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float OffsetFromRoad = 6.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bSpawnOnLeft = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bSpawnOnRight = true;
};

UCLASS()
class IWALKINJIANGCHENG_API AIJRoadSplineActor : public AActor
{
	GENERATED_BODY()

public:
	AIJRoadSplineActor();

protected:
	virtual void OnConstruction(const FTransform& Transform) override;
	virtual void BeginPlay() override;

public:
	UFUNCTION(BlueprintCallable, Category = "RoadGeneration")
	void GenerateRoad();

	UFUNCTION(BlueprintCallable, Category = "RoadGeneration")
	void ClearGenerated();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Road")
	class USplineComponent* RoadSpline;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Road")
	ERoadType RoadType = ERoadType::TwoLane;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Road")
	float RoadWidth = 7.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Road")
	float SidewalkWidth = 2.5f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Road")
	float LaneWidth = 3.5f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Road")
	float RoadThickness = 0.2f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Road")
	UMaterialInterface* RoadMaterial;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Road")
	UMaterialInterface* SidewalkMaterial;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Props")
	TArray<FStreetPropSpawnRule> StreetLightRules;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Props")
	TArray<FStreetPropSpawnRule> TreeRules;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Generation")
	float SplinePointSpacing = 10.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Generation")
	bool bAutoGenerateInEditor = true;

protected:
	UFUNCTION()
	void GenerateRoadMesh();

	UFUNCTION()
	void GenerateSidewalks();

	UFUNCTION()
	void SpawnStreetProps();

	UPROPERTY()
	TArray<UStaticMeshComponent*> GeneratedRoadSegments;

	UPROPERTY()
	TArray<UStaticMeshComponent*> GeneratedSidewalks;

	UPROPERTY()
	TArray<AActor*> SpawnedProps;
};
