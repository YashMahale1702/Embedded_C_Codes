#include <stdint.h>
#include <stdio.h>


/* 32-bit register access */
#define REG32(addr) (*(volatile uint32_t *)(uintptr_t)(addr))

/* Basic operations */
#define REG_READ(addr)           (REG32(addr))
#define REG_WRITE(addr, val)     (REG32(addr) = (uint32_t)(val))

/* Bit operations */
#define REG_SET_BITS(addr, mask)   (REG32(addr) |=  (uint32_t)(mask))
#define REG_CLR_BITS(addr, mask)   (REG32(addr) &= ~(uint32_t)(mask))
#define REG_TGL_BITS(addr, mask)   (REG32(addr) ^=  (uint32_t)(mask))



int main(){

    uint32_t a = 10;
    
    //  register 
    REG32(&a);

    // 
    REG_WRITE(&a, 0x41);
    uint32_t val = REG_READ(&a);

    printf("Value at the register is 0x%x\n", val);

}