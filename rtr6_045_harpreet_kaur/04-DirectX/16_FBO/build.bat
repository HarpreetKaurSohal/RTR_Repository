cl.exe /c /EHsc /I C:\glew-2.1.0\include d3d.cpp
rc.exe d3d.rc
link.exe d3d.obj d3d.res /LIBPATH:C:\glew-2.1.0\lib\Release\x64 User32.lib GDI32.lib /NODEFAULTLIB:MSVCRTD /SUBSYSTEM:WINDOWS