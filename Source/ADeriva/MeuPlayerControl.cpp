// Implementação do controller do jogador.
#include "MeuPlayerControl.h"
#include "HUDJogador.h"
#include "Inventario.h"
#include "Item.h"
#include "Documento.h"
#include "Jogador.h"
#include "MenuPausa.h"
#include "MeuGameInstance.h"
#include "Porta.h"
#include "VelaRitual.h"
#include "Fenolftaleina.h"
#include "Isqueiro.h"
#include "PuzzleRitual.h"
#include "PuzzlePiscina.h"
#include "MesaGarrafas.h"
#include "Garrafa.h"
#include "TelaInventario.h"
#include "TelaMorte.h"
#include "Blueprint/UserWidget.h"
#include "Blueprint/WidgetLayoutLibrary.h"
#include "Components/InputComponent.h"
#include "Engine/World.h"
#include "InputCoreTypes.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"

namespace {
	bool EhPecaPuzzlePiscina(const AActor* ator) {
		return IsValid(ator) && (
			ator->ActorHasTag(FName(TEXT("Piscina_AlavancaEsquerda"))) ||
			ator->ActorHasTag(FName(TEXT("Piscina_BracoDireito"))) ||
			ator->ActorHasTag(FName(TEXT("Piscina_BracoEsquerdo"))) ||
			ator->ActorHasTag(FName(TEXT("Piscina_AlavancaDireita"))));
	}
}

AMeuPlayerController::AMeuPlayerController()
{
	PrimaryActorTick.bCanEverTick = true;
	hub = nullptr; menu = nullptr; inventario = nullptr; morte = nullptr;
	classe_tela_inventario = UTelaInventario::StaticClass();
}
void AMeuPlayerController::BeginPlay()
{
	Super::BeginPlay();
	bShowMouseCursor = false;
	const TSubclassOf<UHUDJogador> classe_hud_ativa = classe_hub ? classe_hub : UHUDJogador::StaticClass();
	hub = CreateWidget<UHUDJogador>(this, classe_hud_ativa);
	if (hub) { hub->AddToViewport(); UE_LOG(LogTemp, Log, TEXT("HUD do jogador criada e adicionada ao viewport.")); }
	else UE_LOG(LogTemp, Error, TEXT("Falha ao criar a HUD do jogador."));
	AtualizarHUD();
	if (hub) if (UMeuGameInstance* instancia = Cast<UMeuGameInstance>(GetGameInstance()))
		hub->AtualizarObjetivo(instancia->objetivo_atual);
}
void AMeuPlayerController::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	AtualizarDicaInteracao();
}
void AMeuPlayerController::AtualizarDicaInteracao()
{
	if (!hub) return;
	if (UGameplayStatics::IsGamePaused(this) || (inventario && inventario->IsInViewport())) {
		hub->AtualizarMira(false, false);
		hub->AtualizarInteracao(FText::GetEmpty(), FVector2D::ZeroVector, false);
		return;
	}
	hub->AtualizarMira(false, true);
	FVector origem; FRotator rotacao;
	GetPlayerViewPoint(origem, rotacao);
	const FVector fim = origem + rotacao.Vector() * 300.0f;
	FHitResult resultado;
	FCollisionQueryParams parametros(SCENE_QUERY_STAT(DicaInteracao), true);
	parametros.AddIgnoredActor(this);
	if (APawn* jogador = GetPawn()) parametros.AddIgnoredActor(jogador);
	const bool atingiu = GetWorld() && GetWorld()->LineTraceSingleByChannel(resultado, origem, fim, ECC_Visibility, parametros);

	AActor* ator_mirado = atingiu ? resultado.GetActor() : nullptr;
	if (AMesaGarrafas* mesa = Cast<AMesaGarrafas>(ator_mirado)) {
		if (mesa->EstaBloqueada()) {
			hub->AtualizarInteracao(FText::GetEmpty(), FVector2D::ZeroVector, false);
			return;
		}
		AJogador* jogador = Cast<AJogador>(GetPawn());
		UInventario* inventario_jogador = IsValid(jogador) ? jogador->ObterInventario() : nullptr;
		FText dica = mesa->EstaOcupada()
			? FText::FromString(TEXT("Pegar garrafa [E]"))
			: (mesa->PodeColocarGarrafa(inventario_jogador)
				? FText::FromString(TEXT("Colocar garrafa [E]"))
				: FText::FromString(TEXT("Mesa vazia")));
		hub->AtualizarMira(true, true);
		const FVector2D tamanho_viewport = UWidgetLayoutLibrary::GetViewportSize(this);
		const float escala_viewport = UWidgetLayoutLibrary::GetViewportScale(this);
		const FVector2D posicao = (tamanho_viewport / FMath::Max(escala_viewport, 0.01f)) * 0.5f + FVector2D(0.0f, 42.0f);
		hub->AtualizarInteracao(dica, posicao, true);
		return;
	}
	if (EhPecaPuzzlePiscina(ator_mirado)) {
		APuzzlePiscina* puzzle_piscina = Cast<APuzzlePiscina>(UGameplayStatics::GetActorOfClass(this, APuzzlePiscina::StaticClass()));
		if (IsValid(puzzle_piscina) && !puzzle_piscina->EstaResolvido()) {
			hub->AtualizarMira(true, true);
			const FVector2D tamanho_viewport = UWidgetLayoutLibrary::GetViewportSize(this);
			const float escala_viewport = UWidgetLayoutLibrary::GetViewportScale(this);
			const FVector2D posicao = (tamanho_viewport / FMath::Max(escala_viewport, 0.01f)) * 0.5f + FVector2D(0.0f, 42.0f);
			hub->AtualizarInteracao(FText::FromString(TEXT("Acionar [E]")), posicao, true);
		} else {
			hub->AtualizarInteracao(FText::GetEmpty(), FVector2D::ZeroVector, false);
		}
		return;
	}

	AVelaRitual* vela_ritual = atingiu ? Cast<AVelaRitual>(resultado.GetActor()) : nullptr;
	if (IsValid(vela_ritual)) {
		AJogador* jogador = Cast<AJogador>(GetPawn());
		UInventario* inventario_jogador = IsValid(jogador) ? jogador->ObterInventario() : nullptr;
		AItem* item_na_mao = IsValid(inventario_jogador) ? inventario_jogador->ObterItemNaMao() : nullptr;
		FText dica;
		bool tem_dica = true;

		if (Cast<AFenolftaleina>(item_na_mao)) {
			if (vela_ritual->EstaAcesa())
				dica = FText::FromString(TEXT("Vela acesa"));
			else if (vela_ritual->EstaMolhada())
				dica = FText::FromString(TEXT("Vela já molhada"));
			else
				dica = FText::FromString(TEXT("Molhar [Q]"));
		}
		else if (Cast<AIsqueiro>(item_na_mao)) {
			if (vela_ritual->EstaAcesa())
				dica = FText::FromString(TEXT("Vela já acesa"));
			else if (!vela_ritual->EstaMolhada())
				dica = FText::FromString(TEXT("Molhe a vela primeiro"));
			else {
				APuzzleRitual* puzzle = Cast<APuzzleRitual>(UGameplayStatics::GetActorOfClass(this, APuzzleRitual::StaticClass()));
				dica = IsValid(puzzle) && puzzle->PodeAcenderAgora()
					? FText::FromString(TEXT("Acender [Q]"))
					: FText::FromString(TEXT("Entre no centro para acender"));
			}
		}
		else {
			tem_dica = false;
		}

		if (tem_dica) {
			hub->AtualizarMira(true, true);
			const FVector2D tamanho_viewport = UWidgetLayoutLibrary::GetViewportSize(this);
			const float escala_viewport = UWidgetLayoutLibrary::GetViewportScale(this);
			const FVector2D posicao_tela = (tamanho_viewport / FMath::Max(escala_viewport, 0.01f)) * 0.5f
				+ FVector2D(0.0f, 42.0f);
			hub->AtualizarInteracao(dica, posicao_tela, true);
		}
		else {
			hub->AtualizarMira(false, true);
			hub->AtualizarInteracao(FText::GetEmpty(), FVector2D::ZeroVector, false);
		}
		return;
	}
	AItem* item_no_cenario = atingiu ? Cast<AItem>(resultado.GetActor()) : nullptr;
	if (ADocumento* documento = Cast<ADocumento>(item_no_cenario)) {
		if (!documento->PodeSerColetado()) {
			hub->AtualizarInteracao(FText::GetEmpty(), FVector2D::ZeroVector, false);
			return;
		}
	}
	if (IsValid(item_no_cenario)) {
		hub->AtualizarMira(true, true);
		// Como o jogador está mirando pelo centro da tela, fixa a dica abaixo da mira.
		// Converte o tamanho físico do viewport para unidades UMG, respeitando o DPI.
		const FVector2D tamanho_viewport = UWidgetLayoutLibrary::GetViewportSize(this);
		const float escala_viewport = UWidgetLayoutLibrary::GetViewportScale(this);
		const FVector2D posicao_item = (tamanho_viewport / FMath::Max(escala_viewport, 0.01f)) * 0.5f
			+ FVector2D(0.0f, 42.0f);
		hub->AtualizarInteracao(FText::FromString(Cast<ADocumento>(item_no_cenario) ? TEXT("Ler [E]") : TEXT("Pegar [E]")), posicao_item, true);
		return;
	}
	APorta* porta = atingiu ? Cast<APorta>(resultado.GetActor()) : nullptr;
	if (!IsValid(porta) || !portas_proximas.Contains(porta)) {
		hub->AtualizarInteracao(FText::GetEmpty(), FVector2D::ZeroVector, false);
		return;
	}
	hub->AtualizarMira(true, true);
	FText dica;
	if (porta->EstaAberta()) dica = FText::FromString(TEXT("Fechar [E]"));
	else if (porta->PrecisaDeChave()) {
		AJogador* jogador = Cast<AJogador>(GetPawn());
		UInventario* inventario_jogador = IsValid(jogador) ? jogador->ObterInventario() : nullptr;
		dica = porta->PodeDestrancarComInventario(inventario_jogador)
			? FText::FromString(TEXT("Destrancar [E]"))
			: FText::FromString(TEXT("Trancada"));
	} else dica = FText::FromString(TEXT("Abrir [E]"));
	FVector2D posicao_tela;
	const FVector posicao_mundo = porta->ObterCentroVisual();
	if (ProjectWorldLocationToScreen(posicao_mundo, posicao_tela, true)) {
		hub->AtualizarInteracao(dica, posicao_tela, true);
	}
	else hub->AtualizarInteracao(FText::GetEmpty(), FVector2D::ZeroVector, false);
}
void AMeuPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();
	if (!InputComponent) return;
	InputComponent->BindKey(EKeys::Escape, IE_Pressed, this, &AMeuPlayerController::Pausar);
	InputComponent->BindKey(EKeys::Tab, IE_Pressed, this, &AMeuPlayerController::AbrirInventario);
	InputComponent->BindKey(EKeys::E, IE_Pressed, this, &AMeuPlayerController::InteragirComPorta);
	InputComponent->BindKey(EKeys::Q, IE_Pressed, this, &AMeuPlayerController::UsarItem);
}
void AMeuPlayerController::Pausar()
{
	if (inventario && inventario->IsInViewport()) return;
	if (UGameplayStatics::IsGamePaused(this)) { Despausar(); return; }
	if (!menu && classe_menu_pausa) menu = CreateWidget<UMenuPausa>(this, classe_menu_pausa);
	if (!menu) { UE_LOG(LogTemp, Warning, TEXT("classe_menu_pausa nao foi definida no PlayerController.")); return; }
	menu->AddToViewport(); UGameplayStatics::SetGamePaused(this, true);
	bShowMouseCursor = true; SetInputMode(FInputModeUIOnly());
}
void AMeuPlayerController::Despausar()
{
	UGameplayStatics::SetGamePaused(this, false);
	if (menu) menu->RemoveFromParent();
	bShowMouseCursor = false; SetInputMode(FInputModeGameOnly());
}
void AMeuPlayerController::AbrirInventario()
{
	if (inventario && inventario->IsInViewport()) { FecharInventario(); return; }
	if (!inventario && classe_tela_inventario) inventario = CreateWidget<UTelaInventario>(this, classe_tela_inventario);
	if (!inventario) { UE_LOG(LogTemp, Warning, TEXT("classe_tela_inventario nao foi definida no PlayerController.")); return; }
	if (AJogador* jogador = Cast<AJogador>(GetPawn()))
		if (UInventario* inventario_jogador = jogador->ObterInventario()) inventario->AbrirInventario(inventario_jogador);
	inventario->AddToViewport();
	if (AJogador* jogador = Cast<AJogador>(GetPawn())) {
		SetIgnoreMoveInput(true);
		SetIgnoreLookInput(true);
		if (jogador->GetCharacterMovement())
			jogador->GetCharacterMovement()->StopMovementImmediately();
	}
	bShowMouseCursor = true;
	FInputModeGameAndUI modo_entrada;
	modo_entrada.SetHideCursorDuringCapture(false);
	SetInputMode(modo_entrada);
}
void AMeuPlayerController::FecharInventario()
{
	if (inventario) { inventario->FecharInventario(); inventario->RemoveFromParent(); }
	SetIgnoreMoveInput(false);
	SetIgnoreLookInput(false);
	bShowMouseCursor = false;
	SetInputMode(FInputModeGameOnly());
}
void AMeuPlayerController::MostrarTelaMorte()
{
	if (morte && morte->IsInViewport()) return;
	if (!tela_morte) { UE_LOG(LogTemp, Warning, TEXT("ClasseTelaMorte nao foi definida no PlayerController.")); return; }
	morte = CreateWidget<UTelaMorte>(this, tela_morte);
	if (morte) morte->AddToViewport();
	UGameplayStatics::SetGamePaused(this, true); bShowMouseCursor = true; SetInputMode(FInputModeUIOnly());
}
void AMeuPlayerController::UsarItem()
{
	if (UGameplayStatics::IsGamePaused(this) || (inventario && inventario->IsInViewport())) return;
	AJogador* jogador = Cast<AJogador>(GetPawn());
	if (!IsValid(jogador)) return;
	UInventario* inventario_jogador = jogador->ObterInventario();
	if (!IsValid(inventario_jogador)) return;
	AItem* item = inventario_jogador->ObterItemNaMao();
	if (!IsValid(item) || !GetWorld()) return;
	FVector origem; FRotator rotacao; GetPlayerViewPoint(origem, rotacao);
	FHitResult resultado; const FVector fim = origem + rotacao.Vector() * 300.0f;
	FCollisionQueryParams parametros(SCENE_QUERY_STAT(UsarItem), true);
	parametros.AddIgnoredActor(this); parametros.AddIgnoredActor(jogador);
	AActor* alvo = GetWorld()->LineTraceSingleByChannel(resultado, origem, fim, ECC_Visibility, parametros) ? resultado.GetActor() : nullptr;
	item->UsarItem(jogador, alvo);
	if (!IsValid(item)) { inventario_jogador->RemoverItem(item); AtualizarHUD(); }
}
void AMeuPlayerController::AtualizarHUD()
{
	if (!hub) return;
	if (AJogador* jogador = Cast<AJogador>(GetPawn())) {
		hub->AtualizarBarraVida(jogador);
		AtualizarBateriaLanternaHUD();
		if (UInventario* inventario_jogador = jogador->ObterInventario()) {
			hub->AtualizarAtalhos(inventario_jogador->ObterItens());
		}
	}
}
void AMeuPlayerController::AtualizarBateriaLanternaHUD()
{
	if (!hub) return;
	if (AJogador* jogador = Cast<AJogador>(GetPawn()))
		hub->AtualizarBateriaLanterna(jogador->ObterBateriaLanterna(), jogador->ObterBateriaLanternaMaxima(), jogador->EstaLanternaLigada());
}
void AMeuPlayerController::AtualizarItemNaMaoHUD()
{
	if (!hub) return;
	if (AJogador* jogador = Cast<AJogador>(GetPawn())) {
		if (UInventario* inventario_jogador = jogador->ObterInventario())
			hub->AtualizarItemNaMao(inventario_jogador->ObterItemNaMao());
		else hub->AtualizarItemNaMao(nullptr);
	} else hub->AtualizarItemNaMao(nullptr);
}
void AMeuPlayerController::AtualizarObjetivo(const FText& novo_objetivo) { if (hub) hub->AtualizarObjetivo(novo_objetivo); }
void AMeuPlayerController::MostrarMensagemTemporaria(const FText& mensagem, float duracao) { if (hub) hub->MostrarMensagemTemporaria(mensagem, duracao); }
void AMeuPlayerController::AdicionarPortasProximas(const TArray<APorta*>& novas_portas, const FVector& centro_trigger)
{
	for (APorta* porta : novas_portas) {
		if (!IsValid(porta)) continue;
		portas_proximas.AddUnique(porta);
		centros_trigger_portas.Add(porta, centro_trigger);
	}
}
void AMeuPlayerController::RemoverPortasProximas(const TArray<APorta*>& portas_a_remover)
{
	for (APorta* porta : portas_a_remover) {
		portas_proximas.Remove(porta);
		centros_trigger_portas.Remove(porta);
	}
}
void AMeuPlayerController::InteragirComPorta()
{
	if (UGameplayStatics::IsGamePaused(this) || (inventario && inventario->IsInViewport())) return;
	AJogador* jogador = Cast<AJogador>(GetPawn());
	if (!IsValid(jogador)) return;
	UInventario* inventario_jogador = jogador->ObterInventario();
	if (!IsValid(inventario_jogador) || !GetWorld()) return;

	FVector origem; FRotator rotacao;
	GetPlayerViewPoint(origem, rotacao);
	const FVector fim = origem + rotacao.Vector() * 300.0f;
	FHitResult resultado;
	FCollisionQueryParams parametros(SCENE_QUERY_STAT(PegarItem), true);
	parametros.AddIgnoredActor(this);
	parametros.AddIgnoredActor(jogador);
	if (GetWorld()->LineTraceSingleByChannel(resultado, origem, fim, ECC_Visibility, parametros)) {
		AActor* ator_atingido = resultado.GetActor();
		if (AMesaGarrafas* mesa = Cast<AMesaGarrafas>(ator_atingido)) {
			mesa->Interagir(inventario_jogador);
			return;
		}
		if (EhPecaPuzzlePiscina(ator_atingido)) {
			APuzzlePiscina* puzzle_piscina = Cast<APuzzlePiscina>(UGameplayStatics::GetActorOfClass(this, APuzzlePiscina::StaticClass()));
			if (IsValid(puzzle_piscina) && !puzzle_piscina->EstaResolvido()) {
				const FText mensagem = puzzle_piscina->RegistrarInteracao(ator_atingido);
				if (hub && !mensagem.IsEmpty())
					hub->MostrarMensagemTemporaria(mensagem);
			}
			return;
		}
		if (ADocumento* documento_no_cenario = Cast<ADocumento>(ator_atingido)) {
			if (documento_no_cenario->PodeSerColetado())
				inventario_jogador->AdicionarDocumento(documento_no_cenario);
			return;
		}
		if (AItem* item_no_cenario = Cast<AItem>(ator_atingido)) {
			inventario_jogador->AdicionarItem(item_no_cenario);
			return;
		}
	}

	for (int32 indice = portas_proximas.Num() - 1; indice >= 0; --indice) {
		APorta* porta = portas_proximas[indice];
		if (!IsValid(porta)) { portas_proximas.RemoveAt(indice); continue; }
		porta->InteragirComInventario(inventario_jogador);
	}
}
