// Fill out your copyright notice in the Description page of Project Settings.


#include "GameplayAbilitySystemFuncLibrary.h"


float UGameplayAbilitySystemFuncLibrary::GetValueAtLevel(const FScalableFloat& ScalableFloat, const float Level /* = 0.f */,	const FString& ContextString /* = "" */)
{
	return ScalableFloat.GetValueAtLevel(Level, &ContextString);
}
