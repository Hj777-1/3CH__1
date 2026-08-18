// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ItemBase.h"
#include "Item2.generated.h"

UCLASS()
class UE_C_API AItem2 : public AItemBase
{
	GENERATED_BODY()
	
public:	
	AItem2();

protected:


	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item|Properties")
	float MoveSpeed = 5.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item|Properties")
	float MaxRange = 150.0f;

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	UFUNCTION(BlueprintPure, Category = "Item|Properties")
	float GetMoveSpeed() const;

};
