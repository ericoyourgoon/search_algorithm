#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_VAL 10000

int linearSearch(int arr[], int n, int key) {
    for (int i = 0; i < n; i++) {
        if (arr[i] == key)
            return i;
    }
    return -1;
}

int binarySearch(int arr[], int n, int key) {
    int left = 0, right = n - 1;
    while (left <= right) {
        int mid = (left + right) / 2;
        if (arr[mid] == key)
            return mid;
        else if (arr[mid] < key)
            left = mid + 1;
        else
            right = mid - 1;
    }
    return -1;
}

void sortArray(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

int hashSearch(int arr[], int n, int key) {
    if (key < 0 || key > MAX_VAL) {
        printf("Value out of range for hashing.\n");
        return 0;
    }

    int hash[MAX_VAL + 1];
    for (int i = 0; i <= MAX_VAL; i++)
        hash[i] = 0;

    for (int i = 0; i < n; i++) {
        if (arr[i] >= 0 && arr[i] <= MAX_VAL)
            hash[arr[i]] = 1;
    }

    return hash[key];
}

void printTiming(const char *label, clock_t t1, clock_t t2) {
    double time_taken = ((double)(t2 - t1)) / CLOCKS_PER_SEC;
    printf("  Time 1 : %ld\n", (long)t1);
    printf("  Time 2 : %ld\n", (long)t2);
    printf("  %s - Time Taken (Time2 - Time1) = %.9f seconds\n\n", label, time_taken);
}

int main() {
    int n, key, choice;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    int arr[n];
    printf("Enter elements:\n");
    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    printf("Enter element to search: ");
    scanf("%d", &key);

    printf("\nMenu:\n");
    printf("a. Linear Search Algorithm\n");
    printf("b. Binary Search\n");
    printf("c. Hashing\n");
    printf("d. Compare All\n");
    printf("\nEnter your choice (1=Linear, 2=Binary, 3=Hashing, 4=Compare All): ");
    scanf("%d", &choice);
    printf("\n");

    clock_t t1, t2;
    int result;

    if (choice == 1 || choice == 4) {
        printf("Linear Search:\n");
        t1 = clock();
        result = linearSearch(arr, n, key);
        t2 = clock();
        if (result != -1)
            printf("  Found at index %d\n", result);
        else
            printf("  Not found\n");
        printTiming("Linear Search", t1, t2);
    }

    if (choice == 2 || choice == 4) {
        printf("Binary Search:\n");
        int sorted[n];
        for (int i = 0; i < n; i++)
            sorted[i] = arr[i];
        sortArray(sorted, n);
        t1 = clock();
        result = binarySearch(sorted, n, key);
        t2 = clock();
        if (result != -1)
            printf("  Found at index %d\n", result);
        else
            printf("  Not found\n");
        printTiming("Binary Search", t1, t2);
    }

    if (choice == 3 || choice == 4) {
        printf("Hashing:\n");
        t1 = clock();
        result = hashSearch(arr, n, key);
        t2 = clock();
        if (result == 1)
            printf("  Found\n");
        else
            printf("  Not found\n");
        printTiming("Hashing", t1, t2);
    }

    if (choice == 4) {
        printf("All algorithms have been compared.\n");
    }

    return 0;
}
