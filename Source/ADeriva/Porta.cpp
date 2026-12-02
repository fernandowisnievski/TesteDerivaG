// Implementação das portas.
#include "Porta.h"

#include "Chave.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Item.h"

APorta::APorta()
{
	PrimaryActorTick.bCanEverTick = false;

	mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PortaMesh"));
	RootComponent = mesh;

	mesh->SetMobility(EComponentMobility::Movable);

	chave = nullptr;
	trinco = nullptr;
	macaneta = nullptr;
	bTrancada = true;
	bPortaAberta = false;
	rotacao_abertura = FRotator(0.0f, 90.0f, 0.0f);
	rotacao_fechada = FRotator::ZeroRotator;
}

void APorta::PrepararAcessorio(AActor* acessorio)
{
	if (!IsValid(acessorio) || acessorio == this || !mesh)
		return;

	USceneComponent* raiz_acessorio = acessorio->GetRootComponent();
	if (!raiz_acessorio)
	{
		UE_LOG(LogTemp, Warning, TEXT("Acessorio da porta nao possui RootComponent."));
		return;
	}

	// O acessório pode ter sido colocado como StaticMeshActor no cenário.
	// Tornamos sua raiz móvel e preservamos o transform mundial ao anexá-lo.
	raiz_acessorio->SetMobility(EComponentMobility::Movable);
	acessorio->AttachToComponent(mesh, FAttachmentTransformRules::KeepWorldTransform);

	// Trinco e maçaneta são peças visuais; a colisão que bloqueia a passagem
	// deve ser a da própria folha da porta.
	acessorio->SetActorEnableCollision(false);
}

void APorta::Abrir(AItem* item_segurado)
{
	if (bPortaAberta || !mesh)
		return;

	if (bTrancada)
	{
		const AChave* chave_segurada = Cast<AChave>(item_segurado);
		if (!IsValid(chave) || chave_segurada != chave)
		{
			UE_LOG(LogTemp, Verbose, TEXT("A porta esta trancada ou a chave nao corresponde."));
			return;
		}

		bTrancada = false;
	}

	// O pivô da malha está na dobradiça. Girar o ator em torno do root
	// move também a colisão e os acessórios anexados à folha.
	AddActorLocalRotation(rotacao_abertura);
	bPortaAberta = true;
}

void APorta::Fechar()
{
	if (!bPortaAberta || !mesh)
		return;

	// Restaura a orientação original capturada no BeginPlay.
	SetActorRotation(rotacao_fechada);
	bPortaAberta = false;
}

void APorta::Interagir(AItem* item_segurado)
{
	if (bPortaAberta)
	{
		Fechar();
		return;
	}

	Abrir(item_segurado);
}

bool APorta::Destrancada() const
{
	return !bTrancada;
}

bool APorta::EstaAberta() const
{
	return bPortaAberta;
}

void APorta::BeginPlay()
{
	Super::BeginPlay();

	if (!mesh)
		return;

	mesh->SetMobility(EComponentMobility::Movable);
	rotacao_fechada = GetActorRotation();

	// Anexa as peças independentes à folha da porta, mantendo exatamente
	// o posicionamento que já tinham no cenário.
	PrepararAcessorio(trinco);
	PrepararAcessorio(macaneta);
}
