/* Coding Assignment 3 */
/* Mahfuza Siddiqua */
/* 1001629653 */

#include <stdlib.h> 
#include <stdio.h> 
#include <string.h>
#include <time.h>

void merge(int Array[], int left, int middle, int right)
{
    int i, j, k;
    int n1 = middle - left + 1;
    int n2 = right - middle;

    int L[n1], R[n2];

    for (i = 0; i < n1; i++)
        L[i] = Array[left + i];
    for (j = 0; j < n2; j++)
        R[j] = Array[middle + 1 + j];

    i = 0;
    j = 0;
    k = left;

    while (i < n1 && j < n2)
    {
        if (L[i] <= R[j])
        {
            Array[k] = L[i];
            i++;
        }
        else
        {
            Array[k] = R[j];
            j++;
        }
        k++;
    } 

    while (i < n1)
    {
        Array[k] = L[i];
        i++;
        k++;
    }

    while (j < n2)
    {
        Array[k] = R[j];
        j++;
        k++;
    }
}

void MergeSort(int Array[], int L, int R)
{
    if (L < R)
    {
        int M = (L + R) / 2;
        MergeSort(Array, L, M);
        MergeSort(Array, M + 1, R);
        merge(Array, L, M, R);
    }
}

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
    clock_t start_merge, end_merge, start_insert, end_insert;
    int ArrayElements;

    ////////////////////////////////////////////////////////////////////
    int *MergeArray = ReadFileIntoArray(argc, argv, &ArrayElements);

    #ifdef PRINTARRAY
        PrintArray(MergeArray, ArrayElements);
    #endif

    start_merge = clock();
	MergeSort(MergeArray, 0, (ArrayElements-1)); 
	end_merge = clock();
    
    #ifdef PRINTARRAY
        PrintArray(MergeArray, ArrayElements);
    #endif

    free(MergeArray);
    ///////////////////////////////////////////////////////////////////////
	int *InsertArray = ReadFileIntoArray(argc, argv, &ArrayElements);
    
    #ifdef PRINTARRAY
        PrintArray(InsertArray, ArrayElements);
    #endif

    start_insert = clock();
	InsertionSort(InsertArray, ArrayElements); 
	end_insert = clock();
    
    #ifdef PRINTARRAY
        PrintArray(InsertArray, ArrayElements);
    #endif

    free(InsertArray);
    ///////////////////////////////////////////////////////////////////////
	printf("Processed %d records\n", ArrayElements);
    printf("Merge Sort = %ld Tics\n", end_merge - start_merge);
    printf("Insertion Sort = %ld Tics\n", end_insert - start_insert);

	return 0; 
} 

/*
int *AP = NULL;
elements = ReadFileIntoArray(argc, argv, A);
int ReadFileIntoArray(int argc, char *argv[], B);
C = malloc(counter * sizeof(int));
D[i] = atoi(FileLine);
*/