// Copyright ADI Studios, all rights reserved


#include "AC_Currency_System.h"
#include "Engine/Engine.h"


// Sets default values for this component's properties
UAC_Currency_System::UAC_Currency_System()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;

	// ...
}


bool UAC_Currency_System::CheckCanTakeCurrency(float const Amount_to_take) const
{
	// check if can take currency off
	if (CurrentCurrency - Amount_to_take < 0.0f)
	{
		// cannot take currency
		return false;
		
	}
	
	return true;
}

void UAC_Currency_System::AddCurrency(float const Amount_to_add)
{
	
	// Add currency
	CurrentCurrency += Amount_to_add;
	
	// debug message
	PrintDebugMessage(
		FString::Printf(TEXT("Added amount: %f"), Amount_to_add)
		
		);
	
	// check if cap is enabled
	if (Enable_Currency_Cap)
	{
		// check if currency is greater than cap
		if (CurrentCurrency >= Max_Currency)
		{
			
			// set current currency as max
			CurrentCurrency = Max_Currency;
			
			// debug
			PrintDebugMessage(
		FString::Printf(TEXT("CURRENCY CAP REACHED"))
		
	);
			
		}
		
	}
	
	// broadcast dispatch
	OnCurrencyAdded.Broadcast(Amount_to_add, CurrentCurrency);
	
	PrintDebugMessage(
		FString::Printf(TEXT("Currency: %f"), CurrentCurrency)
		
		);
	
}

void UAC_Currency_System::TakeCurrency(float const Amount_to_take, bool& CanTakeCurrency)
{
	// check if can take currency
	if (CheckCanTakeCurrency(Amount_to_take))
	{
		// Take amount from current currency
		CurrentCurrency = CurrentCurrency - Amount_to_take;
		
		PrintDebugMessage(
        		FString::Printf(TEXT("Added Taken: %f"), Amount_to_take)
        		
        	);
		
		// set return value as true
		CanTakeCurrency = true;
	}
	else
	{
		// Set return value as false
		CanTakeCurrency = false;
		
		// debug message
		PrintDebugMessage(
		FString::Printf(TEXT("CANNOT TAKE CURRENCY AMOUNT"))
		
		);
		
	}
	// Broadcast dispatch
	OnCurrencyTaken.Broadcast(Amount_to_take, CurrentCurrency);
	
	// DEBUG
	PrintDebugMessage(
		FString::Printf(TEXT("Currency: %f"), CurrentCurrency)
		
	);
	
}

float UAC_Currency_System::GetCurrentCurrency() const
{
	
	// return current currency
	return CurrentCurrency;
	
}

void UAC_Currency_System::PrintDebugMessage(const FString& Message) const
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
void UAC_Currency_System::BeginPlay()
{
	Super::BeginPlay();

	CurrentCurrency = Starting_Currency;
	
}


// Called every frame
void UAC_Currency_System::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

