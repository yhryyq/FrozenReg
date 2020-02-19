// copyright 2019 Variability Associates
/*****************************************
*  Program for adding points. (new way)  *
*****************************************/
/* gcc -Wall Addpoint2.c -o Addpoint2 /lib64/x86_64-linux-gnu/libm.so.6 */
#include<stdio.h>
#include <stdlib.h>
#include <math.h>
int AddPoint2(int option, float a, float b) {
int i,j,ki,kj,nub1;
float x[10],y[10],m[10][10],s[10][10],xm[10],xs[10],ym[10],
      ys[10],xx,yy,mm,ss,zmin,zmax;
int returnValue;

FILE *fp,*fp1,*fp2;
returnValue = 0;
fp = fopen("Addpt.in","r");
for (j=0; j<=4; j++)
   {for (i=0; i<=4; i++)
       {returnValue = fscanf(fp,"%f %f %f %f %f %f",&x[i],&y[j],&m[i][j],
        &s[i][j],&zmin,&zmax);
       }
   }
fclose(fp);

fp = fopen("temp","w");
for (j=0; j<=3; j++)
  {for (kj=0; kj<=3; kj++)
     {ym[0]=(1-kj/4.0)*m[0][j]+(kj/4.0)*m[0][j+1];
      ym[1]=(1-kj/4.0)*m[1][j]+(kj/4.0)*m[1][j+1];
      ym[2]=(1-kj/4.0)*m[2][j]+(kj/4.0)*m[2][j+1];
      ym[3]=(1-kj/4.0)*m[3][j]+(kj/4.0)*m[3][j+1];
      ym[4]=(1-kj/4.0)*m[4][j]+(kj/4.0)*m[4][j+1];
      ys[0]=(1-kj/4.0)*s[0][j]+(kj/4.0)*s[0][j+1];
      ys[1]=(1-kj/4.0)*s[1][j]+(kj/4.0)*s[1][j+1];
      ys[2]=(1-kj/4.0)*s[2][j]+(kj/4.0)*s[2][j+1];
      ys[3]=(1-kj/4.0)*s[3][j]+(kj/4.0)*s[3][j+1];
      ys[4]=(1-kj/4.0)*s[4][j]+(kj/4.0)*s[4][j+1];
      for (i=0; i<=3; i++)
        {xm[0]=ym[i];              xs[0]=ys[i];
         xm[4]=ym[i+1];            xs[4]=ys[i+1];
         xm[2]=(xm[0]+xm[4])/2.0;  xs[2]=(xs[0]+xs[4])/2.0;
         xm[1]=(xm[0]+xm[2])/2.0;  xs[1]=(xs[0]+xs[2])/2.0;
         xm[3]=(xm[2]+xm[4])/2.0;  xs[3]=(xs[2]+xs[4])/2.0;
         for (ki=0; ki<=3; ki++)
           {fprintf(fp,"%.2f  %.2f  %.5f  %.5f\n",
                    i+1+0.25*ki,j+1+0.25*kj,xm[ki],xs[ki]);}
        }
      fprintf(fp,"%.2f  %.2f  %.5f  %.5f\n",i+1.0,j+1+0.25*kj,xm[4],xs[4]);
     }
  }
for (i=0; i<=3; i++)
  {xm[0]=m[i][4];            xs[0]=s[i][4];
   xm[4]=m[i+1][4];          xs[4]=s[i+1][4];
   xm[2]=(xm[0]+xm[4])/2.0;  xs[2]=(xs[0]+xs[4])/2.0;
   xm[1]=(xm[0]+xm[2])/2.0;  xs[1]=(xs[0]+xs[2])/2.0;
   xm[3]=(xm[2]+xm[4])/2.0;  xs[3]=(xs[2]+xs[4])/2.0;
   for (ki=0; ki<=3; ki++)
     {fprintf(fp,"%.2f  %.2f  %.5f  %.5f\n",
              i+1+0.25*ki,j+1.0,xm[ki],xs[ki]);}
  }
fprintf(fp,"%.2f  %.2f  %.5f  %.5f\n",i+1.0,j+1.0,xm[4],xs[4]);
fclose(fp);

fp1 = fopen("Addpt.dat","w");
fp2 = fopen("Addpt.plt","w");
fp = fopen("temp","r");
switch (option)
  {case 1: for (i=0; i<=288; i++)
             {returnValue = fscanf(fp,"%f %f %f %f",&xx,&yy,&mm,&ss);
              if (mm-3.0*ss > a)
                {fprintf(fp1,"%.2f       %.2f       %.5f    %.5f    %.5f\n",xx,yy,mm,ss,fabs(mm)/ss);
                 fprintf(fp2,"%.2f       %.2f\n",xx,yy);
                }
             }
           break;
   case 2: for (i=0; i<=288; i++)
             {returnValue = fscanf(fp,"%f %f %f %f",&xx,&yy,&mm,&ss);
              if (mm+3.0*ss < b)
                {fprintf(fp1,"%.2f       %.2f       %.5f    %.5f    %.5f\n",xx,yy,mm,ss,fabs(mm)/ss);
                 fprintf(fp2,"%.2f       %.2f\n",xx,yy);
                }
             }
           break;
   case 3: for (i=0; i<=288; i++)
             {returnValue = fscanf(fp,"%f %f %f %f",&xx,&yy,&mm,&ss);
              if ((mm-3.0*ss > a-b) && (mm+3.0*ss < a+b))
                {fprintf(fp1,"%.2f       %.2f       %.5f    %.5f    %.5f\n",xx,yy,mm,ss,fabs(mm)/ss);
                 fprintf(fp2,"%.2f       %.2f\n",xx,yy);
                }
             }
           break;
   case 4: for (i=0; i<=288; i++)
             {returnValue = fscanf(fp,"%f %f %f %f",&xx,&yy,&mm,&ss);
              if ((mm > a-b) && (mm < a+b))
                {fprintf(fp1,"%.2f       %.2f       %.5f    %.5f    %.5f\n",xx,yy,mm,ss,fabs(mm)/ss);
                 fprintf(fp2,"%.2f       %.2f\n",xx,yy);
                }
             }
           break;
  }
fclose(fp);
fclose(fp1);
fclose(fp2);

returnValue = system("rm temp");

fp1 = fopen("Addpt.plt","r");
i=0;
while (!feof(fp1))
  {returnValue = fscanf(fp1,"%f %f",&xx,&yy);
   i++;
  }
nub1=i-1;
fclose(fp1);

if (nub1==0)
  {fp1 = fopen("Addpt.plt0","w");
   fprintf(fp1,"none\n");
   fprintf(fp1,"0       0");
   fclose(fp1);
  }
else
  {returnValue = system("cp Addpt.plt Addpt.plt0");}
returnValue++;
return(0);

}
