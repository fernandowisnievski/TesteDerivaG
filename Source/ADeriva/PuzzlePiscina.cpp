#include "PuzzlePiscina.h"
#include "GameFramework/Actor.h"

namespace {
	const FName TagAlavancaEsquerda(TEXT("Piscina_AlavancaEsquerda"));
	const FName TagBracoDireito(TEXT("Piscina_BracoDireito"));
	const FName TagBracoEsquerdo(TEXT("Piscina_BracoEsquerdo"));
	const FName TagAlavancaDireita(TEXT("Piscina_AlavancaDireita"));
}

APuzzlePiscina::APuzzlePiscina() {
	PrimaryActorTick.bCanEverTick = false;
	bPiscinaCheia = false;
	bPilhaLiberada = false;
}

void APuzzlePiscina::BeginPlay() {
	Super::BeginPlay();
	bPiscinaCheia = false;
	bPilhaLiberada = false;
	sequenciaAtual.Empty();
}

void APuzzlePiscina::EncherPiscina() {
	if (bResolvido)
		return;

	bPiscinaCheia = true;
	bPilhaLiberada = true;
	bResolvido = true;
	sequenciaAtual.Empty();
}

FText APuzzlePiscina::RegistrarInteracao(AActor* peca) {
	if (bResolvido || !IsValid(peca))
		return FText::GetEmpty();

	const FName tagPeca = peca->ActorHasTag(TagAlavancaEsquerda) ? TagAlavancaEsquerda
		: peca->ActorHasTag(TagBracoDireito) ? TagBracoDireito
		: peca->ActorHasTag(TagBracoEsquerdo) ? TagBracoEsquerdo
		: peca->ActorHasTag(TagAlavancaDireita) ? TagAlavancaDireita
		: NAME_None;

	if (tagPeca.IsNone())
		return FText::GetEmpty();

	sequenciaAtual.Add(tagPeca);
	if (sequenciaAtual.Num() < 4)
		return FText::GetEmpty();

	const bool sequenciaCorreta =
		sequenciaAtual[0] == TagAlavancaEsquerda &&
		sequenciaAtual[1] == TagBracoDireito &&
		sequenciaAtual[2] == TagBracoEsquerdo &&
		sequenciaAtual[3] == TagAlavancaDireita;

	sequenciaAtual.Empty();

	if (!sequenciaCorreta)
		return FText::FromString(TEXT("Nada acontece"));

	EncherPiscina();
	return FText::FromString(TEXT("Você escuta um barulho de água"));
}
