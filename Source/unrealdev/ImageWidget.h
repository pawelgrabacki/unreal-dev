// ImageWidget.h
#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ImageWidget.generated.h"

class UImage;
class UTexture2D;

// A minimal concrete widget that shows a single image.
// (UUserWidget itself is abstract, so it can't be created directly.)
UCLASS()
class UNREALDEV_API UImageWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	void SetImage(UTexture2D* Texture);

protected:
	virtual bool Initialize() override;

private:
	UPROPERTY()
	UImage* ImageWidget = nullptr;
};
