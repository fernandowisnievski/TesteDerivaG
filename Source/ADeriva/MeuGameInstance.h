#pragma once
#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "MeuGameInstance.generated.h"

UCLASS()
class ADERIVA_API UMeuGameInstance : public UGameInstance {
	GENERATED_BODY()
public:
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Dados do Jogo")
	FText objetivo_atual;
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Dados do Jogo")
	int32 andar_atual = 0;
	UFUNCTION(BlueprintCallable, Category = "Dados do Jogo")
	void AtualizarObjetivo(const FText &novo_objetivo);
	UFUNCTION(BlueprintCallable, Category = "Dados do Jogo")
	void DefinirAndarAtual(int32 novo_andar);
	UFUNCTION(BlueprintCallable, Category = "Dados do Jogo")
	void ReiniciarProgresso();
};