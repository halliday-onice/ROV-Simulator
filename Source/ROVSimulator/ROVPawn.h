// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "ROVPawn.generated.h"
class UStaticMeshComponent;
class APlayerController;	
	
UCLASS()
class ROVSIMULATOR_API AROVPawn : public APawn
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	AROVPawn();
	// Parâmetro	Função
	// EditAnywhere	Permite editar o valor pelo Editor.
	// BlueprintReadWrite	Permite ler e modificar a variável pelos Blueprints.
	// Category	Organiza as propriedades em uma categoria.

	// Buoyancy
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hydrodynamics")
	float WaterDensity = 1025.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hydrodynamics")
	float DisplacedVolume = 0.09756f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hydrodynamics")
	float DragCoefficient = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hydrodynamics")
	float ReferenceArea = 0.1f;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	UStaticMeshComponent* Body;

private:
	void ApplyBuoyancy();

	void ApplyHydrodynamicDrag();

	void ApplyThrusterForces(APlayerController* PC);

	void ApplyControlTorques(APlayerController* PC);

};
