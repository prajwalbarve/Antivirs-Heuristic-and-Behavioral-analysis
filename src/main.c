#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <commctrl.h>
#include <shlobj.h> // For SHBrowseForFolder
#include <shlwapi.h> // For PathCombine
#include <stdio.h>
#include "resource.h"

// --- Global Variables ---
HINSTANCE hInst;
HWND hDlg;
HWND hListView;
HWND hStatusLabel;

// --- Forward Declarations ---
INT_PTR CALLBACK DlgProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam);
void InitializeUI(HWND hDlg);
void HandleScan(HWND hDlg);
void ScanDirectory(const char* dirPath);
void AnalyzeFile(const char* filePath);
void AddResultToList(const char* filePath, const char* result);
void SetStatus(const char* text);

// --- Entry Point ---
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
    hInst = hInstance;
    
    // The main dialog is created non-modally.
    hDlg = CreateDialog(hInstance, MAKEINTRESOURCE(ID_MAIN_DIALOG), 0, DlgProc);
    if (!hDlg)
    {
        MessageBox(NULL, "Failed to create dialog!", "Error", MB_ICONEXCLAMATION | MB_OK);
        return 1;
    }

    ShowWindow(hDlg, nCmdShow);
    UpdateWindow(hDlg);

    // Message loop
    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0))
    {
        // Allow user to use TAB key to navigate controls
        if (!IsDialogMessage(hDlg, &msg))
        {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }

    return (int)msg.wParam;
}

// --- Main Dialog Procedure ---
INT_PTR CALLBACK DlgProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    _Pragma("GCC diagnostic push")
    _Pragma("GCC diagnostic ignored \"-Wswitch\"")
    {
        case WM_INITDIALOG:
            InitializeUI(hDlg);
            return (INT_PTR)TRUE;

        case WM_COMMAND:
            switch (LOWORD(wParam))
            {
                case IDC_SCAN_BUTTON:
                    HandleScan(hDlg);
                    break;
            }
            return (INT_PTR)TRUE;

        case WM_CLOSE:
            DestroyWindow(hDlg);
            return (INT_PTR)TRUE;
        
        case WM_DESTROY:
            PostQuitMessage(0);
            return (INT_PTR)TRUE;
    }
    _Pragma("GCC diagnostic pop")
    return (INT_PTR)FALSE;
}

// --- UI and Logic Functions ---

void InitializeUI(HWND hDlg)
{
    // Set application icon to the system's shield icon
    SendMessage(hDlg, WM_SETICON, ICON_BIG, (LPARAM)LoadIcon(NULL, IDI_SHIELD));
    SendMessage(hDlg, WM_SETICON, ICON_SMALL, (LPARAM)LoadIcon(NULL, IDI_SHIELD));

    // Get handles to controls
    hListView = GetDlgItem(hDlg, IDC_RESULT_LIST);
    hStatusLabel = GetDlgItem(hDlg, IDC_STATUS_LABEL);

    // Initialize the List View columns
    ListView_SetExtendedListViewStyle(hListView, LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);
    LV_COLUMN lvc;
    lvc.mask = LVCF_TEXT | LVCF_WIDTH | LVCF_SUBITEM;
    
    lvc.iSubItem = 0;
    lvc.pszText = "File";
    lvc.cx = 280;
    ListView_InsertColumn(hListView, 0, &lvc);

    lvc.iSubItem = 1;
    lvc.pszText = "Result";
    lvc.cx = 100;
    ListView_InsertColumn(hListView, 1, &lvc);

    SetStatus("Ready. Click 'Scan Directory...' to begin.");
}

void HandleScan(HWND hDlg)
{
    BROWSEINFOA bi = { 0 };
    bi.hwndOwner = hDlg;
    bi.lpszTitle = "Select a directory to scan";
    bi.ulFlags = BIF_RETURNONLYFSDIRS | BIF_NEWDIALOGSTYLE;

    LPITEMIDLIST pidl = SHBrowseForFolderA(&bi);

    if (pidl != NULL)
    {
        char selectedDir[MAX_PATH];
        if (SHGetPathFromIDListA(pidl, selectedDir))
        {
            ListView_DeleteAllItems(hListView);
            SetStatus("Scanning...");
            // We are using a separate thread for scanning in a real app
            // but for this PoC we will block the UI briefly.
            ScanDirectory(selectedDir);
            SetStatus("Scan complete.");
        }
        CoTaskMemFree(pidl);
    }
}

void ScanDirectory(const char* dirPath)
{
    char searchPath[MAX_PATH];
    PathCombineA(searchPath, dirPath, "*");

    WIN32_FIND_DATAA findData;
    HANDLE hFind = FindFirstFileA(searchPath, &findData);

    if (hFind == INVALID_HANDLE_VALUE)
    {
        AddResultToList("Error", "Could not open directory.");
        return;
    }

    do
    {
        // Skip "." and ".." directories
        if (strcmp(findData.cFileName, ".") != 0 && strcmp(findData.cFileName, "..") != 0)
        {
            char fullPath[MAX_PATH];
            PathCombineA(fullPath, dirPath, findData.cFileName);

            if (findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
            {
                // Recursively scan subdirectories
                ScanDirectory(fullPath);
            }
            else
            {
                // Analyze the file
                AnalyzeFile(fullPath);
            }
        }
    } while (FindNextFileA(hFind, &findData) != 0);

    FindClose(hFind);
}

// THIS IS THE CORE HEURISTIC LOGIC
void AnalyzeFile(const char* filePath)
{
    // --- Heuristic 1: Suspicious file extensions ---
    const char* suspiciousExtensions[] = {".pif", ".scr", ".bat", ".cmd", NULL};
    const char* extension = PathFindExtensionA(filePath);
    if (extension) {
        for (int i = 0; suspiciousExtensions[i]; i++) {
            if (_stricmp(extension, suspiciousExtensions[i]) == 0) {
                AddResultToList(filePath, "Suspicious Extension");
                return; // Found something, no need to check further
            }
        }
    }

    // --- Heuristic 2: Check file entropy for packing/encryption ---
    // (A more complex implementation would go here)
    // For this PoC, we are just showing the structure.
    
    // --- Heuristic 3: Scan for suspicious strings within the file ---
    // (A file I/O and string search implementation would go here)

    // If no rules matched, we can consider it clean for this PoC
    // AddResultToList(filePath, "Clean"); // Optional: show clean files
}

void AddResultToList(const char* filePath, const char* result)
{
    LV_ITEM lvi;
    lvi.mask = LVIF_TEXT;
    lvi.iItem = ListView_GetItemCount(hListView);
    
    lvi.iSubItem = 0;
    lvi.pszText = (LPSTR)filePath;
    int index = ListView_InsertItem(hListView, &lvi);

    lvi.iSubItem = 1;
    lvi.pszText = (LPSTR)result;
    ListView_SetItem(hListView, &lvi);
}

void SetStatus(const char* text)
{
    SetWindowTextA(hStatusLabel, text);
}
