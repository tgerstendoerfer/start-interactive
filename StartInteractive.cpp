/*/////////////////////////////////////////////////////////////////////////*/
/* StartInteractive - main program file for StartInteractive.exe           */
/*                                                                         */
/* Copyright(c) 2000 Thomas Gerstendoerfer. All rights reserved.           */
/* http://www.gerstendoerfer.com                                           */
/*                                                                         */
/* date       author                     comment                           */
/* ---------  -------------------------  --------------------------------- */
/* 21jun2000  thomas@gerstendoerfer.com  created                           */
/*                                                                         */
/*/////////////////////////////////////////////////////////////////////////*/

#include <stdio.h>
#include <windows.h>


void PrintHelp(void) {
		// ruler        10        20        30        40        50        60        70        80
		//      ---------+---------+---------+---------+---------+---------+---------+---------+
		printf("StartInteractive 0.1 - written by thomas@gerstendoerfer.com\n\n");
		printf("Starts an application on NT's default interactive dektop.\n");
		printf("This can be useful if you to need start (visible) programs using the Scheduler\n");
		printf("service (AT command or the WinAT tool from the Resource Kit) or similar things.\n\n");
		printf("StartInteractive.exe [program] [parameters]\n\n");
		printf("    program     Program which will be started on the desktop\n");
		printf("    parameters  These are the parameters passed to the program\n");
		printf("\nNote to advanced users:\n");
		printf("This program assumes that WinSta0\\Default is the interactive desktop, which\n");
		printf("of course isn't exactly true if you're using desktop-switching tools ;-)\n");
		printf("\n");
}


int main(int argc, char *argv[]/*, char *envp[]*/)
{
	int					nRet = ERROR_SUCCESS;		// return value
	LPTSTR				lpCmdLine = NULL;			// command line string
    SECURITY_ATTRIBUTES	lsa;
	STARTUPINFO			si;
	PROCESS_INFORMATION	pi;

	if(argc == 1) {
		// no program or parameters specified
		// -> display help screen to user
		PrintHelp();
	} else {

		// calculate buffer size for arguments
		int i = 0;
		int nSize = 1;								// space for the terminating zero
		for(i = 1; i < argc; ++i) {					// ignore first argument
			nSize += strlen(argv[i]) + 1;			// don't forget the separator
		}

		// copy arguments to new command string,
		// which will be passed to CreateProcess()
		lpCmdLine = new char[nSize];
		*lpCmdLine = NULL;
		for(i = 1; i < argc; ++i) {					// ignore first argument (again)
			strcat(lpCmdLine, argv[i]);				// add argument to string
			if(i<argc-1) strcat(lpCmdLine, " ");	// arguments separated by spaces
		}

		// prepare security attribute struct
		lsa.nLength = sizeof(SECURITY_ATTRIBUTES);
		lsa.lpSecurityDescriptor = NULL;
		lsa.bInheritHandle = TRUE;

		// Prepare startup info struct
		si.cb = sizeof(STARTUPINFO);
		si.lpReserved = NULL;
		si.lpDesktop = "WinSta0\\Default";
		si.lpTitle = NULL;
		si.dwX = 0;
		si.dwY = 0;
		si.dwFlags = STARTF_USEPOSITION;
		si.wShowWindow = WS_POPUPWINDOW | WS_VISIBLE;
		si.cbReserved2 = 0;
		si.lpReserved2 = NULL;

		// start program on default interactive desktop
		if(!CreateProcess(
			NULL,		// pointer to name of executable module
			lpCmdLine,	// pointer to command line string
			&lsa,		// pointer to process security attributes
			&lsa,		// pointer to thread security attributes
			TRUE,		// handle inheritance flag
			NULL,		// creation flags
			NULL,		// pointer to new environment block
			NULL,		// pointer to current directory name
			&si,		// pointer to STARTUPINFO
			&pi		 	// pointer to PROCESS_INFORMATION
			))
		{
			// CreateProcess() returned NULL instead of a
			// handle, set return value and display error
			// message.
			nRet = GetLastError();
			LPVOID lpMsgBuf = NULL;
			FormatMessage(
				FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM,
				NULL,
				nRet,
				MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
				(LPTSTR) &lpMsgBuf,
				0,
				NULL);
			printf("%s\n", (LPTSTR)lpMsgBuf);
			LocalFree(lpMsgBuf);	// free string allocated by FormatMessage()
			PrintHelp();			// display help message to user
		}
	}

	delete lpCmdLine;
	return nRet;
}
