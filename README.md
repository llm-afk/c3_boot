# 1.0.1

1. 在 `c3_boot.ld` 中将 Boot 的 Flash 链接范围限定为 `0x08000000` 至 `0x08007FFF`（32 KiB）。中断向量表仍位于 `0x08000000`。
2. Boot 的代码、只读数据和 `.data` 初值均链接到 Boot 分区。SRAM 布局沿用 188 KiB 静态数据区和 4 KiB 主栈。
3. 上电后保持复位默认时钟，不初始化外设。`app/main.c` 调用一次 `Boot_JumpToApp()`，检查 `0x08016000` 的 App 向量表。检查通过后，设置 `VTOR` 和 `MSP` 并跳到 App 的复位入口。检查失败时进入空循环，烧好 App 后复位即可重新检查。

# 1.0.0

1. 为国民技术 N32H473CEU8 建立独立的 c3_boot 最小启动工程。应用入口位于 `app/main.c`，`Driver/` 保留官方 CMSIS、GCC 启动汇编、系统时钟源码和标准外设驱动库。
2. 使用 Arm GCC 为 Cortex-M4F 生成 Thumb-2 指令，启用 FPv4-SP-D16 单精度浮点单元和硬浮点调用约定。C 代码使用 `-O2` 优化，ELF 保留 `-g3` 调试信息。
3. 配置 8 MHz 外部晶振，经二分频和 PLL 50 倍频得到 200 MHz。系统时钟和 AHB 均为 200 MHz，APB1、APB2 均为 100 MHz。开启指令缓存，Flash 读取设置为 4 个等待周期。
4. 在 `c3_boot.ld` 中将全部 512 KiB 片上 Flash 分配给本工程，地址范围为 `0x08000000` 至 `0x0807FFFF`。中断向量表位于首地址，代码、只读常量和 `.data` 的初值也存放在这段 Flash 中。
5. 将 192 KiB SRAM 划为 188 KiB 静态数据区和顶部 4 KiB 主栈。`.data` 和 `.bss` 位于静态数据区，初始主栈指针为 `0x20030000`，按 8 字节对齐。
6. 复位后，官方 `Reset_Handler` 将 `.data` 初值从 Flash 复制到 SRAM，清零 `.bss`，依次调用 `SystemInit()` 和 `__libc_init_array()`，最后进入 `main()` 的空循环。
7. 构建产物集中在 `build/`。`c3_boot.elf` 用于调试，`c3_boot.bin` 和 `c3_boot.hex` 用于烧录，`c3_boot.map` 用于查看各段的地址和占用。
