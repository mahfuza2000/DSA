/* Coding Assignment 1 */
/* Mahfuza Siddiqua */
/* 1001629653 */

#include <stdlib.h> 
#include <stdio.h> 
#include <string.h>
#include <time.h>

typedef struct node
{
	int number;
	struct node *next_ptr;
}
NODE;

void AddNodeToLL(int Number, NODE **LinkedListHead)
{
	// Allocating Memory for New NODE structure
    NODE *NewNode = (NODE *)malloc(sizeof(NODE));

    NewNode->number = Number;
    NewNode->next_ptr = NULL;

    // Assigning values to New NODE structure
    if (*LinkedListHead == NULL)
    {
        *LinkedListHead = NewNode;
    }
    else
    {
        NODE *LastNode = *LinkedListHead;

        while (LastNode->next_ptr != NULL)
        {
            LastNode = LastNode->next_ptr;
        }

        LastNode->next_ptr = NewNode;
    }
}

void ReadFileIntoLL(int argc,  char *argv[], NODE **LLH)
{
    // Exit condition if one file is not provided in command line
	if (argc != 2)
    {
        printf("File must be provided on command line...exiting\n");
        exit(0);
    }
    
    // File is opened
    FILE *file = fopen(argv[1], "r");

    // Exit condition if provided file is empty
    if (file == NULL)
    {
        printf("File must be provided on command line...exiting\n");
        exit(0);
    }

    char buffer[50]; 
    int count = 0;
    int sum = 0;

    // Adding values read in file to linked list
    while (fgets(buffer, sizeof(buffer), file) != NULL)
    {
        int FileValue = atoi(buffer);
        AddNodeToLL(FileValue, LLH);
        count ++;
        sum += FileValue;
    }

    printf("%d records were read for a total sum of %d\n", count, sum);

    // File is closed
    fclose(file);
}

void PrintLL(NODE *LLH) 
{ 
    int count = 0;
    int sum = 0;

    // Printing values and addresses in linked list from beginning to end
    while (LLH != NULL)
    {
        printf("\n%p %d %p\n", LLH, LLH->number, LLH->next_ptr);
        count ++;
        sum += LLH->number;
        LLH = LLH->next_ptr;
    }
    
    printf("\n%d records were read for a total sum of %d\n", count, sum);
}

void FreeLL(NODE **LLH) 
{ 
    int count = 0;
    int sum = 0;

    NODE *TempPtr = *LLH;
    NODE *Holder;

    // Freeing allocated memory in linked list from beginning to end
    while (TempPtr != NULL)
    {
        Holder = TempPtr->next_ptr;

        #ifdef PRINT
            printf("\nFreeing %p %d %p\n", TempPtr, TempPtr->number, TempPtr->next_ptr);
        #endif 

        count ++;
        sum += TempPtr->number;
        free(TempPtr);
        TempPtr = Holder;
    }

    *LLH = NULL;

    printf("\n%d nodes were deleted for a total sum of %d\n", count, sum);
}

int main(int argc, char *argv[]) 
{ 
    clock_t start, end;

	NODE *LLH = NULL;	

	start = clock();
	ReadFileIntoLL(argc, argv, &LLH);
	end = clock();
	printf("\n%ld tics to write the file into the linked list\n", end-start);

    #ifdef PRINT
        start = clock();
        PrintLL(LLH);
        end = clock();
        printf("\n%ld tics to print the linked list\n", end-start);
	#endif

	start = clock();
	FreeLL(&LLH);
	end = clock();
	printf("\n%ld tics to free the linked list\n", end-start);
	
	return 0; 
} 
