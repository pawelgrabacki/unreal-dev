// ScreenSaver.h
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Blueprint/UserWidget.h"   // needed here because UImageWidget derives from it
#include "ScreenSaver.generated.h"

class UCanvasPanel;
class UCanvasPanelSlot;
class UImage;
class UTexture2D;

// ---------------------------------------------------------------------------
// Widget: one image that bounces around the screen like the DVD logo.
// ---------------------------------------------------------------------------
UCLASS()
class UNREALDEV_API UImageWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	// Call once, right after CreateWidget.
	void Setup(UTexture2D* Texture, float InLogoWidth, float InSpeed, bool bInChangeColorOnBounce);

protected:
	virtual bool Initialize() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

private:
	void ChangeColor();

	UPROPERTY()
	UCanvasPanel* RootCanvas = nullptr;

	UPROPERTY()
	UImage* LogoImage = nullptr;

	UPROPERTY()
	UCanvasPanelSlot* ImageSlot = nullptr;

	FVector2D LogoSize = FVector2D(300.0, 300.0);
	FVector2D LogoPosition = FVector2D::ZeroVector;
	FVector2D LogoVelocity = FVector2D(180.0, 135.0);   // pixels per second
	bool bPlaced = false;
	bool bChangeColorOnBounce = true;
};

// ---------------------------------------------------------------------------
// Actor: place it in the level, assign a texture, press Play.
// ---------------------------------------------------------------------------
UCLASS(Blueprintable)
class UNREALDEV_API AScreenSaver : public AActor
{
	GENERATED_BODY()

public:
	AScreenSaver();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	USceneComponent* SceneRoot;

	// The image to show on screen. Assign it in the Details panel.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HUD")
	UTexture2D* HUDImage;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HUD")
	bool bShowHUD = true;

	// Width of the bouncing image in pixels. Height follows the image's aspect ratio.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HUD", meta = (ClampMin = "16.0"))
	float LogoWidth = 300.0f;

	// Movement speed in pixels per second.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HUD", meta = (ClampMin = "1.0"))
	float Speed = 250.0f;

	// Tint the image a new random color every time it hits an edge.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HUD")
	bool bChangeColorOnBounce = true;

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
	// UPROPERTY keeps the garbage collector from deleting the widget.
	UPROPERTY()
	UImageWidget* HUDWidget;
};