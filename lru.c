#include<stdio.h>

int main(){
    int frame[100],page[100],time[100];
    int n,f,found;
    int next=0;
    int fault=0,counter=0;

    printf("Enter no of pages:");
    scanf("%d",&n);

    printf("Enter page references:");
    for(int i=0;i<n;i++){
        scanf("%d",&page[i]);
    }

    printf("Enter no of frames:");
    scanf("%d",&f);

    
    for(int i=0;i<f;i++){
       frame[i]=-1;
       time[i]=0;
    }

    for(int i=0;i<n;i++){
        found=0;
        for(int j=0;j<f;j++){
            if(frame[j]==page[i]){
                counter++;
                time[j]=counter;
                found=1;
                break;
            }
        }
        if(!found){
            int pos=0;
            for(int j=0;j<f;j++){
            if(time[j]<time[pos]){
                pos=j;
            }
        }
            frame[pos]=page[i];
            counter++;
            time[pos]=counter;
            fault++;
        }
        printf("%d\t",page[i]);
        for(int j=0;j<f;j++){
            if(frame[j]==-1){
                printf("-\t");
            }
            else{
                printf("%d\t",frame[j]);
            }


        }

        if(found){
            printf("Hit\n");
        }else{
            printf("fault\n");
        }
    }
    printf("Total page faults= %d",fault);
    return 0;
}