#include "lcd_2inch4.h"
#include "lcd_gui.h"
/*************************************
 * CLK     --> D13
 * MOSI    --> D11
 * LCD_CS  --> D10  
 * LCD_BL  --> D9 
 * LCD_DC  --> D8
 * LCD_RST --> D7 
**************************************/
void LCD_Debug_PrintSize(void)
{
  Serial.print("lcddev.width = ");
  Serial.println(lcddev.width);

  Serial.print("lcddev.height = ");
  Serial.println(lcddev.height);
}



void setup()
{
    Lcd_Gpio_Init();
    //set Serial
    Serial.begin(115200);
      
    SPI.setDataMode(SPI_MODE0);
    SPI.setBitOrder(MSBFIRST);
    SPI.setClockDivider(SPI_CLOCK_DIV2);
    SPI.begin();
    
    Serial.println("2.4Inch LCD Init..."); 
    Lcd_Init();
    LCD_Clear(RED);
    delay(600);
    LCD_Clear(WHITE);
    delay(600);
    // LCD_Debug_PrintSize();

    Gui_draw_line(10, 1, 10, 240, RED, 2, SOLID);
    Gui_draw_line(15, 1, 15, 240, ORANGE, 2, SOLID);
    Gui_draw_line(20, 1, 20, 240, YELLOW, 2, SOLID);
    Gui_draw_line(25, 1, 25, 240, GREEN, 2, SOLID);
    Gui_draw_line(30, 1, 30, 240, GBLUE, 2, SOLID);
    Gui_draw_line(35, 1, 35, 240, BLUE, 2, SOLID);
    Gui_draw_line(40, 1, 40, 240, PURPLE, 2, SOLID);
// //    
    Gui_draw_line(70, 10, 320, 10, BLACK, 1, SOLID);
    Gui_draw_line(70, 20, 320, 20, RED, 2, DOTTED);
    Gui_draw_line(70, 30, 320, 30, YELLOW, 3, SOLID);
    Gui_draw_line(70, 40, 320, 40, MAGENTA, 4, DOTTED);
// //    
//     Gui_draw_rectangle(70, 80, 100, 120, RED, 1, EMPTY);
//     Gui_draw_rectangle(110, 80, 140, 120, GREEN, 1, EMPTY);
//     Gui_draw_rectangle(150, 80, 180, 120, BLUE, 1, EMPTY);

//     Gui_fill_color(220, 80, 260, 120, RED);
//     Gui_fill_color(290, 80, 330, 120, GREEN);
//     Gui_fill_color(360, 80, 400, 120, BLUE);
// //
//     Gui_draw_circle(370, 180, 20, GREEN, 1, FULL);
//     Gui_draw_circle(370, 180, 30, RED, 2, EMPTY);
//     Gui_draw_circle(370, 180, 40, BLUE, 3, EMPTY);
    
    Gui_draw_str(70, 50, "0123456789", &Font24, BLACK, WHITE);
    Gui_draw_str(70, 100, "SEENGREAT!", &Font24, RED, WHITE);
//    Gui_draw_str(70, 150, "www.seengreat.com", &Font24, BLUE, WHITE);
    Gui_draw_str(70, 180, "2.4inch LCD Display!", &Font24, RED, WHITE);

    delay(2000);
    //pinMode(12, INPUT);  // D12 = MISO
}


void loop()
{
    //digitalWrite(LCD_CS, HIGH);
     //Serial.println(digitalRead(12));
    //delay(200); 
   
}

/*********************************************************************************************************
  END FILE
*********************************************************************************************************/
