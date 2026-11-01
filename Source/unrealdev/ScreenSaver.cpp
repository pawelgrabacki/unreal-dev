// ScreenSaver.cpp
#include "ScreenSaver.h"
#include "ImageWidget.h"
#include "Components/SceneComponent.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"

// Filter the Output Log by "LogScreenSaver" to see these messages.
DEFINE_LOG_CATEGORY_STATIC(LogScreenSaver, Log, All);

AScreenSaver::AScreenSaver()
{
	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	RootComponent = SceneRoot;
}

void AScreenSaver::BeginPlay()
{
	Super::BeginPlay();

	if (!bShowHUD)
	{
		return;
	}

	if (!HUDImage)
	{
		UE_LOG(LogScreenSaver, Warning, TEXT("%s: HUDImage is not set - nothing to show."), *GetName());
		return;
	}

	APlayerController* PC = GetWorld()->GetFirstPlayerController();
	if (!PC)
	{
		UE_LOG(LogScreenSaver, Warning, TEXT("%s: no player controller yet."), *GetName());
		return;
	}

	HUDWidget = CreateWidget<UImageWidget>(PC, UImageWidget::StaticClass());
	if (!HUDWidget)
	{
		UE_LOG(LogScreenSaver, Error, TEXT("%s: failed to create the HUD widget."), *GetName());
		return;
	}

	HUDWidget->SetImage(HUDImage);
	HUDWidget->AddToViewport();
	UE_LOG(LogScreenSaver, Log, TEXT("%s: HUD image shown."), *GetName());
}

void AScreenSaver::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (HUDWidget)
	{
		HUDWidget->RemoveFromParent();
		HUDWidget = nullptr;
	}
	Super::EndPlay(EndPlayReason);
}