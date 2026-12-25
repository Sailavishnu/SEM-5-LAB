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

/* number of 1s in a binary string */
int countOnes(const char *s)
{
    int c = 0;
    for (; *s; s++)
        c += *s == '1';
    return c;
}

/* One parity bit for the whole message (no framing).
   It catches only an ODD number of flips; an EVEN number cancels out. */
int main(void)
{
    char msg[MAXB], sent[MAXB], recv[MAXB];
    int odd, len, k, flips = 0, changed = 0, ones, bad;

    printf("\n---- PARITY : SENDER SIDE ----\n");
    printf("Enter the data as binary (0s and 1s): ");
    scanf("%1000s", msg);
    if (!isBinary(msg))
    {
        printf("Invalid input: only 0 and 1 are allowed.\n");
        return 1;
    }
    printf("Choose parity scheme -> 1: Even Parity   2: Odd Parity : ");
    scanf("%d", &odd);
    odd = (odd == 2); /* 0 = even, 1 = odd */

    len = strlen(msg);
    ones = countOnes(msg);
    printf("Original message                  : %s\n", msg);
    printf("Number of 1s in message           : %d\n", ones);

    strcpy(sent, msg);
    sent[len] = '0' + ((ones % 2) ^ odd); /* parity bit */
    sent[len + 1] = '\0';
    printf("Parity bit (%s)                  : %c\n", odd ? "odd " : "even", sent[len]);
    printf("Data to be sent (message + parity): %s\n", sent);

    printf("\n---- PARITY : RECEIVER SIDE ----\n");
    strcpy(recv, sent);
    printf("\nSimulate transmission error(s)\n");
    printf("How many bits do you want to flip? (0 for NO error): ");
    scanf("%d", &k);
    if (k <= 0)
        printf("No error introduced.\n");
    for (int i = 0; i < k; i++)
    {
        int pos;
        printf("  Enter bit position #%d to flip (0 to %d): ", i + 1, len);
        scanf("%d", &pos);
        if (pos >= 0 && pos <= len)
        {
            recv[pos] = (recv[pos] == '0') ? '1' : '0';
            flips++;
            printf("    -> Bit at position %d flipped.\n", pos);
        }
        else
            printf("    -> Invalid position %d, ignored.\n", pos);
    }
    printf("Received data                     : %s\n", recv);

    for (int i = 0; i <= len; i++)
        changed += recv[i] != sent[i];

    ones = countOnes(recv);
    bad = (ones % 2) != odd; /* parity mismatch */
    printf("Number of 1s in received data     : %d\n", ones);

    if (bad)
    {
        printf("Reason : Parity does not match the %s scheme.\n", odd ? "odd" : "even");
        printf("Result : ERROR DETECTED\n");
        return 0;
    }
    printf("Reason : Parity matches the %s scheme.\n", odd ? "odd" : "even");
    printf("Result : NO ERROR DETECTED\n");
    if (changed > 0)
        printf("WARNING: %d bit(s) actually differ from the sent data, but an EVEN number\n"
               "of flips cancels out in parity, so the error went unnoticed!\n",
               changed);
    return 0;
}