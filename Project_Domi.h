
// Project_Domi.h: Hauptheaderdatei für die PROJECT_NAME-Anwendung
//

#pragma once

#ifndef __AFXWIN_H__
	#error "'pch.h' vor dieser Datei für PCH einschließen"
#endif

#include "resource.h"		// Hauptsymbole


// CProjectDomiApp:
// Siehe Project_Domi.cpp für die Implementierung dieser Klasse
//

class CProjectDomiApp : public CWinApp
{
public:
	CProjectDomiApp();

// Überschreibungen
public:
	virtual BOOL InitInstance();

// Implementierung

	DECLARE_MESSAGE_MAP()
};

extern CProjectDomiApp theApp;
