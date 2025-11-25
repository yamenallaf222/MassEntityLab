// Fill out your copyright notice in the Description page of Project Settings.


#include "MassEntityLab/Public/Processors/MassEntityLabEntityUpdateProcessor.h"

#include "MassExecutionContext.h"
#include "Data/MassEntityLabMassFragments.h"

UMassEntityLabEntityUpdateProcessor::UMassEntityLabEntityUpdateProcessor() : EntityQuery(*this)
{
	ProcessingPhase = EMassProcessingPhase::PrePhysics;
	ExecutionOrder.ExecuteInGroup = UE::Mass::ProcessorGroupNames::Tasks;
}

void UMassEntityLabEntityUpdateProcessor::ConfigureQueries(const TSharedRef<FMassEntityManager>& EntityManager)
{
	Super::ConfigureQueries(EntityManager);
	
	EntityQuery.AddRequirement<FMassEntityLabMassFragment>(EMassFragmentAccess::ReadWrite);
	EntityQuery.RegisterWithProcessor(*this);
}

void UMassEntityLabEntityUpdateProcessor::Execute(FMassEntityManager& EntityManager, FMassExecutionContext& Context)
{
	// it simply throws an exception UMassProcessor::Execute should never be called without an AutoExecuteQuery set. Override the function or populate AutoExecuteQuery. Processor name: %s
	// Super::Execute(EntityManager, Context);
	
	EntityQuery.ForEachEntityChunk(Context, [&](FMassExecutionContext& SubContext)
	{
		const TArrayView<FMassEntityLabMassFragment> EntityFragments = SubContext.GetMutableFragmentView<FMassEntityLabMassFragment>();
		const int32 NumEntities = SubContext.GetNumEntities();
		
		for (int32 i = NumEntities - 1; i >=0; i--)
		{
			const FMassEntityHandle Entity = SubContext.GetEntity(i);
			FMassEntityLabMassFragment EntityFragment = EntityFragments[i];
			
			EntityFragment.TimeToLive -= SubContext.GetDeltaTimeSeconds();
			
			if (EntityFragment.TimeToLive <= 0.0f)
			{
				//Destory Entity
				SubContext.Defer().DestroyEntity(Entity);
			}
		}
	});
	
}
