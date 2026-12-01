#include "MyForm.h"
#include "resource.h"
#include <Windows.h>
#include <string>

using namespace Microsoft::Win32;
using namespace System;
using namespace System::Windows::Forms;

// Gets UWF Status from Registry safely without blocking popups
bool getUWF(int& c, int& n)
{
	DWORD current = 0;
	DWORD next = 0;
	HKEY hKey;
	DWORD value_length = sizeof(DWORD);

	if (RegOpenKeyEx(HKEY_LOCAL_MACHINE, TEXT("SYSTEM\\CurrentControlSet\\Services\\uwfvol\\Parameters\\Static\\"), 0, KEY_READ | KEY_WOW64_64KEY, &hKey) != ERROR_SUCCESS)
	{
		return false;
	}

	LONG res1 = RegQueryValueEx(hKey, TEXT("CurrentSettings"), NULL, NULL, (LPBYTE)&current, &value_length);
	value_length = sizeof(DWORD);
	LONG res2 = RegQueryValueEx(hKey, TEXT("UpdatedSettings"), NULL, NULL, (LPBYTE)&next, &value_length);

	RegCloseKey(hKey);

	if (res1 != ERROR_SUCCESS || res2 != ERROR_SUCCESS)
	{
		return false;
	}

	c = (int)current;
	n = (int)next;
	return true;
}

// Get UWF status and load ONLY the matching tray icon
HICON loadIcon()
{
	HINSTANCE hInstance = GetModuleHandle(NULL);
	int current = 0, next = 0;

	if (!getUWF(current, next))
	{
		// Default to Red if UWF key is missing/disabled
		return (HICON)LoadImage(hInstance, MAKEINTRESOURCE(IDI_ICON3), IMAGE_ICON, 0, 0, LR_DEFAULTSIZE);
	}

	int iconId = IDI_ICON2; // Orange (Pending reboot / state mismatch)
	if (current == 0 && current == next)
	{
		iconId = IDI_ICON3; // Red (Disabled)
	}
	else if (current == 1 && current == next)
	{
		iconId = IDI_ICON1; // Green (Enabled)
	}

	return (HICON)LoadImage(hInstance, MAKEINTRESOURCE(iconId), IMAGE_ICON, 0, 0, LR_DEFAULTSIZE);
}

// Launch UWF Manager GUI without freezing the tray icon
int loadMgr()
{
    wchar_t exeDir[MAX_PATH];
    // Launch UWF Manager GUI without freezing the tray icon
int loadMgr()
{
	wchar_t exeDir[MAX_PATH];
	GetModuleFileNameW(NULL, exeDir, MAX_PATH);
	std::wstring fullExePath(exeDir);

	// Separate the folder path and the executable path
	std::wstring folderStr = fullExePath.substr(0, fullExePath.find_last_of(L"\\/"));
	std::wstring mgrPathStr = folderStr + L"\\uwfgui.exe";

	LPCWSTR mgrPath = mgrPathStr.c_str();
	LPCWSTR folderPath = folderStr.c_str();

	if (GetFileAttributesW(mgrPath) == INVALID_FILE_ATTRIBUTES)
	{
		MessageBox::Show("UWF Manager (uwfgui.exe) was not found in the application folder.", "UWF Monitor", MessageBoxButtons::OK, MessageBoxIcon::Warning);
		return 1;
	}

	SHELLEXECUTEINFO ShExecInfo = { 0 };
	ShExecInfo.cbSize = sizeof(SHELLEXECUTEINFO);
	ShExecInfo.fMask = SEE_MASK_DEFAULT;
	ShExecInfo.lpVerb = L"runas";
	ShExecInfo.lpFile = mgrPath;
	ShExecInfo.lpDirectory = folderPath;
	ShExecInfo.nShow = SW_SHOW;

	if (ShellExecuteEx(&ShExecInfo))
	{
		return 0;
	}
	return 1;
}

void checkStartup()
{
	HKEY hKey;
	if (RegOpenKeyEx(HKEY_CURRENT_USER, TEXT("SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Run\\"), 0, KEY_READ, &hKey) != ERROR_SUCCESS)
	{
		return;
	}

	if (RegQueryValueEx(hKey, TEXT("UWF_Monitor"), NULL, NULL, NULL, NULL) != ERROR_SUCCESS)
	{
		RegCloseKey(hKey);
		if (MessageBox::Show("Would you like to add UWF Monitor to Windows startup?", "UWF Monitor", MessageBoxButtons::YesNo, MessageBoxIcon::Information) == DialogResult::Yes)
		{
			wchar_t exePath[MAX_PATH];
			GetModuleFileName(NULL, exePath, MAX_PATH);
			std::wstring path(exePath);

			if (RegOpenKeyEx(HKEY_CURRENT_USER, TEXT("SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Run\\"), 0, KEY_WRITE, &hKey) == ERROR_SUCCESS)
			{
				if (RegSetValueEx(hKey, TEXT("UWF_Monitor"), 0, REG_SZ, (LPBYTE)path.c_str(), (DWORD)((path.size() + 1) * sizeof(wchar_t))) == ERROR_SUCCESS)
				{
					MessageBox::Show("Successfully added to startup!", "UWF Monitor", MessageBoxButtons::OK, MessageBoxIcon::Information);
				}
				RegCloseKey(hKey);
			}
		}
	}
	else
	{
		RegCloseKey(hKey);
	}
}

[STAThread]
void Main(array<String^>^ args)
{
	Application::EnableVisualStyles();
	Application::SetCompatibleTextRenderingDefault(false);

	checkStartup();

	UWFMonitor::MyForm form;
	Application::Run(%form);
}
