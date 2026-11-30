// Essa é a classe de implementação do inventário.
#include "TelaInventario.h"
#include "documento.h"
#include "inventario.h"

UTelaInventario::UTelaInventario(const FObjectInitializer &object_initializer)
	: Super(object_initializer) {
	inventario = nullptr;
	documento_aberto = nullptr;
}

void UTelaInventario::AbrirInventario(UInventario *inventario_atual) {
	inventario = inventario_atual;
	documento_aberto = nullptr;
}

void UTelaInventario::FecharInventario() {
	FecharDocumento();
	inventario = nullptr;
}

void UTelaInventario::AbrirDocumento(ADocumento *documento) {
	if (!IsValid(documento))
		return;
	FecharDocumento();
	documento_aberto = documento;
	documento_aberto->UsarItem();
}

void UTelaInventario::FecharDocumento() {
	if (IsValid(documento_aberto))
		documento_aberto->Fechar();
	documento_aberto = nullptr;
}

TArray<AItem *> UTelaInventario::ObterItens() const {
	return inventario ? inventario->ObterItens() : TArray<AItem *>();
}