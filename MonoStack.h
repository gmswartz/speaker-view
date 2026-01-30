/* Author: Grace Swartz (2414391, gswartz@chapman.edu) */
/* PA 3: Do You See What I See? */
/* Class: CPSC350-02 */
/* Date: 10/10/24 */
/* Summary: 
    - templated MonoStack class
    - includes base code from in class example */

#ifndef MONOSTACK_H
#define MONOSTACK_H
#include <string>
#include <iostream>
using namespace std;

template <typename T>
class MonoStack {
public:
    MonoStack(); //constructor
    MonoStack(int iSize, char o); // overloaded constructor
    virtual ~MonoStack(); // destructor
    void push(T data);
    T pop();
    T peek();
    bool isEmpty();
    bool isFull();
    int getSize();
private:
    T* m_audienceArr;
    int m_top;
    int m_max;
    int m_count;
    bool m_inc;
};

template<typename T>
MonoStack<T>::MonoStack(){ // constructor
    m_count = 0;
    m_max = 64;
    m_audienceArr = new T[m_max];
    m_top = -1;
    m_inc = true; // stack is automatically monotonically decreasing
}

template<typename T>
MonoStack<T>::MonoStack(int iSize, char o){ // overloaded constructor
    m_count = 0;
    m_max = iSize;
    m_top = -1;
    m_audienceArr = new T[m_max];

    if (o == 'i') {
        m_inc = true; // stack is monotonically increasing
    }
    else if (o == 'd') {
        m_inc = false; // stack is monotonically decreasing
    }
}

template<typename T>
MonoStack<T>::~MonoStack(){ //destructor deletes array
    delete[] m_audienceArr;
}

template<typename T>
void MonoStack<T>::push(T data){ 
    if(isFull()){ // if stack is full, create temporary one and copy things over
        T* temp = new T[2*m_max];
        for(int i = 0; i < m_max; ++i){
            temp[i] = m_audienceArr[i];
        }
        m_max *= 2; // doubling size
        delete[] m_audienceArr;
        m_audienceArr = temp;
    }
    else if (isEmpty()) { // if stack is empty, fill the data in
        m_audienceArr[++m_top] = data;
        return;
    }
    else {
        if(m_inc == true) { // if increasing, pop items when data < top item
            while(!isEmpty() && data < m_audienceArr[m_top]) 
                pop();
        }
        else if (m_inc == false) { // if decreasing, pop items when data > top item
            while(!isEmpty() && data > m_audienceArr[m_top])
                pop();
        }
        if (!isEmpty() && data == m_audienceArr[m_top]) {
            return;
        }
    }
    ++m_count;
    m_audienceArr[++m_top] = data;
}

template<typename T>
T MonoStack<T>::pop(){ // popping values
    --m_count;
    return m_audienceArr[m_top--];
}

template<typename T>
T MonoStack<T>::peek(){ // peeking
   return m_audienceArr[m_top];
}

template<typename T>
bool MonoStack<T>::isEmpty() { // if empty
    return (m_top == -1);
}

template<typename T>
bool MonoStack<T>::isFull() { // if full
    return (m_count == m_max);
}

template<typename T>
int MonoStack<T>::getSize(){ // getting size
    return m_count;
}

#endif