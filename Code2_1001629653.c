/* Coding Assignment 2 */
/* Mahfuza Siddiqua */
/* 1001629653 */

#include <stdlib.h> 
#include <stdio.h> 
#include <string.h>
#include <time.h>

void InsertionSort(int Array[], int elements)
{
    int i, key, j;

    for (j = 1; j < elements; j++) 
    {
        key = Array[j];
        i = j - 1;
 
        while (i >= 0 && Array[i] > key) 
        {
            Array[i + 1] = Array[i];
            i = i - 1;
        }

        Array[i + 1] = key;
    }
}

int *ReadFileIntoArray(int argc, char *argv[], int *fileLinesPtr)
{
    if (argc != 2)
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

    char buffer[200010];  
    int fileLines = 0;

    while (fgets(buffer, sizeof(buffer), file) != NULL)
    {
        fileLines++;
    }

    fseek(file, 0, SEEK_SET);

    int *Array = malloc(fileLines * sizeof(int));

    for (int i = 0; i < fileLines; i++) 
    {
        fscanf(file, "%d", &Array[i]);
    }

    fclose(file);

    *fileLinesPtr = fileLines;

    return Array;
}

void PrintArray(int Array[], int elements) 
{ 
    for (int i = 0; i < elements; i++) 
        printf("%d\n", Array[i]); 
        
    printf("\n\n");
}

int main(int argc, char *argv[]) 
{ 
    clock_t start, end;
    int ArrayElements;

    int *FocusArray = ReadFileIntoArray(argc, argv, &ArrayElements);

	#ifdef PRINTARRAY
        PrintArray(FocusArray, ArrayElements);
    #endif

    start = clock();
	InsertionSort(FocusArray, ArrayElements); 
	end = clock();
    
    #ifdef PRINTARRAY
        PrintArray(FocusArray, ArrayElements);
        printf("Processed %d records\n", ArrayElements);
    #endif

	printf("Insertion Sort = %ld Tics\n", end-start);

    free(FocusArray);

	return 0; 
} 