@echo off
REM Builds bin\scoverlay.exe with the Visual Studio 2022 Build Tools (C++). The version comes from VERSION. Fails loud, exit code non-zero.
setlocal EnableDelayedExpansion
cd /d "%~dp0"
if not exist bin mkdir bin
set /p SCVER=<VERSION
if not defined SCVER ( echo [build] VERSION is empty & exit /b 1 )
set "VSDIR="
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
for /f "usebackq tokens=*" %%i in (`"!VSWHERE!" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VSDIR=%%i"
if not defined VSDIR ( echo [build] no Visual Studio C++ tools & exit /b 1 )
call "!VSDIR!\VC\Auxiliary\Build\vcvars64.bat" >nul 2>nul || ( echo [build] vcvars64 failed & exit /b 1 )
cl /nologo /std:c++17 /O2 /EHsc /MT /W3 /utf-8 /DUNICODE /D_UNICODE /DNOMINMAX /DSC_VERSION=\"!SCVER!\" /I3rdparty src\scoverlay.cpp /Fo:bin\scoverlay.obj /Fe:bin\scoverlay.exe /link /SUBSYSTEM:WINDOWS /LIBPATH:3rdparty\openvr openvr_api.lib d3d11.lib dxgi.lib d3dcompiler.lib ws2_32.lib user32.lib gdi32.lib winmm.lib shell32.lib ole32.lib gdiplus.lib winhttp.lib /LIBPATH:3rdparty\velopack velopack_libc_win_x64_msvc.lib ntdll.lib userenv.lib bcrypt.lib advapi32.lib || ( echo [build] compile failed & exit /b 1 )
del bin\scoverlay.obj
copy /y 3rdparty\openvr\openvr_api.dll bin\ >nul || ( echo [build] openvr_api.dll missing & exit /b 1 )
echo [build] ok: %~dp0bin\scoverlay.exe (version !SCVER!)
