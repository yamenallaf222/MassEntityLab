// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MassEntityElementTypes.h"
#include "MassEntityLabMassFragments.generated.h"


USTRUCT()
struct FMassEntityLabMassFragment : public FMassFragment
{
	GENERATED_BODY()
	
	FVector Position;
	FVector Forward;
	float TimeToLive = 0.f;
	
};
