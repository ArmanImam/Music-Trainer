#include <msp430.h> 
#include "Peripherals.h"


/*
 * I2C, TIMER, ADC, SPI/PIXEL
 *
 * Buzzer
 *    BoosterPack: J4.40 -> MCU P2.7
 *    Utilizes TB0.6
 *
 */

int score = 0;
int correctAnswers[2];
int myAnswers[2];

int main(void)
{
	WDTCTL = WDTPW | WDTHOLD;	// stop watchdog timer
	PM5CTL0 &= ~LOCKLPM5;       // Enable GPIO pins

	//Initialize buzzer and tune
    Initialize_ADC();
    Initialize_Pixel_Display();

	// Start up tune (5 second)
    initialize_buzzer();
    startup_tune(); //from buzzer

	//Choose num of questions
	choose_question_Pixel_Display();



	//Initialize srand for random number
	read_ADC();
	srand(TB0R);

	//Go through each question
	int i = 0;
	for(i = 0; i < numQuestions; i++){
	    play_question();

	    while(read_right_ADC() == 0); //right to continue to next question

	    questionNum++;
	}

	//Final screen, shows final score
	final_screen_Pixel_Display(score, numQuestions);

	return 0;
}

//Plays 3 random tunes, keep track of random numbers used
//Structure: Question x
//          two outline boxes
//          the correct/wrong will correspond to green/red for the solid boxes afterwards
void play_question(){
    //Initialize questions display
    Question_Pixel_Display();

    //Get 3 random frequency
    //Ensure tones used are different from each other
    int i;
    for(i = 0; i<3; i++){
        int duplicate;
        int candidate;

        do{
            candidate = notes[randomNumber()];
            duplicate = 0;

            int j;
            for(j = 0; j < i; j++){
                if(candidate == tonesUsed[j]){
                    duplicate = 1;
                    break;
                }
            }
        }while(duplicate);

        tonesUsed[i] = candidate;
    }




    //Correct Answers: 1 if up, 0 if down
    //Answer 1
    //goes down
    if(tonesUsed[0] > tonesUsed[1])
        correctAnswers[0] = 0;
    else //goes up
        correctAnswers[0] = 1;

    //Answer 2
    //goes down
    if(tonesUsed[1] > tonesUsed[2])
        correctAnswers[1] = 0;
    else //goes up
        correctAnswers[1] = 1;

    //Play the tunes
    question_tune(tonesUsed);

    //////////////////////////////////////////////////////////////////////////////
    //At this point, The user should select an answer using up and down
    int answersChosen = 0;
    while(answersChosen < 2){

        if(read_up_ADC()){
            myAnswers[answersChosen] = 1;
            answersChosen++;

            __delay_cycles(1600000);
            while(read_up_ADC()){};
        }

        else if(read_down_ADC()){
            myAnswers[answersChosen] = 0;
            answersChosen++;

            __delay_cycles(1600000);
            while(read_down_ADC()){};
        }

    }


    //Compare myAnswers and correctAnswers
    int x[2]; //1 for correct, 0 for incorrect
    x[0] = myAnswers[0] == correctAnswers[0];

    x[1] = myAnswers[1] == correctAnswers[1];

    //increment score if correct
    if((x[0] == 1) && (x[1] == 1))
        score++;
    /////////////////////////////////////////////////////////////////////////////////
    //Reflect correct/wrong with green/red on the solid boxes
    Graphics_Rectangle rectSolid1 = {30, 70 , 60, 100}; //left solid
    Graphics_Rectangle rectSolid2 = {68, 70 , 98, 100}; //right dolid

    //left red
    if(x[0] == 0){
        Graphics_setForegroundColor(&g_sContext, GRAPHICS_COLOR_RED);
        Graphics_fillRectangle(&g_sContext, &rectSolid1);


    }
    //left green
    else{
        Graphics_setForegroundColor(&g_sContext, GRAPHICS_COLOR_GREEN);
        Graphics_fillRectangle(&g_sContext, &rectSolid1);
    }

    //right red
    if(x[1] == 0){
        Graphics_setForegroundColor(&g_sContext, GRAPHICS_COLOR_RED);
        Graphics_fillRectangle(&g_sContext, &rectSolid2);

    }
    //right green
    else{
        Graphics_setForegroundColor(&g_sContext, GRAPHICS_COLOR_GREEN);
        Graphics_fillRectangle(&g_sContext, &rectSolid2);

    }

    //DONE
}

