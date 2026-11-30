// Essa é a classe do GameModeBase.
#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "MeuGameModeBase.generated.h"

class APawn;
class UTelaCreditos;

UCLASS()
class ADERIVA_API AMeuGameModeBase : public AGameModeBase {
	GENERATED_BODY()
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MeuGameModeBase")
	bool bJogoTerminou;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MeuGameModeBase")
	bool bAcessouTerceiroAndar;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MeuGameModeBase")
	FText objetivo;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MeuGameModeBase")
	TSubclassOf<UTelaCreditos> classe_tela_creditos;
public:
	AMeuGameModeBase();
	void BeginPlay() override;
	AActor* ChoosePlayerStart_Implementation(AController* player) override;
	UFUNCTION(BlueprintCallable, Category = "MeuGameModeBase")
	void IniciarJogo();
	UFUNCTION(BlueprintCallable, Category = "MeuGameModeBase")
	void AtualizarObjetivo(FText novo_objetivo);
	UFUNCTION(BlueprintCallable, Category = "MeuGameModeBase")
	void FimDeJogo(APawn *Jogador);
	UFUNCTION(BlueprintCallable, Category = "MeuGameModeBase")
	void RegistrarProgresso(AActor* objeto);
	UFUNCTION(BlueprintCallable, Category = "MeuGameModeBase")
	void Vitoria();
	UFUNCTION(BlueprintCallable, Category = "MeuGameModeBase")
	void MostrarCreditos();
};