#include "IJGameMode.h"
#include "Kismet/GameplayStatics.h"

AIJGameMode::AIJGameMode()
{
	DefaultPawnClass = nullptr;
}

void AIJGameMode::StartPlay()
{
	Super::StartPlay();

	if (PlayerCharacterClass)
	{
		FActorSpawnParameters SpawnParams;
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

		GetWorld()->SpawnActor<APawn>(
			PlayerCharacterClass,
			PlayerSpawnLocation,
			PlayerSpawnRotation,
			SpawnParams
		);
	}
}
