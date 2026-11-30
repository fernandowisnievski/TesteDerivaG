// Essa é a classe do HUD do jogador.
#pragma once
#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Item.h"
#include "HUDJogador.generated.h"

class APawn;
// Por enquanto vai ter barra de progresso, mas eu pensei em outra ideia.
class UProgressBar;
class UTextBlock;

UCLASS()
class ADERIVA_API UHUDJogador : public UUserWidget {
	GENERATED_BODY()
protected:
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	UProgressBar *BarraVida;
	UPROPERTY(BlueprintReadOnly, meta = (BindWidgetOptional))
	UTextBlock *texto_objetivo;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HUDJogador")
	FText objetivo;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HUDJogador")
	TArray<AItem *> atalhos;
public:
	UHUDJogador(const FObjectInitializer &ObjectInitializer);
	UFUNCTION(BlueprintCallable, Category = "HUDJogador")
	void AtualizarBarraVida(APawn* Jogador);
	UFUNCTION(BlueprintCallable, Category = "HUDJogador")
	void AtualizarObjetivo(const FText &novo_objetivo);
	UFUNCTION(BlueprintCallable, Category = "HUDJogador")
	void AtualizarAtalhos(const TArray<AItem *> &novos_atalhos);
};