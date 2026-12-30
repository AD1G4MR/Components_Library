// Copyright ADI Studios, all rights reserved

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "AC_Currency_System.generated.h"

// delegates

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(
		FOnCurrencyAdded,
		float, Currency_Added,
		float, New_Currency

);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(
		FOnCurrencyTaken,
		float, Currency_Taken,
		float, New_Currency

);

UCLASS(ClassGroup=(Components), meta=(BlueprintSpawnableComponent))
class COMPONENTS_LIBRARY_API UAC_Currency_System : public UActorComponent
{
	GENERATED_BODY()

public:
	
	// Sets default values for this component's properties
	UAC_Currency_System();
	
	// dispatchers
	
	UPROPERTY(BlueprintAssignable, Category = "Currency|Events")
	FOnCurrencyAdded OnCurrencyAdded;
	
	UPROPERTY(BlueprintAssignable, Category = "Currency|Events")
	FOnCurrencyTaken OnCurrencyTaken;
	
	// variables
	
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Debug")
	bool Enable_Debug_Messages = false;
	
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Debug|Values")
	FColor Debug_Color = FColor::Green;
	
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Debug|Values")
	float Message_Duration = 5.0f;
	
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Currency")
	float Starting_Currency = 0.0f;
	
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Currency")
	FString Currency_Symbol = FString("£");
	
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Currency")
	bool Enable_Currency_Cap = false;
	
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Currency|Cap Settings")
	float Max_Currency = 100.0f;
	
	// Functions
	
	UFUNCTION(BlueprintCallable, Category = "Currency")
	bool CheckCanTakeCurrency(float const Amount_to_take) const;
	
	UFUNCTION(BlueprintCallable, Category = "Currency")
	void AddCurrency(float const Amount_to_add);
	
	UFUNCTION(BlueprintCallable, Category = "Currency")
	void TakeCurrency(float const Amount_to_take, bool& CanTakeCurrency);
	
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Currency")
	float GetCurrentCurrency() const;
	
	void PrintDebugMessage(
		const FString& Message
	) const;

protected:
	
	// Called when the game starts
	virtual void BeginPlay() override;
	
	// variables
	
	float CurrentCurrency = 0.0f;

public:
	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	
};
