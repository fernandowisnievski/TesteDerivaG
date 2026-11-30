// Essa é a classe das bandagens.
#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Item.h"
#include "Bandagem.generated.h"

class AJogador;
UCLASS()
class ADERIVA_API ABandagem : public AItem {
	GENERATED_BODY()
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item", meta = (ClampMin = "0"))
	float fator_cura;
public:
	ABandagem();
	void UsarItem(AJogador *jogador = nullptr, AActor *ator = nullptr) override;
};