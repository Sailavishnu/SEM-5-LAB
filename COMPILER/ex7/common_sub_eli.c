
// Input may be in TAC or Quadruple this prgm works for both .
// study all and apply what comes in exam. dont blindly memory it 

#include <stdio.h>
#include <string.h>

#define MAX 100

struct TAC {
    char res[20];
    char op1[20];
    char op[10];
    char op2[20];
};

// Extract TAC format
int readTAC(FILE *fp, struct TAC t[]) {
    char line[100];
    int n = 0;

    while (fgets(line, sizeof(line), fp)) {

        if (sscanf(line, " %19s = %19s %9s %19s",
                   t[n].res, t[n].op1,
                   t[n].op, t[n].op2) == 4) {
            n++;
        }
        else if (sscanf(line, " %19s = %19s",
                        t[n].res, t[n].op1) == 2) {
            strcpy(t[n].op, "=");
            strcpy(t[n].op2, "-");
            n++;
        }
    }

    return n;
}

// Extract Quadruple format
int readQuad(FILE *fp, struct TAC t[]) {
    char line[100];
    int n = 0;

    while (fgets(line, sizeof(line), fp)) {

        if (sscanf(line, " %9s %19s %19s %19s",
                   t[n].op, t[n].op1,
                   t[n].op2, t[n].res) == 4) {
            n++;
        }
    }

    return n;
}

// Common Subexpression Elimination
void commonSubExpression(struct TAC t[], int n) {
    int i, j, k, found, changed;

    printf("\nOptimized Three Address Code:\n");

    for (i = 0; i < n; i++) {

        found = -1;

        // Check only expressions, not assignments
        if (strcmp(t[i].op, "=") != 0) {

            // Search previous expressions
            for (j = 0; j < i; j++) {

                if (strcmp(t[j].op, "=") == 0)
                    continue;

                if (strcmp(t[i].op, t[j].op) == 0 &&
                    strcmp(t[i].op1, t[j].op1) == 0 &&
                    strcmp(t[i].op2, t[j].op2) == 0) {

                    changed = 0;

                    // Check modifications between expressions
                    for (k = j + 1; k < i; k++) {

                        if (strcmp(t[k].res, t[j].op1) == 0 ||
                            strcmp(t[k].res, t[j].op2) == 0 ||
                            strcmp(t[k].res, t[j].res) == 0) {

                            changed = 1;
                            break;
                        }
                    }

                    if (!changed) {
                        found = j;
                        break;
                    }
                }
            }
        }

        if (found != -1) {

            printf("%s = %s\n",
                   t[i].res, t[found].res);

        }
        else if (strcmp(t[i].op, "=") == 0) {

            printf("%s = %s\n",
                   t[i].res, t[i].op1);
        }
        else {

            printf("%s = %s %s %s\n",
                   t[i].res, t[i].op1,
                   t[i].op, t[i].op2);
        }
    }
}

int main() {
    struct TAC t[MAX];
    int choice, n;

    FILE *fp = fopen("input_cse.txt", "r");

    if (fp == NULL) {
        printf("File not found\n");
        return 1;
    }

    printf("1. TAC Input\n");
    printf("2. Quadruple Input\n");
    printf("Enter choice: ");
    scanf("%d", &choice);

    if (choice == 1)
        n = readTAC(fp, t);

    else if (choice == 2)
        n = readQuad(fp, t);

    else {
        printf("Invalid choice\n");
        fclose(fp);
        return 1;
    }

    fclose(fp);

    commonSubExpression(t, n);

    return 0;
}





    // for (i = 0; i < n; i++) {
    //     found = -1;
    //     if (strcmp(t[i].op, "=") != 0) {          // skip copies
    //         for (j = 0; j < i; j++) {
    //             if (strcmp(t[j].op, "=") == 0) continue;
    //             if (same op && same op1 && same op2) {
    //                 changed = 0;
    //                 for (k = j + 1; k < i; k++)
    //                     if (t[k].result == t[j].op1 ||
    //                         t[k].result == t[j].op2 ||
    //                         t[k].result == t[j].result) {
    //                         changed = 1; break;
    //                     }
    //                 if (!changed) { found = j; break; }
    //             }
    //         }
    //     }
    //     if (found != -1)  print "t[i].result = t[found].result"
    //     else if (op == "=") print "result = op1"
    //     else print "result = op1 op op2"
    // }






// line j:   t1 = a + b
// line k:   a  = 10
// line i:   t2 = a + b

// Take the left letter of k: a
// Take the first right letter of j: a

// Same letter. So line k is writing into a, and a is something line j used.

// Meaning: line k is changing a, so we can’t reuse t1.


// line j:   t1 = a + b
// line k:   c  = 10
// line i:   t2 = a + b

// Take the left letter of k: c
// Take the right letters of j: a, b   (and the left letter of j: t1)

// Compare c with a  -> different
// Compare c with b  -> different
// Compare c with t1 -> different

// No match. So line k is writing into c, and c is NOT used by line j.

// Meaning: line k is not changing a, b or t1, so we CAN reuse t1.
// t2 = a + b  becomes  t2 = t1