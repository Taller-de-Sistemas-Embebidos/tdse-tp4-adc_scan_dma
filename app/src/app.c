/* Project includes. */
#include "main.h"


/* App includes. */
#include "app.h"
#include "logger.h"

/* Application includes. */


/********************** macros and definitions *******************************/


/********************** external data declaration *****************************/

extern ADC_HandleTypeDef hadc1;

/********************** external functions definition ************************/


/********************** internal data declaration ****************************/
uint32_t last;
uint32_t tickstart;
uint8_t end_of_conversion;
volatile uint32_t adcBuffer[2];   // un valor por canal


/********************** internal data definition *****************************/

/********************** internal functions definitions ***********************/
//void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef* hadc);
//HAL_StatusTypeDef ADC_Poll_Read(uint16_t *value);

/********************** internal functions declaration ***********************/

void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef* hadc)
{
	end_of_conversion = 1;
}

void app_init(void)
{
	end_of_conversion = 0;

	LOGGER_LOG ("app_init starts\n");
	// tickstart = HAL_GetTick();
	if (HAL_ADC_Start_DMA(&hadc1, (uint32_t*)adcBuffer, 2) != HAL_OK) {
	    LOGGER_LOG("Error start DMA\n");
	}
//	last = HAL_GetTick();
	LOGGER_LOG ("app_init ends\n");

}



void app_update(void)
{

	if (end_of_conversion==1) {
		LOGGER_LOG ("app_update\n");
		end_of_conversion = 2;
	}

   // if (HAL_GetTick() - last >= 500) {  // cada 500 ms
        //LOGGER_LOG("CH0=%u, CH1=%u\n", adcBuffer[0], adcBuffer[1]);
    //    last = HAL_GetTick();
   // }
}



/********************** end of file ******************************************/
