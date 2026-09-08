// Roll No: MT26063
// Name: Mohd Alqama

#include "include/basicIO.h"

bool isValidAge(const char* text)
{
    if (text[0] == '\0')
        return false;

    int i = 0;
    int value = 0;

    while (text[i] != '\0')
    {
        if (text[i] < '0' || text[i] > '9')
            return false;

        int digit = text[i] - '0';

        if (value > 214748364 ||
            (value == 214748364 && digit > 7))
            return false;

        value = value * 10 + digit;
        ++i;
    }

    if (value == 0)
        return false;

    return true;
}


bool isValidConfirmation(const char* text)
{
    return (text[0] == 'y' && text[1] == '\0') ||
           (text[0] == 'n' && text[1] == '\0');
}

int convertToInteger(const char* text)
{
    int value = 0;
    int i = 0;

    while (text[i] != '\0')
    {
        value = value * 10 + (text[i] - '0');
        ++i;
    }

    return value;
}

int main()
{
    char name[128];
    char ageText[32];
    char confirmation[8];

    io.activateInput();

    io.outputstring("Enter your name: ");
    io.inputstring(name, 128);

    while (name[0] == '\0')
    {
        io.outputstring("Name cannot be empty. Enter your name: ");
        io.inputstring(name, 128);
    }

    io.outputstring("Enter your age: ");
    io.inputstring(ageText, 32);

    while (!isValidAge(ageText))
    {
        io.outputstring("Invalid age. Enter a positive whole number: ");
        io.inputstring(ageText, 32);
    }

    int age = convertToInteger(ageText);

    io.outputstring("\nPlease confirm your information:\n");
    io.outputstring("Name: ");
    io.outputstring(name);
    io.outputstring("\nAge: ");
    io.outputint(age);
    io.outputstring("\n");

    io.outputstring("Is this information correct? (y/n): ");
    io.inputstring(confirmation, 8);

    while (!isValidConfirmation(confirmation))
    {
        io.outputstring("Invalid choice. Please enter only y or n: ");
        io.inputstring(confirmation, 8);
    }

    if (confirmation[0] == 'y')
    {
        io.outputstring("Information confirmed.\n");
    }
    else
    {
        io.outputstring("Information not confirmed.\n");
    }

    io.terminate();

    return 0;
}
