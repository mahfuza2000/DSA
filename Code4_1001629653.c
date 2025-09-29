/* Coding Assignment 4 */
/* Mahfuza Siddiqua */
/* 1001629653 */

#include <stdlib.h> 
#include <stdio.h> 
#include <string.h>
#include <time.h>

void swap(int* p1, int* p2)
{
    int temp;

    temp = *p1;
    *p1 = *p2;
    *p2 = temp;
}

int partition(int arr[], int low, int high)
{
    #ifdef QSM 
        int middle = (high+low)/2; 
        swap(&arr[middle], &arr[high]); 
    #elif QSRND 
        int random = (rand() % (high-low+1)) + low;  
        swap(&arr[random], &arr[high]); 
    #endif 

    int pivot = arr[high];
    int i = (low - 1);

    for (int j = low; j <= high - 1; j++) 
    {
        if (arr[j] < pivot) 
        {
            i++;

            swap(&arr[i], &arr[j]);
        }
    }

    swap(&arr[i + 1], &arr[high]);

    return (i + 1);
}

void QuickSort(int arr[], int low, int high)
{
    if (low < high) 
    {
        int pi = partition(arr, low, high);

        QuickSort(arr, low, pi - 1);
        QuickSort(arr, pi + 1, high);
    }
}

void PrintArray(int Array[], int elements) 
{ 
    for (int i = 0; i < elements; i++) 
        printf("%d\n", Array[i]); 
        
    printf("\n\n");
}

int ReadFileIntoArray(int argc, char *argv[], int **Array)
{
    if (argc < 2)
    {
        printf("File must be provided on command line...exiting\n");
        exit(0);
    }

    FILE *file = fopen(argv[1], "r");
    
    if (file == NULL)
    {
        printf("File must be provided on command line...exiting\n");
        exit(0);
    }

    char buffer[50];  
    int counter = 0;
    int i = 0;

    while (fgets(buffer, sizeof(buffer), file) != NULL)
    {
        counter++;
    }

    fseek(file, 0, SEEK_SET);

    *Array = malloc(counter * sizeof(int));

    while (fgets(buffer, sizeof(buffer), file))
    {
        (*Array)[i] = atoi(buffer);
        i++;
    }

    fclose(file);

    return counter;
}

int main(int argc, char *argv[]) 
{ 
    int numOfRuns;
    long int sum = 0;
    int averageTics;

    if (argc != 3)
    {
        numOfRuns = 10;
        printf("Number of runs not specified on command line... defaulting to 10\n");
    }
    else
    {
        numOfRuns = atoi(argv[2]);
    }

    for (int i = 1; i <= numOfRuns; i++)
    {
        clock_t start, end, tics;
        int *FocusArray = NULL;
        
        int ArrayElements = ReadFileIntoArray(argc, argv, &FocusArray);

        #ifdef PRINTARRAY 
            PrintArray(FocusArray, ArrayElements);
        #endif

        start = clock();
        QuickSort(FocusArray, 0, (ArrayElements-1)); 
        end = clock();

        tics = end - start;
        sum += tics;

        printf("Run %d complete : %ld tics\n", i, tics);   

        #ifdef PRINTARRAY
            PrintArray(FocusArray, ArrayElements);
        #endif

        free(FocusArray);

        if (i == numOfRuns)
        {
            averageTics = sum / numOfRuns;

            printf("The average run time for %d runs is %d\n\n", numOfRuns, averageTics); 
            printf("Processed %d records\n", ArrayElements);
        }
    }

	return 0; 
} 
