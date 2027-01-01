// Copyright ADI Studios 2027 All Rights Reserved.

#include "AC_Health_System.h"
#include "Engine/Engine.h"
#include "GameFramework/Actor.h"

// Sets default values for this component's properties
UAC_Health_System::UAC_Health_System()
{
	// This component does not need to tick every frame.
	PrimaryComponentTick.bCanEverTick = false;
}

void UAC_Health_System::TakeHealth(float DamageTaken, const AActor* Damaged_By)
{
	// Ignore invalid damage and prevent further damage once the actor is dead.
	if (DamageTaken <= 0.0f || IsDead())
	{
		return;
	}

	// Subtract damage and ensure health cannot fall below zero.
	CurrentHealth = FMath::Max(0.0f, CurrentHealth - DamageTaken);

	// Check whether the damage caused the actor to die.
	if (IsDead())
	{
		// Broadcast the death event with the actor responsible.
		OnDeath.Broadcast(Damaged_By);
		const FString DamagerName = IsValid(Damaged_By) ? Damaged_By->GetName() : TEXT("Unknown");
		PrintDebugMessage(FString::Printf(TEXT("Killed by: %s"), *DamagerName));
		return;
	}

	// Broadcast damage details while the actor is still alive.
	OnDamaged.Broadcast(DamageTaken, Damaged_By);
	PrintDebugMessage(FString::Printf(TEXT("Health Taken: %s"), *FString::SanitizeFloat(DamageTaken)));
	const FString DamagerName = IsValid(Damaged_By) ? Damaged_By->GetName() : TEXT("Unknown");
	PrintDebugMessage(FString::Printf(TEXT("Damaged By: %s"), *DamagerName));
	PrintDebugMessage(TEXT("Current Health: ") + FString::SanitizeFloat(CurrentHealth));
}

bool UAC_Health_System::IsDead() const
{
	// Return whether current health is zero or below.
	return CurrentHealth <= 0.0f;
}

void UAC_Health_System::AddHealth(float HealthToAdd)
{
	// Ignore invalid healing and do not heal an actor that is already dead.
	if (HealthToAdd <= 0.0f || IsDead())
	{
		return;
	}

	// Store the previous value so the event reports the actual health restored.
	const float PreviousHealth = CurrentHealth;

	// Add health without exceeding the configured maximum.
	CurrentHealth = FMath::Min(MaxHealth, CurrentHealth + HealthToAdd);
	const float ActualHealthAdded = CurrentHealth - PreviousHealth;

	// Broadcast only when health has actually increased.
	if (ActualHealthAdded > 0.0f)
	{
		OnHealed.Broadcast(ActualHealthAdded, CurrentHealth);
		PrintDebugMessage(FString::Printf(TEXT("Health Added: %s"), *FString::SanitizeFloat(ActualHealthAdded)));
		PrintDebugMessage(FString::Printf(TEXT("Current Health: %s"), *FString::SanitizeFloat(CurrentHealth)));
	}
}

void UAC_Health_System::ResetHealth()
{
	// Restore health to the configured maximum.
	CurrentHealth = FMath::Max(0.0f, MaxHealth);
	PrintDebugMessage(FString::Printf(TEXT("Health reset to: %s"), *FString::SanitizeFloat(CurrentHealth)));
}

void UAC_Health_System::PrintDebugMessage(const FString& Message) const
{
	// Only display debug messages when enabled.
	if (GEngine && Enable_Debug_Messages)
	{
		GEngine->AddOnScreenDebugMessage(-1, Message_Duration, Debug_Color, Message);
	}
}

// Called when the game starts
void UAC_Health_System::BeginPlay()
{
	Super::BeginPlay();

	// Initialise current health from the configured maximum.
	CurrentHealth = FMath::Max(0.0f, MaxHealth);
}
