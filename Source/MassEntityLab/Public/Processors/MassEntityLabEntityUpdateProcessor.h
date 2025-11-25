// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MassProcessor.h"
#include "MassEntityConfigAsset.h"
#include "MassEntityLabEntityUpdateProcessor.generated.h"
/**
 * 
 */
UCLASS()
class MASSENTITYLAB_API UMassEntityLabEntityUpdateProcessor : public UMassProcessor
{
	GENERATED_BODY()
public:
	UMassEntityLabEntityUpdateProcessor();
protected:
	virtual void ConfigureQueries(const TSharedRef<FMassEntityManager>& EntityManager) override;
	virtual void Execute(FMassEntityManager& EntityManager, FMassExecutionContext& Context) override;
	
	FMassEntityQuery EntityQuery;
};
