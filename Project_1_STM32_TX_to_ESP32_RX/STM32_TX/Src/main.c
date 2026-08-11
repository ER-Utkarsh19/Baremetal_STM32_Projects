#include <stdio.h>
#include <stm32f4xx.h>  //master header
#include <stdint.h>
#include <usart.h>

void delay(int m)
{
	for(int i =0;i<m;i++)
	{}
}
int main()
{
	usart2_tx_init(); //initialise

	while(1)
	{
		printf("Hello From stm32f407 disc board \n");
		delay(5000000);
	}

}
