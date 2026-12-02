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

	// Referência à instância exata da chave que destranca esta porta.
	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "Porta|Fechadura")
	AChave* chave;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Porta|Fechadura")
	bool bTrancada;

	// Rotação local aplicada quando a porta abre.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Porta|Movimento")
	FRotator rotacao_abertura;

	bool bPortaAberta;

public:
	APorta();

	UFUNCTION(BlueprintCallable, Category = "Porta")
	void Abrir(AItem* item_segurado);

	UFUNCTION(BlueprintPure, Category = "Porta")
	bool Destrancada() const;

	UFUNCTION(BlueprintPure, Category = "Porta")
	bool EstaAberta() const;

	UFUNCTION(BlueprintPure, Category = "Porta")
	bool PrecisaDeChave() const { return bTrancada; }

	virtual void BeginPlay() override;
};