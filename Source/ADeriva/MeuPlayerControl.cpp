// Implementação do controller do jogador.
#include "MeuPlayerControl.h"

#include "HUDJogador.h"
#include "Inventario.h"
#include "Item.h"
#include "Jogador.h"
#include "MenuPausa.h"
#include "MeuGameInstance.h"
#include "Porta.h"
#include "TelaInventario.h"
#include "TelaMorte.h"
#include "Blueprint/UserWidget.h"
#include "Components/InputComponent.h"
#include "Engine/World.h"
#include "InputCoreTypes.h"
#include "Kismet/GameplayStatics.h"

AMeuPlayerController::AMeuPlayerController()
{
	hub = nullptr;
	menu = nullptr;
	inventario = nullptr;
	morte = nullptr;
}

void AMeuPlayerController::BeginPlay()
{
	Super::BeginPlay();
	bShowMouseCursor = false;

	// Se nenhuma classe de HUD foi configurada no editor, usa a classe C++ nativa.
	const TSubclassOf<UHUDJogador> classe_hud_ativa =
		classe_hub ? classe_hub : UHUDJogador::StaticClass();

	hub = CreateWidget<UHUDJogador>(this, classe_hud_ativa);
	if (hub)
	{
		hub->AddToViewport();
		UE_LOG(LogTemp, Log, TEXT("HUD do jogador criada e adicionada ao viewport."));
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("Falha ao criar a HUD do jogador."));
	}

	AtualizarHUD();
	if (hub)
	{
		if (UMeuGameInstance* instancia = Cast<UMeuGameInstance>(GetGameInstance()))
			hub->AtualizarObjetivo(instancia->objetivo_atual);
	}
}

void AMeuPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();
	if (!InputComponent)
		return;

	InputComponent->BindKey(EKeys::Escape, IE_Pressed, this, &AMeuPlayerController::Pausar);
	InputComponent->BindKey(EKeys::I, IE_Pressed, this, &AMeuPlayerController::AbrirInventario);
	InputComponent->BindKey(EKeys::E, IE_Pressed, this, &AMeuPlayerController::InteragirComPorta);
	InputComponent->BindAction(TEXT("Fire"), IE_Pressed, this, &AMeuPlayerController::UsarItem);
}

void AMeuPlayerController::Pausar()
{
	if (UGameplayStatics::IsGamePaused(this))
	{
		Despausar();
		return;
	}

	if (!menu && classe_menu_pausa)
		menu = CreateWidget<UMenuPausa>(this, classe_menu_pausa);

	if (!menu)
	{
		UE_LOG(LogTemp, Warning, TEXT("classe_menu_pausa nao foi definida no PlayerController."));
		return;
	}

	menu->AddToViewport();
	UGameplayStatics::SetGamePaused(this, true);
	bShowMouseCursor = true;
	SetInputMode(FInputModeUIOnly());
}

void AMeuPlayerController::Despausar()
{
	UGameplayStatics::SetGamePaused(this, false);
	if (menu)
		menu->RemoveFromParent();

	bShowMouseCursor = false;
	SetInputMode(FInputModeGameOnly());
}

void AMeuPlayerController::AbrirInventario()
{
	if (inventario && inventario->IsInViewport())
	{
		FecharInventario();
		return;
	}

	if (!inventario && classe_tela_inventario)
		inventario = CreateWidget<UTelaInventario>(this, classe_tela_inventario);

	if (!inventario)
	{
		UE_LOG(LogTemp, Warning, TEXT("classe_tela_inventario nao foi definida no PlayerController."));
		return;
	}

	if (AJogador* jogador = Cast<AJogador>(GetPawn()))
	{
		if (UInventario* inventario_jogador = jogador->ObterInventario())
			inventario->AbrirInventario(inventario_jogador);
	}

	inventario->AddToViewport();
	bShowMouseCursor = true;
	SetInputMode(FInputModeUIOnly());
}

void AMeuPlayerController::FecharInventario()
{
	if (inventario)
	{
		inventario->FecharInventario();
		inventario->RemoveFromParent();
	}

	bShowMouseCursor = false;
	SetInputMode(FInputModeGameOnly());
}

void AMeuPlayerController::MostrarTelaMorte()
{
	if (morte && morte->IsInViewport())
		return;

	if (!tela_morte)
	{
		UE_LOG(LogTemp, Warning, TEXT("ClasseTelaMorte nao foi definida no PlayerController."));
		return;
	}

	morte = CreateWidget<UTelaMorte>(this, tela_morte);
	if (morte)
		morte->AddToViewport();

	UGameplayStatics::SetGamePaused(this, true);
	bShowMouseCursor = true;
	SetInputMode(FInputModeUIOnly());
}

void AMeuPlayerController::UsarItem()
{
	AJogador* jogador = Cast<AJogador>(GetPawn());
	if (!IsValid(jogador))
		return;

	UInventario* inventario_jogador = jogador->ObterInventario();
	if (!IsValid(inventario_jogador))
		return;

	AItem* item = inventario_jogador->ObterItemNaMao();
	if (!IsValid(item) || !GetWorld())
		return;

	FVector origem;
	FRotator rotacao;
	GetPlayerViewPoint(origem, rotacao);

	FHitResult resultado;
	const FVector fim = origem + rotacao.Vector() * 300.0f;
	FCollisionQueryParams parametros(SCENE_QUERY_STAT(UsarItem), true);
	parametros.AddIgnoredActor(this);
	parametros.AddIgnoredActor(jogador);

	AActor* alvo = GetWorld()->LineTraceSingleByChannel(
		resultado, origem, fim, ECC_Visibility, parametros) ? resultado.GetActor() : nullptr;

	item->UsarItem(jogador, alvo);
	if (!IsValid(item))
	{
		inventario_jogador->RemoverItem(item);
		AtualizarHUD();
	}
}

void AMeuPlayerController::AtualizarHUD()
{
	if (!hub)
		return;

	if (AJogador* jogador = Cast<AJogador>(GetPawn()))
	{
		hub->AtualizarBarraVida(jogador);
		if (UInventario* inventario_jogador = jogador->ObterInventario()) {
			hub->AtualizarAtalhos(inventario_jogador->ObterItens());
			hub->AtualizarItemNaMao(inventario_jogador->ObterItemNaMao());
		}
	}
}

void AMeuPlayerController::AtualizarObjetivo(const FText& novo_objetivo)
{
	if (hub)
		hub->AtualizarObjetivo(novo_objetivo);
}

void AMeuPlayerController::AdicionarPortasProximas(const TArray<APorta*>& novas_portas)
{
	for (APorta* porta : novas_portas)
	{
		if (IsValid(porta))
			portas_proximas.AddUnique(porta);
	}
}

void AMeuPlayerController::RemoverPortasProximas(const TArray<APorta*>& portas_a_remover)
{
	for (APorta* porta : portas_a_remover)
	{
		portas_proximas.Remove(porta);
	}
}

void AMeuPlayerController::InteragirComPorta()
{
	UE_LOG(LogTemp, Warning, TEXT("TECLA E PRESSIONADA!"));

	if (UGameplayStatics::IsGamePaused(this) || (inventario && inventario->IsInViewport()))
		return;

	AJogador* jogador = Cast<AJogador>(GetPawn());
	if (!IsValid(jogador))
		return;

	UInventario* inventario_jogador = jogador->ObterInventario();
	AItem* item_na_mao = IsValid(inventario_jogador) ? inventario_jogador->ObterItemNaMao() : nullptr;

	// Envia a mesma interação e o mesmo item (chave) para todas as portas do Trigger.
	for (int32 indice = portas_proximas.Num() - 1; indice >= 0; --indice)
	{
		APorta* porta = portas_proximas[indice];
		if (!IsValid(porta))
		{
			portas_proximas.RemoveAt(indice);
			continue;
		}

		porta->Interagir(item_na_mao);
	}
}
