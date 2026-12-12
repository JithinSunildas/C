#include <stdio.h>
#include <stdlib.h>

int main()
{
    int n, head, i, j, index;
    int req[100], visited[100];
    int seek = 0, min, diff;

    printf("Enter number of requests: ");
    scanf("%d", &n);

    printf("Enter request sequence:\n");
    for(i = 0; i < n; i++)
    {
        scanf("%d", &req[i]);
        visited[i] = 0;
    }

    printf("Enter initial head position: ");
    scanf("%d", &head);

    for(i = 0; i < n; i++)
    {
        min = 10000;

        for(j = 0; j < n; j++)
        {
            if(visited[j] == 0)
            {
                diff = abs(head - req[j]);
          
          if(diff < min)
               {
                   min = diff;
                    index = j;
        }
            }
        }

      seek += min;
       head = req[index];
        visited[index] = 1;
    }

    printf("Total Seek Time = %d\n", seek);

    return 0;
}
