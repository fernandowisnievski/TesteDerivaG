// Essa é a classe dos pratos, que o jogador leva pra cozinha pra lavar e também pode jogar pra despistar o bicho.
#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Item.h"
#include "Prato.generated.h"

class UMaterialInterface;
class AJogador;
UCLASS()
class ADERIVA_API APrato : public AItem {
	GENERATED_BODY()
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Prato")
	bool bLimpo;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Prato")
	UMaterialInterface *material_limpo;
public:
	APrato();
	void UsarItem(AJogador *jogador = nullptr, AActor *ator = nullptr) override;
	bool Limpar();
};