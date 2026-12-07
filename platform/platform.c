#include "platform.h"
#include "n32h47x_48x.h"

#define APP_FLASH_START 0x08016000u
#define APP_FLASH_END   0x08040000u
#define SRAM_START      0x20000000u
#define SRAM_END        0x20030000u

__attribute__((naked, noreturn))
static void JumpToApp(uint32_t stack_top __attribute__((unused)),
                      uint32_t reset_vector __attribute__((unused)))
{
    __asm volatile ("msr msp, r0\n"
                    "bx r1");
}

void SystemInit(void)
{
}

void Boot_JumpToApp(void)
{
    const uint32_t *vectors = (const uint32_t *)APP_FLASH_START;
    uint32_t stack_top = vectors[0];
    uint32_t reset_vector = vectors[1];

    if (stack_top > SRAM_START && stack_top <= SRAM_END &&
        (stack_top & 7u) == 0u && (reset_vector & 1u) != 0u &&
        reset_vector >= APP_FLASH_START && reset_vector < APP_FLASH_END) {
        SCB->VTOR = APP_FLASH_START;
        __DSB();
        __ISB();
        JumpToApp(stack_top, reset_vector);
    }
}
