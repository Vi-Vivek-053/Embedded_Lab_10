#include "tm4c123gh6pm.h"
#include <stdint.h>

#define N_DUMMY   20


void        led_init(void);
void        led_set(uint8_t r, uint8_t g, uint8_t b);
uint32_t    get_PSP(void);
void        delay(uint32_t cycles);
int         series_sum(int k);


uint32_t get_PSP(void);
__asm("get_PSP:\n"
      "  mrs r0, PSP\n"
      "  bx  lr\n");


int main(void)
{
    led_init();

    int k;
    for (k = 100; ; k += 100)
    {
        uint32_t psp_before = get_PSP();
        int sum = series_sum(k);
        uint32_t psp_after  = get_PSP();
        uint32_t delta      = psp_before - psp_after;

        if (delta < 400)        led_set(0,1,0);   /* green  */
        else if (delta < 800)   led_set(0,0,1);   /* blue   */
        else                    led_set(1,1,0);   /* yellow */

        delay(delta << 9);
        led_set(0,0,0);
        delay(8000000);
    }
}


int series_sum(int k)
{
    volatile int a=1, b=2, c=3, d=4, e=5,
                 f=6, g=7, h=8, i=9, j=10,
                 k1=11,k2=12,k3=13,k4=14,k5=15,
                 k6=16,k7=17,k8=18,k9=19,k10=20;

    a+=b; b+=c; c+=d; d+=e; e+=f; f+=g; g+=h; h+=i; i+=j; j+=k1;
    k1+=k2; k2+=k3; k3+=k4; k4+=k5; k5+=k6; k6+=k7; k7+=k8; k8+=k9; k9+=k10;

    if (k <= 0) return 0;
    return k + series_sum(k - 1) + a;
}


void delay(uint32_t cycles)
{
    while (cycles--) __asm(" nop");
}


void led_init(void)
{
    SYSCTL_RCGCGPIO_R |= 0x20;
    while((SYSCTL_PRGPIO_R & 0x20)==0);
    GPIO_PORTF_LOCK_R   = 0x4C4F434B;
    GPIO_PORTF_CR_R    |= 0x0E;
    GPIO_PORTF_DIR_R   |= 0x0E;
    GPIO_PORTF_DEN_R   |= 0x0E;
    GPIO_PORTF_AFSEL_R &=~0x0E;
    GPIO_PORTF_DATA_R  &=~0x0E;
}

void led_set(uint8_t r, uint8_t g, uint8_t b)
{
    uint32_t val = 0;
    if (r) val |= 0x02;
    if (g) val |= 0x08;
    if (b) val |= 0x04;
    GPIO_PORTF_DATA_R = (GPIO_PORTF_DATA_R & ~0x0E) | val;
}
