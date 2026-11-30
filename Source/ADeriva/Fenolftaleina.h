// Essa é a classe da fenolftaleína.
#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Item.h"
#include "Fenolftaleina.generated.h"

class AJogador;
UCLASS()
class ADERIVA_API AFenolftaleina : public AItem {
	GENERATED_BODY()
public:
	AFenolftaleina();
	void UsarItem(AJogador *jogador = nullptr, AActor *ator = nullptr) override;
};