#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "IJGameInstance.generated.h"

UCLASS()
class IWALKINJIANGCHENG_API UIJGameInstance : public UGameInstance
{
	GENERATED_BODY()

public:
	UIJGameInstance();

	virtual void Init() override;
	virtual void Shutdown() override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GlobalConfig")
	float MasterVolume = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GlobalConfig")
	float MusicVolume = 0.8f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GlobalConfig")
	float SFXVolume = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GlobalConfig")
	int32 ResolutionX = 1920;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GlobalConfig")
	int32 ResolutionY = 1080;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GlobalConfig")
	bool bFullscreen = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GlobalConfig")
	int32 TargetFPS = 60;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GlobalConfig")
	int32 GraphicsQuality = 2;
};
