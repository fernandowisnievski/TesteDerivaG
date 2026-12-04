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
	FName socket_mao_item = TEXT("GripPoint");

public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Lanterna", meta = (ClampMin = "0.0"))
	float consumo_bateria_por_segundo = 0.2f;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Lanterna")
	float bateria_lanterna = 100.0f;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Lanterna")
	float bateria_lanterna_maxima = 100.0f;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Lanterna")
	bool bLanternaLigada = false;

	AJogador();
	virtual void Tick(float DeltaSeconds) override;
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
	UFUNCTION(BlueprintCallable, Category = "Lanterna") bool AlternarLanterna();
	UFUNCTION(BlueprintPure, Category = "Lanterna") float ObterBateriaLanterna() const { return bateria_lanterna; }
	UFUNCTION(BlueprintPure, Category = "Lanterna") float ObterBateriaLanternaMaxima() const { return bateria_lanterna_maxima; }
	UFUNCTION(BlueprintPure, Category = "Lanterna") bool EstaLanternaLigada() const { return bLanternaLigada; }
	UFUNCTION(BlueprintPure, Category = "Lanterna") bool PodeRecarregarLanterna() const { return bateria_lanterna < bateria_lanterna_maxima; }
	UFUNCTION(BlueprintCallable, Category = "Lanterna") bool RecarregarLanterna();
	UFUNCTION(BlueprintImplementableEvent, Category = "Lanterna", meta = (DisplayName = "Ao esgotar bateria da lanterna")) void AoEsgotarBateriaLanterna();

	UFUNCTION(BlueprintCallable, Category = "Inventário|Apresentação")
	USceneComponent *ObterPontoAnexacaoItem() const;
	FName ObterSocketMaoItem() const { return socket_mao_item; }
};