#include "stm32f4xx_ll_bus.h"
#include "stm32f4xx_ll_gpio.h"

int main(){

//Setting up the output pin PA5 - LED--------------------------------------------

	//Enabling the clock for GPIOA
	LL_AHB1_GRP1_EnableClock(LL_AHB1_GRP1_PERIPH_GPIOA);

	//Setting PA5 as OUTPUT Pin
	LL_GPIO_SetPinMode (GPIOA, LL_GPIO_PIN_5, LL_GPIO_MODE_OUTPUT);
//------------------------------------------------------------------------

//Setting up the push button at PC13-----------------------------------------------

	//Enabling the clock for GPIOC
	LL_AHB1_GRP1_EnableClock (LL_AHB1_GRP1_PERIPH_GPIOC);

	//Setting PC13 as INPUTPIN
	LL_GPIO_SetPinMode (GPIOC, LL_GPIO_PIN_13, LL_GPIO_MODE_INPUT);


	while(1){


		if(LL_GPIO_IsInputPinSet (GPIOC, LL_GPIO_PIN_13)){
			LL_GPIO_ResetOutputPin (GPIOA, LL_GPIO_PIN_5);
		}
		else{
			LL_GPIO_SetOutputPin (GPIOA, LL_GPIO_PIN_5);
		}



	}

}
