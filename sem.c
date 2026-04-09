#include <stdio.h>
#include <stdlib.h>

int mutex = 1, full = 0, empty = 3, x = 0;

int wait(int s) {
    return --s;
}

int signal(int s) {
    return ++s;
}

void producer() {
    mutex = wait(mutex);
    empty = wait(empty);
    full = signal(full);

    x++;
    printf("\nProduced item %d", x);

    mutex = signal(mutex);
}

void consumer() {
    mutex = wait(mutex);
    full = wait(full);
    empty = signal(empty);

    printf("\nConsumed item %d", x);
    x--;

    mutex = signal(mutex);
}

int main() {
    int choice;

    while(1) {
        printf("\n1. Producer\n2. Consumer\n3. Exit");
        printf("\nEnter choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                if(empty != 0)
                    producer();
                else
                    printf("\nBuffer Full");
                break;

            case 2:
                if(full != 0)
                    consumer();
                else
                    printf("\nBuffer Empty");
                break;

            case 3:
                exit(0);
        }
    }
}
