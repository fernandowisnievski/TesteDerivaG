// Essa é a classe do HUD do jogador.
#pragma once
#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TimerManager.h"
#include "Item.h"
#include "HUDJogador.generated.h"
class APawn;
class UCanvasPanelSlot;
class UProgressBar;
class UTextBlock;
class UBorder;
UCLASS()
class ADERIVA_API UHUDJogador : public UUserWidget {
	GENERATED_BODY()
protected:
	UPROPERTY(Transient) UProgressBar *BarraVida = nullptr;
	UPROPERTY(Transient) UProgressBar *BarraBateriaLanterna = nullptr;
	UPROPERTY(Transient) UTextBlock *texto_bateria_lanterna = nullptr;
	UPROPERTY(Transient) UTextBlock *texto_item_na_mao = nullptr;
	UPROPERTY(Transient) UTextBlock *texto_descricao_item = nullptr;
	UPROPERTY(Transient) UTextBlock *texto_interacao = nullptr;
	UPROPERTY(Transient) UTextBlock *texto_mensagem_temporaria = nullptr;
	UPROPERTY(Transient) TArray<UBorder*> elementos_mira;
	UPROPERTY(Transient) UCanvasPanelSlot *slot_interacao = nullptr;
	UPROPERTY(Transient) FText objetivo;
	UPROPERTY(Transient) TArray<AItem *> atalhos;
	FTimerHandle timer_nome_item;
	FTimerHandle timer_mensagem_temporaria;
	virtual void NativeOnInitialized() override;
	void CriarHUDNativo();
	void OcultarNomeItem();
	void OcultarMensagemTemporaria();
public:
	UHUDJogador(const FObjectInitializer &ObjectInitializer);
	UFUNCTION(BlueprintCallable, Category = "HUDJogador") void AtualizarBarraVida(APawn* Jogador);
	UFUNCTION(BlueprintCallable, Category = "HUDJogador") void AtualizarBateriaLanterna(float bateria, float bateria_maxima, bool ligada);
	UFUNCTION(BlueprintCallable, Category = "HUDJogador") void AtualizarObjetivo(const FText &novo_objetivo);
	UFUNCTION(BlueprintCallable, Category = "HUDJogador") void AtualizarAtalhos(const TArray<AItem *> &novos_atalhos);
	UFUNCTION(BlueprintCallable, Category = "HUDJogador") void AtualizarItemNaMao(AItem *item);
	UFUNCTION(BlueprintCallable, Category = "HUDJogador") void AtualizarInteracao(const FText &texto, const FVector2D &posicao_tela, bool visivel);
	UFUNCTION(BlueprintCallable, Category = "HUDJogador") void AtualizarMira(bool alvo_interativo, bool visivel);
	UFUNCTION(BlueprintCallable, Category = "HUDJogador") void MostrarMensagemTemporaria(const FText& mensagem, float duracao = 2.8f);
};
