// Fill out your copyright notice in the Description page of Project Settings.


#include "Asc.h"
#include "HotPotatoPrison/Character/CharacterBase.h"
#include "HotPotatoPrison/FuncLibrary/GameplayAbilitySystemFuncLibrary.h"

// #include "HotPotatoPrison/AbilitySystem/AttributeSets/LevelAttributeSet.h"
// #include "HotPotatoPrison/AbilitySystem/Data/NativeGameplayTags.h"
// #include "HotPotatoPrison/AbilitySystem/FunctionLibrary/CustomAbilitySystemBlueprintLibrary.h"
// #include "HotPotatoPrison/Characters/CharacterBase.h"


UAsc::UAsc()
{
	// Sets the Ability System Component to use "Mixed" replication mode. This will replicate minimal Gameplay Effects to Simulated Proxies and full info to everyone else.
	ReplicationMode = EGameplayEffectReplicationMode::Mixed;

	// Explicitly set the Ability System Component to replicate.
	SetIsReplicatedByDefault(true);
}

void UAsc::InitAbilityActorInfo(AActor* InOwnerActor, AActor* InAvatarActor)
{
	Super::InitAbilityActorInfo(InOwnerActor, InAvatarActor);
}

void UAsc::OnGameplayEffectAddedCallback(UAbilitySystemComponent* const ASC, const FGameplayEffectSpec& Spec, FActiveGameplayEffectHandle Handle)
{
	// Getting the Effect information, if they exist (which should work) and broadast them as "Added"
	if (const FActiveGameplayEffect* ActiveEffect = GetActiveGameplayEffect(Handle))
	{
		OnCustomGameplayEffectEventDelegate.Broadcast(ECustomEffectEventType::Added, *ActiveEffect);
	}
}

void UAsc::OnGameplayEffectRemovedCallback(const FActiveGameplayEffect& ActiveGameplayEffect)
{
	// Broadcast the removal of this effect with the CustomEffectEventType::Removed.
	OnCustomGameplayEffectEventDelegate.Broadcast(ECustomEffectEventType::Removed, ActiveGameplayEffect);
}

const UAttributeSet* UAsc::GetOrCreateAttributeSet(const TSubclassOf<UAttributeSet>& InAttributeSet)
{
	return GetOrCreateAttributeSubobject(InAttributeSet);
}

ACharacterBase* UAsc::GetCharacterBaseAvatar() const
{
	return Cast<ACharacterBase>(GetAvatarActor_Direct());
}

FActiveGameplayEffectHandle UAsc::SetActiveGameplayEffectInhibit(FActiveGameplayEffectHandle&& ActiveGEHandle, bool bInhibit, bool bInvokeGameplayCueEvents)
{
	FActiveGameplayEffectHandle NewHandle = Super::SetActiveGameplayEffectInhibit(MoveTemp(ActiveGEHandle), bInhibit, bInvokeGameplayCueEvents);

	// Handle cases where new gameplay effect is added but disabled right away. We still want to notify the UI or any listener.
	if (NewHandle.IsValid() && bInhibit)
	{
		FActiveGameplayEffect* const ActiveGE = ActiveGameplayEffects.GetActiveGameplayEffect(ActiveGEHandle);
		if (!ActiveGE)
		{
			return NewHandle;
		}
		OnGameplayEffectAddedCallback(this, ActiveGE->Spec, NewHandle);
	}

	
	return NewHandle;
}

float UAsc::GetFilteredAttribute(const FGameplayAttribute Attribute, const FGameplayTagRequirements SourceTags, const FGameplayTagContainer TargetTags)
{
	return GetFilteredAttributeValue(Attribute, SourceTags, TargetTags);
}

void UAsc::AbilitySpecInputPressed(FGameplayAbilitySpec& Spec)
{
	Super::AbilitySpecInputPressed(Spec);

	/* JeanChene 2025/01/20:
	 * Copy from Lyra where both Pressed/Released works.
	 * It's not needed for Pressed
	 */
	
// 	// We don't support UGameplayAbility::bReplicateInputDirectly.
// 	// Use replicated events instead so that the WaitInputPress ability task works.
// 	if (Spec.IsActive())
// 	{
// PRAGMA_DISABLE_DEPRECATION_WARNINGS
// 		const UGameplayAbility* Instance = Spec.GetPrimaryInstance();
// 		FPredictionKey OriginalPredictionKey = Instance ? Instance->GetCurrentActivationInfo().GetActivationPredictionKey() : Spec.ActivationInfo.GetActivationPredictionKey();
// PRAGMA_ENABLE_DEPRECATION_WARNINGS
//
// 		// Invoke the InputPressed event. This is not replicated here. If someone is listening, they may replicate the InputPressed event to the server.
// 		InvokeReplicatedEvent(EAbilityGenericReplicatedEvent::InputPressed, Spec.Handle, OriginalPredictionKey);
// 	}
}

void UAsc::AbilitySpecInputReleased(FGameplayAbilitySpec& Spec)
{
	Super::AbilitySpecInputReleased(Spec);

	/* JeanChene 2025/01/20:
	 * Copy from Lyra where both Pressed/Released works.
	 * Needed for Released as WaitInputRelease wasn't fired.
	 */
	
	// We don't support UGameplayAbility::bReplicateInputDirectly.
	// Use replicated events instead so that the WaitInputRelease ability task works.
	if (Spec.IsActive())
	{
PRAGMA_DISABLE_DEPRECATION_WARNINGS
		const UGameplayAbility* Instance = Spec.GetPrimaryInstance();
		FPredictionKey OriginalPredictionKey = Instance ? Instance->GetCurrentActivationInfo().GetActivationPredictionKey() : Spec.ActivationInfo.GetActivationPredictionKey();
PRAGMA_ENABLE_DEPRECATION_WARNINGS

		// Invoke the InputReleased event. This is not replicated here. If someone is listening, they may replicate the InputReleased event to the server.
		InvokeReplicatedEvent(EAbilityGenericReplicatedEvent::InputReleased, Spec.Handle, OriginalPredictionKey);
	}
}

FActiveGameplayEffectHandle UAsc::ApplyGameplayEffectSpecToTarget(const FGameplayEffectSpec& GameplayEffect, UAbilitySystemComponent* Target, FPredictionKey PredictionKey)
{
	if (Target->GetOwner())
	{
		// Get the context handle and modify it directly
		FGameplayEffectContextHandle ContextHandle = GameplayEffect.GetEffectContext();
		if (ContextHandle.IsValid())
		{
			// Set the target actor directly on the context
			ContextHandle.AddHitResult(FHitResult(Target->GetOwner(), nullptr, Target->GetOwner()->GetActorLocation(), FVector::ZeroVector));
			// OR set target data
			ContextHandle.Get()->AddActors(TArray<TWeakObjectPtr<AActor>>{Target->GetOwner()}, false);
		}
	}
	
	return Super::ApplyGameplayEffectSpecToTarget(GameplayEffect, Target, PredictionKey);
}

void UAsc::InitializeAbilitySystemData(const FAbilitySystemInitializationData& InitializationData, AActor* InOwningActor, AActor* InAvatarActor)
{
	UE_LOG(LogTemp, Warning, TEXT("UAsc::InitializeAbilitySystemData ENTRY this=%p"), this);
	if (AbilitySystemDataInitialized)
	{
		UE_LOG(LogTemp, Warning, TEXT("UAsc::InitializeAbilitySystemData - Already initialized, skipping"));
		return;
	}
	
	AbilitySystemDataInitialized = true;

	// Set the Owning Actor and Avatar Actor. (Used throughout the Gameplay Ability System to get references etc.)
	InitAbilityActorInfo(InOwningActor, InAvatarActor);

	// Apply the Gameplay Tag container as loose Gameplay Tags. (These are not replicated by default and should be applied on both server and client respectively.)
	if (!InitializationData.GameplayTags.IsEmpty())
	{
		AddLooseGameplayTags(InitializationData.GameplayTags);
	}

	/** This is our entry point for other component to react to gameplay effect added and removed.
	 * Changes to the gameplay effects are handled differently (using their own delegate sets)
	 * -> FActiveGameplayEffectEvents* EventSet = ASC->GetActiveEffectEventSet(Handle);
	 * (See EffectWidgetControllerBase::InitializeController_Implementation)
	 */
	OnActiveGameplayEffectAddedDelegateToSelf.AddUObject(this, &UAsc::OnGameplayEffectAddedCallback);
	ActiveGameplayEffects.OnActiveGameplayEffectRemovedDelegate.AddUObject(this, &UAsc::OnGameplayEffectRemovedCallback);
	
	// Check to see if we have authority. (Attribute Sets / Attribute Base Values / Gameplay Abilities / Gameplay Effects should only be added -or- set on authority and will be replicated to the client automatically.)
	if (!GetOwnerActor()->HasAuthority())
	{
		return;
	}
	
	// Grant Attribute Sets if the array isn't empty.
	if (!InitializationData.AttributeSets.IsEmpty())
	{
		for (const TSubclassOf<UAttributeSet> AttributeSetClass : InitializationData.AttributeSets)
		{
			GetOrCreateAttributeSet(AttributeSetClass);
		}
	}

	// Set base attribute values if the map isn't empty.
	if (!InitializationData.AttributeBaseValues.IsEmpty())
	{
		for (const TTuple<FGameplayAttribute, FCustomAttributeInitializer>& AttributeBaseValue : InitializationData.AttributeBaseValues)
		{
			if (HasAttributeSetForAttribute(AttributeBaseValue.Key))
			{
				SetNumericAttributeBase(AttributeBaseValue.Key, AttributeBaseValue.Value.Value.GetValueAtLevel(0.f));
			}
		}
	}

	// Grant Gameplay Abilities if the array isn't empty.
	if (!InitializationData.GameplayAbilities.IsEmpty())
	{
		for (const TSubclassOf<UGameplayAbility> GameplayAbility : InitializationData.GameplayAbilities)
		{
				FGameplayAbilitySpec AbilitySpec = FGameplayAbilitySpec(GameplayAbility, 0, INDEX_NONE, this);
				
				GiveAbility(AbilitySpec);
		}
	}

	// Apply Gameplay Effects if the array isn't empty.
	if (!InitializationData.GameplayEffects.IsEmpty())
	{
		for (const TSubclassOf<UGameplayEffect>& GameplayEffect : InitializationData.GameplayEffects)
		{
			if (!IsValid(GameplayEffect))
			{
				continue;
			}
			
			FGameplayEffectContextHandle EffectContextHandle = MakeEffectContext();
			EffectContextHandle.AddSourceObject(this);

			if (FGameplayEffectSpecHandle GameplayEffectSpecHandle = MakeOutgoingSpec(GameplayEffect, 1, EffectContextHandle); GameplayEffectSpecHandle.IsValid())
			{
				ApplyGameplayEffectSpecToTarget(*GameplayEffectSpecHandle.Data.Get(), this);
			}
		}
	}
}
