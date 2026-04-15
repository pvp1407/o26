#include<stdio.h>
void main()
{
int n,m,i,j,k,proc=-1,flag=1,rpn,grant=1,f=0;
printf("Enter the number of processes:");
scanf("%d",&n);
printf("Enter the number of resources:");
scanf("%d",&m);
int allocation[n][m],max[n][m],available[m],need[n][m],request[m],work[m],finish[n],sequence[n];
printf("Enter the Allocation Matrix:");
for(i=0;i<n;i++)
for(j=0;j<m;j++)
scanf("%d",&allocation[i][j]);
printf("***Allocation Matrix***\n");
for(i=0;i<n;i++)
{
for(j=0;j<m;j++)
printf("\t%d",allocation[i][j]);
printf("\n");
}
printf("Enter the Max Matrix:");
for(i=0;i<n;i++)
for(j=0;j<m;j++)
scanf("%d",&max[i][j]);
printf("***Max Matrix***\n");
for(i=0;i<n;i++)
{
for(j=0;j<m;j++)
printf("\t%d",max[i][j]);
printf("\n");
}
printf("Enter the Available Matrix:");
for(i=0;i<m;i++)
{
scanf("%d",&available[i]);
work[i]=available[i];
}
printf("***Available Matrix***\n");
for(i=0;i<m;i++)
printf("\t%d",available[i]);
printf("\n\n");

printf("\nIs there any request? [1/0]:");
scanf("%d",&f);
if(f)
{
printf("\nEnter Process no:\n");
scanf("%d",&rpn);
printf("\nEnter Request:\n");
for(i=0;i<m;i++)
scanf("%d",&request[i]);
printf("***Requested Matrix for process P%d***\n",rpn);
for(i=0;i<m;i++)
printf("%d",request[i]);
printf("\n");
}

//calculating need matrix
for(i=0;i<n;i++)
for(j=0;j<m;j++)
need[i][j]=max[i][j]-allocation[i][j];

//printing need matrix
printf("***Need Matrix***\n");
for(i=0;i<n;i++)
{
for(j=0;j<m;j++)
printf("\t%d",need[i][j]);
printf("\n");
}
for(i=0;i<n;i++)
finish[i]=0;

//Banker's Algorithm

outer:
for(i=0;i<n;i++)
{
if(finish[i]==0)
{
for(j=0;j<m;j++)
{
if(need[i][j]>work[j])
flag=0;
}
if(flag==0)
printf("\nProcess P%d must wait! \n Resource not available.....",i);
else
{
printf("\n Process P%d safe",i);
finish[i]=1;
sequence[++proc]=i;
for(k=0;k<m;k++)
work[k]=work[k]+allocation[i][k];
}
flag=1;
}
}
for(i=0;i<n;i++)
if(finish[i]==0)
goto outer;

printf("\n***Safe Sequence***\n");
for(i=0;i<n;i++)
printf("\tP %d ",sequence[i]);
printf("\n\n");

//checking request for grantable or not
for(i=0;i<m;i++)
if(request[i]>need[rpn][i] | request[i]>available[i])
{
grant=0;
break;
}
if(grant==1)
{
printf("\nRequest P%d can be granted immediately \n\n",rpn);
for(i=0;i<m;i++)
{
available[i]=available[i]-request[i];
allocation[rpn][i]=allocation[rpn][i]+request[i];
need[rpn][i]=need[rpn][i]-request[i];
work[i]=available[i];
}
for(i=0;i<n;i++)
finish[i]=0;
flag=1;
proc=-1;

//Bankers Algorithm

outer2:
for(i=0;i<n;i++)
{
if(finish[i]==0)
{
for(j=0;j<m;j++)
{
if(need[i][j]>work[j])
flag=0;
}
if(flag==0)
printf("\nProcess P%d must wait! \n Resource not available.....",i);
else
{
printf("\n Process P%d added",i);
finish[i]=1;
sequence[++proc]=i;
for(k=0;k<m;k++)
work[k]=work[k]+allocation[i][k];
}
flag=1;
}
}
for(i=0;i<n;i++)
if(finish[i]==0)
goto outer2;

printf("\n***New Safe Sequence***\n");
for(i=0;i<n;i++)
printf("\tP %d ",sequence[i]);
printf("\n\n");
}
else
printf("\n Request P%d cannot be granted immediately\n\n",rpn);

}


