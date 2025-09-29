/* Coding Assignment 5 */
/* Mahfuza Siddiqua */
/* 1001629653 */

#include <stdlib.h> 
#include <stdio.h> 
#include <string.h>
#include <limits.h>

#define MAX 50

typedef struct {
    char label[6];
    int distance;
    int previous;
    int visited;
} Vertex;

void initArray(int AM[][MAX])
{
    for(int i = 0; i < MAX; i++)
    {
        for(int j = 0; j < MAX; j++)
        {
            AM[i][j] = -1;
        }
    }

}

int fillMatrix(int argc, char *argv[], int AM[][MAX], Vertex VA[MAX])
{
    if (argc < 2)
    {
        printf("File must be provided on command line...exiting\n");
        exit(0);
    }

    FILE *file = fopen(argv[1], "r+");

    if (file == NULL)
    {
        printf("File must be provided on command line...exiting\n");
        exit(0);
    }    

    char buffer[100];
    int index = 0, VertexCount = 0;
    int end, weight;

    while (fgets(buffer, sizeof(buffer), file)) 
    {
        if (buffer[strlen(buffer)-1] == '\n') 
            buffer[strlen(buffer)-1] = '\0';

        char *token = strtok(buffer, ",");
        int i = 0;

        if (token != NULL) 
            strcpy(VA[index].label, token);

        while(token != NULL)
        {
            token = strtok(NULL, ",");

            if (token != NULL) 
                end = atoi(token);
            
            token = strtok(NULL, ",");

            if (token != NULL) 
                weight = atoi(token);

            AM[index][end] = weight;
        }

        index++;
        VertexCount++;
    }

    fclose(file);
    return VertexCount;
}

void Dijkstra(int StartVertex, int VertexCount, int AM[][MAX], Vertex VA[MAX])
{
    for (int i = 0; i < VertexCount; i++)
    {
        VA[i].distance = INT_MAX;
        VA[i].previous = -1;
        VA[i].visited = 0;
    }
    
    VA[StartVertex].distance = 0;

    for (int x = 0; x < VertexCount; x++)
    {
        int CurrentVertex = -1;
        int SmallestVertex = INT_MAX;

        for (int i = 0; i < VertexCount; i++)
        {
            if (!VA[i].visited && VA[i].distance < SmallestVertex)
            {
                SmallestVertex = VA[i].distance;
                CurrentVertex = i;
            }
        }

        VA[CurrentVertex].visited = 1;

        for (int i = 0; i < VertexCount; i++)
        {
            if (AM[CurrentVertex][i] != -1 && !VA[i].visited)
            {
                int NewDistance = VA[CurrentVertex].distance + AM[CurrentVertex][i];
                if (NewDistance < VA[i].distance)
                {
                    VA[i].distance = NewDistance;
                    VA[i].previous = CurrentVertex;
                }
            }
        }
    }
}


int main(int argc, char *argv[]) 
{
    int AdjMatrix[MAX][MAX];
    Vertex VertexArray[MAX];

    initArray(AdjMatrix);
    int Count = fillMatrix(argc, argv, AdjMatrix, VertexArray);

    #ifdef PRINTIT
    printf("\n");
    for(int i = 0; i < Count; i++)
    {
        for(int j = 0; j < Count; j++)
            printf("%5d\t", AdjMatrix[i][j]);
        printf("\n");
    }
    printf("\n");
    #endif

    char StartLabel[6];

    printf("What is the starting vertex? ");
    scanf("%s", StartLabel);

    int StartVertex = -1;

    for (int i = 0; i < Count; i++)
    {
        if (strcmp(VertexArray[i].label, StartLabel) == 0)
        {
            StartVertex = i;
        }
    }

    if (StartVertex == -1)
    {
        printf("Starting vertex %s is not in graph\n", StartLabel);
    }
    else
    {
        Dijkstra(StartVertex, Count, AdjMatrix, VertexArray);

        #ifdef PRINTIT
        printf("\n\nI\tL\tD\tP\tV\n");
        for(int i = 0; i < Count; i++)
        {
            printf("%d\t%s\t%d\t%d\t%d\n", i, VertexArray[i].label, VertexArray[i].distance, VertexArray[i].previous, VertexArray[i].visited);
        }
        printf("\n");
        #endif

        char EndLabel[6];

        printf("What is the destination vertex? ");
        scanf("%s", EndLabel);

        int EndVertex = -1;

        for (int i = 0; i < Count; i++)
        {
            if (strcmp(VertexArray[i].label, EndLabel) == 0)
            {
                EndVertex = i;
            }
        }

        int path[MAX];
        int w = 0;
        int current = EndVertex;

        while (current != -1)
        {
            path[w++] = current;
            current = VertexArray[current].previous;
        }

        printf("The path from %s to %s is ", StartLabel, EndLabel); 

        for (int i = w-1; i > 0; i--)
        {
            printf("%s->", VertexArray[path[i]].label);
        }
        
        printf("%s", VertexArray[path[0]].label);
        printf(" and has a length of %d\n", VertexArray[EndVertex].distance);
    }

    return 0;
}



