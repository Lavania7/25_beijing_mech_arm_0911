# 25_beijing_mech_arm_0911

这是 RoboMaster BNGU 机器人战队 2025赛季工程机器人机械臂主控代码

此工程的最初版本于 2025-09-11 上机调试（见分支archive-25-09-11），于 2026-11-25 继续开发

# Architecture

上层架构

- App   业务代码
- Bsp   外设配置
- Drv   驱动
- Lib   算法库

此工程不使用 RTOS

# Development

此工程使用 STM32CubeMX 提供CMSIS与HAL库函数，Keil MDK-ARM 进行构建，烧录，调试

# Integrity

此为完整工程代码。合作者的姓名，联系方式均在文件顶有注释，由多人共同完成的代码将只注释“BNGU”作为作者

# Details

这是BNGU战队在北京的第一版工程机器人代码，其结构简单，层次清晰，语义明确，模块轻便，便于协同开发。从比赛角度而言，它在工程复杂度和便携性之间取得了良好的平衡。之后工程机器人的程序设计亦有多次尝试，然而都不及这版代码的综合效果。

# Versions

[1.0.0](/doc/versions/1.0.0.md) 
