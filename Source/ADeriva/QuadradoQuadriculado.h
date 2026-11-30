// Essa é a classe de um quadrado do chão quadriculado.
#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "QuadradoQuadriculado.generated.h"


class AQuadradoQuadriculado;
class UStaticMeshComponent;
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(
	FQuadradoPisado,
	AQuadradoQuadriculado *,Quadrado, int32, linha, int32, coluna);

UCLASS()
class ADERIVA_API AQuadradoQuadriculado : public AActor {
	GENERATED_BODY()
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Quadrado")
	UStaticMeshComponent *mesh;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Quadrado")
	int32 linha;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Quadrado")
	int32 coluna;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Quadrado")
	bool bJaPisado;
public:
	AQuadradoQuadriculado();
	UPROPERTY(BlueprintAssignable, Category = "Quadrado")
	FQuadradoPisado ao_pisarem;
	UFUNCTION(BlueprintCallable, Category = "Quadrado")
	void Pisar();
	UFUNCTION(BlueprintCallable, Category = "Quadrado")
	void Desselecionar();
	void NotifyActorBeginOverlap(AActor *ator) override;
	UFUNCTION(BlueprintPure, Category = "Quadrado")
	int32 ObterLinha() const;
	UFUNCTION(BlueprintPure, Category = "Quadrado")
	int32 ObterColuna() const;
	UFUNCTION(BlueprintCallable, Category = "Quadrado")
	void ResetarPisada();
};