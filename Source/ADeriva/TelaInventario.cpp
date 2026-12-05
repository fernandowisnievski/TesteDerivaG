// Implementação da interface do inventário.
#include "TelaInventario.h"
#include "Garrafa.h"

#include "Blueprint/WidgetTree.h"
#include "Components/Border.h"
#include "Components/Button.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/HorizontalBox.h"
#include "Components/HorizontalBoxSlot.h"
#include "Components/Image.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/ScrollBox.h"
#include "Components/SizeBox.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Components/VerticalBoxSlot.h"
#include "Components/WrapBox.h"
#include "Engine/TextureRenderTarget2D.h"
#include "Engine/World.h"
#include "Inventario.h"
#include "ItemInventarioEntrada.h"
#include "DocumentoInventarioEntrada.h"
#include "MeuPlayerControl.h"
#include "Jogador.h"
#include "Pilha.h"
#include "VisualizadorItemInventario.h"
#include "Documento.h"

UTelaInventario::UTelaInventario(const FObjectInitializer &object_initializer)
	: Super(object_initializer) {
	inventario = nullptr;
	documento_aberto = nullptr;
}

void UTelaInventario::NativeOnInitialized() {
	Super::NativeOnInitialized();
	CriarInterfaceNativa();
}

void UTelaInventario::CriarInterfaceNativa() {
	if (!WidgetTree || WidgetTree->RootWidget)
		return;

	UCanvasPanel *canvas = WidgetTree->ConstructWidget<UCanvasPanel>(UCanvasPanel::StaticClass(), TEXT("CanvasInventario"));
	if (!canvas)
		return;
	WidgetTree->RootWidget = canvas;

	UBorder *fundo = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass(), TEXT("FundoEscuro"));
	if (fundo) {
		UCanvasPanelSlot *slot_fundo = canvas->AddChildToCanvas(fundo);
		if (slot_fundo) {
			slot_fundo->SetAnchors(FAnchors(0.0f, 0.0f, 1.0f, 1.0f));
			slot_fundo->SetOffsets(FMargin(0.0f));
		}
		fundo->SetBrushColor(FLinearColor(0.008f, 0.012f, 0.016f, 0.58f));
	}

	UBorder *painel = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass(), TEXT("PainelInventario"));
	if (!painel)
		return;
	UCanvasPanelSlot *slot_painel = canvas->AddChildToCanvas(painel);
	if (slot_painel) {
		slot_painel->SetAnchors(FAnchors(0.20f, 0.18f, 0.80f, 0.82f));
		slot_painel->SetOffsets(FMargin(0.0f));
	}
	painel->SetPadding(FMargin(26.0f));
	painel->SetBrushColor(FLinearColor(0.025f, 0.035f, 0.042f, 0.84f));

	UVerticalBox *conteudo = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass(), TEXT("ConteudoInventario"));
	painel->SetContent(conteudo);

	UTextBlock *titulo = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("TituloInventario"));
	titulo->SetText(FText::FromString(TEXT("INVENTÁRIO")));
	titulo->SetColorAndOpacity(FSlateColor(FLinearColor(0.92f, 0.83f, 0.62f, 1.0f)));
	titulo->SetJustification(ETextJustify::Center);
	conteudo->AddChildToVerticalBox(titulo);

	UTextBlock *subtitulo = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("SubtituloInventario"));
	subtitulo->SetText(FText::FromString(TEXT("Selecione um item para consultar seus detalhes.")));
	subtitulo->SetColorAndOpacity(FSlateColor(FLinearColor(0.63f, 0.68f, 0.68f, 1.0f)));
	subtitulo->SetJustification(ETextJustify::Center);
	conteudo->AddChildToVerticalBox(subtitulo);

	UHorizontalBox *colunas = WidgetTree->ConstructWidget<UHorizontalBox>(UHorizontalBox::StaticClass(), TEXT("ColunasInventario"));
	UVerticalBoxSlot *slot_colunas = conteudo->AddChildToVerticalBox(colunas);
	if (slot_colunas) {
		slot_colunas->SetSize(FSlateChildSize(ESlateSizeRule::Fill));
		slot_colunas->SetPadding(FMargin(0.0f, 22.0f, 0.0f, 18.0f));
	}

	UBorder *painel_lista = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass(), TEXT("PainelListaItens"));
	painel_lista->SetPadding(FMargin(14.0f));
	painel_lista->SetBrushColor(FLinearColor(0.045f, 0.058f, 0.064f, 0.88f));
	slot_lista_itens = colunas->AddChildToHorizontalBox(painel_lista);
	if (slot_lista_itens) {
		FSlateChildSize tamanho_lista(ESlateSizeRule::Fill);
		tamanho_lista.Value = 1.0f;
		slot_lista_itens->SetSize(tamanho_lista);
		slot_lista_itens->SetPadding(FMargin(0.0f, 0.0f, 10.0f, 0.0f));
	}

	UVerticalBox *conteudo_lista = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass(), TEXT("ConteudoLista"));
	painel_lista->SetContent(conteudo_lista);

	titulo_lista = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("TituloLista"));
	titulo_lista->SetText(FText::FromString(TEXT("ITENS COLETADOS")));
	titulo_lista->SetColorAndOpacity(FSlateColor(FLinearColor(0.82f, 0.85f, 0.82f, 1.0f)));
	conteudo_lista->AddChildToVerticalBox(titulo_lista);

	UHorizontalBox *abas = WidgetTree->ConstructWidget<UHorizontalBox>(UHorizontalBox::StaticClass(), TEXT("AbasInventario"));
	conteudo_lista->AddChildToVerticalBox(abas);
	botao_aba_itens = WidgetTree->ConstructWidget<UButton>(UButton::StaticClass(), TEXT("AbaItens"));
	botao_aba_documentos = WidgetTree->ConstructWidget<UButton>(UButton::StaticClass(), TEXT("AbaDocumentos"));
	UTextBlock *texto_aba_itens = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("TextoAbaItens"));
	UTextBlock *texto_aba_documentos = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("TextoAbaDocumentos"));
	texto_aba_itens->SetText(FText::FromString(TEXT("ITENS")));
	texto_aba_documentos->SetText(FText::FromString(TEXT("DOCUMENTOS")));
	texto_aba_itens->SetJustification(ETextJustify::Center);
	texto_aba_documentos->SetJustification(ETextJustify::Center);
	botao_aba_itens->SetContent(texto_aba_itens);
	botao_aba_documentos->SetContent(texto_aba_documentos);
	botao_aba_itens->OnClicked.AddDynamic(this, &UTelaInventario::AoClicarAbaItens);
	botao_aba_documentos->OnClicked.AddDynamic(this, &UTelaInventario::AoClicarAbaDocumentos);
	abas->AddChildToHorizontalBox(botao_aba_itens);
	abas->AddChildToHorizontalBox(botao_aba_documentos);

	texto_lista_vazia = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("ListaVazia"));
	texto_lista_vazia->SetText(FText::FromString(TEXT("Nenhum item coletado.")));
	texto_lista_vazia->SetColorAndOpacity(FSlateColor(FLinearColor(0.62f, 0.66f, 0.66f, 1.0f)));
	conteudo_lista->AddChildToVerticalBox(texto_lista_vazia);

	UScrollBox *rolagem = WidgetTree->ConstructWidget<UScrollBox>(UScrollBox::StaticClass(), TEXT("RolagemItens"));
	conteudo_lista->AddChildToVerticalBox(rolagem);
	lista_itens = WidgetTree->ConstructWidget<UWrapBox>(UWrapBox::StaticClass(), TEXT("ListaItens"));
	lista_itens->SetInnerSlotPadding(FVector2D(6.0f, 6.0f));
	rolagem->AddChild(lista_itens);

	painel_detalhes = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass(), TEXT("PainelDetalhes"));
	painel_detalhes->SetPadding(FMargin(22.0f));
	painel_detalhes->SetBrushColor(FLinearColor(0.04f, 0.05f, 0.055f, 0.88f));
	slot_painel_detalhes = colunas->AddChildToHorizontalBox(painel_detalhes);
	if (slot_painel_detalhes) {
		FSlateChildSize tamanho_detalhes(ESlateSizeRule::Fill);
		tamanho_detalhes.Value = 4.0f;
		slot_painel_detalhes->SetSize(tamanho_detalhes);
		slot_painel_detalhes->SetPadding(FMargin(10.0f, 0.0f, 0.0f, 0.0f));
	}
	painel_detalhes->SetVisibility(ESlateVisibility::Collapsed);

	UVerticalBox *conteudo_detalhes = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass(), TEXT("ConteudoDetalhes"));
	painel_detalhes->SetContent(conteudo_detalhes);

	UTextBlock *rotulo_detalhes = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("RotuloDetalhes"));
	rotulo_detalhes->SetText(FText::FromString(TEXT("DETALHES DO ITEM")));
	rotulo_detalhes->SetColorAndOpacity(FSlateColor(FLinearColor(0.82f, 0.85f, 0.82f, 1.0f)));
	conteudo_detalhes->AddChildToVerticalBox(rotulo_detalhes);

	render_target_previa = NewObject<UTextureRenderTarget2D>(this, TEXT("RenderTargetPreviaItem"));
	render_target_previa->RenderTargetFormat = RTF_RGBA8;
	render_target_previa->ClearColor = FLinearColor(0.025f, 0.032f, 0.035f, 1.0f);
	render_target_previa->InitAutoFormat(512, 512);
	render_target_previa->UpdateResourceImmediate(true);

	moldura_previa_item = WidgetTree->ConstructWidget<USizeBox>(USizeBox::StaticClass(), TEXT("MolduraPrevia3D"));
	moldura_previa_item->SetWidthOverride(220.0f);
	moldura_previa_item->SetHeightOverride(220.0f);
	imagem_previa_item = WidgetTree->ConstructWidget<UImage>(UImage::StaticClass(), TEXT("Previa3DItem"));
	FSlateBrush pincel_previa;
	pincel_previa.SetResourceObject(render_target_previa);
	pincel_previa.ImageSize = FVector2D(512.0f, 512.0f);
	imagem_previa_item->SetBrush(pincel_previa);
	moldura_previa_item->SetContent(imagem_previa_item);
	UVerticalBoxSlot *slot_previa = conteudo_detalhes->AddChildToVerticalBox(moldura_previa_item);
	if (slot_previa) {
		slot_previa->SetHorizontalAlignment(HAlign_Center);
		slot_previa->SetPadding(FMargin(0.0f, 12.0f, 0.0f, 16.0f));
	}

	moldura_imagem_documento = WidgetTree->ConstructWidget<USizeBox>(USizeBox::StaticClass(), TEXT("MolduraImagemDocumento"));
	moldura_imagem_documento->SetWidthOverride(320.0f);
	moldura_imagem_documento->SetHeightOverride(220.0f);
	imagem_documento = WidgetTree->ConstructWidget<UImage>(UImage::StaticClass(), TEXT("ImagemDocumento"));
	moldura_imagem_documento->SetContent(imagem_documento);
	UVerticalBoxSlot *slot_imagem_documento = conteudo_detalhes->AddChildToVerticalBox(moldura_imagem_documento);
	if (slot_imagem_documento) slot_imagem_documento->SetHorizontalAlignment(HAlign_Center);
	imagem_documento->SetVisibility(ESlateVisibility::Collapsed);

	texto_nome_item = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("NomeItemSelecionado"));
	texto_nome_item->SetText(FText::FromString(TEXT("Nenhum item selecionado")));
	texto_nome_item->SetColorAndOpacity(FSlateColor(FLinearColor(0.94f, 0.84f, 0.62f, 1.0f)));
	conteudo_detalhes->AddChildToVerticalBox(texto_nome_item);

	texto_descricao_item = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("DescricaoItemSelecionado"));
	texto_descricao_item->SetText(FText::FromString(TEXT("Selecione um item na lista para ver sua descrição.")));
	texto_descricao_item->SetColorAndOpacity(FSlateColor(FLinearColor(0.78f, 0.81f, 0.79f, 1.0f)));
	texto_descricao_item->SetAutoWrapText(true);
	UVerticalBoxSlot *slot_descricao = conteudo_detalhes->AddChildToVerticalBox(texto_descricao_item);
	if (slot_descricao)
		slot_descricao->SetPadding(FMargin(0.0f, 14.0f, 0.0f, 14.0f));

	texto_estado_item = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("EstadoItem"));
	texto_estado_item->SetColorAndOpacity(FSlateColor(FLinearColor(0.62f, 0.72f, 0.65f, 1.0f)));
	conteudo_detalhes->AddChildToVerticalBox(texto_estado_item);

	UHorizontalBox *botoes = WidgetTree->ConstructWidget<UHorizontalBox>(UHorizontalBox::StaticClass(), TEXT("BotoesInventario"));
	UVerticalBoxSlot *slot_botoes = conteudo->AddChildToVerticalBox(botoes);
	if (slot_botoes)
		slot_botoes->SetHorizontalAlignment(HAlign_Right);

	botao_equipar = WidgetTree->ConstructWidget<UButton>(UButton::StaticClass(), TEXT("BotaoEquipar"));
	botao_equipar->SetVisibility(ESlateVisibility::Collapsed);
	botao_equipar->SetBackgroundColor(FLinearColor(0.24f, 0.31f, 0.25f, 1.0f));
	botao_equipar->OnClicked.AddDynamic(this, &UTelaInventario::EquiparItemSelecionado);
	texto_botao_equipar = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("TextoEquipar"));
	texto_botao_equipar->SetText(FText::FromString(TEXT("Equipar item")));
	texto_botao_equipar->SetColorAndOpacity(FSlateColor(FLinearColor::White));
	texto_botao_equipar->SetJustification(ETextJustify::Center);
	botao_equipar->SetContent(texto_botao_equipar);
	botoes->AddChildToHorizontalBox(botao_equipar);
}

void UTelaInventario::AbrirInventario(UInventario *inventario_atual) {
	inventario = inventario_atual;
	documento_aberto = nullptr;
	item_selecionado = nullptr;
	documento_selecionado = nullptr;
	SelecionarAba(false);
}

void UTelaInventario::AoClicarAbaItens() { SelecionarAba(false); }
void UTelaInventario::AoClicarAbaDocumentos() { SelecionarAba(true); }

void UTelaInventario::SelecionarAba(bool documentos_ativos) {
	bAbaDocumentos = documentos_ativos;
	item_selecionado = nullptr;
	documento_selecionado = nullptr;
	AtualizarListaAtual();
	AtualizarDetalhes();
}

void UTelaInventario::AtualizarListaAtual() {
	if (!lista_itens) return;
	lista_itens->ClearChildren();
	if (!IsValid(inventario)) {
		if (texto_lista_vazia) {
			texto_lista_vazia->SetText(FText::FromString(TEXT("Inventário indisponível.")));
			texto_lista_vazia->SetVisibility(ESlateVisibility::Visible);
		}
		return;
	}

	if (titulo_lista)
		titulo_lista->SetText(FText::FromString(bAbaDocumentos ? TEXT("DOCUMENTOS ENCONTRADOS") : TEXT("ITENS COLETADOS")));
	if (botao_aba_itens)
		botao_aba_itens->SetBackgroundColor(bAbaDocumentos ? FLinearColor(0.10f, 0.12f, 0.13f, 1.0f) : FLinearColor(0.24f, 0.31f, 0.25f, 1.0f));
	if (botao_aba_documentos)
		botao_aba_documentos->SetBackgroundColor(bAbaDocumentos ? FLinearColor(0.24f, 0.31f, 0.25f, 1.0f) : FLinearColor(0.10f, 0.12f, 0.13f, 1.0f));

	if (!bAbaDocumentos) {
		const TArray<AItem *> itens_atuais = inventario->ObterItens();
		if (texto_lista_vazia) {
			texto_lista_vazia->SetText(FText::FromString(TEXT("Nenhum item coletado.")));
			texto_lista_vazia->SetVisibility(itens_atuais.Num() == 0 ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
		}
		for (AItem *item : itens_atuais) {
			if (!IsValid(item)) continue;
			UItemInventarioEntrada *entrada = CreateWidget<UItemInventarioEntrada>(GetOwningPlayer(), UItemInventarioEntrada::StaticClass());
			if (!entrada) continue;
			entrada->Configurar(item, this);
			lista_itens->AddChildToWrapBox(entrada);
		}
	} else {
		const TArray<ADocumento *> documentos_atuais = inventario->ObterDocumentos();
		if (texto_lista_vazia) {
			texto_lista_vazia->SetText(FText::FromString(TEXT("Nenhum documento encontrado.")));
			texto_lista_vazia->SetVisibility(documentos_atuais.Num() == 0 ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
		}
		for (ADocumento *documento : documentos_atuais) {
			if (!IsValid(documento)) continue;
			UDocumentoInventarioEntrada *entrada = CreateWidget<UDocumentoInventarioEntrada>(GetOwningPlayer(), UDocumentoInventarioEntrada::StaticClass());
			if (!entrada) continue;
			entrada->Configurar(documento, this);
			lista_itens->AddChildToWrapBox(entrada);
		}
	}
}

void UTelaInventario::FecharInventario() {
	FecharDocumento();
	inventario = nullptr;
	item_selecionado = nullptr;
	if (IsValid(visualizador_item))
		visualizador_item->SetActorHiddenInGame(true);
}

void UTelaInventario::AbrirDocumento(ADocumento *documento) {
	if (!IsValid(documento))
		return;
	FecharDocumento();
	documento_aberto = documento;
	documento_aberto->UsarItem();
}

void UTelaInventario::FecharDocumento() {
	if (IsValid(documento_aberto))
		documento_aberto->Fechar();
	documento_aberto = nullptr;
}

TArray<AItem *> UTelaInventario::ObterItens() const {
	return inventario ? inventario->ObterItens() : TArray<AItem *>();
}

void UTelaInventario::SelecionarItem(AItem *item) {
	if (!IsValid(item) || !IsValid(inventario) || !inventario->PossuiItem(item)) return;
	item_selecionado = item;
	documento_selecionado = nullptr;
	AtualizarDetalhes();
}

void UTelaInventario::SelecionarDocumento(ADocumento *documento) {
	if (!IsValid(documento) || !IsValid(inventario) || !inventario->PossuiDocumento(documento)) return;
	documento_selecionado = documento;
	item_selecionado = nullptr;
	AtualizarDetalhes();
}

void UTelaInventario::AtualizarPrevia3D(AItem *item) {
	if (!IsValid(item)) {
		if (IsValid(visualizador_item))
			visualizador_item->SetActorHiddenInGame(true);
		return;
	}

	USkeletalMeshComponent *malha_esqueletica = nullptr;
	if (AGarrafa *garrafa = Cast<AGarrafa>(item))
		malha_esqueletica = garrafa->ObterMalhaEsqueletica();

	UStaticMeshComponent *malha_estatica = item->ObterMalhaItem();
	const bool possui_malha_esqueletica = IsValid(malha_esqueletica) && malha_esqueletica->GetSkeletalMesh();
	const bool possui_malha_estatica = IsValid(malha_estatica) && malha_estatica->GetStaticMesh();

	if (!possui_malha_esqueletica && !possui_malha_estatica) {
		if (IsValid(visualizador_item))
			visualizador_item->SetActorHiddenInGame(true);
		return;
	}

	if (!render_target_previa || !GetWorld())
		return;

	if (!IsValid(visualizador_item)) {
		FVector localizacao = FVector::ZeroVector;
		if (APlayerController *controlador = GetOwningPlayer()) {
			if (APawn *pawn = controlador->GetPawn())
				localizacao = pawn->GetActorLocation() + FVector(0.0f, 0.0f, 10000.0f);
		}
		FActorSpawnParameters parametros;
		parametros.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		visualizador_item = GetWorld()->SpawnActor<AVisualizadorItemInventario>(
			AVisualizadorItemInventario::StaticClass(), localizacao, FRotator::ZeroRotator, parametros);
	}

	if (IsValid(visualizador_item)) {
		visualizador_item->SetActorHiddenInGame(false);
		if (possui_malha_esqueletica)
			visualizador_item->Configurar(malha_esqueletica, render_target_previa);
		else
			visualizador_item->Configurar(malha_estatica, render_target_previa);
	}
}

void UTelaInventario::AtualizarDetalhes() {
	if (!texto_nome_item || !texto_descricao_item || !texto_estado_item || !botao_equipar || !texto_botao_equipar)
		return;

	const bool mostrando_documento = IsValid(documento_selecionado) && IsValid(inventario);
	const bool mostrando_item = IsValid(item_selecionado) && IsValid(inventario);
	const bool mostrar_detalhes = mostrando_documento || mostrando_item;
	if (painel_detalhes)
		painel_detalhes->SetVisibility(mostrar_detalhes ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
	if (botao_equipar)
		botao_equipar->SetVisibility(mostrar_detalhes ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
	if (slot_lista_itens) {
		FSlateChildSize tamanho_lista(ESlateSizeRule::Fill);
		tamanho_lista.Value = mostrar_detalhes ? 6.0f : 1.0f;
		slot_lista_itens->SetSize(tamanho_lista);
	}
	if (slot_painel_detalhes) {
		FSlateChildSize tamanho_detalhes(ESlateSizeRule::Fill);
		tamanho_detalhes.Value = 4.0f;
		slot_painel_detalhes->SetSize(tamanho_detalhes);
	}

	if (!mostrar_detalhes) {
		if (moldura_imagem_documento) moldura_imagem_documento->SetVisibility(ESlateVisibility::Collapsed);
		if (moldura_previa_item) moldura_previa_item->SetVisibility(ESlateVisibility::Visible);
		AtualizarPrevia3D(nullptr);
		texto_nome_item->SetText(FText::FromString(TEXT("Nenhum item selecionado")));
		texto_descricao_item->SetText(FText::FromString(TEXT("Selecione um item na lista para ver sua descrição.")));
		texto_estado_item->SetText(FText::GetEmpty());
		texto_botao_equipar->SetText(FText::FromString(TEXT("Equipar item")));
		botao_equipar->SetIsEnabled(false);
		return;
	}

	if (mostrando_documento) {
		AtualizarPrevia3D(nullptr);
		if (moldura_previa_item) moldura_previa_item->SetVisibility(ESlateVisibility::Collapsed);
		texto_nome_item->SetText(documento_selecionado->ObterTitulo());
		texto_descricao_item->SetText(documento_selecionado->ObterTexto());
		texto_estado_item->SetText(FText::FromString(TEXT("Documento encontrado")));
		if (moldura_imagem_documento) {
			if (documento_selecionado->ObterImagem()) {
				imagem_documento->SetBrushFromTexture(documento_selecionado->ObterImagem());
				imagem_documento->SetVisibility(ESlateVisibility::Visible);
				moldura_imagem_documento->SetVisibility(ESlateVisibility::Visible);
			} else moldura_imagem_documento->SetVisibility(ESlateVisibility::Collapsed);
		}
		botao_equipar->SetVisibility(ESlateVisibility::Collapsed);
		return;
	}
	if (moldura_imagem_documento) moldura_imagem_documento->SetVisibility(ESlateVisibility::Collapsed);
	if (moldura_previa_item) moldura_previa_item->SetVisibility(ESlateVisibility::Visible);
	AtualizarPrevia3D(item_selecionado);
	texto_nome_item->SetText(item_selecionado->ObterNomeItem());
	const FText descricao = item_selecionado->ObterDescricaoItem();
	texto_descricao_item->SetText(descricao.IsEmpty()
		? FText::FromString(TEXT("Nenhuma descrição disponível para este item."))
		: descricao);

	botao_equipar->SetVisibility(ESlateVisibility::Visible);
	const bool esta_na_mao = inventario->ObterItemNaMao() == item_selecionado;
	if (Cast<APilha>(item_selecionado)) {
		AJogador *jogador = Cast<AJogador>(GetOwningPlayer() ? GetOwningPlayer()->GetPawn() : nullptr);
		const bool pode_recarregar = IsValid(jogador) && jogador->PodeRecarregarLanterna();
		texto_estado_item->SetText(FText::FromString(TEXT("Pilha para recarregar a lanterna")));
		texto_botao_equipar->SetText(FText::FromString(TEXT("Recarregar lanterna")));
		botao_equipar->SetIsEnabled(pode_recarregar);
		return;
	}
	texto_estado_item->SetText(esta_na_mao
		? FText::FromString(TEXT("Item atualmente equipado"))
		: FText::FromString(TEXT("Guardado no inventário")));
	const bool pode_equipar = item_selecionado->PodeEquiparNaMao();
	texto_botao_equipar->SetText(pode_equipar
		? FText::FromString(TEXT("Equipar item"))
		: FText::FromString(TEXT("Não é necessário equipar")));
	botao_equipar->SetIsEnabled(pode_equipar && !esta_na_mao);
}

void UTelaInventario::EquiparItemSelecionado() {
	if (!IsValid(item_selecionado) || !IsValid(inventario)) return;
	if (APilha *pilha = Cast<APilha>(item_selecionado)) {
		AJogador *jogador = Cast<AJogador>(GetOwningPlayer() ? GetOwningPlayer()->GetPawn() : nullptr);
		if (!IsValid(jogador) || !jogador->RecarregarLanterna()) return;
		inventario->RemoverItem(pilha);
		pilha->Destroy();
		AbrirInventario(inventario);
		return;
	}
	inventario->TrocarItemMao(item_selecionado);
	AtualizarDetalhes();
}

void UTelaInventario::FecharPelaInterface() {
	if (AMeuPlayerController *controlador = Cast<AMeuPlayerController>(GetOwningPlayer()))
		controlador->FecharInventario();
}
