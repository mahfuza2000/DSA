/* Coding Assignment 6 */
/* Mahfuza Siddiqua */
/* 1001629653 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define HASHTABLESIZE 10
#define MAX 35

/***************DO NOT CHANGE*******************/
typedef struct ControlledSubstance
{
    char *genericName; // Name of generic medication ... Can contain space eg Metformin XR
    float dosageInMG; // Dosage in milligrams eg 12.5 mg
    int controlSchedule; // Schedules 1-5
    char listedDrugForm; // T for tablet, C for capsule, O for oral solution
    struct ControlledSubstance *next_ptr;
}
CONTROLLEDSUBSTANCE;

/***************DO NOT CHANGE*******************/
int MyHashFunction(char *array)
{
    int CharSum = 0;
    for (int i = 0; array[i] != '\0'; i++) 
    {
        CharSum += array[i];
    }

    return CharSum % HASHTABLESIZE;
}
/***************DO NOT CHANGE*******************/

void AddNode(CONTROLLEDSUBSTANCE *NewNode, CONTROLLEDSUBSTANCE *ControlledSubstanceDictionary[])
{
    int CharSum = MyHashFunction(NewNode->genericName);

    if (ControlledSubstanceDictionary[CharSum] == NULL) 
	{
		#if PRINTINSERT
		printf("\nInserting %s at index %d\n", NewNode->genericName, CharSum);
		#endif
		ControlledSubstanceDictionary[CharSum] = NewNode;
	}
    else   
	{
		CONTROLLEDSUBSTANCE *TempPtr = ControlledSubstanceDictionary[CharSum];
	
		while (TempPtr->next_ptr != NULL) 
		{
			TempPtr = TempPtr->next_ptr;
		}
		TempPtr->next_ptr = NewNode;
		#if PRINTINSERT
		printf("\nInserting %s at index %d\n", NewNode->genericName, CharSum);
		#endif
	}
}

void FreeDynamicMemory(CONTROLLEDSUBSTANCE *ControlledSubstanceDictionary[])
{
    CONTROLLEDSUBSTANCE *TempPtr = NULL, *NextPtr = NULL;
	
	for (int i = 0; i < HASHTABLESIZE; i++)
	{
		TempPtr = ControlledSubstanceDictionary[i];
 
		if (TempPtr != NULL) 
		{
			while (TempPtr != NULL) 
			{
				free(TempPtr->genericName);
				NextPtr = TempPtr->next_ptr;
				free(TempPtr);
				TempPtr = NextPtr;
			}	
		}
	}
}

int DeleteNode(CONTROLLEDSUBSTANCE *ControlledSubstanceDictionary[])
{
    char LookupName[100] = {};
	int result = 0;
	
	fgets(LookupName, sizeof(LookupName)-1, stdin);

	printf("Enter the name of the Drug to delete from the Controlled Substance Dictionary ");
	fgets(LookupName, sizeof(LookupName)-1, stdin);
	LookupName[strlen(LookupName)-1] = '\0';

	int CharSum = MyHashFunction(LookupName); 

    CONTROLLEDSUBSTANCE *TempPtr = ControlledSubstanceDictionary[CharSum];
	CONTROLLEDSUBSTANCE *PrevPtr = NULL;

    if (TempPtr == NULL) 
	{
		printf("\n\nDrug %s does not exist in the Controlled Substance Dictionary\n\n", LookupName);
		result = 0;
	}
	else 
	{
		while (TempPtr != NULL) 
		{
			if (strcmp(TempPtr->genericName, LookupName) == 0)
			{
				if (TempPtr == ControlledSubstanceDictionary[CharSum])
				{
					ControlledSubstanceDictionary[CharSum] = TempPtr->next_ptr;
					printf("\nDrug %s has been deleted from the Controlled Substance Dictionary\n\n", TempPtr->genericName);
					free(TempPtr->genericName);
					free(TempPtr);
					TempPtr = NULL;
				}
				else
				{
					PrevPtr->next_ptr = TempPtr->next_ptr;
					printf("\nDrug %s has been deleted from the Controlled Substance Dictionary\n\n", TempPtr->genericName);
					free(TempPtr->genericName);
					free(TempPtr);
					TempPtr = NULL;
				}
				result = 1;
			}
			else
			{
				PrevPtr = TempPtr;
				TempPtr = TempPtr->next_ptr;
			}
		}
		if (result == 0)
		{
			printf("\n\nDrug %s does not exist in the Controlled Substance Dictionary\n\n", LookupName);
		}
	}
	return result;
}

void DisplayHashTable(CONTROLLEDSUBSTANCE *ControlledSubstanceDictionary[])
{
	int i;
	CONTROLLEDSUBSTANCE *TempPtr = NULL;
	
	for (i = 0; i < HASHTABLESIZE; i++) 
	{
		TempPtr = ControlledSubstanceDictionary[i];

		printf("\nControlledSubstanceDictionary[%d]-", i);
		
		if (TempPtr != NULL) 
        {
			while (TempPtr != NULL)
			{
				printf("%s|", TempPtr->genericName);
				TempPtr = TempPtr->next_ptr;
			}
		}
	}
}

void ShowByLetter(CONTROLLEDSUBSTANCE *ControlledSubstanceDictionary[])
{
	int i;
	CONTROLLEDSUBSTANCE *TempPtr = NULL;
	char LookupLetter = 'A';

	printf("\n\nEnter a letter of the alphabet ");
	scanf(" %c", &LookupLetter);
	LookupLetter = toupper(LookupLetter);

	for (i = 0; i < HASHTABLESIZE; i++) 
	{
		TempPtr = ControlledSubstanceDictionary[i];

		if (TempPtr != NULL) 
		{
			while (TempPtr != NULL)
			{
				if (toupper(TempPtr->genericName[0]) == LookupLetter)
				{
					printf("%s\n", TempPtr->genericName);
				}
				TempPtr = TempPtr->next_ptr;
			}
		}
	}
}

void ShowByName(CONTROLLEDSUBSTANCE *ControlledSubstanceDictionary[])
{
	CONTROLLEDSUBSTANCE *TempPtr = NULL;
	char LookupName[100] = {};
	int FoundIt = 0;
	
	fgets(LookupName, sizeof(LookupName)-1, stdin); 

	printf("\n\nEnter the controlled substance's generic name ");
	fgets(LookupName, sizeof(LookupName)-1, stdin); 
	LookupName[strlen(LookupName)-1] = '\0';

	#if TIMING
	clock_t start, end;
	start = clock();
	#endif
	for (int i = 0; i < HASHTABLESIZE; i++) 
	{
		TempPtr = ControlledSubstanceDictionary[i];

		if (TempPtr != NULL) 
		{
			while (TempPtr != NULL)
			{
				if (strcmp(TempPtr->genericName, LookupName) == 0)
				{
					#if TIMING
					end = clock();
					printf("\n\nSearch took %ld tics\n\n", end-start);
					#endif

					FoundIt = 1;
					printf("\n\n%s\n", TempPtr->genericName);
					printf("Common Dosage in Milligrams\t%.2f\n", TempPtr->dosageInMG);
					printf("Drug Schedule\t%d\n", TempPtr->controlSchedule);
					if (TempPtr->listedDrugForm == 'T')
						printf("Drug Form\t\tTablet\n");
					else if (TempPtr->listedDrugForm == 'C')
						printf("Drug Form\t\tCapsule\n");
					else
						printf("Drug Form\t\tOral Solution\n");
				}
				TempPtr = TempPtr->next_ptr;
			}
		}
	}
	
	if (FoundIt == 0)
		printf("\n\nThe drug %s was not found in Controlled Substance Dictionary\n\n", LookupName);
}

void AddNewSubstance(CONTROLLEDSUBSTANCE *ControlledSubstanceDictionary[])
{
	CONTROLLEDSUBSTANCE *NewNode;
	char TempBuffer[100] = {};

	NewNode = malloc(sizeof(CONTROLLEDSUBSTANCE));
	NewNode->next_ptr = NULL;

	fgets(TempBuffer, sizeof(TempBuffer)-1, stdin);

	printf("\n\nEnter new controlled substance's generic name ");
	fgets(TempBuffer, sizeof(TempBuffer)-1, stdin); 
	TempBuffer[strlen(TempBuffer)-1] = '\0';
	NewNode->genericName = malloc(strlen(TempBuffer)*sizeof(char)+1);
	strcpy(NewNode->genericName, TempBuffer);

	printf("\n\nEnter %s's common dosage in milligrams ", NewNode->genericName);
	scanf("%f", &(NewNode->dosageInMG));
	
	printf("\n\nEnter %s's control schedule number ", NewNode->genericName);
	scanf("%d", &(NewNode->controlSchedule));
	
	printf("\n\nEnter %s's drug form (T=Tablet/C=Capsule/O=Oral Solution) ", NewNode->genericName);
	scanf(" %c", &(NewNode->listedDrugForm));
	NewNode->listedDrugForm = toupper(NewNode->listedDrugForm);
	
	AddNode(NewNode, ControlledSubstanceDictionary);
}

int ReadFileIntoHashTable(int argc, char *argv[], CONTROLLEDSUBSTANCE *ControlledSubstanceDictionary[])
{
	FILE *FH = NULL;
	char FileLine[100] = {};
	char *token = NULL;
	int counter = 0;
	CONTROLLEDSUBSTANCE *NewNode;

	if (argc > 1)
	{
		FH = fopen(argv[1], "r");

		if (FH == NULL)
		{
			perror("Exiting ");
			exit(0);
		}
		
		while (fgets(FileLine, sizeof(FileLine)-1, FH))
		{
			token = strtok(FileLine, "|");

			NewNode = malloc(sizeof(CONTROLLEDSUBSTANCE));
			NewNode->next_ptr = NULL;
			
			NewNode->genericName = malloc(strlen(token)*sizeof(char)+1);
			strcpy(NewNode->genericName, token);

			token = strtok(NULL, "|");
			NewNode->dosageInMG = atof(token);

			token = strtok(NULL, "|");
			NewNode->controlSchedule = atoi(token);	

			token = strtok(NULL, "|");
			NewNode->listedDrugForm = *token;

			AddNode(NewNode, ControlledSubstanceDictionary);

			counter++;
		}

	}
	else
	{
		printf("File must be provided on command line...exiting\n");
		exit(0);
	}
	
	fclose(FH);
	
	return counter;
}


int main(int argc, char *argv[])
{
    int MenuChoice = 0;
	int counter = 0;
    CONTROLLEDSUBSTANCE *ControlledSubstanceDictionary[HASHTABLESIZE] = {};

    enum Menu {SHOWBYLETTER=1, SHOWBYNAME, COUNT, DISPLAY, ADD, DELETE, EXIT};

    counter = ReadFileIntoHashTable(argc, argv, ControlledSubstanceDictionary);

    do
	{
		printf("\n\nControlled Substance Dictionary Menu\n\n"
			   "1. Show all Drugs in Controlled Substance Dictionary for a given letter\n"
			   "2. Look up Drugs by name\n"
			   "3. How many Drugs are in the Controlled Substance Dictionary?\n"
			   "4. Display the Controlled Substance Dictionary\n"
			   "5. Add a new Drug\n"
			   "6. Delete a Drug from the Controlled Substance Dictionary\n"
			   "7. Exit\n\n"
			   "Enter menu choice ");
	
		scanf("%d", &MenuChoice);
		printf("\n\n");

		switch (MenuChoice)
		{	
			case SHOWBYLETTER:
				ShowByLetter(ControlledSubstanceDictionary);
				break;
			case SHOWBYNAME:
				ShowByName(ControlledSubstanceDictionary);
				break;
			case COUNT:
				printf("Your Controlled Substance Dictionary contains %d Drugs\n", counter); 
				break;
 			case DISPLAY:
				DisplayHashTable(ControlledSubstanceDictionary);
				break;
			case ADD:
				AddNewSubstance(ControlledSubstanceDictionary);
				counter++;
				break;
			case DELETE:
				if (DeleteNode(ControlledSubstanceDictionary))
				{
					counter--;
				}
				break;
			case EXIT:
				break;
			default : 
				printf("Invalid menu choice\n\n"); 
		}
	}
	while (MenuChoice != EXIT);
	
	FreeDynamicMemory(ControlledSubstanceDictionary);

    return 0;
}