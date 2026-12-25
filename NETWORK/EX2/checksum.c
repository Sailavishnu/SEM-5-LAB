#include <stdio.h>
#include <string.h>

#define MAXB 2100

/* returns 1 if s is a non-empty string of only 0s and 1s */
int isBinary(const char *s) {
    if (!*s)
        return 0;
    for (; *s; s++)
        if (*s != '0' && *s != '1')
            return 0;
    return 1;
}

/* prints every n-bit block; returns their 1's complement sum (end-around carry), n <= 32 */
unsigned long long add_blocks(const char *bits, int count, int n) {
    unsigned long long sum = 0, mask = (1ULL << n) - 1;
    for (int i = 0; i < count; i++) {
        unsigned long long v = 0;
        printf("  Block %d : %.*s\n", i + 1, n, bits + i * n);
        for (int j = 0; j < n; j++)
            v = (v << 1) | (bits[i * n + j] - '0');
        sum += v;
        if (sum > mask)
            sum = (sum & mask) + 1;
    }
    return sum;
}

void to_bits(unsigned long long v, int n, char *out) {
    for (int i = n - 1; i >= 0; i--, v >>= 1)
        out[i] = (v & 1) ? '1' : '0';
    out[n] = '\0';
}

int main(void) {
    char bits[MAXB], sent[MAXB], recv[MAXB], sbits[40], cbits[40];
    int n, len, pos;
    unsigned long long sum, chk, mask;

    printf("\n---- CHECKSUM : SENDER SIDE ----\n");
    printf("Enter the data as binary (0s and 1s): ");
    scanf("%1000s", bits);
    if (!isBinary(bits)) {
        printf("Invalid input: only 0 and 1 are allowed.\n");
        return 1;
    }

    printf("Enter block size n (0 for default n = 8, max 32): ");
    scanf("%d", &n);
    if (n <= 0)
        n = 8;
    if (n > 32) {
        printf("Block size too large (max 32).\n");
        return 1;
    }
    mask = (1ULL << n) - 1;

    len = strlen(bits);
    memset(bits + len, '0', (n - len % n) % n);     /* pad with zeros to a multiple of n */
    len += (n - len % n) % n;
    bits[len] = '\0';
    printf("Data (padded to multiple of %d)    : %s\n", n, bits);

    printf("Blocks:\n");
    sum = add_blocks(bits, len / n, n);
    to_bits(sum, n, sbits);
    printf("Sum of all blocks                 : %s\n", sbits);

    chk = ~sum & mask;
    to_bits(chk, n, cbits);
    printf("Checksum (complement of sum)      : %s\n", cbits);

    strcpy(sent, bits);
    strcat(sent, cbits);
    printf("Data to be transmitted (data+chk) : %s\n", sent);

    printf("\n---- CHECKSUM : RECEIVER SIDE ----\n");
    strcpy(recv, sent);
    printf("\nSimulate a transmission error?\n");
    printf("Enter bit position to flip (0 to %d), or -1 for NO error: ", (int)strlen(recv) - 1);
    scanf("%d", &pos);
    if (pos >= 0 && pos < (int)strlen(recv)) {
        recv[pos] = (recv[pos] == '0') ? '1' : '0';
        printf("Bit at position %d flipped.\n", pos);
    } else
        printf("No error introduced.\n");
    printf("Received data                     : %s\n", recv);

    printf("Blocks (data blocks + checksum block):\n");
    sum = add_blocks(recv, strlen(recv) / n, n);
    to_bits(sum, n, sbits);
    printf("Sum of all blocks                 : %s\n", sbits);

    chk = ~sum & mask;
    to_bits(chk, n, cbits);
    printf("Complement of sum (result)        : %s\n", cbits);

    if (chk != 0) {
        printf("Reason : Complement of sum is NOT all zeros (%s) -> mismatch!\n", cbits);
        printf("Result : ERROR DETECTED\n");
        return 0;
    }
    printf("Reason : Complement of sum is all zeros -> as expected.\n");
    printf("Result : NO ERROR DETECTED\n");
    return 0;
}