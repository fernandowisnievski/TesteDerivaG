// Tela nativa do inventário do jogador.
#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Item.h"
#include "TelaInventario.generated.h"

class ADocumento;
class AVisualizadorItemInventario;
class UInventario;
class UBorder;
class UButton;
class UHorizontalBoxSlot;
class UImage;
class USizeBox;
class UTextureRenderTarget2D;
class UTextBlock;
class UVerticalBox;
class UWrapBox;

UCLASS()
class ADERIVA_API UTelaInventario : public UUserWidget {
	GENERATED_BODY()

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Inventário")
	UInventario *inventario;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Inventário")
	ADocumento *documento_aberto;

	UPROPERTY(Transient) AItem *item_selecionado = nullptr;
	UPROPERTY(Transient) ADocumento *documento_selecionado = nullptr;
	UPROPERTY(Transient) bool bAbaDocumentos = false;
	UPROPERTY(Transient) UButton *botao_aba_itens = nullptr;
	UPROPERTY(Transient) UButton *botao_aba_documentos = nullptr;
	UPROPERTY(Transient) UTextBlock *titulo_lista = nullptr;
	UPROPERTY(Transient) UImage *imagem_documento = nullptr;
	UPROPERTY(Transient) USizeBox *moldura_previa_item = nullptr;
	UPROPERTY(Transient) USizeBox *moldura_imagem_documento = nullptr;

	UPROPERTY(Transient)
	UWrapBox *lista_itens = nullptr;

	UPROPERTY(Transient)
	UTextBlock *texto_nome_item = nullptr;

	UPROPERTY(Transient)
	UTextBlock *texto_descricao_item = nullptr;

	UPROPERTY(Transient)
	UTextBlock *texto_estado_item = nullptr;

	UPROPERTY(Transient)
	UTextBlock *texto_lista_vazia = nullptr;

	UPROPERTY(Transient)
	UBorder *painel_detalhes = nullptr;

	UPROPERTY(Transient)
	UHorizontalBoxSlot *slot_lista_itens = nullptr;

	UPROPERTY(Transient)
	UHorizontalBoxSlot *slot_painel_detalhes = nullptr;

	UPROPERTY(Transient)
	UButton *botao_equipar = nullptr;

	UPROPERTY(Transient)
	UTextBlock *texto_botao_equipar = nullptr;

	UPROPERTY(Transient)
	UImage *imagem_previa_item = nullptr;

	UPROPERTY(Transient)
	UTextureRenderTarget2D *render_target_previa = nullptr;

	UPROPERTY(Transient)
	AVisualizadorItemInventario *visualizador_item = nullptr;

	virtual void NativeOnInitialized() override;
	void CriarInterfaceNativa();
	void AtualizarDetalhes();
	void AtualizarListaAtual();
	void SelecionarAba(bool documentos_ativos);

	UFUNCTION() void AoClicarAbaItens();
	UFUNCTION() void AoClicarAbaDocumentos();
	void AtualizarPrevia3D(AItem *item);

	UFUNCTION()
	void EquiparItemSelecionado();

	UFUNCTION()
	void FecharPelaInterface();

public:
	UTelaInventario(const FObjectInitializer &object_initializer);

	UFUNCTION(BlueprintCallable, Category = "Inventário")
	void AbrirInventario(UInventario *inventario_atual);

	UFUNCTION(BlueprintCallable, Category = "Inventário")
	void FecharInventario();

	UFUNCTION(BlueprintCallable, Category = "Inventário")
	void AbrirDocumento(ADocumento *documento);

	UFUNCTION(BlueprintCallable, Category = "Inventário")
	void FecharDocumento();

	UFUNCTION(BlueprintCallable, Category = "Inventário")
	TArray<AItem *> ObterItens() const;

	UFUNCTION(BlueprintCallable, Category = "Inventário")
	void SelecionarItem(AItem *item);
	UFUNCTION(BlueprintCallable, Category = "Inventário|Documentos") void SelecionarDocumento(ADocumento *documento);
};
