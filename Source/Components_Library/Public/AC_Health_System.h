// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "AC_Health_System.generated.h"

// Delegates

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(
	FOnDamaged,
	const float, Damage_Taken,
	const AActor*, Damaged_By
);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(
	FOnDeath,
	const AActor*, Killed_By
	
);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(
	FOnHealed,
	const float, Healed_Amount,
	const float, New_Current_Health

);

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class COMPONENTS_LIBRARY_API UAC_Health_System : public UActorComponent
{
	GENERATED_BODY()

public:
	
	// Sets default values for this component's properties
	UAC_Health_System();
	
	// Variables
	
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Health")
	float MaxHealth = 100.0f;
	
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Health|Debug")
	bool Enable_Debug_Messages = false;
	
	//Dispatchers
	
	UPROPERTY(BlueprintAssignable, Category = "Health|Events")
	FOnDamaged OnDamaged;

	UPROPERTY(BlueprintAssignable, Category = "Health|Events")
	FOnDeath OnDeath;
	
	UPROPERTY(BlueprintAssignable, Category = "Health|Events")
	FOnHealed OnHealed;
	
	//Functions
	
	UFUNCTION(BlueprintCallable, Category = "Health|Functions")
	void TakeHealth(float const DamageTaken, const AActor* Damaged_By);
	
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Health|Functions")
	bool IsDead() const;
	
	UFUNCTION(BlueprintCallable, Category = "Health|Functions")
	void AddHealth(float const HealthToAdd);
	
	UFUNCTION(BlueprintCallable, Category = "Health|Functions")
	void ResetHealth();

	void PrintDebugMessage(
		const FString& Message
	) const;
	
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Health|Debug")
	FColor Debug_Color = FColor::Green;
	
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Health|Debug")
	float Message_Duration = 5.0f;

protected:
	
	// Called when the game starts
	virtual void BeginPlay() override;
	
	float CurrentHealth = MaxHealth;

public:
	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
};
