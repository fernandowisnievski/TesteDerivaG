// Essa é a implementação do GameInstance.
#include "MeuGameInstance.h"

void UMeuGameInstance::AtualizarObjetivo(const FText &novo_objetivo) {
	objetivo_atual = novo_objetivo;
}

void UMeuGameInstance::DefinirAndarAtual(int32 novo_andar) {
	andar_atual = FMath::Clamp(novo_andar, 0, 3);
}

void UMeuGameInstance::ReiniciarProgresso() {
	objetivo_atual = FText::GetEmpty();
	andar_atual = 0;
}