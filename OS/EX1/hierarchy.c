    //     P1
    //    / \
    //   P2  P3
    //   |    |
    //   P4   P5
    //   |   / \
    //   P6 P7 P8


#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

void print_info(const char *name) {
    printf("%s: PID = %d, PPID = %d\n", name, getpid(), getppid());
}

int main() {
    print_info("P1");

    // Create P2 (left child of P1)
    if (fork() == 0) {
        print_info("P2");

        // Create P4 (child of P2)
        if (fork() == 0) {
            print_info("P4");

            // Create P6 (child of P4)
            if (fork() == 0) {
                print_info("P6");
                return 0;
            }
            wait(NULL);
            return 0;
        }
        wait(NULL);
        return 0;
    }
    wait(NULL);

    // Create P3 (right child of P1)
    if (fork() == 0) {
        print_info("P3");

        // Create P5 (child of P3)
        if (fork() == 0) {
            print_info("P5");

            // Create P7 (left child of P5)
            if (fork() == 0) {
                print_info("P7");
                return 0;
            }

            // Create P8 (right child of P5)
            if (fork() == 0) {
                print_info("P8");
                return 0;
            }
            wait(NULL);
            wait(NULL);
            return 0;
        }
        wait(NULL);
        return 0;
    }
    wait(NULL);

    return 0;
}