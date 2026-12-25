#include <stdio.h>
#include <string.h>

#define MAXB 1100

/* returns 1 if s is a non-empty string of only 0s and 1s */
int isBinary(const char *s)
{
    if (!*s)
        return 0;
    for (; *s; s++)
        if (*s != '0' && *s != '1')
            return 0;
    return 1;
}

/* binary (XOR) long division; remainder = last (len(gen) - 1) bits */
void divide(const char *data, const char *gen, char *rem)
{
    char t[MAXB];
    int dl = strlen(data), gl = strlen(gen);
    strcpy(t, data);
    for (int i = 0; i <= dl - gl; i++)
        if (t[i] == '1')
            for (int j = 0; j < gl; j++)
                t[i + j] = (t[i + j] == gen[j]) ? '0' : '1';
    strcpy(rem, t + dl - (gl - 1));
}

int main(void)
{
    char data[MAXB], gen[32], dividend[MAXB], rem[32];
    char sent[MAXB], recv[MAXB], check[32];
    int dlen, r, pos;

    printf("\n---- CRC : SENDER SIDE ----\n");
    printf("Enter the data as binary (0s and 1s): ");
    scanf("%1000s", data);
    if (!isBinary(data))
    {
        printf("Invalid input: only 0 and 1 are allowed.\n");
        return 1;
    }
    dlen = strlen(data);
    printf("Source data (binary)              : %s\n", data);

    printf("Enter generator polynomial bits (e.g. 1001), or press 0 for default 1001: ");
    scanf("%31s", gen);
    if (strcmp(gen, "0") == 0)
        strcpy(gen, "1001");
    if (!isBinary(gen) || gen[0] != '1' || strlen(gen) < 2)
    {
        printf("Invalid generator: must be binary, start with 1 and have at least 2 bits.\n");
        return 1;
    }
    printf("Generator G(x) used               : %s\n", gen);

    r = strlen(gen) - 1; /* append r zeros, divide, keep remainder */
    strcpy(dividend, data);
    memset(dividend + dlen, '0', r);
    dividend[dlen + r] = '\0';
    printf("Data padded with %d zeros          : %s\n", r, dividend);

    divide(dividend, gen, rem);
    printf("CRC remainder (redundant bits)    : %s\n", rem);

    strcpy(sent, data);
    strcat(sent, rem);
    printf("Data to be transmitted (T = D+CRC): %s\n", sent);

    printf("\n---- CRC : RECEIVER SIDE ----\n");
    strcpy(recv, sent);
    printf("\nSimulate a transmission error?\n");
    printf("Enter bit position to flip (0 to %d), or -1 for NO error: ", (int)strlen(recv) - 1);
    scanf("%d", &pos);
    if (pos >= 0 && pos < (int)strlen(recv))
    {
        recv[pos] = (recv[pos] == '0') ? '1' : '0';
        printf("Bit at position %d flipped.\n", pos);
    }
    else
        printf("No error introduced.\n");
    printf("Received data                     : %s\n", recv);

    divide(recv, gen, check);
    printf("Remainder after division by G(x)  : %s\n", check);

    if (strspn(check, "0") != strlen(check))
    {
        printf("Result : ERROR DETECTED\n");
        return 0;
    }
    printf("Result : NO ERROR DETECTED\n");
    return 0;
}