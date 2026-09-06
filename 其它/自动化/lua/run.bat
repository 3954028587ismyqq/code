
@echo off
"C:\Program Files (x86)\RedPanda-Cpp\MinGW32\bin\g++.exe" -shared -fPIC -o mathlib.dll mathlib.cpp ^
-I D:\郭嘉祺\其它\自动化\lua\include ^
-L D:\郭嘉祺\其它\自动化\lua ^
-llua54 ^
-Wl,--out-implib,mathlib.lib

if exist mathlib.dll (
echo 编译成功！
dir mathlib.dll
) else (
echo 编译失败！
)
endlocal
pause
