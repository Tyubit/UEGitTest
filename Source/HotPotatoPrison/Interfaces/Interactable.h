// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "Interactable.generated.h"


class ACharacterBase;
// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class UInteractable : public UInterface
{
	GENERATED_BODY()
};

class HOTPOTATOPRISON_API IInteractable
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category="Interaction")
	void PressInteraction(bool bIsServerInteract, ACharacterBase* Interactor);

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category="Interaction")
	FString GetInteractableName() const;

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category="Interaction")
	FText GetInteractableActionText() const;
};
