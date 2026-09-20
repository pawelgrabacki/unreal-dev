// HelloWorldActor.h
// Place in: Source/unrealdev/HelloWorldActor.h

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

	/** Text printed on BeginPlay. Editable per-instance in the Details panel. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hello")
	FString Message = TEXT(" HI  form pawgr unrealdev");

	/** Also draw the message on screen, not just in the Output Log. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hello")
	bool bShowOnScreen = true;

protected:
	virtual void BeginPlay() override;
};