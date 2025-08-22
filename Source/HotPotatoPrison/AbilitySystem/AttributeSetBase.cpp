// Fill out your copyright notice in the Description page of Project Settings.


#include "AttributeSetBase.h"

#include "AbilitySystemComponent.h"

/**
 * Checks and gives tag if a Attribute is at Max value
 */
void UAttributeSetBase::CheckMaxReachedForAttribute(const FGameplayAttributeData& MaxAttribute,
                                                    const FGameplayTag& MaxTag, const float& NewValue) const
{
	UAbilitySystemComponent* const Asc = GetOwningAbilitySystemComponent();
	if (!Asc) return;
	const float Max= MaxAttribute.GetCurrentValue();
	const bool bHasTag = Asc ->HasMatchingGameplayTag(MaxTag);

	int32 Count = -1;
	if (NewValue < Max && bHasTag)
	{
		Count = 0;
	} else if (NewValue >= Max && !bHasTag)
	{
		Count = 1;
	}

	if (Count >= 0)
	{
		Asc->SetLooseGameplayTagCount(MaxTag, Count);
		Asc->SetReplicatedLooseGameplayTagCount(MaxTag, Count);
	}
}

/**
 * Checks and gives tag if a Attribute is at 0 or below value
 */
// void UAttributeSetBase::CheckStatusTagForAttribute(const FGameplayTag& StatusTag, const float& NewValue, const float& OldValue) const
// {
// 	UAbilitySystemComponent* const Asc = GetOwningAbilitySystemComponent();
// 	if (!Asc) return;
//
// 	int32 Count = -1;
// 		
// 	if (NewValue <= 0.f && OldValue > 0.f)
// 	{
// 		Count = 0;
// 	}
// 	else if (NewValue > 0.f && OldValue <= 0.f)
// 	{
// 		Count = 1;
// 	}
// 	
// 	if (Count >= 0)
// 	{
// 		Asc->SetLooseGameplayTagCount(StatusTag, Count);
// 		Asc->SetReplicatedLooseGameplayTagCount(StatusTag, Count);
// 	}
// }

void UAttributeSetBase::PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue)
{
	Super::PreAttributeChange(Attribute, NewValue);
	ClampAttributes(Attribute, NewValue);
}

void UAttributeSetBase::PreAttributeBaseChange(const FGameplayAttribute& Attribute, float& NewValue) const
{
	Super::PreAttributeBaseChange(Attribute, NewValue);
	ClampAttributes(Attribute, NewValue);
}

void UAttributeSetBase::PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data)
{
	Super::PostGameplayEffectExecute(Data);
}
