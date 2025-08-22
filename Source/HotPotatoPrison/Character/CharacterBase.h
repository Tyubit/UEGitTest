// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AbilitySystemInterface.h"
#include "HotPotatoPrison/Data/AbilitySystemComponentData.h"
#include "CharacterBase.generated.h"

class UGameplayEffect;
class UAttributeSetBase;
class UGameplayAbility;
class UAsc;

UCLASS(Abstract, NotBlueprintable)
class HOTPOTATOPRISON_API ACharacterBase : public ACharacter, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	ACharacterBase(const FObjectInitializer& ObjectInitializer);

	// Implement the IAbilitySystemInterface. (This is used to find the Ability System Component.)
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

	UFUNCTION(BlueprintPure, Category = "Ability System")
	UAsc* GetCustomAbilitySystemComponent() const;
	
	void InitializeAbilitySystem();

	// This event is fired after Ability System Component initialization is finished.
	UFUNCTION(BlueprintNativeEvent)
	void PostInitializeAbilitySystem();
	
	UFUNCTION(BlueprintPure)
	const FAbilitySystemInitializationData& GetAbilitySystemInitializationData() const
	{
		return AbilitySystemInitializationData;
	}
	
protected:
	// Data used to initialize the Ability System Component. (Can be found in "AbilitySystemData.h")
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "GAS", Meta = (ShowOnlyInnerProperties))
	FAbilitySystemInitializationData AbilitySystemInitializationData;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UAsc> AbilitySystemComponent;

	virtual void PossessedBy(AController* NewController) override;
	virtual void OnRep_Controller() override;
};