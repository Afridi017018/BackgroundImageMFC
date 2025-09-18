
// BGPng.h : main header file for the PROJECT_NAME application
//

#pragma once

#ifndef __AFXWIN_H__
	#error "include 'pch.h' before including this file for PCH"
#endif

#include "resource.h"		// main symbols


// CBGPngApp:
// See BGPng.cpp for the implementation of this class
//

class CBGPngApp : public CWinApp
{
public:
	CBGPngApp();

// Overrides
public:
	virtual BOOL InitInstance();

// Implementation

	DECLARE_MESSAGE_MAP()

public:

	virtual int ExitInstance();   // <-- override ExitInstance

//private:
//	ULONG_PTR m_gdiplusToken;     // <-- GDI+ startup token
};

extern CBGPngApp theApp;
