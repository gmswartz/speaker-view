/* Author: Grace Swartz (2414391, gswartz@chapman.edu) */
/* PA 3: Do You See What I See? */
/* Class: CPSC350-02 */
/* Date: 10/10/24 */
/* Summary: creates speaker view class */

#ifndef SPEAKERVIEW_H
#define SPEAKERVIEW_H
#include "MonoStack.h"
#include <string>
#include <sstream>
#include <fstream>
#include <algorithm> // used in .cpp
#include <iomanip> // used in .cpp
using namespace std;

class speakerView {
public:
    speakerView(); //default constructor
    virtual ~speakerView(); //destructor
    
    string processFile(string input); //file processor
private:
    double** s_heightsArr; // 2D array of our audience members (their heights)
    int s_rows; // row count
    int s_cols; // column count
    MonoStack<double>** stackArray; // used for managing stacks (columns) 
};
#endif