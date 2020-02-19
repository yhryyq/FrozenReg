#include <stdio.h>
/* #include <math.h> */
int main()
{
 float z0,a[15],b[15][15];
 int nrv,i,j,k,q,r;
 FILE *fp;
 fp=fopen("Y000.file","r");
 fscanf(fp,"%d",&nrv);
 fscanf(fp,"%f",&z0);
 i=0;
 for (i=0; i < nrv; ++i) fscanf(fp,"%f",&a[i]);
 j=0;
 k=0;
 for (j=0; j < nrv; ++j)
  { for (k=0; k <= j; ++k) fscanf(fp,"%f",&b[k][j]);}
 fclose(fp);
 fp=fopen("Z000.file","w");
/* printf("      nrv=%d\n",nrv); */
 fprintf(fp,"      z0=%e\n",z0);
 i=0;
 for (i=0; i < nrv; ++i) 
  fprintf(fp,"      a%d=%e\n",i,a[i]);
 j=0;
 k=0;
 for (j=0; j < nrv; ++j)
  { for (k=0; k <= j; ++k) fprintf(fp,"      b%d%d=%e\n",k,j,b[k][j]); }
 q=nrv/8;
 r=nrv%8;
 if (q == 0)
 { fprintf(fp,"      z=z0+a0*x01");
   i=1;
   for (i=1; i < nrv; ++i)
    fprintf(fp,"+a%d*x0%d",i,i+1);
 }
 else
 {
   fprintf(fp,"      z=z0+a0*x01+a1*x02+a2*x03+a3*x04+a4*x05+a5*x06+a6*x07+a7*x08");
   if (r > 0)
    {fprintf(fp,"\n");
     fprintf(fp,"     + +a8*x09");
     if (nrv > 9)
      {i=9;
       for (i=9; i < nrv; ++i)
       fprintf(fp,"+a%d*x%d",i,i+1);
      }
    }
  }
 fprintf(fp,"\n");
 if (nrv >= 1)
 {
  fprintf(fp,"     + +b00*x01*x01");
  if (nrv >= 2)
  {
   fprintf(fp,"+b01*x01*x02+b11*x02*x02");
   if (nrv >= 3) 
   {
    fprintf(fp,"+b02*x01*x03+b12*x02*x03");
    fprintf(fp,"\n"); 
    fprintf(fp,"     + +b22*x03*x03");
    if (nrv >= 4)
    {
     fprintf(fp,"+b03*x01*x04+b13*x02*x04+b23*x03*x04+b33*x04*x04");
     if (nrv >= 5)
     {
      fprintf(fp,"\n");
      fprintf(fp,"     + +b04*x01*x05+b14*x02*x05+b24*x03*x05+b34*x04*x05+b44*x05*x05");
      if (nrv >= 6)
      {
       fprintf(fp,"\n"); 
       fprintf(fp,"     + +b05*x01*x06+b15*x02*x06+b25*x03*x06+b35*x04*x06+b45*x05*x06");
       fprintf(fp,"\n"); 
       fprintf(fp,"     + +b55*x06*x06");
       if (nrv >= 7)
       {
        fprintf(fp,"+b06*x01*x07+b16*x02*x07+b26*x03*x07+b36*x04*x07");
        fprintf(fp,"\n");
        fprintf(fp,"     + +b46*x05*x07+b56*x06*x07+b66*x07*x07");
        if (nrv >= 8)
        {
         fprintf(fp,"+b07*x01*x08+b17*x02*x08");
         fprintf(fp,"\n");
         fprintf(fp,"     + +b27*x03*x08+b37*x04*x08+b47*x05*x08+b57*x06*x08+b67*x07*x08");
         fprintf(fp,"\n");
         fprintf(fp,"     + +b77*x08*x08");
         if (nrv >= 9)
          {
           fprintf(fp,"+b08*x01*x09+b18*x02*x09+b28*x03*x09+b38*x04*x09"); 
           fprintf(fp,"\n");
           fprintf(fp,"     + +b48*x05*x09+b58*x06*x09+b68*x07*x09+b78*x08*x09+b88*x09*x09");
           if (nrv == 10)
           {
            fprintf(fp,"\n");
            fprintf(fp,"     + +b09*x01*x10+b19*x02*x10+b29*x03*x10+b39*x04*x10+b49*x05*x10");
            fprintf(fp,"\n");
            fprintf(fp,"     + +b59*x06*x10+b69*x07*x10+b79*x08*x10+b89*x09*x10+b99*x10*x10");
           }
          }
        }
       }
      }
     }
    }
   }
  }
 }
 fprintf(fp,"\n");
 fclose(fp);
 return 0;  //successful exit
}
