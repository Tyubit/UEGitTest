// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemInterface.h"
#include "GameFramework/PlayerState.h"
#include "HPPPlayerState.generated.h"

class UAsc;
class UAttributeSetBase;

UCLASS()
class HOTPOTATOPRISON_API AHPPPlayerState : public APlayerState, public IAbilitySystemInterface
{
	GENERATED_BODY()
public:
	AHPPPlayerState();
	// Implement the IAbilitySystemInterface. (This is used to find the Ability System Component.)
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	virtual void BeginPlay() override;

protected:
	// Static counter to track player numbers
	static int32 PlayerCounter;
	
	// Function to generate player name
	void SetPlayerName();
    
	// Function to get next available player number
	int32 GetNextAvailablePlayerNumber();
};
