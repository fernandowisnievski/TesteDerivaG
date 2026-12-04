#include "Fenolftaleina.h"
#include "Components/StaticMeshComponent.h"
#include "Copo.h"
#include "Vela.h"

// Implementação da Fenolftaleína.

AFenolftaleina::AFenolftaleina()
{
    PrimaryActorTick.bCanEverTick = false;

    mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("FenolftaleinaMesh"));
    RootComponent = mesh;
}

void AFenolftaleina::UsarItem(AJogador* jogador, AActor* ator)
{
    ACopo* copo = Cast<ACopo>(ator);
    AVela* vela = Cast<AVela>(ator);

    if (copo)
    {
        copo->Misturar();
    }
    else if (vela)
    {
        vela->Molhar();
    }
}
