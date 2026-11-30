#include "PuzzleNotebook.h"

APuzzleNotebook::APuzzleNotebook() {
	PrimaryActorTick.bCanEverTick = false;
	senha = NAME_None;
	bBloqueado = true;
}

void APuzzleNotebook::BeginPlay() {
	Super::BeginPlay();
	bBloqueado = true;
}

bool APuzzleNotebook::VerificarSenha(FName senha_digitada) {
	if (!bBloqueado || senha.IsNone() || senha_digitada != senha)
		return false;

	bBloqueado = false;
	bResolvido = true;
	return true;
}
