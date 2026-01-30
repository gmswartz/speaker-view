/* Author: Grace Swartz (2414391, gswartz@chapman.edu) */
/* PA 3: Do You See What I See? */
/* Class: CPSC350-02 */
/* Date: 10/10/24 */
/* Summary: 
    - processes input file (skipping over first and last line)
    - organizes heights by using an array and then stacks (of each column) 
    - outputs results */

#include "SpeakerView.h"

speakerView::speakerView() {} //default constructor 

speakerView::~speakerView() { //destructor
    delete[] stackArray;
}

string speakerView::processFile(string input) { //file processor
    s_rows = 0;
    s_cols = 0;
    string output;

    ifstream inFile(input);
    if (!inFile.is_open()) {
        throw runtime_error("File DNE.");
    }
    else { // for when file is open
        string line;
        int numLines = 0; // number of total lines (including BEGIN and END)
        int currLine = 0; // what our current line is

        while(getline(inFile, line)) {
            numLines++; // gives us a count of total lines in file
        }

        //"""BEGIN CODE FROM CHATGPT, PROMPT ASKED: how do I get a file to be read from the beginning after going through it already in c++""""
        inFile.clear();
        inFile.seekg(0);
        // """END OF CODE FROM CHATGPT"""

        // reading through input file
        while(getline(inFile, line)) {
            currLine++; //increase count of current line we're on

            if (currLine == 0) { // skips the first line
                continue;
            }
            if (currLine == numLines) { // stops at the last line
                break;
            }
            s_cols = count(line.begin(), line.end(), ' ') + 1; // counting the spaces (returns number of columns -1) 
            s_rows++;
        }

         //"""BEGIN CODE FROM CHATGPT, PROMPT ASKED: how do I get a file to be read from the beginning after going through it already in c++""""
        inFile.clear();
        inFile.seekg(0);
        // """END OF CODE FROM CHATGPT"""

        // creating an array to organize heights
        s_heightsArr = new double*[s_rows]; // heights array
        for (int i=0; i < s_rows; ++i) {
            s_heightsArr[i] = new double[s_cols]; // allocate s_cols doubles for each row
        }

        currLine = 0;  // reset the line we're on
        int row = 0;  // to track the rows in the heights array

        // reading through input file
        while (getline(inFile, line)) {
            currLine++;

            // skipping over the first and last line
            if (currLine == 0 || currLine == numLines) {
                continue;
            }
            // putting the values into the heights array
            for (int col = 0; col < s_cols; ++col) {
                inFile >> s_heightsArr[row][col];
            }
            row++;
        }

        // populating stacks with heights and organizes to be independent from one another
        stackArray = new MonoStack<double>*[s_cols];
        for (int i = s_cols - 1; i >= 0; --i) { 
            stackArray[i] = new MonoStack<double>(s_rows, 'd'); // automatically decreasing
            for (int j = s_rows - 1; j >= 0; --j) {
                stackArray[i]->push(s_heightsArr[j][i]);
            }
        }

        // ouputting results
        for (int i = 0; i < s_cols; ++i) {
            string seeHeights; // heights than can see
            int size = stackArray[i]->getSize(); // getting number of people who can see
            int trueSize = size + 1; // adding one to size because getSize returns the size-1

            output += "In column " + to_string(i) + " there are " + to_string(trueSize) + " that can see. ";
            while (!(stackArray[i]->isEmpty())) {
                stringstream ss; // referenced in README!
                ss << fixed << setprecision(1) << stackArray[i]->pop(); // popping the values that can see
                seeHeights += ss.str() + ", ";
            }
            seeHeights.erase(seeHeights.size() - 2); // removing comma and extra space between last value and "inches"
            output += "Their heights are: " + seeHeights + " inches.\n";
        }
    }
    inFile.close();
    return output;

}