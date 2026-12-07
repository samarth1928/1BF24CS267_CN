
#include <stdio.h>
#include <string.h>

#define MAX_MESSAGE 100
#define MAX_GENERATOR 50

void crcDivision(char data[], const char generator[],
                 int dataLen, int genLen)
{
    for (int i = 0; i <= dataLen - genLen; i++)
    {
        if (data[i] == '1')
        {
            for (int j = 0; j < genLen; j++)
            {
                data[i + j] =
                    (data[i + j] == generator[j]) ? '0' : '1';
            }
        }
    }
}

int isBinary(const char str[])
{
    for (int i = 0; str[i] != '\0'; i++)
    {
        if (str[i] != '0' && str[i] != '1')
        {
            return 0;
        }
    }
    return 1;
}

int main(void)
{
    char generator[MAX_GENERATOR];
    char message[MAX_MESSAGE];
    char temp[MAX_MESSAGE + MAX_GENERATOR];
    char received[MAX_MESSAGE + MAX_GENERATOR];
    char transmitted[MAX_MESSAGE + MAX_GENERATOR];

    int msgLen, genLen;

    printf("Enter the generation polynomial:\n");

    if (scanf("%49s", generator) != 1 ||
        !isBinary(generator) || generator[0] != '1')
    {
        printf("Invalid generator polynomial.\n");
        return 1;
    }

    genLen = (int)strlen(generator);

    if (genLen < 2)
    {
        printf("Generator must contain at least two bits.\n");
        return 1;
    }

    printf("Generator polynomial: %s\n", generator);

    printf("Enter the message:\n");

    if (scanf("%99s", message) != 1 || !isBinary(message))
    {
        printf("Invalid message. Use only 0 and 1.\n");
        return 1;
    }

    msgLen = (int)strlen(message);

    if (msgLen + genLen >= (int)sizeof(temp))
    {
        printf("Message is too long.\n");
        return 1;
    }

    strcpy(temp, message);

    for (int i = 0; i < genLen - 1; i++)
    {
        temp[msgLen + i] = '0';
    }

    temp[msgLen + genLen - 1] = '\0';

    printf("\nMessage with zeros appended:\n%s\n", temp);

    crcDivision(temp, generator, (int)strlen(temp), genLen);

    printf("Checksum (remainder):\n");

    for (int i = msgLen; i < msgLen + genLen - 1; i++)
    {
        printf("%c", temp[i]);
    }

    strcpy(transmitted, message);

    for (int i = 0; i < genLen - 1; i++)
    {
        transmitted[msgLen + i] = temp[msgLen + i];
    }

    transmitted[msgLen + genLen - 1] = '\0';

    printf("\nTransmitted message:\n%s\n", transmitted);

    strcpy(received, transmitted);

    crcDivision(received, generator, (int)strlen(received), genLen);

    printf("\nReceiver side remainder:\n");

    int error = 0;

    for (int i = msgLen; i < msgLen + genLen - 1; i++)
    {
        printf("%c", received[i]);

        if (received[i] != '0')
        {
            error = 1;
        }
    }

    if (error == 0)
        printf("\nNo error detected.\n");
    else
        printf("\nError detected.\n");

    return 0;
}
