// Classe dos documentos, anotações, papéis e placas do cenário.
#pragma once
#include "CoreMinimal.h"
#include "Item.h"
#include "Documento.generated.h"

class AJogador;
class UTexture2D;
class UInterfaceDocumento;
class UWidgetComponent;
class UFont;
class UTextoMundo;

UCLASS()
class ADERIVA_API ADocumento : public AItem {
	GENERATED_BODY()
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Documento|Conteúdo")
	FText titulo;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Documento|Conteúdo", meta = (MultiLine = "true"))
	FText texto;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Documento|Conteúdo")
	UTexture2D *imagem;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Documento|Comportamento")
	bool bColetavel = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Documento|Aparência")
	UFont* fonte_escrita;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Documento|Aparência", meta = (ClampMin = "8", ClampMax = "96"))
	int32 tamanho_fonte = 24;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Documento|Aparência")
	FLinearColor cor_escrita = FLinearColor(0.08f, 0.045f, 0.025f, 1.0f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Documento|Aparência")
	bool bTextoCentralizado = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Documento|Aparência")
	FVector deslocamento_texto = FVector(0.0f, 0.0f, 2.0f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Documento|Aparência")
	FRotator rotacao_texto = FRotator::ZeroRotator;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Documento|Aparência")
	FVector2D tamanho_area_texto = FVector2D(512.0f, 512.0f);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Documento|Aparência")
	UWidgetComponent* componente_texto;

	UPROPERTY()
	UInterfaceDocumento *interface_aberta;

	void AtualizarTextoNoMundo();

public:
	ADocumento();
	virtual void OnConstruction(const FTransform& Transform) override;
	virtual void BeginPlay() override;
	virtual void UsarItem(AJogador *jogador = nullptr, AActor *ator = nullptr) override;

	UFUNCTION(BlueprintCallable, Category = "Documento")
	void Fechar();

	UFUNCTION(BlueprintPure, Category = "Documento")
	bool PodeSerColetado() const { return bColetavel; }

	UFUNCTION(BlueprintPure, Category = "Documento")
	FText ObterTitulo() const { return titulo.IsEmpty() ? GetClass()->GetDisplayNameText() : titulo; }

	UFUNCTION(BlueprintPure, Category = "Documento")
	FText ObterTexto() const { return texto; }

	UFUNCTION(BlueprintPure, Category = "Documento")
	UTexture2D *ObterImagem() const { return imagem; }
};
