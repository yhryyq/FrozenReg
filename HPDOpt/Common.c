// copyright 2018 Variability Associates
/***************************************
*  Program for finding common points.  *
****************************************/
// gcc -Wall Common.c -o Common /lib64/x86_64-linux-gnu/libm.so.6
#include <stdlib.h>
#include<stdio.h>
#include <math.h>

int Common() {
int i,nub1,j,nub2;
float x,y,xx,yy,mm,ss,ms;
int returnValue;
FILE *fp,*fp1,*fp2;
returnValue = 0;
fp1 = fopen("commset","r");
i=0;
while (!feof(fp1))
  {returnValue = fscanf(fp1,"%f %f",&x,&y);
   i++;
  }
nub1=i-1;
fclose(fp1);

fp2 = fopen("dataset","r");
j=0;
while (!feof(fp2))
  {returnValue = fscanf(fp2,"%f %f %f %f %f",&xx,&yy,&mm,&ss,&ms);
   j++;
  }
nub2=j-1;
fclose(fp2);

fp = fopen("ansset","w");
fp1 = fopen("commset","r");
for (i=0; i<=nub1-1; i++)
   {returnValue = fscanf(fp1,"%f %f",&x,&y);
    fp2 = fopen("dataset","r");
    for (j=0; j<=nub2-1; j++)
       {returnValue = fscanf(fp2,"%f %f %f %f %f",&xx,&yy,&mm,&ss,&ms);
        if (fabs(x-xx)<=0.0001 && fabs(y-yy)<=0.0001)
          {fprintf(fp,"%.2f       %.2f       %.5f    %.5f    %.5f\n",xx,yy,mm,ss,ms);
           break;
          }
       }
    fclose(fp2);
   }
fclose(fp1);
fclose(fp);
returnValue++;
return(0);
}
