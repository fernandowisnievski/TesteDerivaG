// Essa classe representa o comunicador.
// Eu estou criando por criar mesmo, não sei se realmente vai precisar ser uma classe separada.
#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Item.h"
#include "Comunicador.generated.h"

class AJogador;
UCLASS()
class ADERIVA_API AComunicador : public AItem {
	GENERATED_BODY()
public:
	AComunicador();
	void UsarItem(AJogador *jogador = nullptr, AActor *ator = nullptr) override;
	UFUNCTION(BlueprintImplementableEvent, Category = "Comunicador")
	void AtivarComunicador();
};