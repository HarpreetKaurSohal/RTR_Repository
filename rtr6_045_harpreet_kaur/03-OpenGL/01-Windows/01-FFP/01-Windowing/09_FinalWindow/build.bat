cl.exe /c /EHsc FinalWindow.c
rc.exe window.rc
link.exe FinalWindow.obj window.res User32.lib GDI32.lib /SUBSYSTEM:WINDOWS