// Copyright ADI Studios 2027 All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "AC_Health_System.generated.h"

// Delegates used to notify Blueprint listeners about health changes.
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnDamaged, float, Damage_Taken, const AActor*, Damaged_By);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnDeath, const AActor*, Killed_By);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnHealed, float, Healed_Amount, float, New_Current_Health);

UCLASS(ClassGroup=(Components), meta=(BlueprintSpawnableComponent))
class COMPONENTS_LIBRARY_API UAC_Health_System : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties.
	UAC_Health_System();

	// Health variables
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category="Health")
	float MaxHealth = 100.0f;

	// Debug settings
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category="Health|Debug")
	bool Enable_Debug_Messages = false;

	// Dispatchers
	UPROPERTY(BlueprintAssignable, Category="Health|Events")
	FOnDamaged OnDamaged;

	UPROPERTY(BlueprintAssignable, Category="Health|Events")
	FOnDeath OnDeath;

	UPROPERTY(BlueprintAssignable, Category="Health|Events")
	FOnHealed OnHealed;

	// Functions
	UFUNCTION(BlueprintCallable, Category="Health|Functions")
	void TakeHealth(float DamageTaken, const AActor* Damaged_By);

	UFUNCTION(BlueprintCallable, BlueprintPure, Category="Health|Functions")
	bool IsDead() const;

	UFUNCTION(BlueprintCallable, Category="Health|Functions")
	void AddHealth(float HealthToAdd);

	UFUNCTION(BlueprintCallable, Category="Health|Functions")
	void ResetHealth();

	void PrintDebugMessage(const FString& Message) const;

	// Debug display settings
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category="Health|Debug")
	FColor Debug_Color = FColor::Green;

	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category="Health|Debug")
	float Message_Duration = 5.0f;

protected:
	// Called when the game starts.
	virtual void BeginPlay() override;

	// Stores the runtime health value.
	float CurrentHealth = MaxHealth;
};
