#!/bin/bash
#RoFtaCD
chmod +x clear.sh
echo 0 >room_list.data
cd source
make all
#make clean
cd ../
for((i = 1 ;i <= 128; i++)) do
    if test -d "room$i" ; then
        rm -r "room$i"
    fi
done 