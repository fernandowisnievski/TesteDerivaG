// Classe reutilizável para portas do jogo.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Porta.generated.h"

class AItem;
class AChave;
class UStaticMeshComponent;

UCLASS()
class ADERIVA_API APorta : public AActor
{
	GENERATED_BODY()

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Porta")
	UStaticMeshComponent* mesh;

	// Atores separados no cenário. Serão anexados à porta sem alterar
	// suas posições atuais e acompanharão sua rotação.
	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "Porta|Componentes")
	AActor* trinco;

	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "Porta|Componentes")
	AActor* macaneta;

	// Referência à instância exata da chave que destranca esta porta.
	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "Porta|Fechadura")
	AChave* chave;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Porta|Fechadura")
	bool bTrancada;

	// Rotação local aplicada quando a porta abre. Ajuste o sinal do yaw
	// no Details caso esta porta precise abrir para o lado oposto.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Porta|Movimento")
	FRotator rotacao_abertura;

	// Rotação original da malha, capturada no BeginPlay.
	FRotator rotacao_fechada;

	bool bPortaAberta;

	void PrepararAcessorio(AActor* acessorio);

public:
	APorta();

	// Abre a porta. Se estiver trancada, exige a chave configurada.
	UFUNCTION(BlueprintCallable, Category = "Porta")
	void Abrir(AItem* item_segurado);

	// Fecha a porta sem exigir a chave novamente.
	UFUNCTION(BlueprintCallable, Category = "Porta")
	void Fechar();

	// Alterna entre abrir e fechar. É o método usado pela interação do jogador.
	UFUNCTION(BlueprintCallable, Category = "Porta")
	void Interagir(AItem* item_segurado);

	UFUNCTION(BlueprintPure, Category = "Porta")
	bool Destrancada() const;

	UFUNCTION(BlueprintPure, Category = "Porta")
	bool EstaAberta() const;

	UFUNCTION(BlueprintPure, Category = "Porta")
	bool PrecisaDeChave() const { return bTrancada; }

	virtual void BeginPlay() override;
};
