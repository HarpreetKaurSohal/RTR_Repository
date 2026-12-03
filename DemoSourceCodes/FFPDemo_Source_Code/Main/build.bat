cls
cl.exe /c /EHsc OGL.c                      
cl.exe /c /EHsc SceneManager.c   
cl.exe /c /EHsc Scenes\Intro\Intro.c                 
cl.exe /c /EHsc Scenes\Scene1\Scene1.c
cl.exe /c /EHsc Scenes\Scene2\Scene2.c
cl.exe /c /EHsc Scenes\Scene3\Scene3.c
cl.exe /c /EHsc Scenes\Scene4\Scene4.c
cl.exe /c /EHsc Scenes\Scene5\Scene5.c
cl.exe /c /EHsc Scenes\Scene6\Scene6.c
rc.exe OGL.rc
link.exe OGL.obj SceneManager.obj Intro.obj Scene1.obj Scene2.obj Scene3.obj Scene4.obj Scene5.obj Scene6.obj OGL.res User32.lib GDI32.lib /SUBSYSTEM:WINDOWS
