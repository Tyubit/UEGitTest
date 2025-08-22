// Fill out your copyright notice in the Description page of Project Settings.


#include "HPPPlayerState.h"

#include "AbilitySystemBlueprintLibrary.h"

// Initialize static counter
int32 AHPPPlayerState::PlayerCounter = 0;

AHPPPlayerState::AHPPPlayerState()
{
	bReplicates = true;
}

UAbilitySystemComponent* AHPPPlayerState::GetAbilitySystemComponent() const
{
	return UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetPawn());
}

void AHPPPlayerState::BeginPlay()
{
	Super::BeginPlay();
    
	// Set the player name when the PlayerState begins play
	SetPlayerName();
}

void AHPPPlayerState::SetPlayerName()
{
	// Increment counter and set name
	PlayerCounter++;
	FString NewPlayerName = FString::Printf(TEXT("Player %d"), PlayerCounter);
	Super::SetPlayerName(NewPlayerName);
}