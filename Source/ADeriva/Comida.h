// Essa é a classe das comidas, que o jogador dá pro boneco e também pode jogar pra despistar o bicho.
#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Item.h"
#include "Comida.generated.h"

class AJogador;
UCLASS()
class ADERIVA_API AComida : public AItem {
	GENERATED_BODY()
public:
	AComida();
	void BeginPlay() override;
	void UsarItem(AJogador *jogador = nullptr, AActor *ator = nullptr) override;
// Será que o jogador vai poder comer também? Talvez fazer o jogador perder vida pela comida estragada, ou ganhar vida com comida boa. Talvez fazer o jogador perder vida pela comida estragada.
};