/* Author: Grace Swartz (2414391, gswartz@chapman.edu) */
/* PA 3: Do You See What I See? */
/* Class: CPSC350-02 */
/* Date: 10/10/24 */
/* Summary: 
    - runs program by taking input as command line argument and calling processFile from speakerview.cpp */
#include <iostream>
#include "SpeakerView.h"

// take in input file as command line argument
int main(int argc, char **argv) {
    speakerView *speakerObj = new speakerView(); // creating an object to manage and process file
    cout << speakerObj->processFile(argv[1]); // calls processFile on object and outputs results to terminal
    delete speakerObj;
    return 0;
}