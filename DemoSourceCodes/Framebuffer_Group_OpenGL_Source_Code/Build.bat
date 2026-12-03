cls

cl.exe /c /EHsc /I "C:\\glew-2.1.0-win32\\glew-2.1.0\\include" /I "C:\\RTR_06\\FramebufferGroup_FinalDemo\\Template\\vcpkg\\installed\\x64-windows\\include" OGL.cpp

rc.exe OGL.rc

link.exe OGL.obj OGL.res User32.lib GDI32.lib /LIBPATH:"C:\\glew-2.1.0-win32\\glew-2.1.0\\lib\\Release\\x64" /LIBPATH:"C:\\RTR_06\\FramebufferGroup_FinalDemo\\Template\\vcpkg\\installed\x64-windows\\lib" /SUBSYSTEM:WINDOWS

OGL.exe
