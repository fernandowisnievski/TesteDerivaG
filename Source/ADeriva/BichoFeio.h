// Essa é a classe do bicho do jogo.
#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "BichoFeio.generated.h"

UCLASS()
class ADERIVA_API ABichoFeio : public ACharacter {
	GENERATED_BODY()
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BichoFeio", meta = (AllowPrivateAccess = "true"))
	float vida = 100.0f; // Tá parecendo rpg isso aqui.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BichoFeio")
	float distancia_de_perseguicao = 1500.0f;
public:
	ABichoFeio();
	UFUNCTION(BlueprintCallable, Category = "BichoFeio")
	void Perseguir(AActor *alvo);
	UFUNCTION(BlueprintCallable, Category = "BichoFeio")
	void Farejar(AActor *alvo);
	UFUNCTION(BlueprintCallable, Category = "BichoFeio")
	void Atacar(AActor *alvo);
	UFUNCTION(BlueprintCallable, Category = "BichoFeio")
	void ReceberDano(float dano_recebido);
};