#include "ItemInventarioEntrada.h"

#include "Blueprint/WidgetTree.h"
#include "Components/Button.h"
#include "Components/Image.h"
#include "Components/SizeBox.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Components/VerticalBoxSlot.h"
#include "Engine/TextureRenderTarget2D.h"
#include "Engine/World.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "VisualizadorItemInventario.h"
#include "TelaInventario.h"

void UItemInventarioEntrada::NativeOnInitialized() {
	Super::NativeOnInitialized();

	if (!WidgetTree || WidgetTree->RootWidget)
		return;

	botao = WidgetTree->ConstructWidget<UButton>(UButton::StaticClass(), TEXT("BotaoItem"));
	if (!botao)
		return;

	WidgetTree->RootWidget = botao;
	botao->SetBackgroundColor(FLinearColor(0.12f, 0.15f, 0.17f, 1.0f));
	botao->OnClicked.AddDynamic(this, &UItemInventarioEntrada::AoClicar);
}

void UItemInventarioEntrada::Configurar(AItem *item_atual, UTelaInventario *tela) {
	item = item_atual;
	tela_inventario = tela;

	if (!botao || !IsValid(item))
		return;

	UVerticalBox *conteudo = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass(), TEXT("ConteudoItem"));
	UImage *imagem = WidgetTree->ConstructWidget<UImage>(UImage::StaticClass(), TEXT("ImagemItem"));
	UTextBlock *nome = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("NomeItem"));
	nome->SetText(item->ObterNomeItem());
	nome->SetColorAndOpacity(FSlateColor(FLinearColor(0.90f, 0.88f, 0.80f, 1.0f)));
	nome->SetJustification(ETextJustify::Center);
	nome->SetAutoWrapText(true);

	USizeBox *tamanho_imagem = WidgetTree->ConstructWidget<USizeBox>(USizeBox::StaticClass(), TEXT("TamanhoImagemItem"));
	tamanho_imagem->SetWidthOverride(58.0f);
	tamanho_imagem->SetHeightOverride(58.0f);
	tamanho_imagem->SetContent(imagem);
	UVerticalBoxSlot *slot_imagem = conteudo->AddChildToVerticalBox(tamanho_imagem);
	if (slot_imagem)
		slot_imagem->SetHorizontalAlignment(HAlign_Center);

	conteudo->AddChildToVerticalBox(nome);
	USizeBox *tamanho = WidgetTree->ConstructWidget<USizeBox>(USizeBox::StaticClass(), TEXT("TamanhoEntrada"));
	tamanho->SetWidthOverride(84.0f);
	tamanho->SetHeightOverride(84.0f);
	tamanho->SetContent(conteudo);
	botao->SetContent(tamanho);

	UStaticMeshComponent *malha = item->ObterMalhaItem();
	if (!malha || !malha->GetStaticMesh() || !GetWorld())
		return;

	render_target_icone = NewObject<UTextureRenderTarget2D>(this, TEXT("RenderTargetIconeItem"));
	render_target_icone->RenderTargetFormat = RTF_RGBA8;
	render_target_icone->ClearColor = FLinearColor(0.045f, 0.058f, 0.064f, 1.0f);
	render_target_icone->InitAutoFormat(128, 128);
	render_target_icone->UpdateResourceImmediate(true);

	FVector localizacao(0.0f, 0.0f, 12000.0f);
	if (APlayerController *controlador = GetOwningPlayer()) {
		if (APawn *pawn = controlador->GetPawn())
			localizacao = pawn->GetActorLocation() + FVector(0.0f, 0.0f, 12000.0f);
	}

	FActorSpawnParameters parametros;
	parametros.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	visualizador_icone = GetWorld()->SpawnActor<AVisualizadorItemInventario>(
		AVisualizadorItemInventario::StaticClass(), localizacao, FRotator::ZeroRotator, parametros);

	if (IsValid(visualizador_icone)) {
		visualizador_icone->Configurar(malha, render_target_icone, false);
		FSlateBrush pincel;
		pincel.SetResourceObject(render_target_icone);
		pincel.ImageSize = FVector2D(128.0f, 128.0f);
		imagem->SetBrush(pincel);
	}
}

void UItemInventarioEntrada::NativeDestruct() {
	if (IsValid(visualizador_icone))
		visualizador_icone->Destroy();
	visualizador_icone = nullptr;
	render_target_icone = nullptr;
	Super::NativeDestruct();
}

void UItemInventarioEntrada::AoClicar() {
	if (IsValid(tela_inventario) && IsValid(item))
		tela_inventario->SelecionarItem(item);
}
