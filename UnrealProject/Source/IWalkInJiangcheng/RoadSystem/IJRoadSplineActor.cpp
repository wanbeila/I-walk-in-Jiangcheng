#include "IJRoadSplineActor.h"
#include "Components/SplineComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInterface.h"

AIJRoadSplineActor::AIJRoadSplineActor()
{
	PrimaryActorTick.bCanEverTick = false;

	RoadSpline = CreateDefaultSubobject<USplineComponent>(TEXT("RoadSpline"));
	RoadSpline->SetupAttachment(RootComponent);

	RoadType = ERoadType::TwoLane;
	RoadWidth = 7.f;
	SidewalkWidth = 2.5f;
	LaneWidth = 3.5f;
	RoadThickness = 0.2f;
	SplinePointSpacing = 10.f;
	bAutoGenerateInEditor = true;
}

void AIJRoadSplineActor::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);

	if (bAutoGenerateInEditor)
	{
		GenerateRoad();
	}
}

void AIJRoadSplineActor::BeginPlay()
{
	Super::BeginPlay();
}

void AIJRoadSplineActor::GenerateRoad()
{
	ClearGenerated();

	switch (RoadType)
	{
	case ERoadType::TwoLane:
		RoadWidth = LaneWidth * 2.f;
		break;
	case ERoadType::FourLane:
		RoadWidth = LaneWidth * 4.f;
		break;
	case ERoadType::Riverside:
		RoadWidth = LaneWidth * 2.f;
		SidewalkWidth = 4.f;
		break;
	case ERoadType::OldTown:
		RoadWidth = LaneWidth * 1.5f;
		SidewalkWidth = 1.5f;
		break;
	}

	GenerateRoadMesh();
	GenerateSidewalks();
	SpawnStreetProps();
}

void AIJRoadSplineActor::ClearGenerated()
{
	for (UStaticMeshComponent* Comp : GeneratedRoadSegments)
	{
		if (Comp) Comp->DestroyComponent();
	}
	GeneratedRoadSegments.Empty();

	for (UStaticMeshComponent* Comp : GeneratedSidewalks)
	{
		if (Comp) Comp->DestroyComponent();
	}
	GeneratedSidewalks.Empty();

	for (AActor* Prop : SpawnedProps)
	{
		if (Prop) Prop->Destroy();
	}
	SpawnedProps.Empty();
}

void AIJRoadSplineActor::GenerateRoadMesh()
{
	if (!RoadSpline) return;

	float SplineLength = RoadSpline->GetSplineLength();
	int32 NumSegments = FMath::CeilToInt(SplineLength / SplinePointSpacing);

	for (int32 i = 0; i < NumSegments; i++)
	{
		float StartDistance = i * SplinePointSpacing;
		float EndDistance = FMath::Min((i + 1) * SplinePointSpacing, SplineLength);

		FVector StartPos = RoadSpline->GetLocationAtDistanceAlongSpline(StartDistance, ESplineCoordinateSpace::World);
		FVector EndPos = RoadSpline->GetLocationAtDistanceAlongSpline(EndDistance, ESplineCoordinateSpace::World);
		FVector StartTangent = RoadSpline->GetTangentAtDistanceAlongSpline(StartDistance, ESplineCoordinateSpace::World);
		FVector EndTangent = RoadSpline->GetTangentAtDistanceAlongSpline(EndDistance, ESplineCoordinateSpace::World);

		FVector MidPoint = (StartPos + EndPos) * 0.5f;
		float SegmentLength = FVector::Dist(StartPos, EndPos);

		FRotator Rotation = StartTangent.Rotation();

		UStaticMeshComponent* RoadSegment = NewObject<UStaticMeshComponent>(this);
		RoadSegment->SetWorldLocation(MidPoint);
		RoadSegment->SetWorldRotation(Rotation);
		RoadSegment->SetWorldScale3D(FVector(SegmentLength / 100.f, RoadWidth / 100.f, RoadThickness));
		RoadSegment->SetMobility(EComponentMobility::Movable);
		RoadSegment->SetupAttachment(RoadSpline);
		RoadSegment->RegisterComponent();

		if (RoadMaterial)
		{
			RoadSegment->SetMaterial(0, RoadMaterial);
		}

		GeneratedRoadSegments.Add(RoadSegment);
	}
}

void AIJRoadSplineActor::GenerateSidewalks()
{
	if (!RoadSpline) return;

	float SplineLength = RoadSpline->GetSplineLength();
	int32 NumSegments = FMath::CeilToInt(SplineLength / SplinePointSpacing);

	for (int32 i = 0; i < NumSegments; i++)
	{
		float StartDistance = i * SplinePointSpacing;
		float EndDistance = FMath::Min((i + 1) * SplinePointSpacing, SplineLength);

		FVector StartPos = RoadSpline->GetLocationAtDistanceAlongSpline(StartDistance, ESplineCoordinateSpace::World);
		FVector EndPos = RoadSpline->GetLocationAtDistanceAlongSpline(EndDistance, ESplineCoordinateSpace::World);
		FVector StartTangent = RoadSpline->GetTangentAtDistanceAlongSpline(StartDistance, ESplineCoordinateSpace::World);

		FVector MidPoint = (StartPos + EndPos) * 0.5f;
		float SegmentLength = FVector::Dist(StartPos, EndPos);
		FRotator Rotation = StartTangent.Rotation();

		FVector RightVector = FRotationMatrix(Rotation).GetScaledAxis(EAxis::Y);

		for (int32 Side = -1; Side <= 1; Side += 2)
		{
			FVector SidewalkPos = MidPoint + RightVector * (RoadWidth * 0.5f + SidewalkWidth * 0.5f) * (float)Side;

			UStaticMeshComponent* Sidewalk = NewObject<UStaticMeshComponent>(this);
			Sidewalk->SetWorldLocation(SidewalkPos);
			Sidewalk->SetWorldRotation(Rotation);
			Sidewalk->SetWorldScale3D(FVector(SegmentLength / 100.f, SidewalkWidth / 100.f, RoadThickness * 1.2f));
			Sidewalk->SetMobility(EComponentMobility::Movable);
			Sidewalk->SetupAttachment(RoadSpline);
			Sidewalk->RegisterComponent();

			if (SidewalkMaterial)
			{
				Sidewalk->SetMaterial(0, SidewalkMaterial);
			}

			GeneratedSidewalks.Add(Sidewalk);
		}
	}
}

void AIJRoadSplineActor::SpawnStreetProps()
{
	if (!RoadSpline) return;

	float SplineLength = RoadSpline->GetSplineLength();

	for (const FStreetPropSpawnRule& Rule : StreetLightRules)
	{
		if (!Rule.PropClass) continue;

		for (float Dist = 0.f; Dist < SplineLength; Dist += Rule.SpawnInterval * 100.f)
		{
			FVector Pos = RoadSpline->GetLocationAtDistanceAlongSpline(Dist, ESplineCoordinateSpace::World);
			FVector Tangent = RoadSpline->GetTangentAtDistanceAlongSpline(Dist, ESplineCoordinateSpace::World);
			FRotator Rotation = Tangent.Rotation();
			FVector RightVector = FRotationMatrix(Rotation).GetScaledAxis(EAxis::Y);

			if (Rule.bSpawnOnLeft)
			{
				FVector SpawnPos = Pos + RightVector * (RoadWidth * 0.5f + Rule.OffsetFromRoad * 100.f);
				AActor* Prop = GetWorld()->SpawnActor<AActor>(Rule.PropClass, &SpawnPos, &Rotation);
				if (Prop) SpawnedProps.Add(Prop);
			}
			if (Rule.bSpawnOnRight)
			{
				FVector SpawnPos = Pos - RightVector * (RoadWidth * 0.5f + Rule.OffsetFromRoad * 100.f);
				AActor* Prop = GetWorld()->SpawnActor<AActor>(Rule.PropClass, &SpawnPos, &Rotation);
				if (Prop) SpawnedProps.Add(Prop);
			}
		}
	}

	for (const FStreetPropSpawnRule& Rule : TreeRules)
	{
		if (!Rule.PropClass) continue;

		for (float Dist = 0.f; Dist < SplineLength; Dist += Rule.SpawnInterval * 100.f)
		{
			FVector Pos = RoadSpline->GetLocationAtDistanceAlongSpline(Dist, ESplineCoordinateSpace::World);
			FVector Tangent = RoadSpline->GetTangentAtDistanceAlongSpline(Dist, ESplineCoordinateSpace::World);
			FRotator Rotation = Tangent.Rotation();
			FVector RightVector = FRotationMatrix(Rotation).GetScaledAxis(EAxis::Y);

			if (Rule.bSpawnOnLeft)
			{
				FVector SpawnPos = Pos + RightVector * (RoadWidth * 0.5f + SidewalkWidth + 1.f) * 100.f;
				AActor* Prop = GetWorld()->SpawnActor<AActor>(Rule.PropClass, &SpawnPos, &Rotation);
				if (Prop) SpawnedProps.Add(Prop);
			}
			if (Rule.bSpawnOnRight)
			{
				FVector SpawnPos = Pos - RightVector * (RoadWidth * 0.5f + SidewalkWidth + 1.f) * 100.f;
				AActor* Prop = GetWorld()->SpawnActor<AActor>(Rule.PropClass, &SpawnPos, &Rotation);
				if (Prop) SpawnedProps.Add(Prop);
			}
		}
	}
}
