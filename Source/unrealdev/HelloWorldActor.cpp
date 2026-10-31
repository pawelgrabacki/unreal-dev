// HelloWorldActor.cpp
// Place in: Source/unrealdev/HelloWorldActor.cpp

#include "HelloWorldActor.h"
#include "Engine/Engine.h"

// Declares a dedicated log category so your output is easy to filter
// in the Output Log (type "LogHello" in the filter box).
DEFINE_LOG_CATEGORY_STATIC(LogHello, Log, All);

AHelloWorldActor::AHelloWorldActor()
{
	// Nothing needs to tick for this example.
	PrimaryActorTick.bCanEverTick = false;
}

void AHelloWorldActor::BeginPlay()
{
	Super::BeginPlay();

	// 1) Output Log  (Window > Output Log)
	UE_LOG(LogHello, Warning, TEXT("%s"), *Message);

	// 2) On-screen debug text, top-left of the viewport
	if (bShowOnScreen && GEngine)
	{
		GEngine->AddOnScreenDebugMessage(
			1,                 // key: -1 means "never overwrite, always add new"
			200.0f,               // seconds to display
			FColor::Blue,
			Message,
			true,
			FVector2D(2.f, 2.f)

		);

		GEngine->AddOnScreenDebugMessage(
				2,                 
				200.0f,               
				FColor::Red,
				Details,
				true,
				FVector2D(2.f, 2.f)
					
									


		);
	}
}