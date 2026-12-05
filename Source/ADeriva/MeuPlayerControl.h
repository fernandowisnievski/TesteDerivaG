// Classe de controle do jogador.
#pragma once
#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "MeuPlayerControl.generated.h"
class APorta;
class UHUDJogador;
class UMenuPausa;
class UTelaInventario;
class UTelaMorte;
class UInputComponent;
UCLASS()
class ADERIVA_API AMeuPlayerController : public APlayerController {
	GENERATED_BODY()
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HUD") TSubclassOf<UHUDJogador> classe_hub;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HUD") UHUDJogador* hub;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Menu") TSubclassOf<UMenuPausa> classe_menu_pausa;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HUD") UMenuPausa* menu;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventário") TSubclassOf<UTelaInventario> classe_tela_inventario;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HUD") UTelaInventario* inventario;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "TelaMorte") TSubclassOf<UTelaMorte> tela_morte;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HUD") UTelaMorte* morte;
	UPROPERTY() TArray<APorta*> portas_proximas;
	UPROPERTY() TMap<APorta*, FVector> centros_trigger_portas;
	void AtualizarDicaInteracao();
public:
	AMeuPlayerController();
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void SetupInputComponent() override;
	UFUNCTION(BlueprintCallable, Category = "PlayerController") void Pausar();
	UFUNCTION(BlueprintCallable, Category = "PlayerController") void Despausar();
	UFUNCTION(BlueprintCallable, Category = "PlayerController") void AbrirInventario();
	UFUNCTION(BlueprintCallable, Category = "PlayerController") void FecharInventario();
	UFUNCTION(BlueprintCallable, Category = "PlayerController") void MostrarTelaMorte();
	UFUNCTION(BlueprintCallable, Category = "PlayerController") void UsarItem();
	UFUNCTION(BlueprintCallable, Category = "PlayerController") void AtualizarHUD();
	UFUNCTION(BlueprintCallable, Category = "PlayerController") void AtualizarBateriaLanternaHUD();
	UFUNCTION(BlueprintCallable, Category = "PlayerController") void AtualizarItemNaMaoHUD();
	UFUNCTION(BlueprintCallable, Category = "PlayerController") void AtualizarObjetivo(const FText& novo_objetivo);
	UFUNCTION(BlueprintCallable, Category = "PlayerController") void MostrarMensagemTemporaria(const FText& mensagem, float duracao = 2.8f);
	UFUNCTION(BlueprintCallable, Category = "Porta") void AdicionarPortasProximas(const TArray<APorta*>& novas_portas, const FVector& centro_trigger);
	UFUNCTION(BlueprintCallable, Category = "Porta") void RemoverPortasProximas(const TArray<APorta*>& portas_a_remover);
	UFUNCTION(BlueprintCallable, Category = "PlayerController") void InteragirComPorta();
};
