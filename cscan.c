#include <stdio.h>
#include <stdlib.h>
#define LOW 0
#define HIGH 199 // Disk range from 0 to 199

int main(){
    // 'req' array, 'head', 'n' (original request count), 'temp' for swapping
    int req[20], head, n, temp; 
    
    // 'idx' is the index of the head in the sorted array, 'size' will be n + 1
    int idx, seek = 0, direction; 
    int size;

    printf("CSCAN Disk Scheduling Algorithm\n");
    printf("\n");
    
    // Inputting the original number of requests into 'n'
    printf("Enter the number of disk requests (n): "); 
    scanf("%d", &n);

    printf("Enter the disk requests:\n");
    for (int i = 0; i < n; i++){
        scanf("%d", &req[i]); 
    }

    printf("Enter initial head position: ");
    scanf("%d", &head);

    printf("Enter direction (0 for Left, 1 for Right): ");
    scanf("%d", &direction);

    // --- Data Preparation and Sorting ---
    req[n] = head;
    size = n + 1; // 'size' is the total count of requests + head

    // Sorting the entire request array (using 'size')
    for (int i = 0; i < size - 1; i++){
        for (int j = i+1; j < size; j++){
            if(req[i] > req[j]){
                temp = req[i];
                req[i] = req[j];
                req[j] = temp;
            }
        }
    }

    // Find the index of the head in the sorted array (using 'size')
    for (int i = 0; i < size; i++){
        if (req[i] == head){
            idx = i; // Storing the index in 'idx'
            break;
        }
    }

    // --- C-SCAN Algorithm Logic ---
    printf("\nSeek Sequence: ");
    int current = head;

    if (direction == 0){ // Move Left (towards LOW)
        // 1. Service Left: From idx down to LOW end
        for (int i = idx; i >= 0; i--){
            printf("%d", req[i]);
            if (i != 0) printf(" -> ");
            seek += abs(current - req[i]);
            current = req[i];
        }

        // Move to LOW boundary (0) if necessary
        if (req[0] != LOW){
            printf(" -> %d", LOW);
            seek += abs(current - LOW);
            current = LOW;
        }
        
        // 2. JUMP from LOW (0) to HIGH (199)
        printf(" -> %d", HIGH);
        seek += abs(current - HIGH); 
        current = HIGH;
        
        // 3. Wrap-Around Service (continues Leftward)
        // Start from the largest remaining request (size - 1) down to the one after the head (idx + 1)
        for (int i = size - 1; i > idx; i--){
            printf(" -> %d", req[i]);
            seek += abs(current - req[i]);
            current = req[i];
        }

    } else { // direction == 1 (Move Right)
        // 1. Service Right: From idx up to HIGH end
        for (int i = idx; i < size; i++){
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

        // 2. JUMP from HIGH (199) to LOW (0)
        printf(" -> %d", LOW);
        seek += abs(current - LOW);
        current = LOW;

        // 3. Wrap-Around Service (continues Rightward)
        // Service requests from the smallest (index 0) up to the one before the head (idx - 1)
        for (int i = 0; i < idx; i++) { 
            printf(" -> %d", req[i]);
            seek += abs(current - req[i]);
            current = req[i];
        }
    }

    printf("\n\nTotal Seek Time: %d", seek);
    // The number of original requests is 'n'
    printf("\nAverage Seek Time: %.2f\n", (float)seek / n); 

    return 0;
}