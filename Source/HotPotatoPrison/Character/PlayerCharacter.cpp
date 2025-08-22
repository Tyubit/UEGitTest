// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerCharacter.h"

#include "HPPPlayerState.h"
#include "HotPotatoPrison/AbilitySystem/Asc.h"


// Called when the game starts or when spawned
void APlayerCharacter::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void APlayerCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

// Called to bind functionality to input
void APlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}

void APlayerCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	InitializeAbilitySystem();
}

// void APlayerCharacter::OnRep_PlayerState()
// {
// 	Super::OnRep_PlayerState();
// 	
// 	AHPPPlayerState* HPPPlayerState = GetPlayerState<AHPPPlayerState>();
// 	if (HPPPlayerState && AbilitySystemComponent)
// 	{
// 		AbilitySystemComponent -> InitializeAbilitySystemData(AbilitySystemInitializationData,HPPPlayerState,this);
// 	}
// }