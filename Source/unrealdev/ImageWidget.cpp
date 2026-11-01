// ImageWidget.cpp
#include "ImageWidget.h"
#include "Components/Image.h"
#include "Blueprint/WidgetTree.h"
#include "Engine/Texture2D.h"

bool UImageWidget::Initialize()
{
	if (!Super::Initialize())
	{
		return false;
	}

	// Build the widget's contents: one image as the root.
	if (WidgetTree && !WidgetTree->RootWidget)
	{
		ImageWidget = WidgetTree->ConstructWidget<UImage>(UImage::StaticClass(), TEXT("Image"));
		// Don't let the image swallow mouse clicks meant for the game.
		ImageWidget->SetVisibility(ESlateVisibility::HitTestInvisible);
		WidgetTree->RootWidget = ImageWidget;
	}
	return true;
}

void UImageWidget::SetImage(UTexture2D* Texture)
{
	if (ImageWidget && Texture)
	{
		ImageWidget->SetBrushFromTexture(Texture);
	}
}
