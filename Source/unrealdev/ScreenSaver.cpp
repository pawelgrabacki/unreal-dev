// ScreenSaver.cpp
#include "ScreenSaver.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/Image.h"
#include "Components/SceneComponent.h"
#include "Blueprint/WidgetTree.h"
#include "Engine/Texture2D.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"

// Filter the Output Log by "LogScreenSaver" to see these messages.
DEFINE_LOG_CATEGORY_STATIC(LogScreenSaver, Log, All);

// ===========================================================================
// UImageWidget
// ===========================================================================
bool UImageWidget::Initialize()
{
	if (!Super::Initialize())
	{
		return false;
	}

	// Build the widget's contents: a full-screen canvas holding one image.
	if (WidgetTree && !WidgetTree->RootWidget)
	{
		RootCanvas = WidgetTree->ConstructWidget<UCanvasPanel>(UCanvasPanel::StaticClass(), TEXT("RootCanvas"));
		RootCanvas->SetVisibility(ESlateVisibility::HitTestInvisible);   // never block game input
		WidgetTree->RootWidget = RootCanvas;

		LogoImage = WidgetTree->ConstructWidget<UImage>(UImage::StaticClass(), TEXT("LogoImage"));
		LogoImage->SetVisibility(ESlateVisibility::HitTestInvisible);
		LogoImage->SetRenderOpacity(0.0f);   // hidden until the first valid position is picked

		ImageSlot = RootCanvas->AddChildToCanvas(LogoImage);
		if (ImageSlot)
		{
			ImageSlot->SetAutoSize(false);
			ImageSlot->SetSize(LogoSize);
			ImageSlot->SetPosition(LogoPosition);
		}
	}
	return true;
}

void UImageWidget::Setup(UTexture2D* Texture, float InLogoWidth, float InSpeed, bool bInChangeColorOnBounce)
{
	if (!Texture || !LogoImage || !ImageSlot)
	{
		return;
	}

	bChangeColorOnBounce = bInChangeColorOnBounce;

	// Width comes from the setting; height follows the texture's aspect ratio.
	const double Width = FMath::Max(InLogoWidth, 16.0f);
	const double Height = (Texture->GetSizeX() > 0) ? Width * Texture->GetSizeY() / Texture->GetSizeX() : Width;
	LogoSize = FVector2D(Width, Height);

	LogoImage->SetBrushFromTexture(Texture);
	ImageSlot->SetSize(LogoSize);

	// Start moving diagonally in a random direction.
	const FVector2D Direction(FMath::RandBool() ? 1.0 : -1.0, FMath::RandBool() ? 0.75 : -0.75);
	LogoVelocity = Direction.GetSafeNormal() * FMath::Max(InSpeed, 1.0f);
}

void UImageWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	if (!ImageSlot)
	{
		return;
	}

	// This widget fills the viewport, so its local size is the playfield.
	const FVector2D Area = MyGeometry.GetLocalSize();
	const FVector2D MaxPos = Area - LogoSize;   // furthest top-left corner the logo can reach
	if (MaxPos.X <= 0.0 || MaxPos.Y <= 0.0)
	{
		return;   // not laid out yet, or the logo is bigger than the screen
	}

	if (!bPlaced)
	{
		LogoPosition = FVector2D(FMath::FRandRange(0.0, MaxPos.X), FMath::FRandRange(0.0, MaxPos.Y));
		LogoImage->SetRenderOpacity(1.0f);
		bPlaced = true;
	}

	// Clamp huge frame times (hitches) so the logo doesn't teleport.
	LogoPosition += LogoVelocity * FMath::Min(InDeltaTime, 0.1f);

	// Bounce off each edge by flipping that axis' velocity.
	bool bBounced = false;

	if (LogoPosition.X <= 0.0)
	{
		LogoPosition.X = 0.0;
		LogoVelocity.X = FMath::Abs(LogoVelocity.X);
		bBounced = true;
	}
	else if (LogoPosition.X >= MaxPos.X)
	{
		LogoPosition.X = MaxPos.X;
		LogoVelocity.X = -FMath::Abs(LogoVelocity.X);
		bBounced = true;
	}

	if (LogoPosition.Y <= 0.0)
	{
		LogoPosition.Y = 0.0;
		LogoVelocity.Y = FMath::Abs(LogoVelocity.Y);
		bBounced = true;
	}
	else if (LogoPosition.Y >= MaxPos.Y)
	{
		LogoPosition.Y = MaxPos.Y;
		LogoVelocity.Y = -FMath::Abs(LogoVelocity.Y);
		bBounced = true;
	}

	if (bBounced && bChangeColorOnBounce)
	{
		ChangeColor();
	}

	ImageSlot->SetPosition(LogoPosition);
}

void UImageWidget::ChangeColor()
{
	if (LogoImage)
	{
		// Random hue, fairly saturated, full brightness. Multiplies with the texture's colors.
		const uint8 Hue = static_cast<uint8>(FMath::RandRange(0, 255));
		LogoImage->SetColorAndOpacity(FLinearColor::MakeFromHSV8(Hue, 200, 255));
	}
}

// ===========================================================================
// AScreenSaver
// ===========================================================================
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

	HUDWidget->Setup(HUDImage, LogoWidth, Speed, bChangeColorOnBounce);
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