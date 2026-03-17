// Copyright Epic Games, Inc. All Rights Reserved.

#include "NavesLAB01USFXGameMode.h"
#include "NavesLAB01USFXPawn.h"
#include "Enemigo.h"
#include "UObject/ConstructorHelpers.h"
#include "Kismet/GameplayStatics.h"

ANavesLAB01USFXGameMode::ANavesLAB01USFXGameMode()
{
	DefaultPawnClass = ANavesLAB01USFXPawn::StaticClass();
}

void ANavesLAB01USFXGameMode::BeginPlay()
{
	Super::BeginPlay();

	UWorld* World = GetWorld();
	if (!World) return;

	for (int32 i = 0; i < 20; i++)
	{
		FVector UbicacionSpawn(-600 + (i * 50), 150 + FMath::Sin(i) * 50, 150);

		AEnemigo* NuevaNave = World->SpawnActor<AEnemigo>(AEnemigo::StaticClass(), UbicacionSpawn, FRotator::ZeroRotator);

		if (NuevaNave)
		{
			NuevaNave->bMovimientoAutonomo = true;
			NuevaNave->IndiceEnFormacion = i;
			NuevaNave->TotalEnFormacion = 20;

			AEnemigos.Add(NuevaNave);

			UE_LOG(LogTemp, Warning, TEXT("Nave %d spawnada"), i);
		}
	}

	PlayerPawn = UGameplayStatics::GetPlayerPawn(this, 0);
}

void ANavesLAB01USFXGameMode::Tick(float DeltaTime)
{
}