// Essa classe vai representar os itens que o jogador pode usar como arma, como a própria arma do capitão e o canibalismo, que é uma arma que o jogador pode usar para atacar os inimigos.
#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Item.h"
#include "Arma.generated.h"

UCLASS()
class ADERIVA_API AArma : public AItem {
	GENERATED_BODY()
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Arma")
	float dano;
};