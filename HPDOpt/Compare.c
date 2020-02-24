// copyright 2020 Variability Associates
/**********************************
*  Program for comparing k sets.  *
**********************************/
// gcc -Wall Compare.c -o Compare /usr/lib/x86_64-linux-gnu/libm.so
#include<stdio.h>
#include<stdlib.h>
#include <math.h>
int Compare( int k ) {
int d,i,nub1,j,nub2,numbcomm;
int d1;
float x,y,xx,yy;
int returnValue;
char command[256];
FILE *fp,*fp1,*fp2;
returnValue = 0;
numbcomm = 0;

if (k == 1)
  {returnValue = system("mv set1 Cprpt.out");
   fp1 = fopen("Cprpt.out","r");
   i=0;
   while (!feof(fp1))
     {returnValue = fscanf(fp1,"%f %f",&x,&y);
      i++;
     }
   numbcomm=i-1;
   fclose(fp1);
   fp=fopen("temp","w");
   fprintf(fp,"%d",numbcomm);
   fclose(fp);
   goto s100;
  }

returnValue = system("cp set1 Cprpt.in1");
returnValue = system("cp set2 Cprpt.in2");
returnValue = system("rm set1");
returnValue = system("rm set2");

for (d=2; d<=k; d++)
  {fp1 = fopen("Cprpt.in1","r");
   i=0;
   while (!feof(fp1))
     {returnValue = fscanf(fp1,"%f %f",&x,&y);
      i++;
     }
   nub1=i-1;
   fclose(fp1);

   fp2 = fopen("Cprpt.in2","r");
   j=0;
   while (!feof(fp2))
     {returnValue = fscanf(fp2,"%f %f",&xx,&yy);
      j++;
     }
   nub2=j-1;
   fclose(fp2);

   numbcomm=0;
   fp = fopen("Cprpt.out","w");
   fp1 = fopen("Cprpt.in1","r");
   for (i=0; i<=nub1-1; i++)
     {returnValue = fscanf(fp1,"%f %f",&x,&y);
      fp2 = fopen("Cprpt.in2","r");
      for (j=0; j<=nub2-1; j++)
        {returnValue = fscanf(fp2,"%f %f",&xx,&yy);
         if (fabs(x-xx)<=0.0001 && fabs(y-yy)<=0.0001)
           {fprintf(fp,"%.2f       %.2f\n",x,y);
            numbcomm++;}
        }
      fclose(fp2);
     }

   fclose(fp1);
   fclose(fp);

   fp=fopen("temp","w");
   fprintf(fp,"%d",numbcomm);
   fclose(fp);

   returnValue = system("rm Cprpt.in1");
   returnValue = system("rm Cprpt.in2");
   if (d <= k-1)
     {returnValue = system("cp Cprpt.out Cprpt.in1");
      d1 = d + 1;
      sprintf(command,"cp set%d Cprpt.in2",d1);
      returnValue = system(command);
      sprintf(command,"rm set%d",d1);
      returnValue = system(command);}
  }


s100:

if (numbcomm==0)
  {fp1 = fopen("Cprpt.out0","w");
   fprintf(fp1,"none\n");
   fprintf(fp1,"0       0");
   fclose(fp1);
}else{
  returnValue = system("cp Cprpt.out Cprpt.out0");
}
   returnValue++;
   return(0);
  }

