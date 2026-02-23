#include "stm32f4xx_ll_bus.h"
#include "stm32f4xx_ll_gpio.h"
#include "stm32f4xx_ll_usart.h"

void usart_init(void);
char usart_read(void);
void usart_write(int ch);

volatile char kar;

int main(){
	usart_init();

	while(1){
		usart_write('Y');
		for (int i =0; i <9000; i++){}
		kar = usart_read();
	}

}


void usart_init(void){
	//defining the usart2, PA2-Tx, PA3-Rx------------------

	//Enabling clock for GPIOA
	LL_AHB1_GRP1_EnableClock (LL_AHB1_GRP1_PERIPH_GPIOA);

	//Enabling clock for usart2
	LL_APB1_GRP1_EnableClock (LL_APB1_GRP1_PERIPH_USART2);

	//Setting to AF- PA2/PA3
	LL_GPIO_SetPinMode (GPIOA, LL_GPIO_PIN_2, LL_GPIO_MODE_ALTERNATE);
	LL_GPIO_SetPinMode (GPIOA, LL_GPIO_PIN_3, LL_GPIO_MODE_ALTERNATE);

	//Setting the gpios to AF PA2/PA3
	LL_GPIO_SetAFPin_0_7 (GPIOA,  LL_GPIO_PIN_2, LL_GPIO_AF_7);
	LL_GPIO_SetAFPin_0_7 (GPIOA,  LL_GPIO_PIN_3, LL_GPIO_AF_7);

	//--------------------------------------------------------------------

	//Configuration for UART
	LL_USART_Disable(USART2);
	LL_USART_SetTransferDirection (USART2, LL_USART_DIRECTION_TX_RX);
	LL_USART_ConfigCharacter (USART2, LL_USART_DATAWIDTH_8B, LL_USART_PARITY_NONE, LL_USART_STOPBITS_1);
	LL_USART_SetBaudRate (USART2, 16000000, LL_USART_OVERSAMPLING_16, 115200);
	LL_USART_Enable(USART2);

}

void usart_write(int ch){

	while(!(LL_USART_IsActiveFlag_TXE (USART2))){
	}

	LL_USART_TransmitData8(USART2, ch);
}

char usart_read(void){

	while(!(LL_USART_IsActiveFlag_RXNE (USART2))){

	}

	return LL_USART_ReceiveData8 (USART2);
}


