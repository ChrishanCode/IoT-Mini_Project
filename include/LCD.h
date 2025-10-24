#include <Arduino.h>

void printGoodCount(unsigned long goodCount);
void printBigDigit(uint8_t digit, uint8_t column);
void printRejectCount(unsigned long rejectCount);
void printTime(int hour, int mint);
void printSetValues(int value, int row, int colom);
void clearRowColumn(int row, int col);
void lcdUpdate(void *parameter);