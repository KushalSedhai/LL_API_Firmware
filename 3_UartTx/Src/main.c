#include "stm32f4xx_ll_bus.h"
#include "stm32f4xx_ll_gpio.h"
#include "stm32f4xx_ll_usart.h"

void usart2_init(void);
void usart2_write(int ch);

int main(){
	usart2_init();
	while(1){
		usart2_write('Y');
		for(int i=0;i<90000;i++){}
	}
}


void usart2_init(void){

	//1. Enable clock for UART gpio
	LL_AHB1_GRP1_EnableClock(LL_AHB1_GRP1_PERIPH_GPIOA);

	//2. Setup clock access for UART module
	LL_APB1_GRP1_EnableClock (LL_APB1_GRP1_PERIPH_USART2);

	//3. Set mode for UART tx pin to alternate function
	LL_GPIO_SetPinMode (GPIOA, LL_GPIO_PIN_2, LL_GPIO_MODE_ALTERNATE);

	//4. Select uart alternate function type
	LL_GPIO_SetAFPin_0_7(GPIOA, LL_GPIO_PIN_2, LL_GPIO_AF_7);

	//5. Configure UART protocol parameters
	 LL_USART_Disable (USART2);
	 LL_USART_SetTransferDirection (USART2, LL_USART_DIRECTION_TX);
	 LL_USART_ConfigCharacter( USART2, LL_USART_DATAWIDTH_8B, LL_USART_PARITY_NONE, LL_USART_STOPBITS_1);

	 LL_USART_SetBaudRate(USART2, 16000000, LL_USART_OVERSAMPLING_16, 115200);
	 LL_USART_Enable (USART2);
}


void usart2_write(int ch){
	//wait for TXE flag to be raised
	while(!LL_USART_IsActiveFlag_TXE (USART2)){

	}

	LL_USART_TransmitData8 (USART2, ch);
}
