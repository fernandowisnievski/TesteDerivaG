// Essa é a classe do isqueiro.
#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Item.h"
#include "Isqueiro.generated.h"

class AJogador;
UCLASS()
class ADERIVA_API AIsqueiro : public AItem {
	GENERATED_BODY()
public:
	AIsqueiro();
	void UsarItem(AJogador *jogador = nullptr, AActor *ator = nullptr) override;
};