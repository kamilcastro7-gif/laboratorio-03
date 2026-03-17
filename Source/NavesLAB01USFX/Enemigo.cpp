// Fill out your copyright notice in the Description page of Project Settings.

#include "Enemigo.h"
#include "Components/StaticMeshComponent.h"

// Sets default values
AEnemigo::AEnemigo()
{
	PrimaryActorTick.bCanEverTick = true;

	MallaEnemigo = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MallaEnemigo"));
	RootComponent = MallaEnemigo;

	static ConstructorHelpers::FObjectFinder<UStaticMesh> MallaAsset(TEXT("StaticMesh'/Game/StarterContent/Shapes/Shape_Torus.Shape_Torus'"));

	if (MallaAsset.Succeeded())
	{
		MallaEnemigo->SetStaticMesh(MallaAsset.Object);
	}
}

// Called when the game starts or when spawned
void AEnemigo::BeginPlay()
{
	Super::BeginPlay();

	PosicionInicial = GetActorLocation();
	PuntosRuta.Empty();

	PuntosRuta.Add(PosicionInicial);

	for (int32 i = 0; i < 10; i++)
	{
		float X = FMath::RandRange(WorldLimitesMin.X, WorldLimitesMax.X);
		float Y = FMath::RandRange(WorldLimitesMin.Y, WorldLimitesMax.Y);
		FVector NuevoPuntoRuta(X, Y, PosicionInicial.Z);
		PuntosRuta.Add(NuevoPuntoRuta);
	}

	IndicePuntoRutaActual = 1;
}

// Called every frame
void AEnemigo::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	TiempoAcumulado += DeltaTime;

	// 5 segundos movimiento normal
	if (TiempoAcumulado <= 5.0f)
	{
		bMovimientoAutonomo = true;
	}

	// 10 segundos formando elipse
	else if (TiempoAcumulado <= 15.0f)
	{
		bMovimientoAutonomo = false;

		float Angulo = IndiceEnFormacion * (2 * PI / TotalEnFormacion);

		float RadioX = 600;
		float RadioY = 300;

		FVector Centro = FVector(0, 0, PosicionInicial.Z);

		FVector PosicionElipse;
		PosicionElipse.X = Centro.X + RadioX * FMath::Cos(Angulo);
		PosicionElipse.Y = Centro.Y + RadioY * FMath::Sin(Angulo);
		PosicionElipse.Z = Centro.Z;

		PosicionDestinoGameMode = PosicionElipse;
	}

	else
	{
		TiempoAcumulado = 0.0f;
		bMovimientoAutonomo = true;
	}

	if (!bMovimientoAutonomo)
	{
		FVector PosicionActual = GetActorLocation();

		float Distancia = FVector::Dist(PosicionActual, PosicionDestinoGameMode);

		if (Distancia > Tolerancia)
		{
			FVector Direccion = (PosicionDestinoGameMode - PosicionActual).GetSafeNormal();
			FVector NuevaUbicacion = PosicionActual + (Direccion * VelocidadMovimiento * DeltaTime);
			SetActorLocation(NuevaUbicacion);
		}
	}
	else if (PuntosRuta.Num() > 1)
	{
		FVector UbicacionActual = GetActorLocation();
		FVector UbicacionDestino = PuntosRuta[IndicePuntoRutaActual];

		float Distancia = FVector::Dist(UbicacionActual, UbicacionDestino);

		if (Distancia <= Tolerancia)
		{
			IndicePuntoRutaActual++;

			if (IndicePuntoRutaActual >= PuntosRuta.Num())
			{
				IndicePuntoRutaActual = 0;
			}
		}
		else
		{
			FVector Direccion = (UbicacionDestino - UbicacionActual).GetSafeNormal();
			FVector NuevaUbicacion = UbicacionActual + (Direccion * VelocidadMovimiento * DeltaTime);
			SetActorLocation(NuevaUbicacion);
		}
	}
}