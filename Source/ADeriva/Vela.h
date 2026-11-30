// Essa é a classe da vela.
#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Item.h"
#include "Vela.generated.h"

class AVela;
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FEstadoDaVelaAlterado, AVela *, vela_alterada, bool, bMolhada, bool, bAcesa);


UCLASS()
class ADERIVA_API AVela : public AItem {
	GENERATED_BODY()
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vela")
	bool bAcesa;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vela")
	bool bMolhada;
public:
	UPROPERTY(BlueprintAssignable, Category = "Vela")
	FEstadoDaVelaAlterado ao_estado_alterar;
	AVela();
	UFUNCTION(BlueprintCallable, Category = "Vela")
	void Acender();
	UFUNCTION(BlueprintCallable, Category = "Vela")
	void Molhar();
	UFUNCTION(BlueprintCallable, Category = "Vela")
	bool EstaMolhada() const;
	UFUNCTION(BlueprintCallable, Category = "Vela")
	bool EstaAcesa() const;
};