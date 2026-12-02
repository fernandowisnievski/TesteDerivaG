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

	// Rotação local aplicada quando a porta abre.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Porta|Movimento")
	FRotator rotacao_abertura;

	// Duração, em segundos, para completar a abertura ou o fechamento.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Porta|Movimento", meta = (ClampMin = "0.1"))
	float duracao_movimento;

	// Rotação original da porta, capturada no BeginPlay.
	FRotator rotacao_fechada;

	bool bPortaAberta;
	bool bEmMovimento;
	bool bDestinoAberto;
	float tempo_movimento;
	FQuat rotacao_inicio_movimento;
	FQuat rotacao_alvo_movimento;

	void PrepararAcessorio(AActor* acessorio);
	void IniciarMovimento(bool abrir);

public:
	APorta();

	UFUNCTION(BlueprintCallable, Category = "Porta")
	void Abrir(AItem* item_segurado);

	UFUNCTION(BlueprintCallable, Category = "Porta")
	void Fechar();

	UFUNCTION(BlueprintCallable, Category = "Porta")
	void Interagir(AItem* item_segurado);

	UFUNCTION(BlueprintPure, Category = "Porta")
	bool Destrancada() const;

	UFUNCTION(BlueprintPure, Category = "Porta")
	bool EstaAberta() const;

	UFUNCTION(BlueprintPure, Category = "Porta")
	bool PrecisaDeChave() const { return bTrancada; }

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
};
