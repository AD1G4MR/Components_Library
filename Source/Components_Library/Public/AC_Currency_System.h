// Copyright ADI Studios 2027 All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "AC_Currency_System.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnCurrencyAdded, float, Currency_Added, float, New_Currency);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnCurrencyTaken, float, Currency_Taken, float, New_Currency);

UCLASS(ClassGroup=(Components), meta=(BlueprintSpawnableComponent))
class COMPONENTS_LIBRARY_API UAC_Currency_System : public UActorComponent
{
	GENERATED_BODY()

public:
	UAC_Currency_System();

	UPROPERTY(BlueprintAssignable, Category="Currency|Events")
	FOnCurrencyAdded OnCurrencyAdded;

	UPROPERTY(BlueprintAssignable, Category="Currency|Events")
	FOnCurrencyTaken OnCurrencyTaken;

	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category="Currency|Debug")
	bool Enable_Debug_Messages = false;

	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category="Currency|Debug")
	FColor Debug_Color = FColor::Green;

	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category="Currency|Debug")
	float Message_Duration = 5.0f;

	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category="Currency")
	float Starting_Currency = 0.0f;

	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category="Currency")
	FString Currency_Symbol = TEXT("£");

	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category="Currency")
	bool Enable_Currency_Cap = false;

	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category="Currency|Cap Settings", meta=(EditCondition="Enable_Currency_Cap", ClampMin="0.0"))
	float Max_Currency = 100.0f;

	UFUNCTION(BlueprintCallable, Category="Currency")
	bool CheckCanTakeCurrency(float Amount_to_take) const;

	UFUNCTION(BlueprintCallable, Category="Currency")
	void AddCurrency(float Amount_to_add);

	UFUNCTION(BlueprintCallable, Category="Currency")
	void TakeCurrency(float Amount_to_take, bool& CanTakeCurrency);

	UFUNCTION(BlueprintCallable, BlueprintPure, Category="Currency")
	float GetCurrentCurrency() const;

	void PrintDebugMessage(const FString& Message) const;

protected:
	virtual void BeginPlay() override;
	float CurrentCurrency = 0.0f;
};
