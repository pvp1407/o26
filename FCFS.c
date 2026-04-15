#include<stdio.h>
#include<stdlib.h>
#include<math.h>
int main()
{
int i,n,req[50],mov=0,hp;
printf("enter the current(initial) head position:");
scanf("%d",&hp);
printf("enter the number of request:");
scanf("%d",&n);
printf("enter the request order:");
for(i=0;i<n;i++)
{
scanf("%d",&req[i]);
}
mov=mov+abs(hp-req[0]);
for(i=1;i<n;i++)
{
mov=mov+abs(req[i]-req[i-1]);
}
printf("\n");
printf("Total head movement=%d\n",mov);
}
