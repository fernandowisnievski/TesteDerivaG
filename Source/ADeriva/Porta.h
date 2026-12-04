// Classe reutilizável para portas do jogo.
#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Porta.generated.h"
class AItem;
class AChave;
class UInventario;
class USceneComponent;
class UStaticMeshComponent;
UCLASS()
class ADERIVA_API APorta : public AActor {
	GENERATED_BODY()
protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Porta") USceneComponent* raiz_porta;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Porta") USceneComponent* pivo_porta;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Porta") UStaticMeshComponent* mesh;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Porta|Pivo", meta = (MakeEditWidget = "true")) FVector deslocamento_pivo;
	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "Porta|Componentes") AActor* trinco;
	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "Porta|Componentes") AActor* macaneta;
	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "Porta|Fechadura") AChave* chave;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Porta|Fechadura") bool bTrancada;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Porta|Movimento") FRotator rotacao_abertura;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Porta|Movimento", meta = (ClampMin = "0.1")) float duracao_movimento;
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
	UFUNCTION(BlueprintCallable, Category = "Porta") void Abrir(AItem* item_segurado);
	UFUNCTION(BlueprintCallable, Category = "Porta") void AbrirComInventario(UInventario* inventario_jogador);
	UFUNCTION(BlueprintCallable, Category = "Porta") void Fechar();
	UFUNCTION(BlueprintCallable, Category = "Porta") void Interagir(AItem* item_segurado);
	UFUNCTION(BlueprintCallable, Category = "Porta") void InteragirComInventario(UInventario* inventario_jogador);
	UFUNCTION(BlueprintPure, Category = "Porta") bool PodeDestrancarComInventario(const UInventario* inventario_jogador) const;
	UFUNCTION(BlueprintPure, Category = "Porta") bool Destrancada() const;
	UFUNCTION(BlueprintPure, Category = "Porta") bool EstaAberta() const;
	UFUNCTION(BlueprintPure, Category = "Porta") FVector ObterCentroVisual() const;
	UFUNCTION(BlueprintPure, Category = "Porta") bool PrecisaDeChave() const { return bTrancada; }
	virtual void OnConstruction(const FTransform& Transform) override;
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
};
