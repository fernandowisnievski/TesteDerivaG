// Essa é a classe do HUD do jogador.
#pragma once
#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Item.h"
#include "HUDJogador.generated.h"

class APawn;
class UProgressBar;
class UTextBlock;

UCLASS()
class ADERIVA_API UHUDJogador : public UUserWidget {
	GENERATED_BODY()
protected:
	UPROPERTY(Transient)
	UProgressBar *BarraVida = nullptr;
	UPROPERTY(Transient)
	UTextBlock *texto_objetivo = nullptr;
	UPROPERTY(Transient)
	UTextBlock *texto_item_na_mao = nullptr;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HUDJogador")
	FText objetivo;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HUDJogador")
	TArray<AItem *> atalhos;

	virtual void NativeOnInitialized() override;
	void CriarHUDNativo();
public:
	UHUDJogador(const FObjectInitializer &ObjectInitializer);
	UFUNCTION(BlueprintCallable, Category = "HUDJogador")
	void AtualizarBarraVida(APawn* Jogador);
	UFUNCTION(BlueprintCallable, Category = "HUDJogador")
	void AtualizarObjetivo(const FText &novo_objetivo);
	UFUNCTION(BlueprintCallable, Category = "HUDJogador")
	void AtualizarAtalhos(const TArray<AItem *> &novos_atalhos);
	UFUNCTION(BlueprintCallable, Category = "HUDJogador")
	void AtualizarItemNaMao(AItem *item);
};
