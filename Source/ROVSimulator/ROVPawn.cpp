// Fill out your copyright notice in the Description page of Project Settings.


#include "ROVPawn.h"
#include "Engine/World.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/PlayerController.h"
#include "InputCoreTypes.h"
// Sets default values
AROVPawn::AROVPawn()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	Body = CreateDefaultSubobject<UStaticMeshComponent>(
		TEXT("Body")
	);
	SetRootComponent(Body);

}

// Called when the game starts or when spawned
void AROVPawn::BeginPlay()
{
	Super::BeginPlay();

	
	
}
void AROVPawn::ApplyBuoyancy()
{
    const float Gravity =
        FMath::Abs(GetWorld()->GetGravityZ());

    float BuoyancyMagnitude =
        WaterDensity * Gravity * DisplacedVolume;

    FVector BuoyancyForce =
        FVector(0.0f, 0.0f, BuoyancyMagnitude);

    Body->AddForce(BuoyancyForce);
}

void AROVPawn::ApplyHydrodynamicDrag()
{
    FVector Velocity =
        Body->GetPhysicsLinearVelocity() / 100.0f;

    float Speed = Velocity.Size();

    FVector DragForce =
        -0.5f * WaterDensity *
        DragCoefficient * ReferenceArea *
        Speed * Velocity;

    Body->AddForce(DragForce * 100.0f);
}
void AROVPawn::ApplyThrusterForces(APlayerController* PC){
	float Surge = 0.0f; //mov em X
	float Sway = 0.0f; // mov em Y
	float Heave = 0.0f; // mov em Z

	//movimento longitudinal
	if (PC->IsInputKeyDown(EKeys::W))
		Surge += 20000.0f;
	if(PC->IsInputKeyDown(EKeys::S))
		Surge -= 20000.0f;

	//movimento Lateral
	if(PC->IsInputKeyDown(EKeys::D))
		Sway += 20000.0f;
	if(PC->IsInputKeyDown(EKeys::A))
		Sway -= 20000.0f;

	// Vertical movement (Z)
	if (PC->IsInputKeyDown(EKeys::E))
			Heave += 20000.0f;

	if (PC->IsInputKeyDown(EKeys::Q))
			Heave -= 20000.0f;

	FVector Force = GetActorForwardVector() * Surge + GetActorRightVector() * Sway + GetActorUpVector() * Heave;


	Body->AddForce(Force); //aplica a força ao corpo fisico

}

void AROVPawn::ApplyControlTorques(APlayerController* PC){
	//trabalhando o torque
	float Roll = 0.0f; //rotacao em X
	float Pitch = 0.0f; //rotacao em Y
	float Yaw = 0.0f; //rotacao em Z
	
	const float TorqueStrength = 200000.0f;

	//Roll X
	if(PC->IsInputKeyDown(EKeys::C))
		Roll += TorqueStrength;
	if(PC->IsInputKeyDown(EKeys::Z))
		Roll -= TorqueStrength;
	
	//Pitch Y
	if(PC->IsInputKeyDown(EKeys::Up))
		Pitch -= TorqueStrength;
	
	if (PC->IsInputKeyDown(EKeys::Down))
    Pitch += TorqueStrength;
	
		// Yaw (Z)
	if (PC->IsInputKeyDown(EKeys::Right))
			Yaw += TorqueStrength;

	if (PC->IsInputKeyDown(EKeys::Left))
			Yaw -= TorqueStrength;
	FVector Torque = GetActorForwardVector() * Roll + GetActorRightVector() * Pitch + GetActorUpVector() * Yaw;

	Body->AddTorqueInRadians(Torque, NAME_None, false); // Esse método aplica um torque ao corpo rígido

}
// Called every frame
void AROVPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	ApplyBuoyancy();
	ApplyHydrodynamicDrag();
	APlayerController* PC = Cast<APlayerController>(GetController());

	
	if(PC == nullptr) return;

	  ApplyThrusterForces(PC);
    ApplyControlTorques(PC);

	

	

}

// Called to bind functionality to input
void AROVPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

