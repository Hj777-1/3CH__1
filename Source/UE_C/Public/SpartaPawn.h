#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "InputActionValue.h"

#include "SpartaPawn.generated.h"

class UCapsuleComponent;
class USpringArmComponent;
class USkeletalMeshComponent;
class UCameraComponent;

UCLASS()
class UE_C_API ASpartaPawn : public APawn
{
	GENERATED_BODY()

public:
	ASpartaPawn();

protected:

	void Move(const FInputActionValue& Value);
	void Look(const FInputActionValue& Value);
	void Jump();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Components")
	UCapsuleComponent* CapsuleComp;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Components")
	USkeletalMeshComponent* SkeletalMeshComp;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera")
	USpringArmComponent* SpringArmComp;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera")
	UCameraComponent* CameraComp;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Properties")
	float MoveSpeed = 500.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Properties")
	float RotationSpeed = 150.0f;

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	void Ground();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Properties|Movement", meta = (ClampMin = "0.0", ClampMax = "1.0"))
	float AirControlFactor = 0.4f;

};
