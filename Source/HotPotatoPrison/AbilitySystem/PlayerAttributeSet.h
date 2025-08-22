// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "HotPotatoPrison/AbilitySystem//AttributeSetBase.h"
#include "PlayerAttributeSet.generated.h"


UCLASS()
class HOTPOTATOPRISON_API UPlayerAttributeSet : public UAttributeSetBase
{
	GENERATED_BODY()
	
public:
	UPlayerAttributeSet();
	// Attribute Set Overrides.
	virtual void PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data) override;
	virtual void ClampAttributes(const FGameplayAttribute& Attribute, float& NewValue) const override;

	//Set Attributes to replicate.
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UPROPERTY(BlueprintReadOnly, Category = "Attributes", ReplicatedUsing = OnRep_CurrentStamina)
	FGameplayAttributeData CurrentStamina;
	ATTRIBUTE_ACCESSORS(UPlayerAttributeSet, CurrentStamina)
	
	UPROPERTY(BlueprintReadOnly, Category = "Attributes", ReplicatedUsing = OnRep_MaxStamina)
	FGameplayAttributeData MaxStamina;
	ATTRIBUTE_ACCESSORS(UPlayerAttributeSet, MaxStamina)

	UPROPERTY(BlueprintReadOnly, Category = "Attributes", ReplicatedUsing = OnRep_StaminaRegenRate)
	FGameplayAttributeData StaminaRegenRate;
	ATTRIBUTE_ACCESSORS(UPlayerAttributeSet, StaminaRegenRate)

	UPROPERTY(BlueprintReadOnly, Category = "Attributes", ReplicatedUsing = "OnRep_InteractionDistance")
	FGameplayAttributeData InteractionDistance;
	ATTRIBUTE_ACCESSORS(UPlayerAttributeSet, InteractionDistance)

	UPROPERTY(BlueprintReadOnly, Category = "Attributes", ReplicatedUsing = "OnRep_WalkSpeed")
	FGameplayAttributeData WalkSpeed;
	ATTRIBUTE_ACCESSORS(UPlayerAttributeSet, WalkSpeed)

	UPROPERTY(BlueprintReadOnly, Category = "Attributes", ReplicatedUsing = "OnRep_RunSpeed")
	FGameplayAttributeData RunSpeed;
	ATTRIBUTE_ACCESSORS(UPlayerAttributeSet, RunSpeed)
	
protected:
	UFUNCTION()
	virtual void OnRep_CurrentStamina(const FGameplayAttributeData& OldValue);
	UFUNCTION()
	virtual void OnRep_MaxStamina(const FGameplayAttributeData& OldValue);
	UFUNCTION()
	virtual void OnRep_StaminaRegenRate(const FGameplayAttributeData& OldValue);
	UFUNCTION()
	virtual void OnRep_WalkSpeed(const FGameplayAttributeData& OldValue);
	UFUNCTION()
	virtual void OnRep_RunSpeed(const FGameplayAttributeData& OldValue);
	UFUNCTION()
	virtual void OnRep_InteractionDistance(const FGameplayAttributeData& OldValue);
};
