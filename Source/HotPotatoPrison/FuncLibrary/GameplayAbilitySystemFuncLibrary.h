// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "GameplayAbilitySystemFuncLibrary.generated.h"

class UAbilitySystemComponent;
class UGameplayAbility;
class UAttributeSet;

enum class EAttributeSearchType : uint8;

UCLASS()
class HOTPOTATOPRISON_API UGameplayAbilitySystemFuncLibrary : public UAbilitySystemBlueprintLibrary
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintPure, Category = "Ability System", meta=(AutoCreateRefTerm="ContextString"))
	static float GetValueAtLevel(const FScalableFloat& ScalableFloat, const float Level = 0.f, const FString& ContextString = "");
};
