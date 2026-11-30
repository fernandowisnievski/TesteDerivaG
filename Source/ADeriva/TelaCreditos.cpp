#include "TelaCreditos.h"

UTelaCreditos::UTelaCreditos(const FObjectInitializer &object_initializer)
	: Super(object_initializer) {
}

void UTelaCreditos::MostrarCreditos() {
	SetVisibility(ESlateVisibility::Visible);
}

void UTelaCreditos::Pular() {
	RemoveFromParent();
}