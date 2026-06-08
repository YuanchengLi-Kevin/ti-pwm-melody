

#include "../../LP_MSPM0G3507/MKII.h"
#include "../../LP_MSPM0G3507/bsp.h"
#include "../../LP_MSPM0G3507/mspm0g350x_int.h"
#include <ti/devices/msp/msp.h>
#include "utils/lcd.h"
#include "utils/music.h"
#include "utils/pwm.h"

static uint32_t ClockFrequency = 32000000;

int main(void)
{
  InitializeLaunchpad(ClockFrequency);
  InitializeBoosterpack(ClockFrequency);

  lcd_init();
  pwm_init();
  music_tasks_init();

  while (1)
  {
    __NOP();
  }
  return 0;
}
