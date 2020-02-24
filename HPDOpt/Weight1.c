// copyright 2020 Variability Associates
/***************************************************************
*  Program for calculating by using weight function. (Part 1)  *
****************************************************************/
/* gcc -Wall Weight1.c -o Weight1 */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
int Weight1(float a)
//int main(int argc, char *argv[])
{
int i,nub1;
float x,y,m,s,ms;
int returnValue;
FILE *fp1,*fp2;

returnValue = 0;

fp1 = fopen("set0","r");
i=0;
while (!feof(fp1))
{  returnValue = fscanf(fp1,"%f %f %f %f %f",&x,&y,&m,&s,&ms);
   i++;
}
nub1=i-1;
fclose(fp1);

fp1 = fopen("set0","r");
fp2 = fopen("set1","w");
for (i=0; i<=nub1-1; i++)
{  returnValue = fscanf(fp1,"%f %f %f %f %f",&x,&y,&m,&s,&ms);
   fprintf(fp2,"%.2f       %.2f       %.5f    %.10f    %.5f\n",x,y,a*m,a*a*s*s,ms);
}

returnValue++;
fclose(fp1);
fclose(fp2);

return(0);
}
