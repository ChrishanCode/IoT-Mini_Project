#include <Arduino.h>
#include <variable.h>

void printGoodCount(unsigned long goodCount);
void printBigDigit(uint8_t digit, uint8_t column);
void printRejectCount(unsigned long rejectCount);
void printTime(int hour, int mint);
void printSetValues(int value, int row, int colom);
void clearRowColumn(int row, int col);

void lcdUpdate(void *parameter)
{
    while (1)
    {
        vTaskDelay(800 / portTICK_PERIOD_MS);
    }
}

void printGoodCount(unsigned long goodCount)
{
    if (goodCount < 10000)
    {
        display.setCursor(0, 0);
        printBigDigit(static_cast<uint8_t>(goodCount / 1000), 0); // thousands
        display.setCursor(4, 0);
        printBigDigit(static_cast<uint8_t>((goodCount / 100) % 10), 4); // hundreds
        display.setCursor(8, 0);
        printBigDigit(static_cast<uint8_t>((goodCount / 10) % 10), 8); // tens
        display.setCursor(12, 0);
        printBigDigit(static_cast<uint8_t>(goodCount % 10), 12); // units
    }
    else
    {
        display.clear();
        display.setCursor(0, 0);
        display.print("Display Limit Exceeded!");
    }
}

void printBigDigit(uint8_t digit, uint8_t column)
{
    switch (digit)
    {
    case 0:
        display.write(0);
        display.write(1);
        display.write(2);
        display.setCursor(column, 1);
        display.write(3);
        display.write(4);
        display.write(5);
        break;

    case 1:
        display.write(1);
        display.write(2);
        display.print(" ");
        display.setCursor(column, 1);
        display.write(4);
        display.write(7);
        display.write(4);
        break;

    case 2:
        display.write(6);
        display.write(6);
        display.write(2);
        display.setCursor(column, 1);
        display.write(3);
        display.write(4);
        display.write(4);
        break;

    case 3:
        display.write(6);
        display.write(6);
        display.write(2);
        display.setCursor(column, 1);
        display.write(4);
        display.write(4);
        display.write(5);
        break;

    case 4:
        display.write(3);
        display.write(4);
        display.write(7);
        display.setCursor(column, 1);
        display.print(" ");
        display.print(" ");
        display.write(7);
        break;

    case 5:
        display.write(3);
        display.write(6);
        display.write(6);
        display.setCursor(column, 1);
        display.write(4);
        display.write(4);
        display.write(5);
        break;

    case 6:
        display.write(0);
        display.write(6);
        display.write(6);
        display.setCursor(column, 1);
        display.write(3);
        display.write(4);
        display.write(5);
        break;

    case 7:
        display.write(1);
        display.write(1);
        display.write(2);
        display.setCursor(column, 1);
        display.print(" ");
        display.print(" ");
        display.write(7);
        break;

    case 8:
        display.write(0);
        display.write(6);
        display.write(2);
        display.setCursor(column, 1);
        display.write(3);
        display.write(4);
        display.write(5);
        break;

    case 9:
        display.write(0);
        display.write(6);
        display.write(2);
        display.setCursor(column, 1);
        display.print(" ");
        display.print(" ");
        display.write(7);
        break;

    default:
        display.print("INV"); // Invalid digit
        break;
    }
}

void printRejectCount(unsigned long rejectCount)
{
    display.setCursor(-4, 3); // Offset column by 4
    display.print(rejectCount);
}

void printTime(int hour, int mint)
{
    // display.clear();
    if (mint == 0)
    {
        display.setCursor(10, 3);
        display.print("00");
    }

    if (mint >= 0 && mint < 10)
    {
        display.setCursor(8, 3); // Offset column by 4
        display.printf("%d", hour);
        display.setCursor(10, 3);
        display.print("0");
        display.setCursor(11, 3); // Offset column by 4
        display.printf("%d", mint);
    }
    else
    {
        display.setCursor(8, 3); // Offset column by 4
        display.printf("%d", hour);
        display.setCursor(10, 3); // Offset column by 4
        display.printf("%d", mint);
        // display.setCursor(15-4 ,3); // Offset column by 4
        // display.print("%");
    }
}

void printSetValues(int value, int row, int colom)
{
    display.setCursor(row, colom); // Offset column by 4
    display.print(value);
}

void clearRowColumn(int col, int row)
{
    display.setCursor(col, row);
    display.print(" ");
}
