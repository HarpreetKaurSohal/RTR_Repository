cl.exe /c /EHsc IconWindow.c
rc.exe window.rc
link.exe IconWindow.obj window.res User32.lib GDI32.lib /SUBSYSTEM:WINDOWS