//Where is the LED 2 connected ? =>
	//Where is the port? Answer : Port A (from the nucleo user guide)
	//Where is the Pin?  Answer : Pin 5 (from the nucleo user guide)

#define PERIPH_BASE   (0x40000000UL) //from datasheet -> memory mapping, the peripheral block starts from this adress

#define AHB1_OFFSET   (0x00020000UL) //AHB1 is the bus that relies GPIOA to the clock, the adress is 0x40000000UL
#define AHB1_BASE     (PERIPH_BASE + AHB1_OFFSET)

#define GPIOA_OFFSET  (0x00000000UL)
#define GPIOA_BASE    (AHB1_BASE + GPIOA_OFFSET) //Because the start adress of GPIOA is the same as the start adress of the bus AHB1

#define RCC_OFFSET    (0x00003800UL) //RCC enables the clock acess to the bus
#define RCC_BASE      (AHB1_BASE + RCC_OFFSET)

#define RCC_AHB1ENR_OFFSET   (0x30UL) //From reference manual, AHB1EN
#define RCC_AHB1ENR_BASE     (*(volatile unsigned int*)(RCC_BASE + RCC_AHB1ENR_OFFSET))

#define GPIOAEN    (1U<<0) //Forcing 1 to the bit 0

#define GPIOA_MODER_OFFSET  (0x0000UL)
#define GPIOA_MODER_BASE    (*(volatile unsigned int*)(GPIOA_BASE + GPIOA_MODER_OFFSET))


#define GPIOA_ODR_OFFSET    (0x14UL)
#define GPIOA_ODR_BASE    (*(volatile unsigned int*)(GPIOA_BASE + GPIOA_ODR_OFFSET))

#define PA5		(1U<<5)  //Setting Pin 5 to 1
#define LED_PIN		(PA5)


int main (void) {
	//1- Enable clock access to GPIOA
	RCC_AHB1ENR_BASE |= GPIOAEN;

	//2- Set PA5 as an Output pin
	GPIOA_MODER_BASE |= (1U<<10); //see reference manual, to set moder5 (between bit 10 and 11 in the register to 01) in order to put PA5 as an output pin
	GPIOA_MODER_BASE &=~(1U<<11); // Same thing, set bit 11 to 0

	while(1) {
		//3- set PA5 high to turn on the LED
		GPIOA_ODR_BASE ^= LED_PIN;
		for (int i=0; i<100000; i++){}
		//4- toggle PA5

	}
}
