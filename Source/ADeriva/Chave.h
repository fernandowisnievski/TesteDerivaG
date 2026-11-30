// Essa classe representa a chave.
#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Item.h"
#include "Chave.generated.h"

class AJogador;
UCLASS()
class ADERIVA_API AChave : public AItem {
	GENERATED_BODY()
public:
	AChave();
	void UsarItem(AJogador *jogador = nullptr, AActor *ator = nullptr) override;
};