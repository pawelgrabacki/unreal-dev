
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "HelloWorldActor.generated.h"

UCLASS()
class UNREALDEV_API AHelloWorldActor : public AActor
{
	GENERATED_BODY()

public:
	AHelloWorldActor();

	//Text printed on BeginPlay. Editable per-instance in the Details panel.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hello")
	FString Message = TEXT(" Hi, pawgr form YSLAB/RESIMO here 1.11.2026");
	FString Details = TEXT(" its just test for now");

	//draw the message on scree
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hello")
	bool bShowOnScreen = true;

protected:
	virtual void BeginPlay() override;
};