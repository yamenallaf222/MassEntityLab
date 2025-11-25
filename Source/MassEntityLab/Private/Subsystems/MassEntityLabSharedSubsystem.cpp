// Fill out your copyright notice in the Description page of Project Settings.


#include "MassEntityLab/Public/Subsystems/MassEntityLabSharedSubsystem.h"

#include "MassCommonFragments.h"
#include "MassEntityConfigAsset.h"
#include "MassEntitySubsystem.h"
#include "MassSpawnerSubsystem.h"
#include "Data/MassEntityLabDeveloperSettings.h"
#include "Data/MassEntityLabMassFragments.h"

void UMassEntityLabSharedSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	
	if (const auto* Settings = GetDefault<UMassEntityLabDeveloperSettings>())
	{
		if (!Settings->EntityConfig.IsNull())
		{
			EntityConfig = Settings->EntityConfig.LoadSynchronous();
		}
		
	}
}

void UMassEntityLabSharedSubsystem::Deinitialize()
{
	Super::Deinitialize();
}

void UMassEntityLabSharedSubsystem::EnqueueSpawnRequest(const FMassEntityLabSpawnRequest SpawnRequest)
{
	PendingSpawns.Add(SpawnRequest);
}

void UMassEntityLabSharedSubsystem::StartSpawnManager()
{
	const auto& WorldContext = GetWorldRef();
	if (!IsValid(&WorldContext)) return;
	
	if (!WorldContext.GetTimerManager().IsTimerActive((SpawnTimerHandle)))
	{
		WorldContext.GetTimerManager().SetTimer(SpawnTimerHandle, this,
			&UMassEntityLabSharedSubsystem::SpawnManager, 0.1f, true);
	}
	
}

void UMassEntityLabSharedSubsystem::StopSpawnManager()
{
	const auto& WorldContext = GetWorldRef();
	if (!IsValid(&WorldContext)) return;
	
	WorldContext.GetTimerManager().ClearTimer(SpawnTimerHandle);
}

void UMassEntityLabSharedSubsystem::ProcessPendingSpawnRequests()
{
	if (!EntityManager || !SpawnerSubsystem) return;
	
	const auto* Settings = GetDefault<UMassEntityLabDeveloperSettings>();
	if (!Settings) return;
	
	TArray<FMassEntityHandle> SpawnedEntities;
	int32 SpawnThisTick = Settings->MaxSpawnPerTick;
	for (int i = PendingSpawns.Num() - 1; i >= 0; --i)
	{
		FMassEntityLabSpawnRequest SpawnRequest = PendingSpawns[i];
		const int32 ThisBatch = FMath::Min(SpawnRequest.Count, SpawnThisTick);
		if (ThisBatch == 0) 
		{
			PendingSpawns.RemoveAtSwap(i);
			continue;
		}

		FMassEntityTemplate RequestEntityTemplate;
		switch (SpawnRequest.Type)
		{
			case EMassEntityLabDataTypes::Entity: RequestEntityTemplate = EntityTemplate;
			break;
			
		}
		
		TArray<FMassEntityHandle> RequestEntities;
		SpawnerSubsystem->SpawnEntities(RequestEntityTemplate, ThisBatch, RequestEntities);
		
		ConfigureSpawnedEntities(SpawnRequest, RequestEntities);
		
		SpawnRequest.Count -= ThisBatch;
		SpawnThisTick -= ThisBatch;
		
		if (SpawnRequest.Count <= 0)
		{
			PendingSpawns.RemoveAtSwap(i);
		}
		
		if (SpawnThisTick <= 0)
		{
			return;
		}
	}
}

void UMassEntityLabSharedSubsystem::ConfigureSpawnedEntities(const FMassEntityLabSpawnRequest& SpawnRequest,
	const TArray<FMassEntityHandle> RequestEntities)
{
	for ( const auto& RequestEntity : RequestEntities )
	{
		if (FTransformFragment* TransformFragement = EntityManager->GetFragmentDataPtr<FTransformFragment>(RequestEntity))
		{
			TransformFragement->GetMutableTransform().SetLocation(SpawnRequest.WorldPos);
		}
		
		switch (SpawnRequest.Type)
		{
		case EMassEntityLabDataTypes::Entity:
			{
				if (FMassEntityLabMassFragment* EntityFragment = EntityManager->GetFragmentDataPtr<FMassEntityLabMassFragment>(RequestEntity))
				{
					EntityFragment->TimeToLive = SpawnRequest.TimeToLive;
				}						
			}
			break;
		}
	}
}

void UMassEntityLabSharedSubsystem::SpawnEntities()
{
	// Calculate position
	
	// Generate spawn request
	FMassEntityLabSpawnRequest SpawnRequest;
	SpawnRequest.Type = EMassEntityLabDataTypes::Entity;
	SpawnRequest.WorldPos = FVector::ZeroVector;
	SpawnRequest.Count = 1; 
	SpawnRequest.TimeToLive = 10.f;
	
	EnqueueSpawnRequest(SpawnRequest);
}

void UMassEntityLabSharedSubsystem::OnWorldBeginPlay(UWorld& InWorld)
{
	Super::OnWorldBeginPlay(InWorld);
	
	if (!EntityConfig) return;
	
	EntityTemplate = EntityConfig->GetOrCreateEntityTemplate(InWorld);
	
	
	if (auto* EntitySub = InWorld.GetSubsystem<UMassEntitySubsystem>())
	{
		EntityManager = &EntitySub->GetMutableEntityManager(); 
	}
	
	SpawnerSubsystem = InWorld.GetSubsystem<UMassSpawnerSubsystem>();
	
	StartSpawnManager();
}

void UMassEntityLabSharedSubsystem::SpawnManager()
{
	ProcessPendingSpawnRequests();
	SpawnEntities(); 
}

