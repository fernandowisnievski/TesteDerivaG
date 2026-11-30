<<<<<<< HEAD:Source/ADeriva/Fenolftaleina.cpp
// Essa é a implementação da Fenolftaleína.
=======
﻿// Essa é a implementação da Fenolftaleína.
#include "CoreMinimal.h"
>>>>>>> 88af2142a40fa5bec3fa877762c10820b3e3895d:source/Fenolftaleina.cpp
#include "Fenolftaleina.h"
#include "CoreMinimal.h"
#include "Components/StaticMeshComponent.h"
#include "Copo.h"
#include "Vela.h"

AFenolftaleina::AFenolftaleina() {
	PrimaryActorTick.bCanEverTick = false;
	mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("FenolftaleinaMesh"));
	RootComponent = mesh;
}

void AFenolftaleina::UsarItem(AJogador *jogador, AActor *ator) {
	ACopo *copo = Cast<ACopo>(ator);
	AVela *vela = Cast<AVela>(ator);
	if (copo)
		copo->Misturar();
	else if (vela)
		vela->Molhar();
}