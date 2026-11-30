#include "Inventario.h"

UInventario::UInventario() {
	PrimaryComponentTick.bCanEverTick = false;
	item_na_mao = nullptr;
}

void UInventario::BeginPlay() {
	Super::BeginPlay();
	itens.RemoveAll([](AItem *item) { return !IsValid(item); });
	if (!itens.Contains(item_na_mao))
		item_na_mao = nullptr;
}

void UInventario::AdicionarItem(AItem *item) {
	AActor *dono = GetOwner();
	if (!IsValid(item) || !IsValid(dono) || !dono->GetRootComponent() || itens.Contains(item))
		return;

	itens.Add(item);
	item->SetOwner(dono);
	item->SetActorEnableCollision(false);
	item->SetActorHiddenInGame(true);
	item->AttachToComponent(dono->GetRootComponent(), FAttachmentTransformRules::KeepWorldTransform);

	if (!item_na_mao)
		TrocarItemMao(item);
}

void UInventario::TrocarItemMao(AItem *item) {
	AActor *dono = GetOwner();
	if (!IsValid(item) || !itens.Contains(item) || !IsValid(dono) || !dono->GetRootComponent())
		return;

	if (IsValid(item_na_mao)) {
		item_na_mao->SetActorHiddenInGame(true);
		item_na_mao->SetActorEnableCollision(false);
	}

	item_na_mao = item;
	item_na_mao->SetActorHiddenInGame(false);
	item_na_mao->SetActorEnableCollision(false);
	item_na_mao->AttachToComponent(dono->GetRootComponent(), FAttachmentTransformRules::SnapToTargetNotIncludingScale);
}

void UInventario::DroparItem(AItem *item) {
	if (!IsValid(item) || !itens.Remove(item))
		return;

	if (item_na_mao == item)
		item_na_mao = nullptr;

	item->DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
	if (AActor *dono = GetOwner())
		item->SetActorLocation(dono->GetActorLocation() + dono->GetActorForwardVector() * 100.0f);

	item->SetOwner(nullptr);
	item->SetActorHiddenInGame(false);
	item->SetActorEnableCollision(true);
}

void UInventario::RemoverItem(AItem *item) {
	itens.Remove(item);
	if (item_na_mao == item)
		item_na_mao = nullptr;
}

AItem *UInventario::ObterItemNaMao() const {
	return item_na_mao;
}

const TArray<AItem *> &UInventario::ObterItens() const {
	return itens;
}