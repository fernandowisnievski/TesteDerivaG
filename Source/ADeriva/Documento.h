// Essa é a classe dos Documentos, anotações e papéis que o jogador pode ler.
#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Item.h"
#include "documento.generated.h"

class AJogador;
class UTexture2D;
class UInterfaceDocumento;
UCLASS()
class ADERIVA_API ADocumento : public AItem {
	GENERATED_BODY()
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Documento")
	FText titulo;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Documento")
	FText texto;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Documento")
	UTexture2D *imagem;
	UPROPERTY()
	UInterfaceDocumento *interface_aberta;
public:
	ADocumento();
	void UsarItem(AJogador *jogador = nullptr, AActor *ator = nullptr) override;
	UFUNCTION(BlueprintCallable, Category = "Documento")
	void Fechar();
};