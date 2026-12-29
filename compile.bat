@echo off
:: RoFtaCD 
 
:: 创建room_list.data文件并写入0
echo 0 > room_list.data
 
:: 切换到source目录
cd source
 
g++ -O2 -std=c++17 -static game_data.cpp game.cpp account.cpp endless.cpp poker.cpp main.cpp rule.cpp -o ../play

:: 返回到上级目录
cd ..
 
:: 遍历1到128的房间目录并删除它们（如果存在）
for /L %%i in (1,1,128) do (
    if exist "room%%i" (
        rmdir /s /q "room%%i"
    )
)
 
:: 脚本结束
echo Compile finished.