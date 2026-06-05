//
// Created by ayejo on 2026/3/20.
//
#include "adc.h"
#include "OLED.h"
#include "my_adc.h"

void table_init(int8_t table[])
{
    table[0] = 0;
    for (uint16_t i = 1; i <= stage1; i++)
    {
        table[i] = -100.0+(i / 2000.0 * 100);
    }
    for (uint16_t i = stage1+1; i <= stage2; i++)
    {
        table[i] = 0;
    }
    for (uint16_t i = stage2+1; i <= stage3; i++)
    {
        table[i] = (i - 2100.0) / (4095.0 - 2100.0) * 100.0;
    }
}


void return_to_zero(int32_t *adc1_val, int32_t *adc2_val)
{
    if (*adc1_val >=2000&&*adc1_val <= 2099)
    {
        *adc1_val = 0;
    }
    if(*adc2_val >= 2000 && *adc2_val <= 2099)
    {
        *adc2_val = 0;
    }
}

void mapping(int32_t *adc1_val, int32_t *adc2_val)
{
    if(*adc1_val > 0 && *adc1_val < 2000)
    {
        *adc1_val = -100.0+(*adc1_val / 2000.0 * 100);
    }
    if(*adc1_val > 2100 && *adc1_val <= 4095)
    {
        *adc1_val = (*adc1_val - 2100.0) / (4095.0 - 2100.0) * 100.0;
    }
    if(*adc2_val > 0 && *adc2_val < 2000)
    {
        *adc2_val = 100.0 - (*adc2_val / 2000.0 * 100.0);
    }
    if(*adc2_val > 2099 && *adc2_val <= 4095)
    {
        *adc2_val = - (*adc2_val - 2100.0) / (4095.0f - 2100.0) * 100.0;
    }
}

void mapping_test(int32_t *adc1_val, int32_t *adc2_val,int8_t table[])
{
    *adc1_val = table[*adc1_val];
    *adc2_val = table[*adc2_val];
}
void check_adc_value(int32_t *adc1_val, int32_t *adc2_val,int8_t table[])
{
    HAL_ADC_Start(&hadc1);
    HAL_ADC_Start(&hadc2);
    *adc1_val = HAL_ADC_GetValue(&hadc1);
    *adc2_val = HAL_ADC_GetValue(&hadc2);
    //  mapping(adc1_val, adc2_val);
    //  return_to_zero(adc1_val, adc2_val);
    mapping_test(adc1_val, adc2_val,table);
}

void show(int32_t *adc1_val, int32_t *adc2_val,int8_t table[])
{
    check_adc_value(adc1_val, adc2_val,table);
    OLED_ShowString(2, 1, "ADC1:");
    OLED_ShowString(4, 1, "ADC2:");
    OLED_ShowSignedNum(2, 6, *adc1_val, 3);
    OLED_ShowSignedNum(4, 6, *adc2_val, 3);
    OLED_ShowString(2, 10, "%");
    OLED_ShowString(4, 10, "%");
}
