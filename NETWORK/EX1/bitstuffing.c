#include <stdio.h>
#include <string.h>

int flag[8] = {0, 1, 1, 1, 1, 1, 1, 0}; /* frame flag 01111110 */

void printBits(const char *label, const int *a, int n)
{
    printf("%s", label);
    for (int i = 0; i < n; i++)
        printf("%d%s", a[i], ((i + 1) % 8 == 0 && i != n - 1) ? " " : "");
    printf("\n");
}

int main(void)
{
    char str[1000];
    int data[1000], stuffed[1500], framed[1600], backup[1600], destuffed[1500];
    int n = 0, sLen = 0, fLen, dLen = 0, ones = 0, error = 0;
    int ask, idx;

    printf("\n--- BIT STUFFING ---\n");
    printf("Enter the data as binary (0s and 1s): ");
    scanf("%999s", str);

    for (int i = 0; str[i]; i++)
    {
        if (str[i] != '0' && str[i] != '1')
        {
            printf("Invalid input: only 0 and 1 are allowed.\n");
            return 1;
        }
        data[n++] = str[i] - '0';
    }

    printf("\n--- TRANSMITTER SIDE ---\n");
    printBits("Original Bin : ", data, n);

    /* stuff a 0 after every five consecutive 1s */
    for (int i = 0; i < n; i++)
    {
        stuffed[sLen++] = data[i];
        ones = data[i] ? ones + 1 : 0;
        if (ones == 5)
        {
            stuffed[sLen++] = 0;
            ones = 0;
        }
    }
    printBits("Stuffed Bin  : ", stuffed, sLen);

    /* frame = FLAG + stuffed data + FLAG */
    memcpy(framed, flag, sizeof flag);
    memcpy(framed + 8, stuffed, sLen * sizeof(int));
    memcpy(framed + 8 + sLen, flag, sizeof flag);
    fLen = sLen + 16;
    printBits("Framed Bin   : ", framed, fLen);
    memcpy(backup, framed, fLen * sizeof(int));

    printf("\nFlip a bit to simulate a network error? (1 = Yes, 0 = No): ");
    scanf("%d", &ask);
    if (ask == 1)
    {
        printf("Enter bit index to flip (0 to %d): ", fLen - 1);
        scanf("%d", &idx);
        if (idx >= 0 && idx < fLen)
        {
            framed[idx] = !framed[idx];
            printf("Bit at index %d flipped.\n", idx);
            printBits("Corrupted Bin: ", framed, fLen);
        }
        else
            printf("Invalid index. Proceeding without bit flip.\n");
    }

    printf("\n--- RECEIVER SIDE ---\n");
    for (int i = 0; i < 8; i++) /* both flags must be intact */
        if (framed[i] != flag[i] || framed[fLen - 8 + i] != flag[i])
            error = 1;

    ones = 0;
    for (int i = 8; !error && i < fLen - 8; i++)
    { /* remove stuffed 0s */
        if (ones == 5)
        { /* bit after five 1s must be a stuffed 0 */
            if (framed[i] != 0)
                error = 1;
            ones = 0;
            continue;
        }
        destuffed[dLen++] = framed[i];
        ones = framed[i] ? ones + 1 : 0;
    }

    if (error || dLen != n || memcmp(destuffed, data, n * sizeof(int)) != 0)
    {
        printBits("Actual data:    ", backup, fLen);
        printBits("Changed data:   ", framed, fLen);
        printf("Both don't match, so message discarded.\n");
        return 0;
    }

    printBits("Destuffed data: ", destuffed, dLen);
    printf("Data matches perfectly!\n");
    return 0;
}