#include "utils/pwm.h"
#include "../../LP_MSPM0G3507/MKII.h"
#include "../../LP_MSPM0G3507/timer.h"
#include <ti/devices/msp/msp.h>

#define PWM_PRESCALE 31
#define PWM_TIMER TIMA1

#define PWM_PERIOD (10 * ONE_MILLISECOND_DELAY)

static uint32_t ClockFrequency = 32000000;

static Timer_ClockConfig PWMTimerClockConfig = {
    .clockSel = GPTIMER_CLKSEL_BUSCLK_SEL_ENABLE,
    .divideRatio = GPTIMER_CLKDIV_RATIO_DIV_BY_1,
    .prescale = PWM_PRESCALE};

static Timer_TimerConfig PWMTimerConfig = {
    .period = 0,
    .timerMode = (GPTIMER_CTRCTL_CM_DOWN | GPTIMER_CTRCTL_REPEAT_REPEAT_1)};

static Timer_PWMConfig PWMTimerPWMConfig = {
    .index = BP_BUZZER_INDEX,
    .iomuxMode = (IOMUX_PINCM_PC_CONNECTED | IOMUX_MODE4),
    .ccr = 0,
    .ccpd = GPTIMER_CCPD_C0CCP0_OUTPUT,
    .ccctl = GPTIMER_CCCTL_01_COC_COMPARE,
    .octl = GPTIMER_OCTL_01_CCPO_FUNCVAL,
    .ccact = (GPTIMER_CCACT_01_CDACT_CCP_LOW | GPTIMER_CCACT_01_LACT_CCP_HIGH),
    .duty = 0,
};

void pwm_mute() { PWM_TIMER->COUNTERREGS.CC_01[0] = 0; }

void pwm_loadNote(uint32_t frequency)
{
  uint32_t ScalingFactor = (PWMTimerClockConfig.divideRatio + 1) *
                           (PWMTimerClockConfig.prescale + 1);
  uint32_t timerClockFreq = ClockFrequency / ScalingFactor;
  uint32_t newPeriod = timerClockFreq / frequency;

  PWM_TIMER->COUNTERREGS.LOAD = newPeriod;
  PWM_TIMER->COUNTERREGS.CC_01[0] = newPeriod / 2;
}

void pwm_init()
{
  InitializeTimerClock(PWM_TIMER, &PWMTimerClockConfig);
  InitializeTimerCompare(PWM_TIMER, &PWMTimerConfig);
  InitializeTimerPWM(PWM_TIMER, &PWMTimerPWMConfig);
  EnableTimer(PWM_TIMER);
}
