#include "SpartaPawn.h"
#include "SpartaPlayerController.h"
#include "EnhancedInputComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"

ASpartaPawn::ASpartaPawn()
{
	PrimaryActorTick.bCanEverTick = false;

	CapsuleComp = CreateDefaultSubobject<UCapsuleComponent>(TEXT("CapsuleComp"));
	SetRootComponent(CapsuleComp);

	SkeletalMeshComp = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("SkeletalMeshComp"));
	SkeletalMeshComp->SetupAttachment(CapsuleComp);

	SpringArmComp = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArmComp->SetupAttachment(RootComponent);
	SpringArmComp->TargetArmLength = 300.0f;
	SpringArmComp->bUsePawnControlRotation = false;

	CameraComp = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	CameraComp->SetupAttachment(SpringArmComp, USpringArmComponent::SocketName);
	CameraComp->bUsePawnControlRotation = false;

	CapsuleComp->SetSimulatePhysics(false);
	SkeletalMeshComp->SetSimulatePhysics(false);
}

void ASpartaPawn::BeginPlay()
{
	Super::BeginPlay();
	
}

void ASpartaPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ASpartaPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	if (UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		if (ASpartaPlayerController* PC = Cast<ASpartaPlayerController>(GetController()))
		{
			if (PC->MoveAction)
			{
				EnhancedInput->BindAction(PC->MoveAction, ETriggerEvent::Triggered, this, &ASpartaPawn::Move);
			}

			if (PC->LookAction)
			{
				EnhancedInput->BindAction(PC->LookAction, ETriggerEvent::Triggered, this, &ASpartaPawn::Look);
			}
		}
	}
}

void ASpartaPawn::Move(const FInputActionValue& value)
{
	FVector2D MoveInput = value.Get<FVector2D>();

	if (MoveInput.IsNearlyZero()) return;

	FVector LocalMoveDirection = FVector(MoveInput.Y, MoveInput.X, 0.0f).GetSafeNormal();

	const float DeltaTime = GetWorld()->GetDeltaSeconds();
	FVector DeltaLocation = LocalMoveDirection * MoveSpeed * DeltaTime;

	AddActorLocalOffset(DeltaLocation, true);
}

void ASpartaPawn::Look(const FInputActionValue& value)
{
	FVector2D LookInput = value.Get<FVector2D>();

	if (LookInput.IsNearlyZero()) return;

	const float DeltaTime = GetWorld()->GetDeltaSeconds();

	float YawDelta = LookInput.X * RotationSpeed * DeltaTime;
	AddActorLocalRotation(FRotator(0.0f, YawDelta, 0.0f));

	float PitchDelta = -LookInput.Y * RotationSpeed * DeltaTime;
	FRotator CurrentArmRotation = SpringArmComp->GetRelativeRotation();

	float NewPitch = FMath::Clamp(CurrentArmRotation.Pitch + PitchDelta, -80.0f, 80.0f);
	SpringArmComp->SetRelativeRotation(FRotator(NewPitch, 0.0f, 0.0f));
}