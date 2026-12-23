#define REG(addr)     (*(volatile unsigned int *)(addr))

#define RCC_AHB1ENR   REG(0x40023830)
#define RCC_APB1ENR   REG(0x40023840)
#define GPIOA_MODER   REG(0x40020000)
#define GPIOA_AFRL    REG(0x40020020)
#define USART2_SR     REG(0x40004400)
#define USART2_DR     REG(0x40004404)
#define USART2_BRR    REG(0x40004408)
#define USART2_CR1    REG(0x4000440C)

static void uart_init(void)
{
    RCC_AHB1ENR |= (1u << 0);                  /* GPIOA clock */
    RCC_APB1ENR |= (1u << 17);                 /* USART2 clock */

    GPIOA_MODER &= ~((3u << 4) | (3u << 6));
    GPIOA_MODER |=  ((2u << 4) | (2u << 6));   /* PA2, PA3: alternate function */

    GPIOA_AFRL &= ~((0xFu << 8) | (0xFu << 12));
    GPIOA_AFRL |=  ((7u << 8) | (7u << 12));   /* AF7 = USART2 */

    USART2_BRR = 365;                          /* 42 MHz / 115200 */
    USART2_CR1 = (1u << 13) | (1u << 3) | (1u << 2);  /* UE, TE, RE */
}

static void uart_putc(char c)
{
    while (!(USART2_SR & (1u << 7)))           /* wait: TX register empty */
        ;
    USART2_DR = c;
}

static char uart_getc(void)
{
    while (!(USART2_SR & (1u << 5)))           /* wait: byte received */
        ;
    return (char)USART2_DR;
}

static void uart_puts(const char *s)
{
    while (*s)
        uart_putc(*s++);
}

int main(void)
{
    char buf[32];
    int i = 0;

    uart_init();
    uart_puts("Type something:\r\n");

    while (1) {
        char c = uart_getc();

        if (c == '\r') {                 /* Enter: reply */
            buf[i] = '\0';
            uart_puts("\r\nYou sent: ");
            uart_puts(buf);
            uart_puts("\r\n");
            i = 0;
        } else if (i < 31) {             /* collect and echo */
            buf[i++] = c;
            uart_putc(c);
        }
    }
}