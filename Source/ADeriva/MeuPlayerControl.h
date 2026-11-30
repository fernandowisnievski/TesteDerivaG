// Essa é a classe do controle do jogador.
#pragma once
#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "MeuPlayerControl.generated.h"

class UHUDJogador;
class UMenuPausa;
class UTelaInventario;
class UTelaMorte;
class UInputComponent;
UCLASS()
class ADERIVA_API AMeuPlayerController : public APlayerController
{
	GENERATED_BODY()
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HUD")
	TSubclassOf<UHUDJogador> classe_hub;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HUD")
	UHUDJogador *hub;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Menu")
	TSubclassOf<UMenuPausa> classe_menu_pausa;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HUD")
	UMenuPausa *menu;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventário")
	TSubclassOf<UTelaInventario> classe_tela_inventario;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HUD")
		UTelaInventario *inventario;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "TelaMorte")
	TSubclassOf<UTelaMorte> tela_morte;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HUD")
	UTelaMorte *morte;
public:
	AMeuPlayerController();
	UFUNCTION(BlueprintCallable, Category = "PlayerControler")
	void BeginPlay() override;
	UFUNCTION(BlueprintCallable, Category = "PlayerControler")
	void SetupInputComponent() override;
	UFUNCTION(BlueprintCallable, Category = "PlayerControler")
	void Pausar();
	UFUNCTION(BlueprintCallable, Category = "PlayerControler")
	void Despausar();
	UFUNCTION(BlueprintCallable, Category = "PlayerControler")
	void AbrirInventario();
	UFUNCTION(BlueprintCallable, Category = "PlayerControler")
	void FecharInventario();
	UFUNCTION(BlueprintCallable, Category = "PlayerControler")
	void MostrarTelaMorte();
	UFUNCTION(BlueprintCallable, Category = "PlayerControler")
	void UsarItem();
	UFUNCTION(BlueprintCallable, Category = "PlayerControler")
	void AtualizarHUD();
	UFUNCTION(BlueprintCallable, Category = "PlayerControler")
	void AtualizarObjetivo(const FText &novo_objetivo);
};