// Implementação das portas.
#include "Porta.h"
#include "Chave.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Inventario.h"
#include "Item.h"
APorta::APorta() {
	PrimaryActorTick.bCanEverTick = true;
	raiz_porta = CreateDefaultSubobject<USceneComponent>(TEXT("RaizPorta"));
	RootComponent = raiz_porta;
	pivo_porta = CreateDefaultSubobject<USceneComponent>(TEXT("PivoPorta"));
	pivo_porta->SetupAttachment(RootComponent);
	mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PortaMesh"));
	mesh->SetupAttachment(pivo_porta);
	mesh->SetMobility(EComponentMobility::Movable);
	deslocamento_pivo = FVector::ZeroVector;
	chave = nullptr; trinco = nullptr; macaneta = nullptr;
	bTrancada = true; bPortaAberta = false; bEmMovimento = false; bDestinoAberto = false;
	tempo_movimento = 0.0f; duracao_movimento = 1.0f;
	rotacao_abertura = FRotator(0.0f, 70.0f, 0.0f);
	rotacao_fechada = FRotator::ZeroRotator;
	rotacao_inicio_movimento = FQuat::Identity; rotacao_alvo_movimento = FQuat::Identity;
}
void APorta::OnConstruction(const FTransform& Transform) {
	Super::OnConstruction(Transform);
	if (!pivo_porta || !mesh) return;
	pivo_porta->SetRelativeLocation(deslocamento_pivo);
	mesh->SetRelativeLocation(-deslocamento_pivo);
}
void APorta::PrepararAcessorio(AActor* acessorio) {
	if (!IsValid(acessorio) || acessorio == this || !mesh) return;
	USceneComponent* raiz_acessorio = acessorio->GetRootComponent();
	if (!raiz_acessorio) { UE_LOG(LogTemp, Warning, TEXT("Acessorio da porta nao possui RootComponent.")); return; }
	raiz_acessorio->SetMobility(EComponentMobility::Movable);
	acessorio->AttachToComponent(mesh, FAttachmentTransformRules::KeepWorldTransform);
	acessorio->SetActorEnableCollision(false);
}
void APorta::IniciarMovimento(bool abrir) {
	if (!pivo_porta || bEmMovimento) return;
	bEmMovimento = true; bDestinoAberto = abrir; tempo_movimento = 0.0f;
	rotacao_inicio_movimento = pivo_porta->GetRelativeRotation().Quaternion();
	rotacao_alvo_movimento = abrir ? rotacao_fechada.Quaternion() * rotacao_abertura.Quaternion() : rotacao_fechada.Quaternion();
}
void APorta::Abrir(AItem* item_segurado) {
	if (bPortaAberta || bEmMovimento || !pivo_porta) return;
	if (bTrancada) {
		const AChave* chave_segurada = Cast<AChave>(item_segurado);
		if (!IsValid(chave) || chave_segurada != chave) { UE_LOG(LogTemp, Verbose, TEXT("A porta esta trancada ou a chave nao corresponde.")); return; }
		bTrancada = false;
	}
	IniciarMovimento(true);
}
bool APorta::PodeDestrancarComInventario(const UInventario* inventario_jogador) const {
	return !bTrancada || (IsValid(chave) && IsValid(inventario_jogador) && inventario_jogador->PossuiItem(chave));
}
void APorta::AbrirComInventario(UInventario* inventario_jogador) {
	if (bPortaAberta || bEmMovimento || !pivo_porta) return;
	if (!PodeDestrancarComInventario(inventario_jogador)) { UE_LOG(LogTemp, Verbose, TEXT("A porta esta trancada: chave correspondente ausente no inventario.")); return; }
	bTrancada = false;
	IniciarMovimento(true);
}
void APorta::Fechar() {
	if (!bPortaAberta || bEmMovimento || !pivo_porta) return;
	IniciarMovimento(false);
}
void APorta::Interagir(AItem* item_segurado) {
	if (bEmMovimento) return;
	if (bPortaAberta) { Fechar(); return; }
	Abrir(item_segurado);
}
void APorta::InteragirComInventario(UInventario* inventario_jogador) {
	if (bEmMovimento) return;
	if (bPortaAberta) { Fechar(); return; }
	AbrirComInventario(inventario_jogador);
}
void APorta::Tick(float DeltaTime) {
	Super::Tick(DeltaTime);
	if (!bEmMovimento || !pivo_porta) return;
	tempo_movimento += DeltaTime;
	const float duracao = FMath::Max(duracao_movimento, 0.1f);
	const float alpha = FMath::Clamp(tempo_movimento / duracao, 0.0f, 1.0f);
	const float alpha_suave = FMath::InterpEaseInOut(0.0f, 1.0f, alpha, 2.0f);
	const FQuat rotacao_atual = FQuat::Slerp(rotacao_inicio_movimento, rotacao_alvo_movimento, alpha_suave);
	pivo_porta->SetRelativeRotation(rotacao_atual);
	if (alpha >= 1.0f) {
		pivo_porta->SetRelativeRotation(rotacao_alvo_movimento);
		bPortaAberta = bDestinoAberto; bEmMovimento = false;
	}
}
FVector APorta::ObterCentroVisual() const { return mesh ? mesh->Bounds.Origin : GetActorLocation(); }
bool APorta::Destrancada() const { return !bTrancada; }
bool APorta::EstaAberta() const { return bPortaAberta; }
void APorta::BeginPlay() {
	Super::BeginPlay();
	if (!mesh || !pivo_porta) return;
	mesh->SetMobility(EComponentMobility::Movable);
	rotacao_fechada = pivo_porta->GetRelativeRotation();
	PrepararAcessorio(trinco); PrepararAcessorio(macaneta);
}
