// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Enemigo.generated.h"

class UStaticMeshComponent;

UCLASS()
class NAVESLAB01USFX_API AEnemigo : public AActor
{
	GENERATED_BODY()

public:
	AEnemigo();

	UStaticMeshComponent* MallaEnemigo;

	float VelocidadMovimiento = 100.0f;

	FVector WorldLimitesMin = FVector(-1000, -1000, 0);
	FVector WorldLimitesMax = FVector(1000, 1000, 0);

public:

	int32 IndiceEnFormacion = 0;
	int32 TotalEnFormacion = 20;

private:

	TArray<FVector> PuntosRuta;

	int32 IndicePuntoRutaActual = 0;

	FVector PosicionInicial;

	float Tolerancia = 50.0f;

	float TiempoAcumulado = 0.0f;

public:

	bool bMovimientoAutonomo = false;

	FVector PosicionDestinoGameMode;

protected:

	virtual void BeginPlay() override;

public:

	virtual void Tick(float DeltaTime) override;
};