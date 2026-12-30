@echo off
g++ -std=c++17 -Wall -Wextra src\main.cpp src\file_io.cpp src\billing.cpp src\tests.cpp -o mess_app.exe
if %errorlevel% equ 0 mess_app.exe