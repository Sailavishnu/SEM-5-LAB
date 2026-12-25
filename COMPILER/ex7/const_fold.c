#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX 100

struct TAC {
    char result[20], op1[20], op[10], op2[20];
};

int isNumber(char s[]) {
    int i = 0;

    if (s[0] == '-' || s[0] == '+')
        i++;

    if (s[i] == '\0')
        return 0;

    for (; s[i] != '\0'; i++) {
        if (s[i] < '0' || s[i] > '9')
            return 0;
    }

    return 1;
}

// ---------- Function 1: read TAC from file ----------
int readTAC(FILE *fp, struct TAC t[]) {
    char line[100];
    int n = 0;

    while (fgets(line, sizeof(line), fp)) {

        if (sscanf(line, "%19s = %19s %9s %19s",
                   t[n].result, t[n].op1,
                   t[n].op, t[n].op2) == 4) {
            n++;
        }
        else if (sscanf(line, "%19s = %19s",
                        t[n].result, t[n].op1) == 2) {
            strcpy(t[n].op, "=");
            strcpy(t[n].op2, "-");
            n++;
        }
    }

    return n;
}

// ---------- Function 2: constant folding ----------
void constantFolding(struct TAC t[], int n) {
    int i, a, b, result;

    printf("\nOptimized TAC:\n");

    for (i = 0; i < n; i++) {

        if (isNumber(t[i].op1) &&
            isNumber(t[i].op2)) {

            a = atoi(t[i].op1);
            b = atoi(t[i].op2);

            if (strcmp(t[i].op, "+") == 0)
                result = a + b;

            else if (strcmp(t[i].op, "-") == 0)
                result = a - b;

            else if (strcmp(t[i].op, "*") == 0)
                result = a * b;

            else if (strcmp(t[i].op, "/") == 0 && b != 0)
                result = a / b;

            else {
                printf("%s = %s %s %s\n",
                       t[i].result, t[i].op1,
                       t[i].op, t[i].op2);
                continue;
            }

            printf("%s = %d\n", t[i].result, result);
        }
        else if (strcmp(t[i].op, "=") == 0) {
            printf("%s = %s\n",
                   t[i].result, t[i].op1);
        }
        else {
            printf("%s = %s %s %s\n",
                   t[i].result, t[i].op1,
                   t[i].op, t[i].op2);
        }
    }
}

// ---------- main ----------
int main() {
    struct TAC t[MAX];
    int n;

    FILE *fp = fopen("input_copyfold.txt", "r");

    if (fp == NULL) {
        printf("File not found");
        return 1;
    }

    n = readTAC(fp, t);
    fclose(fp);

    constantFolding(t, n);

    return 0;
}











// for (i = 0; i < n; i++) {

//     // STEP 1: both operands are numbers?
//     if (isNumber(op1) && isNumber(op2)) {
//         a = atoi(op1);
//         b = atoi(op2);

//         // STEP 2: compute a op b
//         if (op == "+")        result = a + b;
//         else if (op == "-")   result = a - b;
//         else if (op == "*")   result = a * b;
//         else if (op == "/" && b != 0)  result = a / b;
//         else {                           // unknown op or divide by zero
//             print "result = op1 op op2"  // keep the original line
//             continue;
//         }
//         print "result = value"           // folded
//     }

//     // STEP 3: not both numbers, but a copy
//     else if (op == "=")
//         print "result = op1"

//     // STEP 4: anything else
//     else
//         print "result = op1 op op2"
// }