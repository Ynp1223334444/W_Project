//
// Created by ayejo on 2026/3/20.
//

#ifndef EXAM_01_MY_ADC_H
#define EXAM_01_MY_ADC_H

#define stage1 2000
#define stage2 2099
#define stage3 4095

void table_init(int8_t table[]);
void return_to_zero(int32_t *adc1_val, int32_t *adc2_val);
void mapping(int32_t *adc1_val, int32_t *adc2_val);
void check_adc_value(int32_t *adc1_val, int32_t *adc2_val,int8_t table[]);
void show(int32_t *adc1_val, int32_t *adc2_val,int8_t table[]);
void mapping_test(int32_t *adc1_val, int32_t *adc2_val,int8_t table[]);

#endif //EXAM_01_MY_ADC_H