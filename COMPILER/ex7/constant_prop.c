#include <stdio.h>
#include <string.h>

#define MAX 100

struct TAC {
    char result[20], op1[20], op[10], op2[20];
};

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

// ---------- Function 2: constant propagation using used[] ----------
void constantPropagation(struct TAC t[], int n) {
    char name[MAX][20], value[MAX][20];   // name -> constant value
    int used[MAX];                        // 1 = slot holds a known constant, 0 = free
    int i, j, k;

    for (j = 0; j < MAX; j++)
        used[j] = 0;

    for (i = 0; i < n; i++) {

        // Replace op1 with constant
        for (j = 0; j < MAX; j++)
            if (used[j] && strcmp(t[i].op1, name[j]) == 0)
                strcpy(t[i].op1, value[j]);

        // Replace op2 with constant
        for (j = 0; j < MAX; j++)
            if (used[j] && strcmp(t[i].op2, name[j]) == 0)
                strcpy(t[i].op2, value[j]);

        // Print statement
        if (strcmp(t[i].op, "=") == 0)
            printf("%s = %s\n", t[i].result, t[i].op1);
        else
            printf("%s = %s %s %s\n",
                   t[i].result, t[i].op1, t[i].op, t[i].op2);

        // Find the slot for result (if any)
        k = -1;
        for (j = 0; j < MAX; j++)
            if (used[j] && strcmp(name[j], t[i].result) == 0) {
                k = j;
                break;
            }

        if (strcmp(t[i].op, "=") == 0 &&
            t[i].op1[0] >= '0' && t[i].op1[0] <= '9') {

            // x = constant -> add or update
            if (k == -1) {
                // find a free slot
                for (j = 0; j < MAX; j++)
                    if (!used[j]) {
                        k = j;
                        break;
                    }
            }
            strcpy(name[k], t[i].result);
            strcpy(value[k], t[i].op1);
            used[k] = 1;
        }
        else if (k != -1) {
            // x got a non-constant value -> free its slot
            used[k] = 0;
        }
    }
}

// ---------- main ----------
int main() {
    struct TAC t[MAX];
    int n;

    FILE *fp = fopen("input_constprop.txt", "r");
    if (fp == NULL) {
        printf("File not found");
        return 1;
    }

    n = readTAC(fp, t);
    fclose(fp);

    printf("Optimized Code:\n");
    constantPropagation(t, n);

    return 0;
}



// constant table: name[] = variable names, value[] = their constant values
// used[j] = 1 means slot j holds a known constant, 0 means the slot is free
// used[] all set to 0 first

// for (i = 0; i < n; i++) {

//     // STEP 1: replace op1 and op2 using the table
//     for (j = 0; j < MAX; j++)
//         if (used[j] && t[i].op1 == name[j])  t[i].op1 = value[j];

//     for (j = 0; j < MAX; j++)
//         if (used[j] && t[i].op2 == name[j])  t[i].op2 = value[j];

//     // STEP 2: print
//     if (op == "=")  print "result = op1"
//     else            print "result = op1 op op2"

//     // STEP 3: update the table
//     k = -1;
//     for (j = 0; j < MAX; j++)                  // is result already in table?
//         if (used[j] && name[j] == t[i].result) { k = j; break; }

//     if (op == "=" && op1 is a number) {        // x = constant
//         if (k == -1)
//             k = first j where used[j] == 0;    // find a free slot
//         name[k] = t[i].result;
//         value[k] = t[i].op1;                   // add or update
//         used[k] = 1;
//     }
//     else if (k != -1) {                        // x got a non-constant value
//         used[k] = 0;                           // free the slot, no shifting
//     }
// }