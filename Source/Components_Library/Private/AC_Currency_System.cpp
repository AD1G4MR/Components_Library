// Copyright ADI Studios 2027 All Rights Reserved.

#include "AC_Currency_System.h"
#include "Engine/Engine.h"

// Sets default values for this component's properties
UAC_Currency_System::UAC_Currency_System()
{
	// This component does not need to tick every frame.
	PrimaryComponentTick.bCanEverTick = false;
}

// Checks whether the current balance can cover the requested amount.
bool UAC_Currency_System::CheckCanTakeCurrency(float Amount_to_take) const
{
	return Amount_to_take >= 0.0f && CurrentCurrency >= Amount_to_take;
}

void UAC_Currency_System::AddCurrency(float Amount_to_add)
{
	// Reject invalid amounts so the balance cannot be reduced by an add operation.
	if (Amount_to_add <= 0.0f)
	{
		return;
	}

	// Store the previous balance so the event reports the actual amount added.
	const float PreviousCurrency = CurrentCurrency;
	CurrentCurrency += Amount_to_add;

	// Apply the optional currency cap.
	if (Enable_Currency_Cap)
	{
		CurrentCurrency = FMath::Min(CurrentCurrency, FMath::Max(0.0f, Max_Currency));
	}

	// Broadcast only when the balance has actually increased.
	const float ActualCurrencyAdded = CurrentCurrency - PreviousCurrency;
	if (ActualCurrencyAdded > 0.0f)
	{
		OnCurrencyAdded.Broadcast(ActualCurrencyAdded, CurrentCurrency);
		PrintDebugMessage(FString::Printf(TEXT("Currency added: %s"), *FString::SanitizeFloat(ActualCurrencyAdded)));
	}
	else if (Enable_Currency_Cap)
	{
		PrintDebugMessage(TEXT("Currency cap reached; no currency added."));
	}

	PrintDebugMessage(FString::Printf(TEXT("Currency: %s"), *FString::SanitizeFloat(CurrentCurrency)));
}

void UAC_Currency_System::TakeCurrency(float Amount_to_take, bool& CanTakeCurrency)
{
	// Check affordability and reject zero or negative transaction amounts.
	CanTakeCurrency = CheckCanTakeCurrency(Amount_to_take) && Amount_to_take > 0.0f;

	if (CanTakeCurrency)
	{
		// Take the requested amount from the current balance.
		CurrentCurrency -= Amount_to_take;

		// Broadcast the successful transaction.
		OnCurrencyTaken.Broadcast(Amount_to_take, CurrentCurrency);
		PrintDebugMessage(FString::Printf(TEXT("Currency taken: %s"), *FString::SanitizeFloat(Amount_to_take)));
	}
	else
	{
		// Leave the balance unchanged when the transaction cannot be completed.
		PrintDebugMessage(TEXT("Currency transaction rejected: insufficient balance or invalid amount."));
	}

	PrintDebugMessage(FString::Printf(TEXT("Currency: %s"), *FString::SanitizeFloat(CurrentCurrency)));
}

float UAC_Currency_System::GetCurrentCurrency() const
{
	// Return the current currency balance.
	return CurrentCurrency;
}

void UAC_Currency_System::PrintDebugMessage(const FString& Message) const
{
	// Only display debug messages when enabled.
	if (GEngine && Enable_Debug_Messages)
	{
		GEngine->AddOnScreenDebugMessage(-1, Message_Duration, Debug_Color, Message);
	}
}

// Called when the game starts
void UAC_Currency_System::BeginPlay()
{
	Super::BeginPlay();

	// Initialise the starting balance and apply the optional cap.
	CurrentCurrency = FMath::Max(0.0f, Starting_Currency);
	if (Enable_Currency_Cap)
	{
		CurrentCurrency = FMath::Min(CurrentCurrency, FMath::Max(0.0f, Max_Currency));
	}
}
