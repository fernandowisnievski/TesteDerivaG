// Essa é a classe do personagem do jogador.
#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Jogador.generated.h"

class UInventario;
class USceneComponent;

UCLASS()
class ADERIVA_API AJogador : public ACharacter {
	GENERATED_BODY()
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Jogador")
	float vida;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Jogador")
	float vida_maxima;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Jogador")
	UInventario *inventario;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Inventário|Apresentação")
	FName socket_mao_item = TEXT("ItemSocket");

public:
	AJogador();
	UFUNCTION(BlueprintCallable, Category = "Jogador")
	void BeginPlay() override;
	UFUNCTION(BlueprintCallable, Category = "Jogador")
	void Esconder();
	UFUNCTION(BlueprintCallable, Category = "Jogador")
	void Curar(float fator);
	UFUNCTION(BlueprintCallable, Category = "Jogador")
	void ReceberDano(float dano_recebido);
	UFUNCTION(BlueprintCallable, Category = "Jogador")
	float ObterVida() const;
	UFUNCTION(BlueprintCallable, Category = "Jogador")
	UInventario *ObterInventario() const;
	UFUNCTION(BlueprintCallable, Category = "Jogador")
	float ObterVidaMaxima() const;

	UFUNCTION(BlueprintCallable, Category = "Inventário|Apresentação")
	USceneComponent *ObterPontoAnexacaoItem() const;
	FName ObterSocketMaoItem() const { return socket_mao_item; }
};