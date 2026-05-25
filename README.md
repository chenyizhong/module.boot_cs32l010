# TinyMCU Boot软体

这是一个用于处理给TinyMcu OTA升级的Boot程序，主要处理跟SOC进行数据传输功能。

## 版本信息

查看[版本历史记录](VERSION.md)获取详细的版本更新信息。

## 功能特性

- 支持TinyMcu IIC通信协议的升级
- 支持TinyMcu UART通信协议的升级

## 目录结构

```
Core/
├── include/                   # 头文件
│   └── cs32l010_hal_conf.h    # cs32l010芯片硬件库头文件
│   └── cs32l010_it.h          # cs32l010芯片中断函数头文件
│   └── i2c_config.h           # i2c硬件配置头文件
│   └── log_config.h           # 打印配置头文件
│   └── main.h                 # 主函数头文件
│   └── systemClock.h          # 系统时钟配置头文件
│   └── uart_config.h          # uart硬件配置头文件
├── src/                       # 源代码
│   └── cs32l010_hal_conf.h    # cs32l010芯片硬件库源文件
│   └── cs32l010_it.h          # cs32l010芯片中断函数源文件
│   └── i2c_config.h           # i2c硬件配置源文件
│   └── log_config.h           # 打印配置源文件
│   └── main.h                 # 主函数源文件
│   └── systemClock.h          # 系统时钟配置源文件
│   └── uart_config.h          # uart硬件配置源文件
Drivers/
├── BSP/                       # 头文件








├── README.md                  # 本文档
└── VERSION.md                 # 版本历史
```

## 依赖组件


## 配置说明
主要配置项在`core.subboard`目录下:

- SubBoard_HAL_IIC.h - 硬件IIC配置
- SubBoard_HAL_UART.h - 硬件UART配置


## EventLoop 事件说明
### SubBoard Events


## 使用示例



## 单元测试



## API参考

详细的API说明请参考[SubBoard.h](include/SubBoard.h)文件。

## 联系方式

如有问题，请联系：
- 技术支持：[wushengwen@johnsonfitness.com](mailto:wushengwen@johnsonfitness.com)
- 问题反馈：[issues](https://bitbucket.org/johnsonhealthtech/core.subboard/jira)

## 许可证

Copyright © 2025 Johnson Health Tech. All rights reserved.