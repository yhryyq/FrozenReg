// copyright 2019 Variability Associates
/***************************************************************
*  Program for calculating by using weight function. (Part 2)  *
****************************************************************/
/* gcc -Wall Weight2.c -o Weight2 /lib64/x86_64-linux-gnu/libm.so.6 */
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
//int main(int argc, char *argv[])
int Weight2(){
int i,nub1,nubmin,nubmax;
float xx,yy,mm,ss,ms,s,min_ss,max_ms;
int returnValue;

FILE *fp,*fp1,*fp2;
returnValue = 0;
fp1 = fopen("set1","r");
i=0;
while (!feof(fp1))
  {returnValue = fscanf(fp1,"%f %f %f %f %f",&xx,&yy,&mm,&ss,&ms);
   i++;
  }
nub1=i-1;
fclose(fp1);

fp2 = fopen("ans","w");
fp1 = fopen("set1","r");

for (i=0; i<=nub1-1; i++)
{returnValue = fscanf(fp1,"%f %f %f %f %f",&xx,&yy,&mm,&ss,&ms);
    s=sqrt(ss);
    fprintf(fp2,"%.2f       %.2f       %.5f    %.5f    %.5f\n",xx,yy,mm,s,fabs(mm)/s);
 }
fclose(fp1);
fclose(fp2);

fp2 = fopen("ans","r");
returnValue = fscanf(fp2,"%f %f %f %f %f",&xx,&yy,&mm,&ss,&ms);
//xmin=xx;
//ymin=yy;
min_ss=ss;
//xmax=xx;
//ymax=yy;
max_ms=ms;
for (i=1; i<=nub1-1; i++)
   {returnValue = fscanf(fp2,"%f %f %f %f %f",&xx,&yy,&mm,&ss,&ms);
    if (ss < min_ss)
      {//xmin=xx;
       //ymin=yy;
       min_ss=ss;
      }
    if (ms > max_ms)
      {//xmax=xx;
       //ymax=yy;
       max_ms=ms;
      }
   }
fclose(fp2);

fp1 = fopen("min","w");
fp2 = fopen("max","w");
if (nub1==0)
  {fprintf(fp1,"none\n");
   fprintf(fp1,"0       0");
   fprintf(fp2,"none\n");
   fprintf(fp2,"0       0");}
else
  {nubmin=0;
   fp = fopen("ans","r");
   for (i=0; i<=nub1-1; i++)
      {returnValue = fscanf(fp,"%f %f %f %f %f",&xx,&yy,&mm,&ss,&ms);
       if (fabs(min_ss-ss)<=0.000001)
         {fprintf(fp1,"%.2f       %.2f\n",xx,yy);
          nubmin++;}
      }
   fclose(fp);

   nubmax=0;
   fp = fopen("ans","r");
   for (i=0; i<=nub1-1; i++)
      {returnValue = fscanf(fp,"%f %f %f %f %f",&xx,&yy,&mm,&ss,&ms);
       if (fabs(max_ms-ms)<=0.000001)
         {fprintf(fp2,"%.2f       %.2f\n",xx,yy);
          nubmax++;}
      }
   fclose(fp);
  }
returnValue++;
fclose(fp1);
fclose(fp2);
return(0);
}

