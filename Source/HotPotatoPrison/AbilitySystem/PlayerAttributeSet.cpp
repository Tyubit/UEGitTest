#include "PlayerAttributeSet.h"

#include "GameplayEffectExtension.h"
#include "Net/UnrealNetwork.h"

UPlayerAttributeSet::UPlayerAttributeSet()
{
}

void UPlayerAttributeSet::PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data)
{
	Super::PostGameplayEffectExecute(Data);

	CheckMaxReachedForAttribute(GetMaxStamina(),FGameplayTag::RequestGameplayTag(FName("Max.FullStamina")),GetCurrentStamina());
}

void UPlayerAttributeSet::ClampAttributes(const FGameplayAttribute& Attribute, float& NewValue) const
{
	Super::ClampAttributes(Attribute, NewValue);

	if(Attribute == GetCurrentStaminaAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.0f, GetMaxStamina());
		return;
	}

	if (Attribute == GetStaminaRegenRateAttribute())
	{
		NewValue = FMath::Max(0.f,NewValue);
		return;
	}
}

void UPlayerAttributeSet::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	FDoRepLifetimeParams Params{};
	Params.bIsPushBased = true;

	//Replicate by rep rules
	Params.Condition = COND_None;
	DOREPLIFETIME_WITH_PARAMS_FAST(UPlayerAttributeSet, CurrentStamina, Params);
	DOREPLIFETIME_WITH_PARAMS_FAST(UPlayerAttributeSet,MaxStamina, Params);
	DOREPLIFETIME_WITH_PARAMS_FAST(UPlayerAttributeSet,WalkSpeed, Params);
	DOREPLIFETIME_WITH_PARAMS_FAST(UPlayerAttributeSet,RunSpeed, Params);
	
	Params.Condition = COND_OwnerOnly;
	DOREPLIFETIME_WITH_PARAMS_FAST(UPlayerAttributeSet,StaminaRegenRate, Params);
	DOREPLIFETIME_WITH_PARAMS_FAST(UPlayerAttributeSet,InteractionDistance, Params);
}

void UPlayerAttributeSet::OnRep_CurrentStamina(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UPlayerAttributeSet, CurrentStamina, OldValue);
}

void UPlayerAttributeSet::OnRep_MaxStamina(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UPlayerAttributeSet, MaxStamina, OldValue);
}

void UPlayerAttributeSet::OnRep_StaminaRegenRate(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UPlayerAttributeSet, StaminaRegenRate, OldValue);
}

void UPlayerAttributeSet::OnRep_WalkSpeed(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UPlayerAttributeSet, WalkSpeed, OldValue);
}

void UPlayerAttributeSet::OnRep_RunSpeed(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UPlayerAttributeSet, RunSpeed, OldValue);
}

void UPlayerAttributeSet::OnRep_InteractionDistance(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UPlayerAttributeSet, InteractionDistance, OldValue);
}