#include <stdio.h>
#include <stdlib.h>

int main()
{
    int n, head, i, j, temp, seek = 0;
    int req[100];

    printf("Enter number of requests: ");
    scanf("%d",&n);

    printf("Enter request sequence:\n");
    for(i=0;i<n;i++)
        scanf("%d",&req[i]);

    printf("Enter initial head position: ");
    scanf("%d",&head);

    for(i=0;i<n-1;i++)
        for(j=i+1;j<n;j++)
            if(req[i]>req[j])
            {
                temp=req[i];
                req[i]=req[j];
                req[j]=temp;
            }

    for(i=0;i<n;i++)
        if(head<req[i])
            break;

    for(j=i;j<n;j++)
    {
        seek+=abs(head-req[j]);
        head=req[j];
    }

    head=req[0];

    for(j=0;j<i;j++)
    {
        seek+=abs(head-req[j]);
        head=req[j];
    }

    printf("Total Seek Time = %d",seek);

    return 0;
}
