#!/bin/bash
echo "run Download shell"

# jlink 安装路径
Jlink_Install_Path_Addr='/Applications/SEGGER/JLink_V770b/'
# 当前工作文件夹的路径
Project_Base_Address=$(pwd)
# 切换到Jlink安装的路径中
cd $Jlink_Install_Path_Addr

# debug log output
# ls
# echo $Project_Base_Address

JLinkExe -autoconnect 1 -device CS32L010F8 -if swd -speed 4000 -commandfile $Project_Base_Address/download.jlink

JLinkExe -autoconnect 1 -device CS32L010F8 -if swd -speed 4000 -commandfile $Project_Base_Address/download.jlink
