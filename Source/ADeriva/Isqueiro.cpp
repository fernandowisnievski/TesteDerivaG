<<<<<<< HEAD:Source/ADeriva/Isqueiro.cpp
// Essa é a implementação dos isqueiros.
=======
﻿// Essa é a implementação dos isqueiros.
#include "CoreMinimal.h"
>>>>>>> 88af2142a40fa5bec3fa877762c10820b3e3895d:source/Isqueiro.cpp
#include "Isqueiro.h"
#include "CoreMinimal.h"
#include "Components/StaticMeshComponent.h"
#include "Vela.h"

AIsqueiro::AIsqueiro() {
	PrimaryActorTick.bCanEverTick = false;
	mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("IsqueiroMesh"));
	RootComponent = mesh;
}

void AIsqueiro::UsarItem(AJogador *jogador, AActor *ator) {
	AVela *vela = Cast<AVela>(ator);
	if (vela)
	vela->Acender();
}