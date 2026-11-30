// Essa é a classe da espingarda do capitão.
#pragma once
#include "CoreMinimal.h"
#include "Arma.h"
#include "Espingarda.generated.h"

class AJogador;
UCLASS()
class ADERIVA_API AEspingarda : public AArma {
	GENERATED_BODY()
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Arma", meta = (ClampMin = "0", ClampMax = "4"))
	int32 municao;
public:
	AEspingarda();
	void UsarItem(AJogador *jogador = nullptr, AActor *ator = nullptr) override;
	UFUNCTION(BlueprintCallable, Category = "Arma")
	int32 QuantidadeMunicao() const;
	UFUNCTION(BlueprintCallable, Category = "Arma")
	void Recarregar();
};