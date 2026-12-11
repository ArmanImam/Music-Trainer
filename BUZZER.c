/*
 * BUZZER.c
 *
 *  Created on: Nov 26, 2026
 *      Author: Arman
 */
#include "Peripherals.h"

#include <stdlib.h> //Rand()
#include <stdint.h>
#include <time.h>

//Buzzer:
//    BoosterPack: J4.40 -> MCU P2.7
//    Utilizes TB0.6
//    Needs to play 3 different tones, and save values for going up and down

//12 Music Notes for buzzer

int notes[10] = {600, 700, 800, 900, 1000,
                  1100, 1200, 1300, 1400, 1500};


int tonesUsed[3];    //3 values



//Initializes the buzzer
void initialize_buzzer(){

    //BUZZER SPECIFIC
    P2DIR |= BIT7;
    P2SEL1 &= ~BIT7;
    P2SEL0 |= BIT7;

    //Timer_B0

    //Reset/Set mode
    TB0CCR0 = 32767;         //cycles = frequency * seconds -> 32khz cycles = 32Khz * 1s //PWN Period
    TB0CCTL6 |= OUTMOD_7;    // Modify OUTMOD field to 7
    TB0CCR6 = 0;             // 0% duty cycle //PWN duty cycle


    // Configure Timer_B: SMCLK(1Mhz), div by 1, up mode
    //TB0CTL = Timer_A0 Control Register
    TB0CTL = TBSSEL_2 | ID_0 | MC_1 | TBCLR;

}

//Plays in beginning for 5 seconds
void startup_tune(){
    // freq = cycles/time -> cycles = freq * time = 16 Mhz* 1s

    play_tone(notes[0]);
    __delay_cycles(16000000); // 1s

    play_tone(notes[2]);
    __delay_cycles(16000000);

    play_tone(notes[4]);
    __delay_cycles(16000000);

    play_tone(notes[6]);
    __delay_cycles(16000000);

    play_tone(notes[9]);
    __delay_cycles(16000000);

    stop_buzzer();
}

//3 tones played for each question
void question_tune(int tonesUsed[3]){
    play_tone(tonesUsed[0]);
    __delay_cycles(16000000); // 1s

    play_tone(tonesUsed[1]);
    __delay_cycles(16000000); // 1s

    play_tone(tonesUsed[2]);
    __delay_cycles(16000000); // 1s

    stop_buzzer();
}


//RANDOM NUMBER GENERATOR between 0 and 11 in notes
int randomNumber(){
    //(rand() % (max - min + 1)) + min
    //0 to 9
    return rand() % 10;
}


//Plays a tone
void play_tone(unsigned int frequency){
    // PWN period in cycles = PWN duration * clock frequency
    // PWN period in cycles = (1/PWN frequency) * Target Frequency
    // PWN period in cycles = clock frequency / PWN Frequency

    unsigned int period = 1000000/frequency;

    TB0CCR0 = period - 1;       //PWN period  0|high|   low   | 100
    TB0CCR6 = period / 50;      //PWN duty cycle (2-3%): VOLUME
}




//Stops the buzzer
void stop_buzzer(){
    TB0CCR6 = 0; // 0% duty cycle //PWN duty cycle
}


