/* Project includes. */
#include "main.h"


/* App includes. */
#include "app.h"
#include "logger.h"

/* Application includes. */


/********************** macros and definitions *******************************/
#define ADC_CHANNELS 2

/********************** external data declaration *****************************/

extern ADC_HandleTypeDef hadc1;

/********************** external functions definition ************************/


/********************** internal data declaration ****************************/
uint32_t last;
uint32_t tickstart;
uint8_t end_of_conversion;
volatile uint16_t adcBuffer[ADC_CHANNELS];


/********************** internal data definition *****************************/

/********************** internal functions definitions ***********************/
void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef* hadc);
void HAL_ADC_ConvHalfCpltCallback(ADC_HandleTypeDef* hadc);
void app_adc_convert();
/********************** internal functions declaration ***********************/

void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef* hadc)
{
	end_of_conversion++;
}

void HAL_ADC_ConvHalfCpltCallback(ADC_HandleTypeDef* hadc)
{
	end_of_conversion++;
}

void app_adc_convert()
{
	end_of_conversion = 0;
	if (HAL_OK != HAL_ADC_Start_DMA(&hadc1, (uint32_t*)adcBuffer, ADC_CHANNELS))
	{
		LOGGER_LOG("Error start DMA\n");
	}

}

void app_init(void)
{
	app_adc_convert();
	LOGGER_LOG ("%s exit\n",__FUNCTION__);
}

void app_update(void)
{
	if (ADC_CHANNELS == end_of_conversion) {
		LOGGER_LOG("CH0=%u, CH1=%u\n", adcBuffer[0], adcBuffer[1]);
		app_adc_convert();
	}
}



/********************** end of file ******************************************/
