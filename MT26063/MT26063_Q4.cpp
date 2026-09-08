// Roll No: MT26063
// Name: Mohd Alqama

#include "include/basicIO.h"

extern "C" long syscall3(long number, long arg1, long arg2, long arg3);

extern "C" long syscall6(
    long number,
    long arg1,
    long arg2,
    long arg3,
    long arg4,
    long arg5,
    long arg6
);

const long SYS_READ = 0;
const long SYS_MMAP = 9;
const long SYS_MUNMAP = 11;

const long STDIN = 0;

const long PROT_READ = 1;
const long PROT_WRITE = 2;

const long MAP_PRIVATE = 2;
const long MAP_ANONYMOUS = 32;

const int MAX_NAMES = 1000;
const int MAX_FILENAME_LENGTH = 127;
const int FILENAME_CAPACITY = MAX_FILENAME_LENGTH + 1;

bool isValidPositiveInteger(const char* text)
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

    return value > 0;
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

void* allocateMemory(long bytes)
{
    long result = syscall6(
        SYS_MMAP,
        0,
        bytes,
        PROT_READ | PROT_WRITE,
        MAP_PRIVATE | MAP_ANONYMOUS,
        -1,
        0
    );

    if (result < 0)
        return 0;

    return (void*)result;
}

void releaseMemory(void* address, long bytes)
{
    syscall3(
        SYS_MUNMAP,
        (long)address,
        bytes,
        0
    );
}

bool readFilename(char* buffer, int capacity)
{
    int i = 0;
    bool overflow = false;
    char ch;

    while (true)
    {
        long bytes = syscall3(
            SYS_READ,
            STDIN,
            (long)&ch,
            1
        );

        if (bytes <= 0 || ch == '\n')
            break;

        if (i < capacity - 1)
        {
            buffer[i] = ch;
            i = i + 1;
        }
        else
        {
            overflow = true;
        }
    }

    buffer[i] = '\0';

    return !overflow && i > 0;
}

int main()
{
    char countText[32];
    char countExtra;

    io.activateInput();

    io.outputstring("Enter number of names: ");

    int countLength = 0;
    bool countOverflow = false;

    while (true)
    {
        long bytes = syscall3(
            SYS_READ,
            STDIN,
            (long)&countExtra,
            1
        );

        if (bytes <= 0 || countExtra == '\n')
            break;

        if (countLength < 31)
        {
            countText[countLength] = countExtra;
            countLength = countLength + 1;
        }
        else
        {
            countOverflow = true;
        }
    }

    countText[countLength] = '\0';

    while (countOverflow || !isValidPositiveInteger(countText))
    {
        io.outputstring(
            "Invalid number. Enter a positive whole number: "
        );

        countLength = 0;
        countOverflow = false;

        while (true)
        {
            long bytes = syscall3(
                SYS_READ,
                STDIN,
                (long)&countExtra,
                1
            );

            if (bytes <= 0 || countExtra == '\n')
                break;

            if (countLength < 31)
            {
                countText[countLength] = countExtra;
                countLength = countLength + 1;
            }
            else
            {
                countOverflow = true;
            }
        }

        countText[countLength] = '\0';
    }

    int numberOfNames = convertToInteger(countText);

    while (numberOfNames > MAX_NAMES)
    {
        io.outputstring(
            "Too many names. Maximum allowed is 1000: "
        );

        countLength = 0;
        countOverflow = false;

        while (true)
        {
            long bytes = syscall3(
                SYS_READ,
                STDIN,
                (long)&countExtra,
                1
            );

            if (bytes <= 0 || countExtra == '\n')
                break;

            if (countLength < 31)
            {
                countText[countLength] = countExtra;
                countLength = countLength + 1;
            }
            else
            {
                countOverflow = true;
            }
        }

        countText[countLength] = '\0';

        while (countOverflow || !isValidPositiveInteger(countText))
        {
            io.outputstring(
                "Invalid number. Enter a positive whole number: "
            );

            countLength = 0;
            countOverflow = false;

            while (true)
            {
                long bytes = syscall3(
                    SYS_READ,
                    STDIN,
                    (long)&countExtra,
                    1
                );

                if (bytes <= 0 || countExtra == '\n')
                    break;

                if (countLength < 31)
                {
                    countText[countLength] = countExtra;
                    countLength = countLength + 1;
                }
                else
                {
                    countOverflow = true;
                }
            }

            countText[countLength] = '\0';
        }

        numberOfNames = convertToInteger(countText);
    }

    long pointerBytes =
        (long)numberOfNames * (long)sizeof(char*);

    char** names = (char**)allocateMemory(pointerBytes);

    if (names == 0)
    {
        io.outputstring("Memory allocation failed.\n");
        io.terminate();
        return 1;
    }

    int allocatedNames = 0;

    while (allocatedNames < numberOfNames)
    {
        names[allocatedNames] =
            (char*)allocateMemory(FILENAME_CAPACITY);

        if (names[allocatedNames] == 0)
        {
            io.outputstring("Memory allocation failed.\n");

            for (int i = 0; i < allocatedNames; ++i)
            {
                releaseMemory(
                    names[i],
                    FILENAME_CAPACITY
                );
            }

            releaseMemory(names, pointerBytes);

            io.terminate();
            return 1;
        }

        allocatedNames = allocatedNames + 1;
    }

    io.outputstring("Allocated space for ");
    io.outputint(numberOfNames);
    io.outputstring(" names.\n");

    for (int i = 0; i < numberOfNames; ++i)
    {
        io.outputstring("Enter filename ");
        io.outputint(i + 1);
        io.outputstring(": ");

        while (!readFilename(names[i], FILENAME_CAPACITY))
        {
            io.outputstring(
                "Invalid or too-long filename. "
                "Maximum length is 127 characters. Try again: "
            );
        }
    }

    io.outputstring("\nEntered filenames:\n");

    for (int i = 0; i < numberOfNames; ++i)
    {
        io.outputstring(names[i]);
        io.outputstring("\n");
    }

    for (int i = 0; i < numberOfNames; ++i)
    {
        releaseMemory(
            names[i],
            FILENAME_CAPACITY
        );
    }

    releaseMemory(names, pointerBytes);

    io.terminate();

    return 0;
}
