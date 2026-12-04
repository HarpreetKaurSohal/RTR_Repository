@echo off
rem Set GLEW_DIR and VCPKG_ROOT to match your machine. Install Assimp with: vcpkg install assimp:x64-windows
if not defined GLEW_DIR set "GLEW_DIR=C:\glew-2.1.0"
if not defined VCPKG_ROOT set "VCPKG_ROOT=%~dp0vcpkg"

cl.exe /c /EHsc /I "%GLEW_DIR%\include" /I "%VCPKG_ROOT%\installedd-windows\include" OGL.cpp || exit /b 1

rc.exe OGL.rc || exit /b 1

link.exe OGL.obj OGL.res User32.lib GDI32.lib /LIBPATH:"%GLEW_DIR%\lib\Released" /LIBPATH:"%VCPKG_ROOT%\installedd-windows\lib" /SUBSYSTEM:WINDOWS || exit /b 1

OGL.exe
