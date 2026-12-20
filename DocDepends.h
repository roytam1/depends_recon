// DocDepends.h : interface of the CDocDepends class
//

#ifndef __DOCDEPENDS_H__
#define __DOCDEPENDS_H__

#ifndef IMAGE_DOS_SIGNATURE
typedef struct _DEPENDS_DATA_DIRECTORY
{
	DWORD VirtualAddress;
	DWORD Size;
} IMAGE_DATA_DIRECTORY;

typedef struct _IMAGE_FILE_HEADER
{
	WORD Machine;
	WORD NumberOfSections;
	DWORD TimeDateStamp;
	DWORD PointerToSymbolTable;
	DWORD NumberOfSymbols;
	WORD SizeOfOptionalHeader;
	WORD Characteristics;
} IMAGE_FILE_HEADER;

typedef struct _IMAGE_OPTIONAL_HEADER
{
	WORD Magic;
	BYTE MajorLinkerVersion;
	BYTE MinorLinkerVersion;
	DWORD SizeOfCode;
	DWORD SizeOfInitializedData;
	DWORD SizeOfUninitializedData;
	DWORD AddressOfEntryPoint;
	DWORD BaseOfCode;
	DWORD BaseOfData;
	DWORD ImageBase;
	DWORD SectionAlignment;
	DWORD FileAlignment;
	WORD MajorOperatingSystemVersion;
	WORD MinorOperatingSystemVersion;
	WORD MajorImageVersion;
	WORD MinorImageVersion;
	WORD MajorSubsystemVersion;
	WORD MinorSubsystemVersion;
	DWORD Win32VersionValue;
	DWORD SizeOfImage;
	DWORD SizeOfHeaders;
	DWORD CheckSum;
	WORD Subsystem;
	WORD DllCharacteristics;
	DWORD SizeOfStackReserve;
	DWORD SizeOfStackCommit;
	DWORD SizeOfHeapReserve;
	DWORD SizeOfHeapCommit;
	DWORD LoaderFlags;
	DWORD NumberOfRvaAndSizes;
	IMAGE_DATA_DIRECTORY DataDirectory[16];
} IMAGE_OPTIONAL_HEADER;

typedef struct _DEPENDS_IMAGE_OPTIONAL_HEADER64
{
	WORD Magic;
	BYTE MajorLinkerVersion;
	BYTE MinorLinkerVersion;
	DWORD SizeOfCode;
	DWORD SizeOfInitializedData;
	DWORD SizeOfUninitializedData;
	DWORD AddressOfEntryPoint;
	DWORD BaseOfCode;
	unsigned __int64 ImageBase;
	DWORD SectionAlignment;
	DWORD FileAlignment;
	WORD MajorOperatingSystemVersion;
	WORD MinorOperatingSystemVersion;
	WORD MajorImageVersion;
	WORD MinorImageVersion;
	WORD MajorSubsystemVersion;
	WORD MinorSubsystemVersion;
	DWORD Win32VersionValue;
	DWORD SizeOfImage;
	DWORD SizeOfHeaders;
	DWORD CheckSum;
	WORD Subsystem;
	WORD DllCharacteristics;
	unsigned __int64 SizeOfStackReserve;
	unsigned __int64 SizeOfStackCommit;
	unsigned __int64 SizeOfHeapReserve;
	unsigned __int64 SizeOfHeapCommit;
	DWORD LoaderFlags;
	DWORD NumberOfRvaAndSizes;
	IMAGE_DATA_DIRECTORY DataDirectory[16];
} IMAGE_OPTIONAL_HEADER64;

typedef struct _IMAGE_SECTION_HEADER
{
	BYTE Name[8];
	DWORD VirtualSize;
	DWORD VirtualAddress;
	DWORD SizeOfRawData;
	DWORD PointerToRawData;
	DWORD PointerToRelocations;
	DWORD PointerToLinenumbers;
	WORD NumberOfRelocations;
	WORD NumberOfLinenumbers;
	DWORD Characteristics;
} IMAGE_SECTION_HEADER;

typedef struct _IMAGE_IMPORT_DESCRIPTOR
{
	DWORD OriginalFirstThunk;
	DWORD TimeDateStamp;
	DWORD ForwarderChain;
	DWORD Name;
	DWORD FirstThunk;
} IMAGE_IMPORT_DESCRIPTOR;

typedef struct _DEPENDS_IMAGE_DELAY_IMPORT_DESCRIPTOR
{
	DWORD grAttrs;
	DWORD rvaDLLName;
	DWORD rvaHmod;
	DWORD rvaIAT;
	DWORD rvaINT;
	DWORD rvaBoundIAT;
	DWORD rvaUnloadIAT;
	DWORD dwTimeStamp;
} IMAGE_DELAY_IMPORT_DESCRIPTOR;

typedef struct _IMAGE_EXPORT_DIRECTORY
{
	DWORD Characteristics;
	DWORD TimeDateStamp;
	WORD MajorVersion;
	WORD MinorVersion;
	DWORD Name;
	DWORD Base;
	DWORD NumberOfFunctions;
	DWORD NumberOfNames;
	DWORD AddressOfFunctions;
	DWORD AddressOfNames;
	DWORD AddressOfNameOrdinals;
} IMAGE_EXPORT_DIRECTORY;

#define IMAGE_DOS_SIGNATURE 0x5A4D
#define IMAGE_NT_SIGNATURE 0x00004550
#define IMAGE_DIRECTORY_ENTRY_EXPORT 0
#define IMAGE_DIRECTORY_ENTRY_IMPORT 1
#define IMAGE_DIRECTORY_ENTRY_DEBUG 6
#define IMAGE_DIRECTORY_ENTRY_DELAY_IMPORT 13
#endif

struct Function;
struct ModuleData;
class CTreeViewModules;
class CListViewModules;
class CListViewFunction;

struct Function
{
	Function* pNext;        // +0
	int ordinal;            // +4
	int hint;               // +8
	DWORD address;          // +12
	union
	{
		char* pszForwarder; // +16 exports
		Function* pResolvedExport; // +16 imports
	} u;
	char szName[1];         // +20 (null terminated)
};

struct ModuleData
{
	DWORD bProcessed;       // +0
	DWORD timeDateStamp;    // +4 packed DOS date/time
	DWORD fileSize;         // +8
	DWORD attributes;       // +12
	DWORD machine;          // +16
	DWORD subsystem;        // +20
	DWORD imageBase;        // +24
	DWORD imageVersion;     // +28
	DWORD linkerVersion;    // +32
	DWORD osVersion;        // +36
	DWORD subsystemVersion; // +40
	DWORD fileVersionMS;    // +44
	DWORD fileVersionLS;    // +48
	DWORD productVersionMS; // +52
	DWORD productVersionLS; // +56
	Function* pExports;     // +60
	int debugInfo;          // +64
	char* pszError;         // +68
	BOOL bMissing;          // +72
	char* pszFileName;      // +76 points into szPath
	char szPath[1];         // +80
};

struct Module
{
	Module* pNext;          // +0
	Module* pDependents;    // +4
	Function* pImports;     // +8
	Module* pResolved;      // +12
	int depth;              // +16
	BOOL bImportError;      // +20
	BOOL bForwarder;        // +24
	ModuleData* pData;      // +28
	char* pszDisplayFileName;
	char* pszDisplayFilePath;
	DWORD imageBaseHigh;
	BOOL bPE64;
	BOOL bDelayLoad;
};

inline LPCSTR GetModuleDisplayFileName(Module* pModule)
{
	return pModule->pszDisplayFileName ?
		pModule->pszDisplayFileName : pModule->pData->pszFileName;
}

inline LPCSTR GetModuleDisplayFilePath(Module* pModule)
{
	return pModule->pszDisplayFilePath ?
		pModule->pszDisplayFilePath : pModule->pData->szPath;
}

class CDocDepends : public CDocument
{
protected: // create from serialization only
	CDocDepends();
	DECLARE_DYNCREATE(CDocDepends)

// Attributes
public:
	HANDLE m_hFile;
	LPVOID m_lpBase;
	IMAGE_FILE_HEADER* m_pFileHeader;
	IMAGE_OPTIONAL_HEADER* m_pOptionalHeader;
	IMAGE_SECTION_HEADER* m_pSectionHeaders;
	BOOL m_bMemoryError;
	BOOL m_bCircular;
	BOOL m_bMachineMismatch;
	int m_machine;
	Module* m_pRootModule;

	CTreeViewModules* m_pTreeView;
	CListViewModules* m_pModulesView;
	CListViewFunction* m_pImportsView;
	CListViewFunction* m_pExportsView;
	BOOL m_bViewFullPath;
	Module* m_pCurrentModule;
	int m_nMaxOrdinalDigits;
	int m_nMaxHintDigits;
	int m_nImportCount;
	int m_nExportCount;
	int m_anColumnWidth[4];
	BOOL m_bPE64;

	Module* GetRootModule() const { return m_pRootModule; }
	Module* GetCurrentModule() const { return m_pCurrentModule; }
	BOOL GetViewFullPath() const { return m_bViewFullPath; }

	void PrepareTreeDisplayNames();

	Module* CreateModule(LPCSTR lpszFileName, int nDepth);
	Function* CreateFunction(int ordinal, int hint, LPCSTR lpszName, DWORD address, LPCSTR lpszForwarder);
	void FreeModuleList(Module* pModule);
	Module* FindModule(Module* pModule, LPCSTR lpszPath);
	void SetModuleError(Module* pModule, LPCSTR lpszFormat, ...);
	void UpdateViews(Module* pModule);

	BOOL ProcessModule(Module* pModule);
	void ShowProperties(Module* pModule);

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDocDepends)
	public:
	virtual BOOL OnOpenDocument(LPCTSTR lpszPathName);
	virtual void DeleteContents();
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CDocDepends();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:
	BOOL ParseHeaders(Module* pModule);
	BOOL ReadFileInfo(Module* pModule);
	BOOL ReadOptionalHeader(Module* pModule);
	BOOL ReadVersionInfo(Module* pModule);
	BOOL ParseImports(Module* pModule);
	BOOL ParseDelayImports(Module* pModule);
	BOOL ParseImportThunks(Module* pChild, BYTE* pBase, DWORD dwThunkRVA,
		DWORD dwAddressRVA);
	BOOL ParseExports(Module* pModule);
	BOOL ResolveImports(Module* pModule);
	BOOL ReadDebugInfo(Module* pModule);
	void PrepareModuleTreeNames(Module* pModule, DWORD dwRootMachine);
	IMAGE_SECTION_HEADER* FindSection(DWORD dwRVA);
	IMAGE_DATA_DIRECTORY* GetDataDirectory(int nIndex);
	static DWORD ConvertTime(FILETIME* lpFileTime);

// Generated message map functions
protected:
	//{{AFX_MSG(CDocDepends)
	afx_msg void OnUpdateViewFullPath(CCmdUI* pCmdUI);
	afx_msg void OnViewFullPath();
	afx_msg void OnExpandAll();
	afx_msg void OnRefresh();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

#endif //__DOCDEPENDS_H__
