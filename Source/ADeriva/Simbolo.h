// Essa é a classe de um símbolo selecionável do puzzle.
#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Simbolo.generated.h"

class ASimbolo;
class UStaticMeshComponent;
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FSimboloSelecionado, ASimbolo *, Simbolo);

UCLASS()
class ADERIVA_API ASimbolo : public AActor {
	GENERATED_BODY()
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Simbolo")
	UStaticMeshComponent *mesh;
	bool bSelecionado;
public:
	ASimbolo();
	UPROPERTY(BlueprintAssignable, Category = "Simbolo")
	FSimboloSelecionado ao_selecionar;
	UFUNCTION(BlueprintCallable, Category = "Simbolo")
	void Selecionar();
	UFUNCTION(BlueprintCallable, Category = "Simbolo")
	void Desselecionar();
};