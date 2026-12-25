#include <stdio.h>
#include <string.h>

#define FLAG 0x7E /* frame flag 01111110 */

int esc; /* escape byte */

void printByte(int b)
{
    for (int i = 7; i >= 0; i--)
        printf("%d", (b >> i) & 1);
}

void printBytes(const char *label, const int *a, int n)
{
    printf("%s", label);
    for (int i = 0; i < n; i++)
    {
        printByte(a[i]);
        printf(" ");
    }
    printf("\n");
}

/* read one byte given as 8 binary digits; returns -1 if invalid */
int readBinByte(const char *prompt)
{
    char s[32];
    printf("%s", prompt);
    scanf("%31s", s);
    if (strlen(s) != 8)
        return -1;
    int v = 0;
    for (int i = 0; i < 8; i++)
    {
        if (s[i] != '0' && s[i] != '1')
            return -1;
        v = (v << 1) | (s[i] - '0');
    }
    return v;
}

int main(void)
{
    int data[500], stuffed[1000], framed[1010], backup[1010], destuffed[1000];
    int n, sLen = 0, fLen, dLen = 0, error, ask;

    printf("\n--- BYTE STUFFING ---\n");
    printf("Flag byte = 01111110\n");
    esc = readBinByte("Enter Escape byte (8 bits, e.g. 01111101): ");
    if (esc < 0)
    {
        printf("Invalid escape byte.\n");
        return 1;
    }
    if (esc == FLAG)
    {
        printf("Escape byte must differ from the flag.\n");
        return 1;
    }

    printf("Enter number of data bytes: ");
    scanf("%d", &n);
    if (n < 1 || n > 500)
    {
        printf("Invalid count (1 to 500).\n");
        return 1;
    }
    for (int i = 0; i < n; i++)
    {
        char p[40];
        sprintf(p, "Byte %d (8 bits): ", i + 1);
        data[i] = readBinByte(p);
        if (data[i] < 0)
        {
            printf("Invalid byte: enter exactly 8 binary digits.\n");
            return 1;
        }
    }

    printf("\n--- TRANSMITTER SIDE ---\n");
    printf("FLAG = ");
    printByte(FLAG);
    printf("\nEsc  = ");
    printByte(esc);
    printf("\n");
    printBytes("Original data: ", data, n);

    /* put an ESC before every FLAG / ESC byte in the data */
    for (int i = 0; i < n; i++)
    {
        if (data[i] == FLAG || data[i] == esc)
            stuffed[sLen++] = esc;
        stuffed[sLen++] = data[i];
    }
    printBytes("Stuffed data : ", stuffed, sLen);

    /* frame = FLAG + stuffed data + FLAG */
    framed[0] = FLAG;
    memcpy(framed + 1, stuffed, sLen * sizeof(int));
    framed[sLen + 1] = FLAG;
    fLen = sLen + 2;
    printBytes("Framed data  : ", framed, fLen);
    memcpy(backup, framed, fLen * sizeof(int));

    printf("\nCorrupt a byte to simulate a network error? (1 = Yes, 0 = No): ");
    scanf("%d", &ask);
    if (ask == 1)
    {
        int idx, value;
        printf("Enter byte index to change (0 to %d): ", fLen - 1);
        scanf("%d", &idx);
        if (idx >= 0 && idx < fLen)
        {
            value = readBinByte("Enter new value for this byte (8 bits): ");
            if (value < 0)
                printf("Invalid byte. Proceeding without corruption.\n");
            else
            {
                framed[idx] = value;
                printf("Byte at index %d altered.\n", idx);
                printBytes("Corrupted data: ", framed, fLen);
            }
        }
        else
            printf("Invalid index. Proceeding without byte manipulation.\n");
    }

    printf("\n--- RECEIVER SIDE ---\n");
    error = framed[0] != FLAG || framed[fLen - 1] != FLAG;
    for (int i = 1; !error && i < fLen - 1; i++)
    {
        if (framed[i] == esc)
        { /* byte after ESC is plain data */
            if (i + 1 >= fLen - 1)
                error = 1;
            else
                destuffed[dLen++] = framed[++i];
        }
        else if (framed[i] == FLAG)
            error = 1; /* unescaped flag inside the frame */
        else
            destuffed[dLen++] = framed[i];
    }

    if (error || dLen != n || memcmp(destuffed, data, n * sizeof(int)) != 0)
    {
        printBytes("Actual data:    ", backup, fLen);
        printBytes("Changed data:   ", framed, fLen);
        printf("Both don't match, so message discarded.\n");
        return 0;
    }

    printBytes("Destuffed data: ", destuffed, dLen);
    printf("Data matches perfectly!\n");
    return 0;
}