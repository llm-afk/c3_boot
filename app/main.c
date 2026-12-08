#include "n32h47x_48x.h"

#define BOOT_JUMP_TO_APP()                                                        \
    do {                                                                          \
        const uint32_t app_base = 0x08016000u;                                    \
        const uint32_t *vectors = (const uint32_t *)app_base;                     \
        uint32_t stack_top = vectors[0];                                          \
        uint32_t reset_vector = vectors[1];                                       \
                                                                                  \
        if (stack_top > SRAM_BASE && stack_top <= 0x20030000u &&                  \
            (stack_top & 7u) == 0u && (reset_vector & 1u) != 0u &&                \
            reset_vector >= app_base + 8u && reset_vector < 0x08040000u) {        \
            SCB->VTOR = app_base;                                                 \
            __DSB();                                                              \
            __ISB();                                                              \
            __asm volatile ("msr msp, %0\n"                                       \
                            "bx %1"                                               \
                            : : "r" (stack_top), "r" (reset_vector) : "memory");  \
            __builtin_unreachable();                                              \
        }                                                                         \
    } while (0)

int main(void)
{
    BOOT_JUMP_TO_APP();

    while (1)
    {
    }
}
