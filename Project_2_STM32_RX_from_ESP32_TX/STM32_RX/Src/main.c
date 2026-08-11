#include <stdio.h>
#include <stm32f4xx.h>  //master header
#include <stdint.h>
#include <usart.h>

#define GPIODEN (1<<3U)
#define PIN13   (1<<13U)
#define orange_led (PIN13)

void delay(int m)
{
	for(int i =0;i<m;i++)
	{}
}
char key;
int main()
{
	 RCC ->AHB1ENR|=GPIODEN;

	 GPIOD->MODER &= ~(1U<<27);
	 GPIOD->MODER |=(1U<<26);

	usart2_rxtx_init(); //initialise

	while(1)
	{
		/*printf("Hello From stm32f407 disc board \n");
		delay(5000000);*/
		key=usart2_read();
		if(key=='1')
		{
			GPIOD->ODR|=orange_led;
		}
		else
		{
			GPIOD->ODR&= ~orange_led;
		}
	}

}
