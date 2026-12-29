@echo off
:: 检查是否传递了一个参数（目录名）
if "%~1"=="" (
    echo 请提供一个目录名作为参数。
    exit /b 1
)
 
:: 检查目录是否存在，如果不存在则创建
if not exist "%~1" (
    mkdir "%~1"
)
 
:: 切换到新目录
cd /d "%~1"
 
:: 创建并初始化数据文件
echo.0 > regicide_0.data
echo.0 > regicide_1.data
echo.0 > regicide_2.data
echo.0 > regicide_3.data
echo.0 -1 -1 > game_status.data
echo.0 > desktop.data
echo.0 > card_heap.data
echo.0 > boss_heap.data
echo.0 > discard_heap.data
echo.0 > regicide_show.data
echo.0 > playerID.data
echo.0 > endless.data
echo.0 > tarot.data

