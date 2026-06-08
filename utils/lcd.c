#include "../../LP_MSPM0G3507/LCD.h"

void lcd_init()
{
    LCD_Init();
    LCD_FillScreen(LCD_BLACK);
    LCD_SetCursor(2, 4);
    LCD_SetTextColor(LCD_YELLOW);

    LCD_SetCursor(0, 6);
    LCD_SetTextColor(LCD_WHITE);
}

void lcd_updateChar(const char *name)
{
    LCD_SetCursor(3, 4);
    LCD_SetTextColor(LCD_GREEN);
    LCD_OutString("Now Playing:");
    LCD_SetCursor(7, 6);
    LCD_SetTextColor(LCD_WHITE);
    LCD_OutString((char *)name);
}