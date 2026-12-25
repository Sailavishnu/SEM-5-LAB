#include <stdio.h>
#include <string.h>

#define MAX 100

struct TAC
{
    char result[20], op1[20], op[10], op2[20];
};

// ---------- Function 1: read TAC from file ----------
int readTAC(FILE *fp, struct TAC t[])
{
    char line[100];
    int n = 0;

    while (fgets(line, sizeof(line), fp))
    {

        if (sscanf(line, "%19s = %19s %9s %19s",
                   t[n].result, t[n].op1,
                   t[n].op, t[n].op2) == 4)
        {
            n++;
        }
        else if (sscanf(line, "%19s = %19s",
                        t[n].result, t[n].op1) == 2)
        {
            strcpy(t[n].op, "=");
            strcpy(t[n].op2, "-");
            n++;
        }
    }

    return n;
}

void copyPropagation(struct TAC t[], int n)
{
    char var[MAX][20], val[MAX][20]; // var = val (copy)
    int used[MAX] = {0};             // 1 = slot in use
    int i, j, k;

    for (i = 0; i < n; i++)
    {

        // Replace op1 and op2
        for (j = 0; j < MAX; j++)
        {
            if (used[j] && strcmp(t[i].op1, var[j]) == 0)
                strcpy(t[i].op1, val[j]);
            if (used[j] && strcmp(t[i].op2, var[j]) == 0)
                strcpy(t[i].op2, val[j]);
        }

        // Print
        if (strcmp(t[i].op, "=") == 0)
            printf("%s = %s\n", t[i].result, t[i].op1);
        else
            printf("%s = %s %s %s\n", t[i].result, t[i].op1, t[i].op, t[i].op2);

        // Find result's slot
        k = -1;
        for (j = 0; j < MAX; j++)
            if (used[j] && strcmp(var[j], t[i].result) == 0)
            {
                k = j;
                break;
            }

        // Update
        if (strcmp(t[i].op, "=") == 0 &&
            !(t[i].op1[0] >= '0' && t[i].op1[0] <= '9'))
        {

            if (k == -1)
                for (j = 0; j < MAX; j++)
                    if (!used[j])
                    {
                        k = j;
                        break;
                    }

            strcpy(var[k], t[i].result);
            strcpy(val[k], t[i].op1);
            used[k] = 1;
        }
        else if (k != -1)
        {
            used[k] = 0; // remove: no shifting
        }
    }
}
// ---------- main ----------
int main()
{
    struct TAC t[MAX];
    int n;

    FILE *fp = fopen("input_copyprop.txt", "r");

    if (fp == NULL)
    {
        printf("File not found");
        return 1;
    }

    n = readTAC(fp, t);
    fclose(fp);

    printf("Optimized TAC:\n");
    copyPropagation(t, n);

    return 0;
}

// for (i = 0; i < n; i++) {

//     // STEP 1: replace op1 and op2 with the variable they were copied from
//     for (j = 0; j < MAX; j++) {
//         if (used[j] && op1 == var[j])  op1 = val[j];
//         if (used[j] && op2 == var[j])  op2 = val[j];
//     }

//     // STEP 2: print
//     if (op == "=")  print "result = op1"
//     else            print "result = op1 op op2"

//     // STEP 3: is result already in the table?
//     k = -1;
//     for (j = 0; j < MAX; j++)
//         if (used[j] && var[j] == result) { k = j; break; }

//     // STEP 4: update the table
//     if (op == "=" && op1 is not a number) {    // x = y (copy)
//         if (k == -1) k = first j where used[j] == 0;
//         var[k] = result;
//         val[k] = op1;                          // add or update
//         used[k] = 1;
//     }
//     else if (k != -1) {                        // x assigned something else
//         used[k] = 0;                           // free the slot
//     }

//     // STEP 5 (needed for correctness): x changed, so copies of x are stale
//     for (j = 0; j < MAX; j++)
//         if (used[j] && val[j] == result)  used[j] = 0;
// }