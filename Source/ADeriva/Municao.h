// Classe da munição.
#pragma once
#include "CoreMinimal.h"
#include "Item.h"
#include "Municao.generated.h"

class AJogador;

UCLASS()
class ADERIVA_API AMunicao : public AItem {
	GENERATED_BODY()
public:
	AMunicao();
	virtual void BeginPlay() override;

	UFUNCTION(BlueprintCallable, Category = "Municao")
	void UsarItem(AJogador *jogador = nullptr, AActor *ator = nullptr) override;
};