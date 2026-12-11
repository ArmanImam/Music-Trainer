/*
 * ADC.c
 *
 *  Created on: Nov 26, 2026
 *      Author: Arman
 */
#include "Peripherals.h"
#define redLED BIT0

unsigned int resultX, resultY;


//Check if read up
int read_up_ADC(){
    read_ADC();
    __delay_cycles(1000000);
    return (resultY > 3900);
}

//Check if read down
int read_down_ADC(){
    read_ADC();
    __delay_cycles(1000000);
    return (resultY < 100);
}

//Check if read left
int read_left_ADC(){
    read_ADC();
    __delay_cycles(1000000);
    return (resultX < 100);
}

//Check if read right
int read_right_ADC(){
    read_ADC();
    __delay_cycles(1000000);
    return (resultX > 3900);
}




void read_ADC(void){
    //START ADC
    ADC12CTL0 |= ADC12SC;   //Used to START the conversion

    //Wait for busy bit to clear
    while((ADC12CTL1 & ADC12BUSY) != 0){
        P1OUT |= redLED;   // Red On
    }
    P1OUT &= ~redLED;   // Red off

    //Once complete, the result is ready
    resultX = ADC12MEM0;
    resultY = ADC12MEM1;

    //END ADC
}


void Initialize_ADC() {
    //Initialize redLED
    P1DIR |= redLED;    // Direct pin as output
    P1OUT &= ~redLED;   // Turn LED Off

    // Configure the pins to analog functionality
    // X-axis: A10/P9.2, for A10 (P9DIR=x, P9SEL1=1, P9SEL0=1)
    P9SEL1 |= BIT2;
    P9SEL0 |= BIT2;

    // NEW: Configure the vertical signals pin to analog functionality
    // Y-axis: j3.26 -> A4/P8.7 (P8SEL1=1, P8SEL0=1)
    P8SEL1 |= BIT7;
    P8SEL0 |= BIT7;

    // Turn on the ADC module
    ADC12CTL0 |= ADC12ON;

    // Turn off ENC (Enable Conversion) bit while modifying the configuration
    ADC12CTL0 &= ~ADC12ENC;

    //*************** ADC12CTL0 ***************
    // Set ADC12SHT0 (select the number of cycles that you computed)
    // NEW: Set the bit ADC12MSC (Multiple Sample and Conversion)

    ADC12CTL0 |= ADC12SHT0_2 | ADC12MSC; //16 cycles


    //*************** ADC12CTL1 ***************
    //Controls how and when the ADC receives its trigger and clock.
    // NEW: Set ADC12CONSEQ (select sequence-of-channels)
    // Set ADC12SHS (select ADC12SC bit as the trigger)
    // Set ADC12SHP bit
    // Set ADC12DIV (select the divider you determined)
    // Set ADC12SSEL (select MODOSC)
    ADC12CTL1 = ADC12SHS_0 | ADC12SHP | ADC12DIV_0 | ADC12SSEL_0 | ADC12CONSEQ_1;



    //*************** ADC12CTL2 ***************
    //Controls the ADC's resolution and output format.
    // Set ADC12RES (select 12-bit resolution)
    // Set ADC12DF (select unsigned binary format)
    ADC12CTL2 = ADC12RES_2; //ADC12DF should be 0 by default


    //*************** ADC12CTL3 ***************
    //Controls additional ADC features, including how conversion results are stored.
    // Set ADC12CSTARTADD to 0 (first conversion in ADC12MEM0)
    ADC12CTL3 = ADC12CSTARTADD_0;



    //*************** ADC12MCTL0 ***************
    //Configures the input and reference voltages for a specific ADC conversion.
    // Set ADC12VRSEL (select VR+=AVCC, VR-=AVSS)
    // Set ADC12INCH (select channel A10)

    ADC12MCTL0 = ADC12VRSEL_0 | ADC12INCH_10;


    //NEW
    //*************** ADC12MCTL1 ***************
    // Set ADC12VRSEL (select VR+=AVCC, VR-=AVSS)
    // Set ADC12INCH (select the analog channel that you found)
    // Set ADC12EOS (last conversion in ADC12MEM1)
    ADC12MCTL1  = ADC12VRSEL_0 | ADC12INCH_4 | ADC12EOS;

    // Turn on ENC (Enable Conversion) bit at the end of the configuration
    ADC12CTL0 |= ADC12ENC;
    return;
}



