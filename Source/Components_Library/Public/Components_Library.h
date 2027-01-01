// Copyright ADI Studios 2027 All Rights Reserved.

#pragma once

#include "Modules/ModuleManager.h"

class FComponents_LibraryModule : public IModuleInterface
{
public:
	virtual void StartupModule() override;
	virtual void ShutdownModule() override;
};
