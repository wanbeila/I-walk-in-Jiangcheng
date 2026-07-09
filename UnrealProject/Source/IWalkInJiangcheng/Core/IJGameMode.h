#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "IJGameMode.generated.h"

UCLASS()
class IWALKINJIANGCHENG_API AIJGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AIJGameMode();

	virtual void StartPlay() override;

	UPROPERTY(EditDefaultsOnly, Category = "Player")
	TSubclassOf<class ACharacter> PlayerCharacterClass;

	UPROPERTY(EditDefaultsOnly, Category = "Player")
	FVector PlayerSpawnLocation = FVector(0.f, 0.f, 100.f);

	UPROPERTY(EditDefaultsOnly, Category = "Player")
	FRotator PlayerSpawnRotation = FRotator::ZeroRotator;
};
