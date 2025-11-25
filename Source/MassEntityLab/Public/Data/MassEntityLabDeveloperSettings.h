// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettingsBackedByCVars.h"
#include "MassEntityLabDeveloperSettings.generated.h"

class UMassEntityConfigAsset;

/**
 * 
 */
UCLASS(Config = Game, DefaultConfig, meta=(DisplayName = "Mass Entity Lab Settings"))
class MASSENTITYLAB_API UMassEntityLabDeveloperSettings : public UDeveloperSettingsBackedByCVars
{
	GENERATED_BODY()
	
public:
	UMassEntityLabDeveloperSettings();
	
	UPROPERTY(EditDefaultsOnly, Config, Category="System Settings")
	int32 MaxSpawnPerTick = 64;
	
	//remember soft pointers need loading upon use
	UPROPERTY(EditDefaultsOnly, Config, Category="System Settings")
	TSoftObjectPtr<UMassEntityConfigAsset> EntityConfig;
};
