/*
 * PIXEL_DISPLAY.c
 *
 *  Created on: Nov 27, 2026
 *      Author: Arman
 */

#include "Peripherals.h"

//Graphics_Context g_sContext; // Declare a graphic library context
int questionNum = 1;
int numQuestions = 1;
char myString[3];

//Intializes the display
void Initialize_Pixel_Display(){

    // Configure clock system
    Initialize_Clock_System();

    ////////////////////////////////////////////////////////////////////////////////////////////
    Crystalfontz128x128_Init();         // Initialize the display

    // Set the screen orientation
    Crystalfontz128x128_SetOrientation(0);

    // Initialize the context
    Graphics_initContext(&g_sContext, &g_sCrystalfontz128x128);

    // Set background and foreground colors
    Graphics_setBackgroundColor(&g_sContext, GRAPHICS_COLOR_WHITE);
    Graphics_setForegroundColor(&g_sContext, GRAPHICS_COLOR_BLACK);

    // Set the default font for strings
    GrContextFontSet(&g_sContext, &g_sFontFixed6x8);

    //Clear the screen
    Graphics_clearDisplay(&g_sContext);

    //>>>>>>>>>>>>>>>>>>START SCREEN<<<<<<<<<<<<<<<<<<<<<<<<<
    //String                                                                       x  y
    Graphics_drawStringCentered(&g_sContext, "Music Trainer", AUTO_STRING_LENGTH, 64, 30, OPAQUE_TEXT);

    //Horizontal line               x1  x2   y
    Graphics_drawLineH(&g_sContext, 30, 98, 50);

    //Choose number of questions
    Graphics_drawStringCentered(&g_sContext, "Number of Questions", AUTO_STRING_LENGTH, 64, 70, OPAQUE_TEXT);


    //Prints 1 currently

    sprintf(myString, "%d", numQuestions);
    Graphics_drawStringCentered(&g_sContext, myString, AUTO_STRING_LENGTH, 64, 80, OPAQUE_TEXT);



}
//Choose number of questions
void choose_question_Pixel_Display(){

    //                        xmin ymin  xmax ymax
    Graphics_Rectangle rect1 = {50, 77 , 80, 90}; //filled

    //Move to questions segment if analog goes right
    while(read_right_ADC() == 0){

        //Increase numQuestions
        if(read_up_ADC()){
            if(numQuestions >= 100){}
            else numQuestions++;
            //clear the number, place white rectangle there
            Graphics_setForegroundColor(&g_sContext, GRAPHICS_COLOR_WHITE);
            Graphics_fillRectangle(&g_sContext, &rect1);

            Graphics_setForegroundColor(&g_sContext, GRAPHICS_COLOR_BLACK);

            //prints to display
            sprintf(myString, "%d", numQuestions);
            Graphics_drawStringCentered(&g_sContext, myString, AUTO_STRING_LENGTH, 64, 80, OPAQUE_TEXT);

            while(read_up_ADC()){}
        }
        //Decrease numQuestions
        else if(read_down_ADC()){
            if(numQuestions <= 1){}
            else numQuestions--;
            //clear the number, place white rectangle there
            //                        xmin ymin  xmax ymax
            Graphics_setForegroundColor(&g_sContext, GRAPHICS_COLOR_WHITE);
            Graphics_fillRectangle(&g_sContext, &rect1);

            Graphics_setForegroundColor(&g_sContext, GRAPHICS_COLOR_BLACK);

            //prints to display
            sprintf(myString, "%d", numQuestions);
            Graphics_drawStringCentered(&g_sContext, myString, AUTO_STRING_LENGTH, 64, 80, OPAQUE_TEXT);

            while(read_down_ADC()){}
        }


    }
}



//FINAL SCREEN
void final_screen_Pixel_Display(int score, int questions){
    Graphics_setForegroundColor(&g_sContext, GRAPHICS_COLOR_BLACK);

    //Clear the screen
    Graphics_clearDisplay(&g_sContext);

    //String                                                                       x  y
    Graphics_drawStringCentered(&g_sContext, "Final Result", AUTO_STRING_LENGTH, 64, 30, OPAQUE_TEXT);

    //Horizontal line               x1  x2   y
    Graphics_drawLineH(&g_sContext, 30, 98, 50);

    //Score
    sprintf(myString, "%d", score);
    Graphics_drawStringCentered(&g_sContext, myString, AUTO_STRING_LENGTH, 64, 70, OPAQUE_TEXT);

    //Horizontal line
    Graphics_drawStringCentered(&g_sContext, "-------", AUTO_STRING_LENGTH, 64, 80, OPAQUE_TEXT);

    //num of questions
    sprintf(myString, "%d", questions);
    Graphics_drawStringCentered(&g_sContext, myString, AUTO_STRING_LENGTH, 64, 90, OPAQUE_TEXT);


}

//Questions
void Question_Pixel_Display(){
    Graphics_clearDisplay(&g_sContext);
    Graphics_setForegroundColor(&g_sContext, GRAPHICS_COLOR_BLACK);

    //Question                                                                x   y
    Graphics_drawStringCentered(&g_sContext, "Question ", AUTO_STRING_LENGTH, 64, 30, OPAQUE_TEXT);
    //Number
    sprintf(myString, "%d", questionNum);
    Graphics_drawStringCentered(&g_sContext, myString , AUTO_STRING_LENGTH, 100, 30, OPAQUE_TEXT);

    //Horizontal line               x1  x2   y
    Graphics_drawLineH(&g_sContext, 30, 98, 50);


    //add two outline boxes initially
    //                        xmin ymin  xmax ymax
    Graphics_Rectangle rect2 = {30, 70 , 60, 100}; //left outline
    Graphics_Rectangle rect3 = {68, 70 , 98, 100}; //right outline

    Graphics_drawRectangle(&g_sContext, &rect2);
    Graphics_drawRectangle(&g_sContext, &rect3);


}




//Clock system
void Initialize_Clock_System() {
  // DCO frequency = 16 MHz
  // MCLK = fDCO/1 = 16 MHz
  // SMCLK = fDCO/1 = 16 MHz

  // Activate memory wait state
  FRCTL0 = FRCTLPW | NWAITS_1;    // Wait state=1
  CSCTL0 = CSKEY;


  // Set DCOFSEL to 4 (3-bit field)
  CSCTL1 &= ~DCOFSEL_7;
  CSCTL1 |= DCOFSEL_4;


  // Set DCORSEL to 1 (1-bit field)
  CSCTL1 |= DCORSEL;


  // Change the dividers to 0 (div by 1)
  CSCTL3 &= ~(DIVS2|DIVS1|DIVS0);    // DIVS=0 (3-bit)

  CSCTL3 |= DIVS_4;                  //Divide SMCLK by 16, giving 1 MHz

  CSCTL3 &= ~(DIVM2|DIVM1|DIVM0);    // DIVM=0 (3-bit)
  CSCTL0_H = 0;

  return;
}
