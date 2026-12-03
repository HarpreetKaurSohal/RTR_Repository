cl.exe /c /EHsc FullScreenWindow.c
rc.exe window.rc
link.exe FullScreenWindow.obj window.res User32.lib GDI32.lib /SUBSYSTEM:WINDOWS