/*
 * Peripherals.h
 *
 *  Created on: Nov 27, 2026
 *      Author: Arman
 */

#ifndef PERIPHERALS_H_
#define PERIPHERALS_H_

//Define
#include "msp430fr6989.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>



//ADC
void read_ADC(void);
void Initialize_ADC();
int read_up_ADC();
int read_down_ADC();
int read_left_ADC();
int read_right_ADC();

extern unsigned int resultX, resultY;


//BUZZER
void initialize_buzzer();
void startup_tune();
int randomNumber();
void play_tone(unsigned int frequency);
void stop_buzzer();
void question_tune(int tonesUsed[3]);

extern int notes[10];
extern int tonesUsed[3];    //3 values



//PIXEL DISPLAY
#include "msp430fr6989.h"
#include "Grlib/grlib/grlib.h"          // Graphics library (grlib)
#include "LcdDriver/lcd_driver.h"       // LCD driver

Graphics_Context g_sContext; // Declare a graphic library context
void Initialize_Pixel_Display();
void Question_Pixel_Display();
void Initialize_Clock_System();
void choose_question_Pixel_Display();
void final_screen_Pixel_Display();
void Question_Pixel_Display();

extern int questionNum;
extern int numQuestions;

#endif /* PERIPHERALS_H_ */
