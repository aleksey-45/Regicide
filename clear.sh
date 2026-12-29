#!/bin/bash
if [[ $# == 1 ]]; then
if [[ ! -d $1 ]]; then mkdir $1; fi
cd $1
echo 0 >regicide_0.data
echo 0 >regicide_1.data
echo 0 >regicide_2.data
echo 0 >regicide_3.data
echo 0 -1 -1 >game_status.data
echo 0 >desktop.data
echo 0 >card_heap.data
echo 0 >boss_heap.data
echo 0 >discard_heap.data
echo 0 >regicide_show.data
echo 0 >playerID.data
echo 0 >endless.data
echo 0 >tarot.data
fi
