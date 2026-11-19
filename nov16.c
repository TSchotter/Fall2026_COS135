// Making a 2d array and time differences of going through it.

#include <stdio.h>
#include <time.h>
#include <stdlib.h>

int main(int argc, char **argv){
    // Make sure they've typed in one argument
    if (argc != 2){
        printf("Not enough arguments\n");
        return 1;
    }
    int count = atoi(argv[1]);

    clock_t start = clock();
    // make a 2d array of numbers, count * count size
    int **numArray = malloc(sizeof(int*) * count);
    
    for(int i = 0; i < count; i++){
        numArray[i] = calloc(count, sizeof(int));
    }

    clock_t end = clock();
    double diff = (double)(end-start)/ CLOCKS_PER_SEC;

    printf("Time taken to create array: %.4f seconds\n", diff);

    start = clock();
    for(int i = 0; i < count; i++){
        for(int j = 0; j < count; j++){
            numArray[i][j] += i + j;
        }
    }
    end = clock();
    diff = (double)(end-start)/ CLOCKS_PER_SEC;
    printf("Time taken to navigate outside first: %.4f seconds\n", diff);
    start = clock();
    for(int i = 0; i < count; i++){
        for(int j = 0; j < count; j++){
            numArray[j][i] += i + j;
        }
    }
    end = clock();
    diff = (double)(end-start)/ CLOCKS_PER_SEC;
    printf("Time taken to navigate inside first: %.4f seconds\n", diff);

    int **ptr = numArray;
    ptr++;
    
    int *ptr2 = *ptr;
    ptr2+=3;
    *ptr2 = -20;
    printf("%d\n", numArray[1][3]);

    return 0;
}