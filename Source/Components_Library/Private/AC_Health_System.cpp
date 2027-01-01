// Copyright ADI Studios 2027 All Rights Reserved.

#include "AC_Health_System.h"
#include "Engine/Engine.h"
#include "GameFramework/Actor.h"

UAC_Health_System::UAC_Health_System()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UAC_Health_System::TakeHealth(float DamageTaken, const AActor* Damaged_By)
{
	if (DamageTaken <= 0.0f || IsDead())
	{
		return;
	}

	CurrentHealth = FMath::Max(0.0f, CurrentHealth - DamageTaken);

	if (IsDead())
	{
		OnDeath.Broadcast(Damaged_By);
		const FString DamagerName = IsValid(Damaged_By) ? Damaged_By->GetName() : TEXT("Unknown");
		PrintDebugMessage(FString::Printf(TEXT("Killed by: %s"), *DamagerName));
		return;
	}

	OnDamaged.Broadcast(DamageTaken, Damaged_By);
	PrintDebugMessage(FString::Printf(TEXT("Health Taken: %s"), *FString::SanitizeFloat(DamageTaken)));
	const FString DamagerName = IsValid(Damaged_By) ? Damaged_By->GetName() : TEXT("Unknown");
	PrintDebugMessage(FString::Printf(TEXT("Damaged By: %s"), *DamagerName));
	PrintDebugMessage(TEXT("Current Health: ") + FString::SanitizeFloat(CurrentHealth));
}

bool UAC_Health_System::IsDead() const
{
	return CurrentHealth <= 0.0f;
}

void UAC_Health_System::AddHealth(float HealthToAdd)
{
	if (HealthToAdd <= 0.0f || IsDead())
	{
		return;
	}

	const float PreviousHealth = CurrentHealth;
	CurrentHealth = FMath::Min(MaxHealth, CurrentHealth + HealthToAdd);
	const float ActualHealthAdded = CurrentHealth - PreviousHealth;

	if (ActualHealthAdded > 0.0f)
	{
		OnHealed.Broadcast(ActualHealthAdded, CurrentHealth);
		PrintDebugMessage(FString::Printf(TEXT("Health Added: %s"), *FString::SanitizeFloat(ActualHealthAdded)));
		PrintDebugMessage(FString::Printf(TEXT("Current Health: %s"), *FString::SanitizeFloat(CurrentHealth)));
	}
}

void UAC_Health_System::ResetHealth()
{
	CurrentHealth = FMath::Max(0.0f, MaxHealth);
	PrintDebugMessage(FString::Printf(TEXT("Health reset to: %s"), *FString::SanitizeFloat(CurrentHealth)));
}

void UAC_Health_System::PrintDebugMessage(const FString& Message) const
{
	if (GEngine && Enable_Debug_Messages)
	{
		GEngine->AddOnScreenDebugMessage(-1, Message_Duration, Debug_Color, Message);
	}
}

void UAC_Health_System::BeginPlay()
{
	Super::BeginPlay();
	CurrentHealth = FMath::Max(0.0f, MaxHealth);
}
