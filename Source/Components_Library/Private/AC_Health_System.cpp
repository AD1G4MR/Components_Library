// Fill out your copyright notice in the Description page of Project Settings.


#include "AC_Health_System.h"
#include "Engine/Engine.h"
#include "GameFramework/Actor.h"


// Sets default values for this component's properties
UAC_Health_System::UAC_Health_System()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	
	PrimaryComponentTick.bCanEverTick = false;

	// ...
}


void UAC_Health_System::TakeHealth(float const DamageTaken, const AActor* Damaged_by)
{
	//Take health
	CurrentHealth = CurrentHealth - DamageTaken;
	
	//Check if dead
	if (IsDead())
	{
		// Make sure health is 0
		CurrentHealth = 0;
		
		// Broadcast death event
		OnDeath.Broadcast(Damaged_by);
		
		// Debug message
		const FString DamagerName = IsValid(Damaged_by)
			? Damaged_by->GetName()
			:TEXT("Unknown");

		PrintDebugMessage(
			FString::Printf(TEXT("Killed by By: %s"), *DamagerName)
		);
		
	}
	else
	{
		// Broadcast damaged params
		OnDamaged.Broadcast(DamageTaken, Damaged_by);
		
		// Debug messages
		PrintDebugMessage(
			FString::Printf(TEXT("Health Taken: %f"), DamageTaken)
		);
		
		const FString DamagerName = IsValid(Damaged_by)
			? Damaged_by->GetName()
			:TEXT("Unknown");

		PrintDebugMessage(
			FString::Printf(TEXT("Damaged By: %s"), *DamagerName)
		);
	
		PrintDebugMessage(
			TEXT("Current Health: ") + FString::SanitizeFloat(CurrentHealth)
		);
		
	}
}

bool UAC_Health_System::IsDead() const
{
	
	// Return
	return CurrentHealth <= 0;
	
}

void UAC_Health_System::AddHealth(float const HealthToAdd)
{
	// Add health
	CurrentHealth = CurrentHealth + HealthToAdd;
	
	//Check if limit exceeds
	if (CurrentHealth >= MaxHealth)
	{
		// Reset health
		CurrentHealth = MaxHealth;
		
	}
	
	//Broadcast healed event
	OnHealed.Broadcast(HealthToAdd, CurrentHealth);
	
	// Debug messages
	PrintDebugMessage(
		FString::Printf(TEXT("Health Added: %f"), HealthToAdd)
		
	);
	
	PrintDebugMessage(
		FString::Printf(TEXT("Current Health %f"), CurrentHealth)
		
	);
	
}

void UAC_Health_System::ResetHealth()
{
	// Set current to max
	CurrentHealth = MaxHealth;
	
	PrintDebugMessage(
		FString::Printf(TEXT("Player respawned, new health at: %f"), CurrentHealth)
		
	);
	
}

void UAC_Health_System::PrintDebugMessage(
	const FString& Message
	) const
{
	if (GEngine && Enable_Debug_Messages)
	{
		GEngine->AddOnScreenDebugMessage(
			-1,
			Message_Duration,
			Debug_Color,
			Message
		);
	}
	
}

// Called when the game starts
void UAC_Health_System::BeginPlay()
{
	
	Super::BeginPlay();

	// ...
	
	CurrentHealth = MaxHealth;
	
}


// Called every frame
void UAC_Health_System::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

