#include "Inventario.h"
#include "Documento.h"
#include "Components/SceneComponent.h"
#include "Jogador.h"
#include "MeuPlayerControl.h"
UInventario::UInventario() {
	PrimaryComponentTick.bCanEverTick = false;
	item_na_mao = nullptr;
}
void UInventario::BeginPlay() {
	Super::BeginPlay();
	itens.RemoveAll([](AItem *item) { return !IsValid(item); });
	documentos.RemoveAll([](ADocumento *documento) { return !IsValid(documento); });
	if (!itens.Contains(item_na_mao)) item_na_mao = nullptr;
}
void UInventario::AdicionarItem(AItem *item) {
	AActor *dono = GetOwner();
	if (!IsValid(item) || !IsValid(dono) || !dono->GetRootComponent() || itens.Contains(item)) return;
	itens.Add(item); item->SetOwner(dono); item->SetActorEnableCollision(false); item->SetActorHiddenInGame(true);
	item->AttachToComponent(dono->GetRootComponent(), FAttachmentTransformRules::KeepWorldTransform);
	if (!IsValid(item_na_mao) && item->PodeEquiparNaMao()) TrocarItemMao(item);
}
void UInventario::AdicionarDocumento(ADocumento *documento) {
	AActor *dono = GetOwner();
	if (!IsValid(documento) || !IsValid(dono) || !dono->GetRootComponent() || documentos.Contains(documento)) return;
	documentos.Add(documento);
	documento->SetOwner(dono);
	documento->SetActorEnableCollision(false);
	documento->SetActorHiddenInGame(true);
	documento->AttachToComponent(dono->GetRootComponent(), FAttachmentTransformRules::KeepWorldTransform);
}
const TArray<ADocumento *> &UInventario::ObterDocumentos() const { return documentos; }
bool UInventario::PossuiDocumento(const ADocumento *documento) const { return IsValid(documento) && documentos.Contains(const_cast<ADocumento *>(documento)); }
void UInventario::TrocarItemMao(AItem *item) {
	AJogador *jogador = Cast<AJogador>(GetOwner());
	if (!IsValid(item) || !itens.Contains(item) || !item->PodeEquiparNaMao() || !IsValid(jogador)) return;
	USceneComponent *ponto_mao = jogador->ObterPontoAnexacaoItem();
	if (!IsValid(ponto_mao)) return;
	if (IsValid(item_na_mao)) { item_na_mao->SetActorHiddenInGame(true); item_na_mao->SetActorEnableCollision(false); }
	item_na_mao = item; item_na_mao->SetActorEnableCollision(false);
	item_na_mao->AttachToComponent(ponto_mao, FAttachmentTransformRules::SnapToTargetNotIncludingScale, jogador->ObterSocketMaoItem());
	item_na_mao->SetActorRelativeTransform(item_na_mao->ObterTransformNaMao());
	item_na_mao->SetActorHiddenInGame(false);
	if (AMeuPlayerController *controlador = Cast<AMeuPlayerController>(jogador->GetController()))
		controlador->AtualizarItemNaMaoHUD();
}
void UInventario::DroparItem(AItem *item) {
	if (!IsValid(item) || !itens.Remove(item)) return;
	const bool era_item_na_mao = item_na_mao == item;
	if (era_item_na_mao) item_na_mao = nullptr;
	item->DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
	if (AActor *dono = GetOwner()) item->SetActorLocation(dono->GetActorLocation() + dono->GetActorForwardVector() * 100.0f);
	item->SetOwner(nullptr); item->SetActorHiddenInGame(false); item->SetActorEnableCollision(true);
	if (era_item_na_mao) {
		for (AItem *proximo_item : itens) if (IsValid(proximo_item) && proximo_item->PodeEquiparNaMao()) { TrocarItemMao(proximo_item); break; }
		if (!IsValid(item_na_mao)) {
			if (AJogador *jogador = Cast<AJogador>(GetOwner()))
				if (AMeuPlayerController *controlador = Cast<AMeuPlayerController>(jogador->GetController()))
					controlador->AtualizarItemNaMaoHUD();
		}
	}
}
void UInventario::RemoverItem(AItem *item) {
	const bool era_item_na_mao = item_na_mao == item;
	itens.Remove(item);
	if (!era_item_na_mao) return;
	item_na_mao = nullptr;
	for (AItem *proximo_item : itens) if (IsValid(proximo_item) && proximo_item->PodeEquiparNaMao()) { TrocarItemMao(proximo_item); break; }
	if (!IsValid(item_na_mao)) {
		if (AJogador *jogador = Cast<AJogador>(GetOwner()))
			if (AMeuPlayerController *controlador = Cast<AMeuPlayerController>(jogador->GetController()))
				controlador->AtualizarItemNaMaoHUD();
	}
}
AItem *UInventario::ObterItemNaMao() const { return item_na_mao; }
bool UInventario::PossuiItem(const AItem *item) const {
	return IsValid(item) && itens.Contains(const_cast<AItem *>(item));
}
const TArray<AItem *> &UInventario::ObterItens() const { return itens; }
