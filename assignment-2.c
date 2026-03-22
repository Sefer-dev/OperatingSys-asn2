#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main(int argc, char *argv[]){
    // make sure we got both numbers from command line
    if(argc < 3){
        printf("Usage: %s <num1> <num2>\n", argv[0]);
        exit(0);
    }

    int num1 = atoi(argv[1]);
    int num2 = atoi(argv[2]);

    // only 4 digit numbers allowed
    if(num1 < 1000 || num1 > 9999 || num2 < 1000 || num2 > 9999){
        printf("Numbers have to be within range: 1000-9999\n");
        exit(0);
    }

    printf("Your integers are: %d %d\n", num1, num2);

    // split each number into two halves (first 2 digits and last 2 digits)
    int a1 = num1/100;
    int a2 = num1%100;
    int b1 = num2/100;
    int b2 = num2%100;

    // need two pipes
    int parentToChild[2];  // parent writes to [1], child reads from [0]
    int childToParent[2];  // child writes to [1], parent reads from [0]
    pid_t pid, child, parent;

    if(pipe(parentToChild) < 0 || pipe(childToParent) < 0){
        perror("pipe error");
        exit(0);
    }
    
    pid = fork();
    if(pid < 0){
        perror("fork error");
        exit(0);
    }

    parent = getpid();

    if(pid > 0){
        // PARENT PROCESS
        printf("Parent (PID %d): created child (PID %d)\n\n", parent, pid);

        // X = a1*b1 * 10^4
        printf("###\n# Calculating X\n###\n");

        printf("Parent (PID %d): Sending %d to child\n", parent, a1);
        write(parentToChild[1], &a1, sizeof(int));
        printf("Parent (PID %d): Sending %d to child\n", parent, b1);
        write(parentToChild[1], &b1, sizeof(int));

        // read blocks here until child sends the result back
        int a;
        read(childToParent[0], &a, sizeof(int));
        printf("Parent (PID %d): Received %d from child\n\n", parent, a);
        int x = a * (pow(10, 4));

        // Y = (a2*b1 + a1*b2) * 10^2
        printf("###\n# Calculating Y\n###\n");

        // first get a2*b1
        printf("Parent (PID %d): Sending %d to child\n", parent, a2);
        write(parentToChild[1], &a2, sizeof(int));
        printf("Parent (PID %d): Sending %d to child\n", parent, b1);
        write(parentToChild[1], &b1, sizeof(int));

        int b;
        read(childToParent[0], &b, sizeof(int));
        printf("Parent (PID %d): Received %d from child\n", parent, b);

        // then get a1*b2
        printf("Parent (PID %d): Sending %d to child\n", parent, a1);
        write(parentToChild[1], &a1, sizeof(int));
        printf("Parent (PID %d): Sending %d to child\n", parent, b2);
        write(parentToChild[1], &b2, sizeof(int));

        int c;
        read(childToParent[0], &c, sizeof(int));
        printf("Parent (PID %d): Received %d from child\n\n", parent, c);
        int y = (b + c) * (pow(10, 2));

        // Z = a2*b2 * 10^0 
        printf("###\n# Calculating Z\n###\n");
        
        printf("Parent (PID %d): Sending %d to child\n", parent, a2);
        write(parentToChild[1], &a2, sizeof(int));
        printf("Parent (PID %d): Sending %d to child\n", parent, b2);
        write(parentToChild[1], &b2, sizeof(int));

        int d;
        read(childToParent[0], &d, sizeof(int));
        printf("Parent (PID %d): Received %d from child\n\n", parent, d);
        int z = d * (pow(10, 0));

        // final answer is just x + y + z which gives us num1 * num2
        int answer = x + y + z;

        printf("%d*%d == %d + %d + %d == %d\n", num1, num2, x, y, z, answer);

    } 
    else{
        // CHILD PROCESS
        // all the child does is read two numbers, multiply them, and send it back
        int val1, val2, multiply;
        child = getpid();

        // 1st multiplication (for X)
        read(parentToChild[0], &val1, sizeof(int));
        printf("Child (PID %d): Received %d from parent\n", child, val1);
        read(parentToChild[0], &val2, sizeof(int));
        printf("Child (PID %d): Received %d from parent\n", child, val2);
        
        multiply = val1 * val2;
        printf("Child (PID %d): Sending %d to parent\n", child, multiply);
        write(childToParent[1], &multiply, sizeof(int));

        // 2nd multiplication (for Y, first part)
        read(parentToChild[0], &val1, sizeof(int));
        printf("Child (PID %d): Received %d from parent\n", child, val1);
        read(parentToChild[0], &val2, sizeof(int));
        printf("Child (PID %d): Received %d from parent\n", child, val2);
        
        multiply = val1 * val2;
        printf("Child (PID %d): Sending %d to parent\n", child, multiply);
        write(childToParent[1], &multiply, sizeof(int));

        // 3rd multiplication (for Y, second part)
        read(parentToChild[0], &val1, sizeof(int));
        printf("Child (PID %d): Received %d from parent\n", child, val1);
        read(parentToChild[0], &val2, sizeof(int));
        printf("Child (PID %d): Received %d from parent\n", child, val2);
        
        multiply = val1 * val2;
        printf("Child (PID %d): Sending %d to parent\n", child, multiply);
        write(childToParent[1], &multiply, sizeof(int));

        // 4th multiplication (for Z)
        read(parentToChild[0], &val1, sizeof(int));
        printf("Child (PID %d): Received %d from parent\n", child, val1);
        read(parentToChild[0], &val2, sizeof(int));
        printf("Child (PID %d): Received %d from parent\n", child, val2);
        
        multiply = val1 * val2;
        printf("Child (PID %d): Sending %d to parent\n", child, multiply);
        write(childToParent[1], &multiply, sizeof(int));
        
        exit(0);
    }
    return 0;
}