// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MassEntityTemplate.h"
#include "Data/MassEntityLabDataTypes.h"
#include "Subsystems/WorldSubsystem.h"
#include "MassEntityLabSharedSubsystem.generated.h"

class UMassSpawnerSubsystem;
class UMassEntityConfigAsset;
/**
 * 
 */
UCLASS()
class MASSENTITYLAB_API UMassEntityLabSharedSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;
	void EnqueueSpawnRequest(const FMassEntityLabSpawnRequest SpawnRequest);
	
	void StartSpawnManager();
	void StopSpawnManager();
	
	
protected:
	virtual void OnWorldBeginPlay(UWorld& InWorld) override;
	void SpawnManager();
	void ProcessPendingSpawnRequests();
	void ConfigureSpawnedEntities(const FMassEntityLabSpawnRequest& SpawnRequest, const TArray<FMassEntityHandle> RequestEntities);
	void SpawnEntities();
	
	UPROPERTY()
	UMassEntityConfigAsset* EntityConfig;
	
	
	UPROPERTY()
	TArray<FMassEntityLabSpawnRequest> PendingSpawns;
	

	
	UPROPERTY()
	UMassSpawnerSubsystem* SpawnerSubsystem;
	
private:
	FTimerHandle SpawnTimerHandle;
	FMassEntityManager* EntityManager;
	FMassEntityTemplate EntityTemplate;
	
};
