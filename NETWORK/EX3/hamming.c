#include <stdio.h>
#include <string.h>

/* Position : ... 11 10  9  8  7  6  5  4  3  2  1
   Type     : ... D7 D6 D5 P4 D4 D3 D2 P3 D1 P2 P1
   Pk sits at position 2^(k-1); a value of -1 means "still empty" */

int isPow2(int x) { return (x & (x - 1)) == 0; }

/* prints the position, type (P/D) and value rows, highest position first */
void show(const int *code, int len)
{
    char type[128][8];
    int p = 0, d = 0;
    for (int j = 1; j <= len; j++)
    {
        if (isPow2(j))
            sprintf(type[j], "P%d", ++p);
        else
            sprintf(type[j], "D%d", ++d);
    }
    printf("\nPosition :\n");
    for (int j = len; j >= 1; j--)
        printf("%3d", j);
    printf("\n\nType :\n");
    for (int j = len; j >= 1; j--)
        printf("%3s", type[j]);
    printf("\n\nValue :\n");
    for (int j = len; j >= 1; j--)
    {
        if (code[j] < 0)
            printf("  _");
        else
            printf("%3d", code[j]);
    }
    printf("\n");
}

/* one function: encodes the data, simulates an error, then decodes and corrects */
void hamming(const char *data, int odd)
{
    int n = strlen(data), p = 1, len, i = 0, syn = 0, pos;
    int code[128], recv[128];

    printf("\n---- HAMMING : SENDER SIDE ----\n");
    printf("\nStep 1:\nNumber of data bits (n) = %d\n", n);
    printf("\nStep 2:\nFinding parity bits (p)\n");
    for (; n + p + 1 > (1 << p); p++)
        printf("\nTry p = %d\n%d + %d + 1 <= 2^%d  -> No\n", p, n, p, p);
    printf("\nTry p = %d\n%d + %d + 1 <= 2^%d  -> Yes\n", p, n, p, p);
    printf("\nRequired parity bits = %d\n", p);
    len = n + p;
    printf("Total bits = %d\n", len);

    for (int j = len; j >= 1; j--) /* first typed bit -> highest position */
        code[j] = isPow2(j) ? -1 : data[i++] - '0';
    printf("\nStep 3:\nInsert empty parity locations\n");
    show(code, len);

    printf("\nStep 4:\nCalculating parity bits (%s parity)\n", odd ? "Odd" : "Even");
    for (int k = 1; k <= p; k++)
    {
        int pw = 1 << (k - 1), count = 0; /* Pk covers positions having bit k set */
        printf("\nCalculate P%d\n\nChecking positions\n", k);
        for (int j = 1; j <= len; j++)
            if (j & pw)
                printf("%d ", j);
        printf("\n\nValues\n");
        for (int j = 1; j <= len; j++)
        {
            if (!(j & pw))
                continue;
            if (j == pw)
                printf("_ ");
            else
            {
                printf("%d ", code[j]);
                count += code[j];
            }
        }
        code[pw] = (count % 2) ^ odd;
        printf("\n\nP%d = %d\n", k, code[pw]);
    }

    printf("\nFinal Hamming Code\n");
    show(code, len);
    printf("\nData to be transmitted: ");
    for (int j = len; j >= 1; j--)
        printf("%d", code[j]);
    printf("\n");

    printf("\n---- HAMMING : RECEIVER SIDE ----\n");
    memcpy(recv, code, sizeof code);
    printf("\nSimulate a transmission error?\n");
    printf("Enter position to flip (1 to %d), or 0 for NO error: ", len);
    scanf("%d", &pos);
    if (pos >= 1 && pos <= len)
    {
        recv[pos] ^= 1;
        printf("Bit at position %d flipped.\n", pos);
    }
    else
        printf("No error introduced.\n");
    printf("\nReceived Code\n");
    show(recv, len);

    for (int k = 1; k <= p; k++)
    { /* failed checks add up to the error position */
        int pw = 1 << (k - 1), count = 0;
        for (int j = 1; j <= len; j++)
            if (j & pw)
                count += recv[j];
        syn += ((count % 2) ^ odd) * pw;
    }

    if (syn == 0)
        printf("\nResult : NO ERROR DETECTED\n");
    else
    {
        printf("\nResult : ERROR DETECTED at position %d -> bit flipped back to correct it.\n", syn);
        recv[syn] ^= 1;
        printf("\nCorrected Code\n");
        show(recv, len);
    }

    printf("\nOriginal Data: ");
    for (int j = len; j >= 1; j--)
        if (!isPow2(j))
            printf("%d", recv[j]);
    printf("\n");
}

int main(void)
{
    char input[100];
    int odd;

    printf("=== HAMMING CODE PROGRAM ===\n");
    printf("Enter parity type (0 = Even, 1 = Odd): ");
    scanf("%d", &odd);
    odd = (odd != 0);

    printf("Enter data bits (e.g. 1011010): ");
    scanf("%99s", input);
    for (int i = 0; input[i]; i++)
        if (input[i] != '0' && input[i] != '1')
        {
            printf("Invalid input: only 0 and 1 are allowed.\n");
            return 1;
        }

    hamming(input, odd);
    return 0;
}