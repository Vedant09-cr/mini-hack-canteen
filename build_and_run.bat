@echo off
gcc -Iinclude student1_ui\ui.c student2_backend\orders.c student3_main\main.c -o SmartCanteen.exe
if %errorlevel% equ 0 (
    SmartCanteen.exe
)
