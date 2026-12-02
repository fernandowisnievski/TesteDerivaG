// Implementação das portas.
#include "Porta.h"

#include "Chave.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Item.h"

APorta::APorta()
{
	PrimaryActorTick.bCanEverTick = true;

	mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PortaMesh"));
	RootComponent = mesh;

	mesh->SetMobility(EComponentMobility::Movable);

	chave = nullptr;
	trinco = nullptr;
	macaneta = nullptr;
	bTrancada = true;
	bPortaAberta = false;
	bEmMovimento = false;
	bDestinoAberto = false;
	tempo_movimento = 0.0f;
	duracao_movimento = 1.0f;
	rotacao_abertura = FRotator(0.0f, 70.0f, 0.0f);
	rotacao_fechada = FRotator::ZeroRotator;
	rotacao_inicio_movimento = FQuat::Identity;
	rotacao_alvo_movimento = FQuat::Identity;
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

void APorta::IniciarMovimento(bool abrir)
{
	if (!mesh || bEmMovimento)
		return;

	bEmMovimento = true;
	bDestinoAberto = abrir;
	tempo_movimento = 0.0f;
	rotacao_inicio_movimento = GetActorQuat();

	if (abrir)
	{
		// Equivale a aplicar a rotação de abertura no espaço local da porta.
		rotacao_alvo_movimento = rotacao_fechada.Quaternion() * rotacao_abertura.Quaternion();
	}
	else
	{
		rotacao_alvo_movimento = rotacao_fechada.Quaternion();
	}
}

void APorta::Abrir(AItem* item_segurado)
{
	if (bPortaAberta || bEmMovimento || !mesh)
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

	IniciarMovimento(true);
}

void APorta::Fechar()
{
	if (!bPortaAberta || bEmMovimento || !mesh)
		return;

	IniciarMovimento(false);
}

void APorta::Interagir(AItem* item_segurado)
{
	if (bEmMovimento)
		return;

	if (bPortaAberta)
	{
		Fechar();
		return;
	}

	Abrir(item_segurado);
}

void APorta::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!bEmMovimento)
		return;

	tempo_movimento += DeltaTime;
	const float duracao = FMath::Max(duracao_movimento, 0.1f);
	const float alpha = FMath::Clamp(tempo_movimento / duracao, 0.0f, 1.0f);

	// Interpolação suave, com duração total de aproximadamente 1 segundo.
	const float alpha_suave = FMath::InterpEaseInOut(0.0f, 1.0f, alpha, 2.0f);
	const FQuat rotacao_atual = FQuat::Slerp(rotacao_inicio_movimento, rotacao_alvo_movimento, alpha_suave);
	SetActorRotation(rotacao_atual);

	if (alpha >= 1.0f)
	{
		SetActorRotation(rotacao_alvo_movimento);
		bPortaAberta = bDestinoAberto;
		bEmMovimento = false;
	}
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
