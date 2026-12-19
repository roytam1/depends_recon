# Microsoft Developer Studio Generated NMAKE File, Format Version 4.10
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Application" 0x0101

!IF "$(CFG)" == ""
CFG=depends_recon - Win32 Debug
!MESSAGE No configuration specified.  Defaulting to depends_recon - Win32\
 Debug.
!ENDIF 

!IF "$(CFG)" != "depends_recon - Win32 Release" && "$(CFG)" !=\
 "depends_recon - Win32 Debug"
!MESSAGE Invalid configuration "$(CFG)" specified.
!MESSAGE You can specify a configuration when running NMAKE on this makefile
!MESSAGE by defining the macro CFG on the command line.  For example:
!MESSAGE 
!MESSAGE NMAKE /f "depends_recon.mak" CFG="depends_recon - Win32 Debug"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "depends_recon - Win32 Release" (based on "Win32 (x86) Application")
!MESSAGE "depends_recon - Win32 Debug" (based on "Win32 (x86) Application")
!MESSAGE 
!ERROR An invalid configuration is specified.
!ENDIF 

!IF "$(OS)" == "Windows_NT"
NULL=
!ELSE 
NULL=nul
!ENDIF 
################################################################################
# Begin Project
RSC=rc.exe
MTL=mktyplib.exe
F90=fl32.exe
CPP=cl.exe

!IF  "$(CFG)" == "depends_recon - Win32 Release"

# PROP BASE Use_MFC 5
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "Release"
# PROP BASE Intermediate_Dir "Release"
# PROP BASE Target_Dir ""
# PROP Use_MFC 5
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "Release"
# PROP Intermediate_Dir "Release"
# PROP Target_Dir ""
OUTDIR=.\Release
INTDIR=.\Release

ALL : "$(OUTDIR)\depends_recon.exe"

CLEAN : 
	-@erase "$(INTDIR)\ChildFrm.obj"
	-@erase "$(INTDIR)\depends_recon.obj"
	-@erase "$(INTDIR)\depends_recon.pch"
	-@erase "$(INTDIR)\depends_recon.res"
	-@erase "$(INTDIR)\DlgAbout.obj"
	-@erase "$(INTDIR)\DlgViewer.obj"
	-@erase "$(INTDIR)\DocDepends.obj"
	-@erase "$(INTDIR)\ListViewFunction.obj"
	-@erase "$(INTDIR)\ListViewModules.obj"
	-@erase "$(INTDIR)\TreeViewModules.obj"
	-@erase "$(INTDIR)\DynApi.obj"
	-@erase "$(INTDIR)\MainFrm.obj"
	-@erase "$(INTDIR)\StdAfx.obj"
	-@erase "$(OUTDIR)\depends_recon.exe"

"$(OUTDIR)" :
    if not exist "$(OUTDIR)/$(NULL)" mkdir "$(OUTDIR)"

# ADD BASE F90 /Ox /I "Release/" /c /nologo
# ADD F90 /Ox /I "Release/" /c /nologo
F90_PROJ=/Ox /I "Release/" /c /nologo /Fo"Release/" 
F90_OBJS=.\Release/
# ADD BASE CPP /nologo /MT /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /Yu"stdafx.h" /c
# ADD CPP /nologo /MT /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS" /Yu"stdafx.h" /c
CPP_PROJ=/nologo /MT /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D\
 "_MBCS" /Fp"$(INTDIR)/depends_recon.pch" /Yu"stdafx.h" /Fo"$(INTDIR)/" /c 
CPP_OBJS=.\Release/
CPP_SBRS=.\.
# ADD BASE MTL /nologo /D "NDEBUG" /win32
# ADD MTL /nologo /D "NDEBUG" /win32
MTL_PROJ=/nologo /D "NDEBUG" /win32 
# ADD BASE RSC /l 0xc04 /d "NDEBUG"
# ADD RSC /l 0xc04 /d "NDEBUG"
RSC_PROJ=/l 0x409 /fo"$(INTDIR)/depends_recon.res" /d "NDEBUG" 
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
BSC32_FLAGS=/nologo /o"$(OUTDIR)/depends_recon.bsc" 
BSC32_SBRS= \
	
LINK32=link.exe
# ADD BASE LINK32 /nologo /subsystem:windows /machine:I386
# ADD LINK32 /nologo /subsystem:windows /machine:I386
LINK32_FLAGS=/nologo /subsystem:windows /incremental:no\
 /pdb:"$(OUTDIR)/depends_recon.pdb" /machine:I386\
 /out:"$(OUTDIR)/depends_recon.exe" version.lib
LINK32_OBJS= \
	"$(INTDIR)\ChildFrm.obj" \
	"$(INTDIR)\depends_recon.obj" \
	"$(INTDIR)\depends_recon.res" \
	"$(INTDIR)\DlgAbout.obj" \
	"$(INTDIR)\DlgViewer.obj" \
	"$(INTDIR)\DocDepends.obj" \
	"$(INTDIR)\ListViewFunction.obj" \
	"$(INTDIR)\ListViewModules.obj" \
	"$(INTDIR)\MainFrm.obj" \
	"$(INTDIR)\StdAfx.obj" \
	"$(INTDIR)\TreeViewModules.obj" \
	"$(INTDIR)\DynApi.obj" \
	"support\DynImp.obj"

"$(OUTDIR)\depends_recon.exe" : "$(OUTDIR)" $(DEF_FILE) $(LINK32_OBJS)
    $(LINK32) @<<
  $(LINK32_FLAGS) $(LINK32_OBJS)
<<

!ELSEIF  "$(CFG)" == "depends_recon - Win32 Debug"

# PROP BASE Use_MFC 5
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "Debug"
# PROP BASE Intermediate_Dir "Debug"
# PROP BASE Target_Dir ""
# PROP Use_MFC 5
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "Debug"
# PROP Intermediate_Dir "Debug"
# PROP Target_Dir ""
OUTDIR=.\Debug
INTDIR=.\Debug

ALL : "$(OUTDIR)\depends_recon.exe"

CLEAN : 
	-@erase "$(INTDIR)\ChildFrm.obj"
	-@erase "$(INTDIR)\depends_recon.obj"
	-@erase "$(INTDIR)\depends_recon.pch"
	-@erase "$(INTDIR)\depends_recon.res"
	-@erase "$(INTDIR)\DlgAbout.obj"
	-@erase "$(INTDIR)\DlgViewer.obj"
	-@erase "$(INTDIR)\DocDepends.obj"
	-@erase "$(INTDIR)\ListViewFunction.obj"
	-@erase "$(INTDIR)\ListViewModules.obj"
	-@erase "$(INTDIR)\TreeViewModules.obj"
	-@erase "$(INTDIR)\DynApi.obj"
	-@erase "$(INTDIR)\MainFrm.obj"
	-@erase "$(INTDIR)\StdAfx.obj"
	-@erase "$(INTDIR)\vc40.idb"
	-@erase "$(INTDIR)\vc40.pdb"
	-@erase "$(OUTDIR)\depends_recon.exe"
	-@erase "$(OUTDIR)\depends_recon.ilk"
	-@erase "$(OUTDIR)\depends_recon.pdb"

"$(OUTDIR)" :
    if not exist "$(OUTDIR)/$(NULL)" mkdir "$(OUTDIR)"

# ADD BASE F90 /Zi /I "Debug/" /c /nologo
# ADD F90 /Zi /I "Debug/" /c /nologo
F90_PROJ=/Zi /I "Debug/" /c /nologo /Fo"Debug/" /Fd"Debug/depends_recon.pdb" 
F90_OBJS=.\Debug/
# ADD BASE CPP /nologo /MTd /W3 /Gm /GX /Zi /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_MBCS" /Yu"stdafx.h" /c
# ADD CPP /nologo /MTd /W3 /Gm /GX /Zi /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_MBCS" /Yu"stdafx.h" /c
CPP_PROJ=/nologo /MTd /W3 /Gm /GX /Zi /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS"\
 /D "_MBCS" /Fp"$(INTDIR)/depends_recon.pch" /Yu"stdafx.h" /Fo"$(INTDIR)/"\
 /Fd"$(INTDIR)/" /c 
CPP_OBJS=.\Debug/
CPP_SBRS=.\.
# ADD BASE MTL /nologo /D "_DEBUG" /win32
# ADD MTL /nologo /D "_DEBUG" /win32
MTL_PROJ=/nologo /D "_DEBUG" /win32 
# ADD BASE RSC /l 0xc04 /d "_DEBUG"
# ADD RSC /l 0xc04 /d "_DEBUG"
RSC_PROJ=/l 0x409 /fo"$(INTDIR)/depends_recon.res" /d "_DEBUG" 
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
BSC32_FLAGS=/nologo /o"$(OUTDIR)/depends_recon.bsc" 
BSC32_SBRS= \
	
LINK32=link.exe
# ADD BASE LINK32 /nologo /subsystem:windows /debug /machine:I386
# ADD LINK32 /nologo /subsystem:windows /debug /machine:I386
LINK32_FLAGS=/nologo /subsystem:windows /incremental:yes\
 /pdb:"$(OUTDIR)/depends_recon.pdb" /debug /machine:I386\
 /out:"$(OUTDIR)/depends_recon.exe" version.lib
LINK32_OBJS= \
	"$(INTDIR)\ChildFrm.obj" \
	"$(INTDIR)\depends_recon.obj" \
	"$(INTDIR)\depends_recon.res" \
	"$(INTDIR)\DlgAbout.obj" \
	"$(INTDIR)\DlgViewer.obj" \
	"$(INTDIR)\DocDepends.obj" \
	"$(INTDIR)\ListViewFunction.obj" \
	"$(INTDIR)\ListViewModules.obj" \
	"$(INTDIR)\MainFrm.obj" \
	"$(INTDIR)\StdAfx.obj" \
	"$(INTDIR)\TreeViewModules.obj" \
	"$(INTDIR)\DynApi.obj" \
	"support\DynImp.obj"

"$(OUTDIR)\depends_recon.exe" : "$(OUTDIR)" $(DEF_FILE) $(LINK32_OBJS)
    $(LINK32) @<<
  $(LINK32_FLAGS) $(LINK32_OBJS)
<<

!ENDIF 

.for{$(F90_OBJS)}.obj:
   $(F90) $(F90_PROJ) $<  

.f{$(F90_OBJS)}.obj:
   $(F90) $(F90_PROJ) $<  

.f90{$(F90_OBJS)}.obj:
   $(F90) $(F90_PROJ) $<  

.c{$(CPP_OBJS)}.obj:
   $(CPP) $(CPP_PROJ) $<  

.cpp{$(CPP_OBJS)}.obj:
   $(CPP) $(CPP_PROJ) $<  

.cxx{$(CPP_OBJS)}.obj:
   $(CPP) $(CPP_PROJ) $<  

.c{$(CPP_SBRS)}.sbr:
   $(CPP) $(CPP_PROJ) $<  

.cpp{$(CPP_SBRS)}.sbr:
   $(CPP) $(CPP_PROJ) $<  

.cxx{$(CPP_SBRS)}.sbr:
   $(CPP) $(CPP_PROJ) $<  

################################################################################
# Begin Target

# Name "depends_recon - Win32 Release"
# Name "depends_recon - Win32 Debug"

!IF  "$(CFG)" == "depends_recon - Win32 Release"

!ELSEIF  "$(CFG)" == "depends_recon - Win32 Debug"

!ENDIF 

################################################################################
# Begin Source File

SOURCE=.\ReadMe.txt

!IF  "$(CFG)" == "depends_recon - Win32 Release"

!ELSEIF  "$(CFG)" == "depends_recon - Win32 Debug"

!ENDIF 

# End Source File
################################################################################
# Begin Source File

SOURCE=.\depends_recon.cpp
DEP_CPP_DEPEN=\
	".\ChildFrm.h"\
	".\depends_recon.h"\
	".\DocDepends.h"\
	".\DlgViewer.h"\
	".\DlgAbout.h"\
	".\TreeViewModules.h"\
	".\MainFrm.h"\
	".\StdAfx.h"\
	

"$(INTDIR)\depends_recon.obj" : $(SOURCE) $(DEP_CPP_DEPEN) "$(INTDIR)"\
 "$(INTDIR)\depends_recon.pch"


# End Source File
################################################################################
# Begin Source File

SOURCE=.\StdAfx.cpp
DEP_CPP_STDAF=\
	".\StdAfx.h"\
	

!IF  "$(CFG)" == "depends_recon - Win32 Release"

# ADD CPP /Yc"stdafx.h"

BuildCmds= \
	$(CPP) /nologo /MT /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_MBCS"\
 /Fp"$(INTDIR)/depends_recon.pch" /Yc"stdafx.h" /Fo"$(INTDIR)/" /c $(SOURCE) \
	

"$(INTDIR)\StdAfx.obj" : $(SOURCE) $(DEP_CPP_STDAF) "$(INTDIR)"
   $(BuildCmds)

"$(INTDIR)\depends_recon.pch" : $(SOURCE) $(DEP_CPP_STDAF) "$(INTDIR)"
   $(BuildCmds)

!ELSEIF  "$(CFG)" == "depends_recon - Win32 Debug"

# ADD CPP /Yc"stdafx.h"

BuildCmds= \
	$(CPP) /nologo /MTd /W3 /Gm /GX /Zi /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS"\
 /D "_MBCS" /Fp"$(INTDIR)/depends_recon.pch" /Yc"stdafx.h" /Fo"$(INTDIR)/"\
 /Fd"$(INTDIR)/" /c $(SOURCE) \
	

"$(INTDIR)\StdAfx.obj" : $(SOURCE) $(DEP_CPP_STDAF) "$(INTDIR)"
   $(BuildCmds)

"$(INTDIR)\depends_recon.pch" : $(SOURCE) $(DEP_CPP_STDAF) "$(INTDIR)"
   $(BuildCmds)

!ENDIF 

# End Source File
################################################################################
# Begin Source File

SOURCE=.\MainFrm.cpp
DEP_CPP_MAINF=\
	".\depends_recon.h"\
	".\MainFrm.h"\
	".\StdAfx.h"\
	

"$(INTDIR)\MainFrm.obj" : $(SOURCE) $(DEP_CPP_MAINF) "$(INTDIR)"\
 "$(INTDIR)\depends_recon.pch"


# End Source File
################################################################################
# Begin Source File

SOURCE=.\ChildFrm.cpp
DEP_CPP_CHILD=\
	".\ChildFrm.h"\
	".\depends_recon.h"\
	".\StdAfx.h"\
	

"$(INTDIR)\ChildFrm.obj" : $(SOURCE) $(DEP_CPP_CHILD) "$(INTDIR)"\
 "$(INTDIR)\depends_recon.pch"


# End Source File
################################################################################
# Begin Source File

################################################################################
# Begin Source File

SOURCE=.\DlgAbout.cpp
DEP_CPP_DLGABOUT=\
	".\depends_recon.h"\
	".\StdAfx.h"\
	

"$(INTDIR)\DlgAbout.obj" : $(SOURCE) $(DEP_CPP_DLGABOUT) "$(INTDIR)"\
 "$(INTDIR)\depends_recon.pch"


# End Source File
################################################################################
# Begin Source File

SOURCE=.\DlgViewer.cpp
DEP_CPP_DLGVIEWER=\
	".\depends_recon.h"\
	".\StdAfx.h"\
	

"$(INTDIR)\DlgViewer.obj" : $(SOURCE) $(DEP_CPP_DLGVIEWER) "$(INTDIR)"\
 "$(INTDIR)\depends_recon.pch"


# End Source File
################################################################################
# Begin Source File

SOURCE=.\DocDepends.cpp
DEP_CPP_DOCDEPENDS=\
	".\depends_recon.h"\
	".\StdAfx.h"\
	

"$(INTDIR)\DocDepends.obj" : $(SOURCE) $(DEP_CPP_DOCDEPENDS) "$(INTDIR)"\
 "$(INTDIR)\depends_recon.pch"


# End Source File
################################################################################
# Begin Source File

SOURCE=.\ListViewFunction.cpp
DEP_CPP_LISTVIEWFUNCTION=\
	".\depends_recon.h"\
	".\StdAfx.h"\
	

"$(INTDIR)\ListViewFunction.obj" : $(SOURCE) $(DEP_CPP_LISTVIEWFUNCTION) "$(INTDIR)"\
 "$(INTDIR)\depends_recon.pch"


# End Source File
################################################################################
# Begin Source File

SOURCE=.\ListViewModules.cpp
DEP_CPP_LISTVIEWMODULES=\
	".\depends_recon.h"\
	".\StdAfx.h"\
	

"$(INTDIR)\ListViewModules.obj" : $(SOURCE) $(DEP_CPP_LISTVIEWMODULES) "$(INTDIR)"\
 "$(INTDIR)\depends_recon.pch"


# End Source File
################################################################################
# Begin Source File

SOURCE=.\TreeViewModules.cpp
DEP_CPP_TREEVIEWMODULES=\
	".\depends_recon.h"\
	".\StdAfx.h"\
	

"$(INTDIR)\TreeViewModules.obj" : $(SOURCE) $(DEP_CPP_TREEVIEWMODULES) "$(INTDIR)"\
 "$(INTDIR)\depends_recon.pch"


# End Source File
################################################################################
# Begin Source File

SOURCE=.\DynApi.cpp
DEP_CPP_DYNAPI=\
	".\depends_recon.h"\
	".\DynApi.h"\
	".\StdAfx.h"\
	


"$(INTDIR)\DynApi.obj" : $(SOURCE) $(DEP_CPP_DYNAPI) "$(INTDIR)"\
 "$(INTDIR)\depends_recon.pch"


# End Source File
SOURCE=.\depends_recon.rc
DEP_RSC_DEPENDS_=\
	".\res\depends_recon.ico"\
	".\res\depends_recon.rc2"\
	".\res\dependsDoc.ico"\
	".\res\Toolbar.bmp"\
	

"$(INTDIR)\depends_recon.res" : $(SOURCE) $(DEP_RSC_DEPENDS_) "$(INTDIR)"
   $(RSC) $(RSC_PROJ) $(SOURCE)


# End Source File
# End Target
# End Project
################################################################################
