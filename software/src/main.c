#include <main.h>

#define PULSE_DISTANCE 25
void setupPWM(uint16_t period, uint16_t prescaler, uint16_t pulse);
void modifyPWM(uint8_t number, uint16_t pulse);

const uint8_t sinTable[256] = 
{128,  131,  134,  137,  140,  143,  146,  149,  152,  156,  159,  162,  165,  168,  171,  173,  
176,  179,  182,  185,  188,  190,  193,  196,  199,  201,  204,  206,  209,  211,  213,  216,  
218,  220,  222,  224,  226,  228,  230,  232,  234,  235,  237,  239,  240,  242,  243,  244,  
246,  247,  248,  249,  250,  251,  251,  252,  253,  253,  254,  254,  255,  255,  255,  255,  
255,  255,  255,  255,  255,  254,  254,  253,  253,  252,  251,  251,  250,  249,  248,  247,  
246,  244,  243,  242,  240,  239,  237,  235,  234,  232,  230,  228,  226,  224,  222,  220,  
218,  216,  213,  211,  209,  206,  204,  201,  199,  196,  193,  191,  188,  185,  182,  179,  
176,  174,  171,  168,  165,  162,  159,  156,  152,  149,  146,  143,  140,  137,  134,  131,  
128,  124,  121,  118,  115,  112,  109,  106,  103,  100,  96,  93,  90,  87,  84,  82,  79,  
76,  73,  70,  67,  65,  62,  59,  57,  54,  51,  49,  46,  44,  42,  39,  37,  35,  33,  31,  
29,  27,  25,  23,  21,  20,  18,  16,  15,  13,  12,  11,  9,  8,  7,  6,  5,  4,  4,  3,  2,  
2,  1,  1,  0,  0,  0,  0,  0,  0,  0,  0,  0,  1,  1,  2,  2,  3,  4,  4,  5,  6,  7,  8,  9,  
11,  12,  13,  15,  16,  18,  20,  21,  23,  25,  27,  29,  31,  33,  35,  37,  39,  42,  44,  
46,  49,  51,  54,  56,  59,  62,  64,  67,  70,  73,  76,  79,  81,  84,  87,  90,  93,  96,  
99,  103,  106,  109,  112,  115,  118,  121,  124, }; 

int main(void) {
    SystemCoreClockUpdate();
    Delay_Init();
    
    setupPWM(255, 120-1, 95); // F_out = 48e6 / (120 * 101)

    uint16_t ledPulses[5] = {0};
    
    ledPulses[1] = PULSE_DISTANCE;
    ledPulses[2] = PULSE_DISTANCE*2;
    ledPulses[3] = PULSE_DISTANCE*3;
    ledPulses[4] = PULSE_DISTANCE*4;
    while (1) {

        for (uint16_t index = 0; index < 5; index++) {

            ledPulses[index] += 1;
            if (ledPulses[index] > 254) {
                ledPulses[index] = 0;
            }
            modifyPWM(index, sinTable[ledPulses[index]]);
        }

        Delay_Ms(6);
    }
    return 0;
}

void NMI_Handler(void) {}

void HardFault_Handler(void) {
    while (1) {
    }
}

void modifyPWM(uint8_t number, uint16_t pulse) {

    TIM_OCInitTypeDef TIM_OCInitStructure={0};

    TIM_Cmd(TIM1, DISABLE);
    TIM_Cmd(TIM2, DISABLE);
    TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
    TIM_OCInitStructure.TIM_OutputNState = TIM_OutputNState_Disable;
    TIM_OCInitStructure.TIM_Pulse = pulse;
    TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;
    TIM_OCInitStructure.TIM_OCNPolarity = TIM_OCNPolarity_High;
    TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;

    switch (number)
    {
    case 0:
        TIM_OC3Init(TIM2, &TIM_OCInitStructure); // PC3 TIM2_CH3_4
        break;
    case 1:
        TIM_OC1Init(TIM1, &TIM_OCInitStructure); // PC4 TIM1_CH1_3
        break;
    case 2:
        TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Disable;
        TIM_OCInitStructure.TIM_OutputNState = TIM_OutputNState_Enable;
        TIM_OC3Init(TIM1, &TIM_OCInitStructure); // PC6 TIM1_CH3N_3
        break;
    case 3:
        TIM_OC2Init(TIM1, &TIM_OCInitStructure); // PC7 TIM1_CH2_3
        break;
    case 4:
        TIM_OC4Init(TIM1, &TIM_OCInitStructure); // PD4 TIM1_CH4_3
        break;
    default:
        break;
    }

    TIM_Cmd(TIM2, ENABLE);
    TIM_Cmd(TIM1, ENABLE);
}

void setupPWM(uint16_t period, uint16_t prescaler, uint16_t pulse) {
    GPIO_InitTypeDef GPIO_InitStructure = {0};
    TIM_OCInitTypeDef TIM_OCInitStructure={0};
    TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure={0};

    TIM_Cmd(TIM1, DISABLE);
    TIM_Cmd(TIM2, DISABLE);
    RCC_PB2PeriphClockCmd(RCC_PB2Periph_GPIOC, ENABLE);
    RCC_PB2PeriphClockCmd(RCC_PB2Periph_GPIOD, ENABLE);
    RCC_PB2PeriphClockCmd(RCC_PB2Periph_TIM1, ENABLE);
    RCC_PB1PeriphClockCmd(RCC_PB1Periph_TIM2, ENABLE);
    RCC_PB2PeriphClockCmd(RCC_PB2Periph_AFIO, ENABLE);

    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_30MHz;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_3 | GPIO_Pin_4 | GPIO_Pin_6 | GPIO_Pin_7;
    GPIO_Init(GPIOC, &GPIO_InitStructure);

    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_4;
    GPIO_Init(GPIOD, &GPIO_InitStructure);

    TIM_TimeBaseInitStructure.TIM_Period = period;
    TIM_TimeBaseInitStructure.TIM_Prescaler = prescaler;
    TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up;
    TIM_TimeBaseInit(TIM1, &TIM_TimeBaseInitStructure);
    TIM_TimeBaseInit(TIM2, &TIM_TimeBaseInitStructure);

    TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
    TIM_OCInitStructure.TIM_OutputNState = TIM_OutputNState_Disable;
    TIM_OCInitStructure.TIM_Pulse = pulse;
    TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;
    TIM_OCInitStructure.TIM_OCNPolarity = TIM_OCNPolarity_High;
    TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;

    TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
    TIM_OCInitStructure.TIM_OutputNState = TIM_OutputNState_Enable;

    // Remapping the speciffic configurations, it affects all pins that are turned on
    GPIO_PinRemapConfig(GPIO_PartialRemap3_TIM1, ENABLE); // remap option 3
    GPIO_PinRemapConfig(GPIO_PartialRemap4_TIM2, ENABLE); // remap option 4

    // Initialization of channels of two timers
    TIM_OC3Init(TIM2, &TIM_OCInitStructure); //channel 3
    
    TIM_OC1Init(TIM1, &TIM_OCInitStructure); //channel 1
    TIM_OC2Init(TIM1, &TIM_OCInitStructure); //channel 2
    TIM_OC3Init(TIM1, &TIM_OCInitStructure); //channel 3
    TIM_OC4Init(TIM1, &TIM_OCInitStructure); //channel 4


    TIM_CtrlPWMOutputs(TIM1, ENABLE); // Enabling the pwm otputs for tim1 and 2
    TIM_CtrlPWMOutputs(TIM2, ENABLE);

    TIM_CCxNCmd(TIM1, TIM_Channel_1, TIM_CCxN_Disable); // disabling the complementary n output of the channel 1 for timer 1

    TIM_Cmd(TIM2, ENABLE);
    TIM_Cmd(TIM1, ENABLE);
}