// Fill out your copyright notice in the Description page of Project Settings.


#include "CharacterBase.h"

#include "HPPPlayerState.h"
#include "HotPotatoPrison/AbilitySystem/Asc.h"


// Sets default values
ACharacterBase::ACharacterBase(const FObjectInitializer& ObjectInitializer)
: Super(ObjectInitializer)
{
	// If the NetUpdateFrequency is too low, there will be a delay on Ability activation / Effect application on the client.
	NetUpdateFrequency = 100.f;

	AbilitySystemComponent = CreateDefaultSubobject<UAsc>(TEXT("AbilitySystemComponent"));
	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);
}

UAbilitySystemComponent* ACharacterBase::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent.Get();
}

UAsc* ACharacterBase::GetCustomAbilitySystemComponent() const
{
	return AbilitySystemComponent.Get();
}

void ACharacterBase::InitializeAbilitySystem()
{
	UE_LOG(LogTemp, Error, TEXT("UAsc::InitializeAbilitySystemData: 'AbilitySystemComponent'"));
	if (!IsValid(AbilitySystemComponent))
	{
		return;
	}
	if (!AbilitySystemComponent)
	{
		// Shouldn't happen, but if it is, return an error.
		return;
	}

	// Call the function on "Custom Ability System Component" to set up references and Init data. (Client)
	AbilitySystemComponent->InitializeAbilitySystemData(AbilitySystemInitializationData, GetPlayerState(), this);
	
}

void ACharacterBase::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	InitializeAbilitySystem();
}

void ACharacterBase::OnRep_Controller()
{
	Super::OnRep_Controller();
	InitializeAbilitySystem();
}

void ACharacterBase::PostInitializeAbilitySystem_Implementation()
{
	if (!AbilitySystemComponent)
	{
		return;
	}
}
