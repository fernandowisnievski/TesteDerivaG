// Classe reutilizável para portas do jogo.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Porta.generated.h"

class AItem;
class AChave;
class USceneComponent;
class UStaticMeshComponent;

UCLASS()
class ADERIVA_API APorta : public AActor
{
	GENERATED_BODY()

protected:
	// Raiz fixa do ator. O pivô de rotação fica como filho desta raiz.
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Porta")
	USceneComponent* raiz_porta;

	// Componente que representa o eixo da dobradiça.
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Porta")
	USceneComponent* pivo_porta;

	// Folha da porta. Sua posição é compensada pelo deslocamento do pivô.
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Porta")
	UStaticMeshComponent* mesh;

	// Deslocamento, em coordenadas locais, entre a origem original da malha
	// e o ponto onde deve ficar a dobradiça.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Porta|Pivo", meta = (MakeEditWidget = "true"))
	FVector deslocamento_pivo;

	// Atores separados no cenário. Serão anexados à malha sem alterar
	// suas posições atuais e acompanharão a rotação da porta.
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
	// Use ângulo positivo ou negativo conforme o lado da dobradiça.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Porta|Movimento")
	FRotator rotacao_abertura;

	// Duração, em segundos, para completar a abertura ou o fechamento.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Porta|Movimento", meta = (ClampMin = "0.1"))
	float duracao_movimento;

	// Rotação original do pivô, capturada no BeginPlay.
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

	virtual void OnConstruction(const FTransform& Transform) override;
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
};
