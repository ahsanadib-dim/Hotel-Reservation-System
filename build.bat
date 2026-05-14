@echo off
cls
echo ========================================
echo    COMPILING HOTEL SYSTEM
echo ========================================
echo.

echo Cleaning old files...
del *.exe 2>nul
del *.o 2>nul

echo Compiling files...
gcc -c main.c
gcc -c auth.c
gcc -c guest.c
gcc -c admin.c
gcc -c utils.c
gcc -c file_ops.c

echo Linking...
gcc main.o auth.o guest.o admin.o utils.o file_ops.o -o hotel.exe

if exist hotel.exe (
    echo.
    echo SUCCESS! Running program...
    echo.
    hotel.exe
) else (
    echo FAILED! Check errors above.
    pause
)