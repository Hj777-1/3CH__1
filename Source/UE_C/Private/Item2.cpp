#include "Item2.h"


AItem2::AItem2()
{
	static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("/Game/Resources/Shapes/Shape_Cylinder.Shape_Cylinder"));
	if (MeshAsset.Succeeded())
	{
		StaticMeshComp->SetStaticMesh(MeshAsset.Object);
	}

	static ConstructorHelpers::FObjectFinder<UMaterialInterface> MaterialAsset(TEXT("/Game/Resources/Materials/M_Power_Sphere.M_Power_Sphere"));
	if (MaterialAsset.Succeeded())
	{
		StaticMeshComp->SetMaterial(0, MaterialAsset.Object);
	}

	PrimaryActorTick.bCanEverTick = true;
}


void AItem2::BeginPlay()
{
	Super::BeginPlay();
}

void AItem2::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	float RunningTime = GetWorld()->GetTimeSeconds();
	float DeltaZ = FMath::Sin(RunningTime * MoveSpeed) * MaxRange;

	SetActorLocation(StartLocation + FVector(0.0f, 0.0f, DeltaZ));
}

float AItem2::GetMoveSpeed() const
{
	return MoveSpeed;
}

