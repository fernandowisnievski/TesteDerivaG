// Implementação de um conjunto de velas do ritual.
#include "VelaRitual.h"

AVelaRitual::AVelaRitual() {
	PrimaryActorTick.bCanEverTick = false;
	bMolhada = false;
	bAcesa = false;
}

bool AVelaRitual::Molhar() {
	if (bAcesa || bMolhada)
		return false;

	bMolhada = true;
	ao_estado_alterar.Broadcast(this, bMolhada, bAcesa);
	return true;
}

bool AVelaRitual::Acender() {
	if (!bMolhada || bAcesa)
		return false;

	bAcesa = true;

	// Chama o Custom Event existente na BP_VelaRitual para mostrar as seis chamas.
	static const FName evento_acender(TEXT("AcenderVela"));
	if (UFunction* funcao = FindFunction(evento_acender))
		ProcessEvent(funcao, nullptr);

	ao_estado_alterar.Broadcast(this, bMolhada, bAcesa);
	return true;
}

bool AVelaRitual::EstaMolhada() const {
	return bMolhada;
}

bool AVelaRitual::EstaAcesa() const {
	return bAcesa;
}
