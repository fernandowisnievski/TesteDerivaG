// Classe dos documentos, anotações e papéis que o jogador pode ler.
#pragma once
#include "CoreMinimal.h"
#include "Item.h"
#include "Documento.generated.h"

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
	virtual void UsarItem(AJogador *jogador = nullptr, AActor *ator = nullptr) override;

	UFUNCTION(BlueprintCallable, Category = "Documento")
	void Fechar();

	UFUNCTION(BlueprintPure, Category = "Documento") FText ObterTitulo() const { return titulo.IsEmpty() ? GetClass()->GetDisplayNameText() : titulo; }
	UFUNCTION(BlueprintPure, Category = "Documento") FText ObterTexto() const { return texto; }
	UFUNCTION(BlueprintPure, Category = "Documento") UTexture2D *ObterImagem() const { return imagem; }
};