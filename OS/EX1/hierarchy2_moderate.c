// P1
// ├── P2
// │   ├── P4
// │   │   └── P7
// │   └── P5
// │       └── P8
// └── P3
//     └── P6
//         └── P9



#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

void print_info(const char *name) {
    printf("%s: PID = %d, PPID = %d\n", name, getpid(), getppid());
}

int main() {
    print_info("P1");

    // Create P2
    if (fork() == 0) {
        print_info("P2");

        // Create P4
        if (fork() == 0) {
            print_info("P4");

            // Create P7
            if (fork() == 0) {
                print_info("P7");
                return 0;
            }
            wait(NULL);
            return 0;
        }
        wait(NULL);

        // Create P5
        if (fork() == 0) {
            print_info("P5");

            // Create P8
            if (fork() == 0) {
                print_info("P8");
                return 0;
            }
            wait(NULL);
            return 0;
        }
        wait(NULL);
        return 0;
    }
    wait(NULL);

    // Create P3
    if (fork() == 0) {
        print_info("P3");

        // Create P6
        if (fork() == 0) {
            print_info("P6");

            // Create P9
            if (fork() == 0) {
                print_info("P9");
                return 0;
            }
            wait(NULL);
            return 0;
        }
        wait(NULL);
        return 0;
    }
    wait(NULL);

    return 0;
}
