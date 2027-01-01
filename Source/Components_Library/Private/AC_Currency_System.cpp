// Copyright ADI Studios 2027 All Rights Reserved.

#include "AC_Currency_System.h"
#include "Engine/Engine.h"

UAC_Currency_System::UAC_Currency_System()
{
	PrimaryComponentTick.bCanEverTick = false;
}

bool UAC_Currency_System::CheckCanTakeCurrency(float Amount_to_take) const
{
	return Amount_to_take >= 0.0f && CurrentCurrency >= Amount_to_take;
}

void UAC_Currency_System::AddCurrency(float Amount_to_add)
{
	if (Amount_to_add <= 0.0f)
	{
		return;
	}

	const float PreviousCurrency = CurrentCurrency;
	CurrentCurrency += Amount_to_add;

	if (Enable_Currency_Cap)
	{
		CurrentCurrency = FMath::Min(CurrentCurrency, FMath::Max(0.0f, Max_Currency));
	}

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
	CanTakeCurrency = CheckCanTakeCurrency(Amount_to_take) && Amount_to_take > 0.0f;

	if (CanTakeCurrency)
	{
		CurrentCurrency -= Amount_to_take;
		OnCurrencyTaken.Broadcast(Amount_to_take, CurrentCurrency);
		PrintDebugMessage(FString::Printf(TEXT("Currency taken: %s"), *FString::SanitizeFloat(Amount_to_take)));
	}
	else
	{
		PrintDebugMessage(TEXT("Currency transaction rejected: insufficient balance or invalid amount."));
	}

	PrintDebugMessage(FString::Printf(TEXT("Currency: %s"), *FString::SanitizeFloat(CurrentCurrency)));
}

float UAC_Currency_System::GetCurrentCurrency() const
{
	return CurrentCurrency;
}

void UAC_Currency_System::PrintDebugMessage(const FString& Message) const
{
	if (GEngine && Enable_Debug_Messages)
	{
		GEngine->AddOnScreenDebugMessage(-1, Message_Duration, Debug_Color, Message);
	}
}

void UAC_Currency_System::BeginPlay()
{
	Super::BeginPlay();
	CurrentCurrency = FMath::Max(0.0f, Starting_Currency);
	if (Enable_Currency_Cap)
	{
		CurrentCurrency = FMath::Min(CurrentCurrency, FMath::Max(0.0f, Max_Currency));
	}
}
