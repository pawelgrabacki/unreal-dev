// ScreenSaver.h
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ScreenSaver.generated.h"

class UTexture2D;
class UImageWidget;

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

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
	// UPROPERTY keeps the garbage collector from deleting the widget.
	UPROPERTY()
	UImageWidget* HUDWidget;
};