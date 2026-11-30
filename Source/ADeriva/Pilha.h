// Essa é a classe das pilhas.
#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Item.h"
#include "Pilha.generated.h"

class AJogador;
UCLASS()
class ADERIVA_API APilha : public AItem {
	GENERATED_BODY()
public:
	APilha();
	void UsarItem(AJogador *jogador = nullptr, AActor *ator = nullptr) override;
};