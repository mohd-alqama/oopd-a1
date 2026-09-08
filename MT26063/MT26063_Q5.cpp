// Roll No: MT26063
// Name: Mohd Alqama
// Question: Q5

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


bool readYesNo()
{
    char ch;
    bool valid = false;
    bool answer = false;

    while (!valid)
    {
        long bytes = syscall3(
            SYS_READ,
            STDIN,
            (long)&ch,
            1
        );

        if (bytes <= 0)
            return false;

        if (ch == '\n')
            continue;

        if (ch == 'y' || ch == 'Y')
        {
            answer = true;
            valid = true;
        }
        else if (ch == 'n' || ch == 'N')
        {
            answer = false;
            valid = true;
        }

        while (ch != '\n')
        {
            bytes = syscall3(
                SYS_READ,
                STDIN,
                (long)&ch,
                1
            );

            if (bytes <= 0 || ch == '\n')
                break;
        }

        if (!valid)
        {
            io.outputstring("Please enter y or n: ");
        }
    }

    return answer;
}


bool resizeNameArray(
    char** oldNames,
    int oldCount,
    int newCount,
    char*** newNames
)
{
    long newPointerBytes =
        (long)newCount * (long)sizeof(char*);

    char** resizedNames =
        (char**)allocateMemory(newPointerBytes);

    if (resizedNames == 0)
        return false;

    int retainedCount = oldCount;

    if (newCount < retainedCount)
        retainedCount = newCount;

    for (int i = 0; i < retainedCount; ++i)
    {
        resizedNames[i] = oldNames[i];
    }

    if (newCount < oldCount)
    {
        for (int i = newCount; i < oldCount; ++i)
        {
            releaseMemory(
                oldNames[i],
                FILENAME_CAPACITY
            );
        }
    }

    long oldPointerBytes =
        (long)oldCount * (long)sizeof(char*);

    releaseMemory(oldNames, oldPointerBytes);

    *newNames = resizedNames;

    return true;
}


bool readNumber(
    char* buffer,
    int capacity,
    bool* overflow
)
{
    int length = 0;
    char ch;

    *overflow = false;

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

        if (length < capacity - 1)
        {
            buffer[length] = ch;
            length = length + 1;
        }
        else
        {
            *overflow = true;
        }
    }

    buffer[length] = '\0';

    return !(*overflow);
}


bool readValidNameCount(
    char* buffer,
    int capacity,
    int* value
)
{
    bool overflow;

    readNumber(
        buffer,
        capacity,
        &overflow
    );

    while (
        overflow ||
        !isValidPositiveInteger(buffer) ||
        convertToInteger(buffer) > MAX_NAMES
    )
    {
        if (overflow || !isValidPositiveInteger(buffer))
        {
            io.outputstring(
                "Invalid number. Enter a positive whole number: "
            );
        }
        else
        {
            io.outputstring(
                "Too many names. Maximum allowed is 1000: "
            );
        }

        readNumber(
            buffer,
            capacity,
            &overflow
        );
    }

    *value = convertToInteger(buffer);

    return true;
}


int main()
{
    char countText[32];

    io.activateInput();

    io.outputstring("Enter number of names: ");

    bool countOverflow = false;

    readNumber(
        countText,
        32,
        &countOverflow
    );

    while (
        countOverflow ||
        !isValidPositiveInteger(countText)
    )
    {
        io.outputstring(
            "Invalid number. Enter a positive whole number: "
        );

        readNumber(
            countText,
            32,
            &countOverflow
        );
    }

    int numberOfNames =
        convertToInteger(countText);

    while (numberOfNames > MAX_NAMES)
    {
        io.outputstring(
            "Too many names. Maximum allowed is 1000: "
        );

        readNumber(
            countText,
            32,
            &countOverflow
        );

        while (
            countOverflow ||
            !isValidPositiveInteger(countText)
        )
        {
            io.outputstring(
                "Invalid number. Enter a positive whole number: "
            );

            readNumber(
                countText,
                32,
                &countOverflow
            );
        }

        numberOfNames =
            convertToInteger(countText);
    }

    long pointerBytes =
        (long)numberOfNames * (long)sizeof(char*);

    char** names =
        (char**)allocateMemory(pointerBytes);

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

            releaseMemory(
                names,
                pointerBytes
            );

            io.terminate();
            return 1;
        }

        allocatedNames =
            allocatedNames + 1;
    }

    io.outputstring("Allocated space for ");
    io.outputint(numberOfNames);
    io.outputstring(" names.\n");

    for (int i = 0; i < numberOfNames; ++i)
    {
        io.outputstring("Enter filename ");
        io.outputint(i + 1);
        io.outputstring(": ");

        while (!readFilename(
            names[i],
            FILENAME_CAPACITY
        ))
        {
            io.outputstring(
                "Invalid or too-long filename. "
                "Maximum length is 127 characters. Try again: "
            );
        }
    }

    int newNumberOfNames;

    while (true)
    {
        io.outputstring(
            "\nDo you want to change the number of names? (y/n): "
        );

        bool answer = readYesNo();

        if (!answer)
            break;

        io.outputstring(
            "Enter new number of names: "
        );

        readValidNameCount(
            countText,
            32,
            &newNumberOfNames
        );

        if (newNumberOfNames == numberOfNames)
        {
            io.outputstring(
                "Number of names is unchanged.\n"
            );

            continue;
        }

        char** resizedNames = 0;

        if (!resizeNameArray(
            names,
            numberOfNames,
            newNumberOfNames,
            &resizedNames
        ))
        {
            io.outputstring(
                "Memory allocation failed.\n"
            );

            for (int i = 0; i < numberOfNames; ++i)
            {
                releaseMemory(
                    names[i],
                    FILENAME_CAPACITY
                );
            }

            long failedPointerBytes =
                (long)numberOfNames *
                (long)sizeof(char*);

            releaseMemory(
                names,
                failedPointerBytes
            );

            io.terminate();
            return 1;
        }

        names = resizedNames;

        if (newNumberOfNames > numberOfNames)
        {
            int oldNumberOfNames =
                numberOfNames;

            for (
                int i = oldNumberOfNames;
                i < newNumberOfNames;
                ++i
            )
            {
                names[i] =
                    (char*)allocateMemory(
                        FILENAME_CAPACITY
                    );

                if (names[i] == 0)
                {
                    io.outputstring(
                        "Memory allocation failed.\n"
                    );

                    for (
                        int j = oldNumberOfNames;
                        j < i;
                        ++j
                    )
                    {
                        releaseMemory(
                            names[j],
                            FILENAME_CAPACITY
                        );
                    }

                    for (
                        int j = 0;
                        j < oldNumberOfNames;
                        ++j
                    )
                    {
                        releaseMemory(
                            names[j],
                            FILENAME_CAPACITY
                        );
                    }

                    long failedPointerBytes =
                        (long)newNumberOfNames *
                        (long)sizeof(char*);

                    releaseMemory(
                        names,
                        failedPointerBytes
                    );

                    io.terminate();
                    return 1;
                }

                io.outputstring(
                    "Enter filename "
                );

                io.outputint(i + 1);

                io.outputstring(
                    ": "
                );

                while (!readFilename(
                    names[i],
                    FILENAME_CAPACITY
                ))
                {
                    io.outputstring(
                        "Invalid or too-long filename. "
                        "Maximum length is 127 characters. Try again: "
                    );
                }
            }
        }

        numberOfNames =
            newNumberOfNames;

        io.outputstring(
            "Number of names changed successfully.\n"
        );
    }

    io.outputstring(
        "\nEntered filenames:\n"
    );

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

    long finalPointerBytes =
        (long)numberOfNames *
        (long)sizeof(char*);

    releaseMemory(
        names,
        finalPointerBytes
    );

    io.terminate();

    return 0;
}
