#include <stdio.h>
#include <stdlib.h>
#define LOW 0
#define HIGH 199

int main() {
    // Array to store requests, 'head', number of requests 'n', and 'temp' for swapping
    int req[20], head, n, temp; 
    int idx, seek = 0, direction; // Changed 'dioc' to 'idx'
    int size; // 'size' holds the total number of elements in the req array (n + 1)

    printf("Enter the number of disk requests (n): ");
    scanf("%d", &n);

    printf("Enter the disk requests:\n");
    for (int i = 0; i < n; i++) {
        scanf("%d", &req[i]);
    }

    printf("Enter initial head position: ");
    scanf("%d", &head);

    printf("Enter direction (0 for Left/Low, 1 for Right/High): ");
    scanf("%d", &direction);

    // --- Data Preparation and Sorting ---
    // Add head position to the array at index 'n'
    req[n] = head;
    size = n + 1; // 'size' is the total count of requests + head

    // Sorting the request array (req[])
    for (int i = 0; i < size - 1; i++) {
        for (int j = i + 1; j < size; j++) {
            if (req[i] > req[j]) {
                temp = req[i];
                req[i] = req[j];
                req[j] = temp;
            }
        }
    }

    // Find the index of the head in the sorted array
    for (int i = 0; i < size; i++) {
        if (req[i] == head) {
            idx = i; // Storing the head's index in 'idx'
            break;
        }
    }

    // --- SCAN Algorithm Logic ---
    printf("\nSeek Sequence: ");
    int current = head;

    if (direction == 0) { // Move Left (towards LOW)
        // 1. Service Left: Head moves from idx down to the LOW end of the array
        for (int i = idx; i >= 0; i--) {
            printf("%d", req[i]);
            if (i != 0) printf(" -> ");
            seek += abs(current - req[i]);
            current = req[i];
        }

        // Move to LOW boundary (0) if necessary
        if (req[0] != LOW) {
            printf(" -> %d", LOW);
            seek += abs(current - LOW);
            current = LOW;
        }

        // 2. Reverse Direction: Move Right and service remaining requests
        for (int i = idx + 1; i < size; i++) {
            printf(" -> %d", req[i]);
            seek += abs(current - req[i]);
            current = req[i];
        }

    } else { // direction == 1 (Right)
        // 1. Service Right: Head moves from idx up to the HIGH end of the array
        for (int i = idx; i < size; i++) {
            printf("%d", req[i]);
            if (i != size - 1) printf(" -> ");
            seek += abs(current - req[i]);
            current = req[i];
        }

        // Move to HIGH boundary (199) if necessary
        if (req[size - 1] != HIGH) {
            printf(" -> %d", HIGH);
            seek += abs(current - HIGH);
            current = HIGH;
        }

        // 2. Reverse Direction: Move Left and service remaining requests
        for (int i = idx - 1; i >= 0; i--) {
            printf(" -> %d", req[i]);
            seek += abs(current - req[i]);
            current = req[i];
        }
    }

    printf("\n\nTotal Seek Time: %d", seek);
    // The average is calculated using 'n' (the original number of requests)
    printf("\nAverage Seek Time: %.2f\n", (float)seek / n); 
    return 0;
}