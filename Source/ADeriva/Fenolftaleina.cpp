#include "Fenolftaleina.h"
#include "Components/StaticMeshComponent.h"
#include "Copo.h"
#include "Vela.h"
#include "VelaRitual.h"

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
    AVelaRitual* vela_ritual = Cast<AVelaRitual>(ator);
    AVela* vela = Cast<AVela>(ator);

    if (copo)
    {
        copo->Misturar();
    }
    else if (vela_ritual)
    {
        vela_ritual->Molhar();
    }
    else if (vela)
    {
        vela->Molhar();
    }
}
