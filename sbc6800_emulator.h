
// sbc6800_emulator.h: PROJECT_NAME 應用程式的主要標頭檔
//

#pragma once

#ifndef __AFXWIN_H__
	#error "對 PCH 在包含此檔案前先包含 'pch.h'"
#endif

#include "resource.h"		// 主要符號


// Csbc6800emulatorApp:
// 查看 sbc6800_emulator.cpp 以了解此類別的實作
//

class Csbc6800emulatorApp : public CWinApp
{
public:
	Csbc6800emulatorApp();

// 覆寫
public:
	virtual BOOL InitInstance();

// 程式碼實作

	DECLARE_MESSAGE_MAP()
};

extern Csbc6800emulatorApp theApp;
