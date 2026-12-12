#include <stdio.h>

int main()
{
    int n, head, i;
    int req[100];
    int seek = 0;

    printf("Enter number of requests: ");
    scanf("%d", &n);

    printf("Enter request sequence:\n");
    for(i = 0; i < n; i++)
        scanf("%d", &req[i]);

    printf("Enter initial head position: ");
    scanf("%d", &head);

    for(i = 0; i < n; i++)
    {
        if(head > req[i])
            seek += head - req[i];
        else
            seek += req[i] - head;

        head = req[i];
    }

    printf("Total Seek Time = %d\n", seek);

    return 0;
}
