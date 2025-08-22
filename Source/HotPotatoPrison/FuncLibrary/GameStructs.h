// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/StaticMesh.h"
#include "GameStructs.generated.h" 

UENUM(BlueprintType)
enum class EItemType : uint8
{
	None					UMETA(DisplayName = "None", Description = "None"),
	Consumable				UMETA(DisplayName = "Consumable", Description = "effect on player themself.Effect stats, vision, bomb"),
	Melee					UMETA(DisplayName = "Melee", Description = "Effect other players or enviroment by hiting them"),
	Gun						UMETA(DisplayName = "Gun", Description = "effec	t other players or enviroment by projectile  hiting them"),
	LevelManipulator        UMETA(DisplayName = "LevelManipulator", Description = "change map layout, add obstacles")
};

USTRUCT(BlueprintType)
struct FItem
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString Name;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString Description;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMesh* Mesh;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EItemType ItemType;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float SpawnRate;

	FItem()
	{
		Name = "";
		Description = "";
		Mesh = nullptr;
		ItemType = EItemType::None;
		SpawnRate = 0;
	}
};

USTRUCT(BlueprintType)
struct FAttributeRow : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float DefaultValue;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MaxValue;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MinValue;

	FAttributeRow()
		: DefaultValue(0.0f)
		, MaxValue(100.0f)
		, MinValue(0.0f)
	{}
};