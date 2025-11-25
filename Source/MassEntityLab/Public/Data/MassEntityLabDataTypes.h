// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MassEntityLabDataTypes.generated.h"
/**
 * 
 */

UENUM()
enum class EMassEntityLabDataTypes : uint8
{
	Entity
};

USTRUCT()
struct FMassEntityLabSpawnRequest
{
	GENERATED_BODY()
	
public:
	EMassEntityLabDataTypes Type = EMassEntityLabDataTypes::Entity;
	int32 Count = 0;
	FVector WorldPos = FVector::ZeroVector;
	float TimeToLive = 10.f;
	
};

