// copyright 2019 Variability Associates
#include <stdio.h>
// sabina added for chdir
#include<unistd.h>

/* gcc -Wall Opt2.c printPlot.o -o Opt2 /usr/lib/x86_64-linux-gnu/libm.so */
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <errno.h>
#include <time.h>
#include <math.h>
//#include "nr.h"
//#include "nrutil.h"
#include "Opt2.h"
int ipow(int base, int exp);
int Opt2(char *hm, char *name, int mc, char* runno, int spread, char* exeloc)
{

 //  char fullname[200];
    char fullname[256];

/*
  hm =  home directory name
  name = project name

 // prnt = option code
 //      = 0, generate 17 points operating window plot files
 //      = 1, output plot files
  mc = package code
     = 0, full factorial
     = 1, central composite
     = 2, Mixed
  runno = the run number
  spread = the spread code
         = false => no spread
         = true  => use spread

*/

strcat(strcat(strcpy(fullname,hm),"/"),name);

ow(name, fullname, mc, runno, spread, exeloc);
return(0);
}

/********************************************************************
 *  Sub Program for OW (Operating Windows & Robust Point)  *
 ********************************************************************/
int ow(char *name, char *fullname, int mc, char *runno, int spread, char* exeloc){
//void ow(char hm[],char name[],char fullname[],int prnt,
 //       int mc, char runno[], char exeloc[])
/*
        
          name = project name
          fullname = project subdirectory name
       //   prnt = option code
       //        = 0, generate 17 points operating window plot files
        //       = 1, output plot files
          mc = package code
             = 0, full factorial
             = 1, central composite
             = 2, Mixed
         runno = the run number
         exeloc = directory of precompiled executeables
         l0 = total number cases
         l1 and l2 are vectors dependent on the number of cases
*/

FILE  *fpp,*fp,*fp1,*fp2,*fp3;
FILE * myfile;  //used to check if ans file exists
int   i,j,k,k1,l,lv,kk[20],l0,lvv;
int    *l1, *l2;
// changed from *l1, *l2 for debug
//int   l1[100], l2[100];
int   chk,numb,numbrv,kprint,chk1;
int   vs[10],targ0[10],v2[10][21],v20[21],iptmm[10],n[6],comm2;
int   comm3[6],*comm,*p1,*d;
float targ1[10],targ2[10],w[10];
float xx,yy,mm,ss,mmss,*x,*y,*m,*s,*ms,ylo;

char  aLoc[300];

char  plotParmname[400], plotFileName[400];
char  titleNameOne[10], titleNameTwo[10];
char  path[10];
char  myplotdat[20], myplotprnt[20], myplotjpeg[20];
char  namerv[10][20][50],namerv0[20][50],ptx[10][50],pty[10][50],
      namex[20][50];
char  command_v[500],file_chk[400],some[400],date[50],time[50];
char  *command;

// sabina
 int returnValue;
 int maxNumberToPrint;

 lvv = 0;  // initialize
 l0  = 0;
 l1  = 0;
 l2  = 0;
 comm  = 0;
 comm2 = 0;
 returnValue = 0;
 numbrv = 0;
 chk1   = 0;

 returnValue++; // for compiler

 maxNumberToPrint = 10;

 strcpy(aLoc,exeloc);

   if (spread){
      strcat(aLoc, "/PlotParms/PlotSpread.g");

      strcpy(plotFileName, "myoptspread");
      strcpy(titleNameOne, "spread");
      strcpy(titleNameTwo, "sp");
   } else {
      strcat(aLoc, "/PlotParms/Plot.g");

      strcpy(plotFileName, "myoptplot");
      strcpy(titleNameOne, "sigma");
      strcpy(titleNameTwo, "s");
   }

   strcpy(plotParmname, aLoc);
   strcpy(myplotdat, plotFileName);
   strcat(myplotdat, ".dat");
   strcpy(myplotprnt, plotFileName);
   strcat(myplotprnt,".ps");
   strcpy(myplotjpeg, plotFileName);
   strcat(myplotjpeg,".jpeg");
   command=command_v;
   kprint=5;
   lv=3;

   returnValue = chdir(fullname);

   // default path
   sprintf (path, "(FF Path)");
   if ( mc == 1 ) {  // sabina adds
        sprintf (path, "(CC Path)");
   }
   returnValue = system("date '+%m/%d/%y%n%H:%M:%S' > tmp.ma");
   fp = fopen("tmp.ma","r");
   returnValue = fscanf(fp,"%s\n",date);
   returnValue = fscanf(fp,"%s\n",time);
   fclose(fp);

   returnValue = system("rm tmp.ma");

   numb = 1;
   i = 0;

   strcat(strcpy(file_chk,fullname),"/OWRP");
   if ((fp=fopen(file_chk,"r")) != NULL) {
/* numb = number of performance characteristics */
     returnValue = fscanf(fp,"%d",&numb);
/* numbrv = total combined RV of all opt run */
    returnValue =  fscanf(fp,"%d\n",&numbrv);
// printf(" numbrv = %d\n",numbrv);
/* ptx[0] = rv of x axis for plot */
    returnValue =  fscanf(fp,"%s\n",ptx[0]);
/* pty[0] = rv of y axis for plot */
    returnValue =  fscanf(fp,"%s\n",pty[0]);
/* vs[0] = */
   returnValue =   fscanf(fp,"%d\n",&vs[0]);
/* v20[i] (i = 0 to 3) = */
     for (i=0; i<=numbrv; i++)
        {returnValue = fscanf(fp,"%d\n",&v20[i]);}
     for (i=1; i<=numbrv-2; i++)
        {returnValue = fscanf(fp,"%s\n",namerv0[v20[i]-1]);}
     for (i=1; i<=numbrv; i++)
        {returnValue = fscanf(fp,"%s\n",namex[i]);}
     if (numbrv == 2)
       {returnValue = fscanf(fp,"%d\n",&comm2);}
     if (numbrv == 3){
       for (i=1; i<=5; i++)
           {returnValue = fscanf(fp,"%d\n",&comm3[i]);}
     }
     if (numbrv > 3){
        returnValue = fscanf(fp,"%d\n",&l0);
    //    printf("l0 = %d\n",l0);
        l1   = ivector(1,l0);
        l2   = ivector(1,l0);
        comm = ivector(1,l0);
        for (i=1; i<=l0; i++){
           returnValue = fscanf(fp,"%d %d %d\n",&l1[i],&l2[i],&comm[i]);
    //       printf("%d %d %d\n",l1[i],l2[i],comm[i]);
        }
     }
   fclose(fp);
   i = 0;
   fp = fopen("target.dat","r");
   returnValue = fscanf(fp,"%d %f %f",&targ0[i],&targ1[i],&targ2[i]);
   fclose(fp);
   if ( mc == 0 ) {
      sprintf(command,"option_a.dat");
      if ((fp=fopen(command,"r")) == NULL){
         fp = fopen("option_l.dat","r");
         returnValue = fscanf(fp,"%d %d %d %d %d %d",&n[0],&n[1],&n[2],&n[3],&n[4],&iptmm[i]);
         fclose(fp);
      } else {
         returnValue = fscanf(fp,"%d %d %d %d %d",&n[0],&n[1],&n[2],&n[3],&iptmm[i]);
         fclose(fp);
      }
   } else {  //mc != 0
     iptmm[0] = 2;
  }
  if ( ( fp=fopen("level.dat","r") ) == NULL ) {
    lvv = 0;
  } else {
    returnValue = fscanf(fp,"%d",&lvv);
    iptmm[0] = 2;
    fclose(fp);
   }
   // for OWRP existing, jump
     goto s3;
   }
   // for OWRP not existing                                   }
   fp = fopen("v2.dat","r");
   returnValue = fscanf(fp,"%d",&v2[i][0]);

   for (j=1; j<=v2[i][0]-2; j++)
      {returnValue = fscanf(fp,"%d",&v2[i][j]);
      }
   fclose(fp);

   fp = fopen("vs.dat","r");
   returnValue = fscanf(fp,"%d",&vs[i]);
   fclose(fp);
// unused file type.run
//   fp = fopen("type.run","r");
//   fscanf(fp,"%d",&type[i]);
//   fclose(fp);

if ( ( fp=fopen("level.dat","r") ) == NULL ) {
    lvv = 0;
 } else {
    returnValue = fscanf(fp,"%d",&lvv);
    fclose(fp);
 }

if ( ( fp=fopen("xv.dat","r") ) == NULL ) {
   fp = fopen("R000.var","r");
                                          }
   for (j=0; j<=v2[i][0]-1; j++)
      {returnValue = fscanf(fp,"%s",namerv[i][j]);
      }
   if (fp != NULL) fclose(fp);

   fp = fopen("temp","w");
   for (k=1; k<=v2[i][0]; k++)
      {for (j=1; j<=v2[i][0]-2; j++)
          {if (k == v2[i][j])
             {goto s2;}
          }
       fprintf(fp,"%d ",k);
s2:
       fprintf(fp," ");
      }
   if (fp != NULL) fclose(fp);
   fp = fopen("temp","r");
   for (j=v2[i][0]-1; j<=v2[i][0]; j++)
      {returnValue = fscanf(fp,"%d",&v2[i][j]);}
   fclose(fp);
   returnValue = system("rm temp");

   if (vs[i] == 1)
     {j=v2[i][v2[i][0]-1];
      strcpy(ptx[i],namerv[i][j-1]);
      j=v2[i][v2[i][0]];
      strcpy(pty[i],namerv[i][j-1]);
     }
   if (vs[i] == 2)
     {j=v2[i][v2[i][0]-1];
      strcpy(pty[i],namerv[i][j-1]);
      j=v2[i][v2[i][0]];
      strcpy(ptx[i],namerv[i][j-1]);
     }

   if (i == 0)
     {for (j=0; j<=v2[i][0]-1; j++)
         {v20[j]=v2[i][j];
          strcpy(namerv0[j],namerv[i][j]);
         }
      v20[v2[i][0]]=v2[i][v2[i][0]];
      numbrv=v20[0];
     }
    w[i]=1.;
//    ww=1.;
    // Rpt1 for the sigmas
    // Rpt3 for the spread
    // the heading for the report is in Rpt1
    if (!spread){
fpp = fopen("Rpt1","w");
    } else {
        fpp = fopen("Rpt3","w");
    }
    if(!spread){ // remove heading from Rpt3
fprintf(fpp," Date: %s                 *******************************\n",date);
fprintf(fpp," Time: %s                 *                             *\n",time);
fprintf(fpp,"                                *       17x17 OW REPORT       *\n");
fprintf(fpp,"                                *                             *\n");
fprintf(fpp,"                                *******************************\n");
// fprintf(fpp,"\n");
// fprintf(fpp,"\n");
fprintf(fpp,"\n");
fprintf(fpp,"\n");
fprintf(fpp," Project Name                     : %s          Run: %s\n",name,runno);

// fprintf(fpp,"\n");
fprintf(fpp,"\n");
fprintf(fpp," -------------------------------------------------------------------------------------------------\n");
fprintf(fpp," There are %d design variables in this project: \n",numbrv);
fprintf(fpp,"\n");

/* if numbrv <= 9 start */
if (numbrv <= 9)
  {for (i=1; i<=numbrv; i++)
      {
       fprintf(fpp,"        x0%d = %s \n",i,namerv0[i-1]);
       sprintf(namex[i],"x0%d",i);
      }
  }
/* if numbrv <= 9 end */
/* else numbrv > 9 start */
else {
     for (i=1; i<=9; i++){
       fprintf(fpp,"        x0%d = %s \n",i,namerv0[i-1]);
       sprintf(namex[i],"x0%d",i);
     }
     for (i=10; i<=numbrv; i++){
       fprintf(fpp,"        x%d = %s \n",i,namerv0[i-1]);
       sprintf(namex[i],"x%d",i);
     }
 }
/* else numbrv > 9 end */

fprintf(fpp," \n");

/* if numbrv > 2 start */
if (numbrv > 2)
  {
   fprintf(fpp," You have chosen %s & %s to view your results \n",namex[v20[numbrv-1]],namex[v20[numbrv]]);
   fprintf(fpp," with ");
   for (i=1; i<=numbrv-3; i++)
      {
       fprintf(fpp,"%s, ",namex[v20[i]]);
      }

   fprintf(fpp,"%s ",namex[v20[numbrv-2]]);
   fprintf(fpp,"taking on FIXED levels. \n");
  }
/* if numbrv > 2 end */
fprintf(fpp," -------------------------------------------------------------------------------------------------\n");
i = 0;
   fp = fopen("target.dat","r");
   returnValue = fscanf(fp,"%d %f %f",&targ0[i],&targ1[i],&targ2[i]);
   fclose(fp);
if ( mc == 0 ) {
   sprintf(command,"option_a.dat");
   if ((fp=fopen(command,"r")) == NULL)
     {// do not close if null, fclose(fp);
      fp = fopen("option_l.dat","r");
      returnValue = fscanf(fp,"%d %d %d %d %d %d",&n[0],&n[1],&n[2],&n[3],&n[4],&iptmm[i]);
      fclose(fp);
     }
   else
     {returnValue = fscanf(fp,"%d %d %d %d %d",&n[0],&n[1],&n[2],&n[3],&iptmm[i]);
      fclose(fp);
     }
              }
else {
iptmm[0] = 2;
     }
if ( lvv != 0 ) iptmm[0] = 2;

/* if (numbrv == 2 start */
if (numbrv == 2)
  {
   fprintf(fpp,"\n");
   fprintf(fpp,"          *****************************************************************************\n");
   fprintf(fpp,"          *                                                                           *\n");
   fprintf(fpp,"          *       The Optimization region is discretized into 17X17 gridpoints.       *\n");
   fprintf(fpp,"          *                                                                           *\n");
   fprintf(fpp,"          *****************************************************************************\n");
   fprintf(fpp,"\n");
  }
/* if (numbrv == 2 end */

/* if (numbrv > 2 start */
if (numbrv > 2){
   fprintf(fpp,"\n");
   fprintf(fpp,"        *********************************************************************************\n");
   fprintf(fpp,"        *                                                                               *\n");
   fprintf(fpp,"        * At each (combo of) fixed level(s), the 2-D Optimization region is discretized *\n");
   fprintf(fpp,"        *                            into 17X17 gridpoints.                             *\n");
   fprintf(fpp,"        *                                                                               *\n");
   fprintf(fpp,"        *********************************************************************************\n");
   fprintf(fpp,"\n");
}
/* if (numbrv > 2 end */
} // add to eliminate heading from Rpt3
    if (!spread){
        fprintf(fpp," -------------------------------------------------------------------------------------------------\n");
        fprintf(fpp,"\n");
        fprintf(fpp,"                  ********** Robustness that uses Sigma-based Criteria ***********\n\n");

    } else {
        fprintf(fpp," -------------------------------------------------------------------------------------------------\n");
        fprintf(fpp,"\n");
        fprintf(fpp,"                  ********** Robustness that uses Spread-based Criteria ***********\n\n");

    }

/* if (numbrv == 2 start */
if (numbrv == 2){
   fprintf(fpp," -------------------------------------------------------------------------------------------------\n");
   fprintf(fpp,"\n");
   fprintf(fpp," Case #  At Level   # of Pts.    ********** The Most Robust Points ***********\n");
}
/* if (numbrv == 2 end */

/* if (numbrv == 3 start */
if (numbrv == 3){
   fprintf(fpp," -------------------------------------------------------------------------------------------------\n");
   fprintf(fpp,"\n");
   fprintf(fpp," Case #     At Level   # of Pts.  ********** The Most Robust Points ***********\n");
}
/* if (numbrv == 3 end */

/* if (numbrv > 3 start */
if (numbrv > 3){
   fprintf(fpp,"-------------------------------------------------------------------------------------------------\n");
   fprintf(fpp,"\n");
   fprintf(fpp," Case #    ");
   for (i=1; i<=2*(numbrv-4)-1; i++){
       fprintf(fpp,"*");
   }
   if (2*(numbrv-4)-1 == -1){
      fprintf(fpp,"At Level ");
   } else {
      fprintf(fpp,"At Level ");
   }
   for (i=1; i<=2*(numbrv-4); i++)
   {
      fprintf(fpp,"*");
   }
   fprintf(fpp,"  # of Pts.   ********** The Most Robust Points ***********\n");
  }
/* if (numbrv > 3 end */

if (numbrv == 2){
   fprintf(fpp,"                                  (min %s)(%% fr. min) (max |m|/%s)(%% fr. max)\n", titleNameOne, titleNameTwo);
}
if (numbrv == 3){
    fprintf(fpp,"             ");
    for (i=1; i<=numbrv-2; i++){
        fprintf(fpp,"%s ",namex[v20[i]]);
    }
   fprintf(fpp,"                 (min %s)(%% fr. min) (max |m|/%s)(%% fr. max)\n", titleNameOne, titleNameTwo);
}
if (numbrv > 3){
   fprintf(fpp,"           ");
   for (i=1; i<=numbrv-2; i++){
       fprintf(fpp,"%s ",namex[v20[i]]);
   }
   fprintf(fpp,"               (min %s)(%% fr. min) (max |m|/%s)(%% fr. max)\n", titleNameOne, titleNameTwo);
 }

/* start switch numbrv */

 switch (numbrv){

/* start switch numbrv, case 2 */
  case 2:
          i = 0;
          if (vs[i] == 2){
              if (spread){
                 sprintf(some,"x25s.ans");
              }else{
                 sprintf(some,"x25.ans");
              }
              xyswitch(some);
          }
          if (spread) {
              sprintf(command,"mv x25s.ans Addpt.in");
          } else {
             sprintf(command,"mv x25.ans Addpt.in");
          }
             returnValue = system(command);
             if (iptmm[i] == 1){
                 AddPoint1(targ0[i],targ1[i],targ2[i]);
             } else {
                 AddPoint2(targ0[i],targ1[i],targ2[i]);
             }
             if (spread){
                 sprintf(command,"rm x25s.plt");
                 returnValue = system(command);
                 sprintf(command,"cp Addpt.plt x25s.plt");
             } else {
                 sprintf(command,"rm x25.plt");
                 returnValue = system(command);
                 sprintf(command,"cp Addpt.plt x25.plt");
             }
             returnValue = system(command);
             sprintf(command,"mv Addpt.plt set%d",i+1);
             returnValue = system(command);

          //   sprintf(command,"mv Addpt.plt x25.plt");

          //   system(command);

             if (spread){
                 sprintf(command,"mv Addpt.in x25s.ans");
             } else {
                 sprintf(command,"mv Addpt.in x25.ans");
             }
             returnValue = system(command);
               if (vs[i] == 2) {
                   if (spread){
                     sprintf(some,"x25s.ans");
                   } else {
                     sprintf(some,"x25.ans");
                   }
                xyswitch(some);
             }
             if (spread){
                     sprintf(command,"mv Addpt.dat x25s.dat");
             }else{
                 sprintf(command,"mv Addpt.dat x25.dat");
             }
             returnValue = system(command);
             if (spread){
                sprintf(command,"mv Addpt.plt0 x25s.plt");
             } else {
                 sprintf(command,"mv Addpt.plt0 x25.plt");
             }
             returnValue = system(command);

             Compare(numb);
         // sprintf(command,"%s %d 0",comparename,numb);
         // system(command);
          fp=fopen("temp","r");
          returnValue = fscanf(fp,"%d",&comm2);
          fclose(fp);
          returnValue = system("rm temp");
  //        printf("\n");
  //        printf("  1                   %3d          ",comm2);
          fprintf(fpp,"\n");
          fprintf(fpp,"   1                   %3d          ",comm2);
          sprintf(command,"mv Cprpt.out com");
          returnValue = system(command);
          sprintf(command,"mv Cprpt.out0 comm");
          returnValue = system(command);

    i = 0;
             sprintf(command,"cp com commset");
             returnValue = system(command);
             if (spread){
                sprintf(command,"mv x25s.dat dataset");
             } else {
                sprintf(command,"mv x25.dat dataset");
             }
             returnValue = system(command);
        //     sprintf(command,"%s",commonname);
         //    system(command);
             Common();
             if (spread){
                sprintf(command,"mv dataset x25s.dat");
             } else {
                 sprintf(command,"mv dataset x25.dat");
             }
             returnValue = system(command);
             if (spread){
                 sprintf(command,"mv ansset x25s.com");
             } else {
                 sprintf(command,"mv ansset x25.com");
             }
             returnValue = system(command);
             returnValue = system("rm commset");

          sprintf(command,"rm com");
          returnValue = system(command);
          if (spread){
              sprintf(command,"cp x25s.com set0");
          } else {
               sprintf(command,"cp x25.com set0");
          }
          returnValue = system(command);
       //   sprintf(command,"%s %f",weight1name,w[0]);
          Weight1(w[0]);
      //    system(command);
          returnValue = system("rm set0");

        //  sprintf(command,"%s",weight2name);
       //   system(command);
          Weight2();
          returnValue = system("rm set1");
          sprintf(some,"ans");
          massort(comm2,kprint,some);

          if (comm2==0){
            //printf(" (   N/A   )            (   N/A   )\n");
             fprintf(fpp,"         (   N/A   )            (   N/A   )\n");
            }
          else
            {if (comm2 < kprint)
               {l=comm2;}
             else
               {l=kprint;}
             fp1=fopen("minsdat","r");
             fp2=fopen("maxsdat","r");
             returnValue = fscanf(fp1,"%f %f %f %f %f",&xx,&yy,&mm,&ss,&mmss);
           //  printf(" (%.2f,%.2f)",xx,yy);

             fprintf(fpp,"   (%.2f,%.2f)",xx,yy);   // first min sigma
             returnValue   = fscanf(fp2,"%f %f %f %f %f",&xx,&yy,&mm,&ss,&mmss);
           //  printf("            (%.2f,%.2f)\n",xx,yy);
//sabina add  spaces
             fprintf(fpp,"            (%.2f,%.2f)\n",xx,yy);  // first max mean over sigma
             if (l > 1)
               {for (i=2;i<=l-1;i++)
                   {returnValue = fscanf(fp1,"%f %f %f %f %f",&xx,&yy,&mm,&ss,&mmss);
                //    printf("  	    \t\t\t    (%.2f,%.2f)",xx,yy);
// sabina take away  spaces
                    fprintf(fpp,"                                       (%.2f,%.2f)",xx,yy);  // subsequent min sigma
                    returnValue   = fscanf(fp2,"%f %f %f %f %f",&xx,&yy,&mm,&ss,&mmss);
                //    printf("            (%.2f,%.2f)\n",xx,yy);
                    fprintf(fpp,"            (%.2f,%.2f)\n",xx,yy);  // subsequent mean over sigma
                   }
                returnValue = fscanf(fp1,"%f %f %f %f %f",&xx,&yy,&mm,&ss,&mmss);    // last min sigma
          //      printf("  	    \t\t\t    (%.2f,%.2f)",xx,yy);
// sabina take away  spaces
                fprintf(fpp,"                                       (%.2f,%.2f)",xx,yy);
                returnValue   = fscanf(fp1,"%d",&k);

                fprintf(fpp,"  %2d%%",k);
                returnValue = fscanf(fp2,"%f %f %f %f %f",&xx,&yy,&mm,&ss,&mmss);

                fprintf(fpp,"       (%.2f,%.2f)",xx,yy);              // last max mean over sigma
                returnValue   = fscanf(fp2,"%d",&k);

                fprintf(fpp,"  %2d%%\n",k);
               }
             fclose(fp1);
             fclose(fp2);
            }
          returnValue = system("rm minsdat");
          returnValue = system("rm maxsdat");
          break;
/* end switch numbrv, case 2 */

/* start switch numbrv, case 3 */
   case 3:
       fp3=fopen("id","w");
       fprintf(fp3,"CASE #    Levels (%s)\n",namerv0[v20[1]-1]);
       fprintf(fp3,"\n");

       for (k1=1; k1<=5; k1++) {

i = 0;
             if (v2[i][0] == 2)
               {if (k1 == 1)
                 { if (spread){
                         sprintf(command,"rm x25s_%d.ans",k1);
                         returnValue = system(command);
                     sprintf(command,"cp x25s.ans x25s_%d.ans",k1);
                     }else {
                         sprintf(command,"rm x25_%d.ans",k1);
                         returnValue = system(command);
                     sprintf(command,"cp x25.ans x25_%d.ans",k1);
                     }
                     returnValue = system(command);
                  } else {
                     if (spread){
                     sprintf(command,"cp x25s_%d.ans x25s_%d.ans",k1-1,k1);
                     } else {
                     sprintf(command,"cp x25_%d.ans x25_%d.ans",k1-1,k1);
                     }
                     returnValue = system(command);
                   goto s24;
                  }
               }
             if (vs[i] == 2)
               {
                 if (spread){
                  sprintf(some,"x25s_%d.ans",k1);
                 }else {
                  sprintf(some,"x25_%d.ans",k1);
                 }
                xyswitch(some);
               }
s24:
                 if (spread){
                     sprintf(command,"mv x25s_%d.ans Addpt.in",k1);
                 } else {
                     sprintf(command,"mv x25_%d.ans Addpt.in",k1);
                 }
             returnValue = system(command);
             if (iptmm[i] == 1){
                   AddPoint1(targ0[i],targ1[i],targ2[i]);
             } else {
                   AddPoint2(targ0[i],targ1[i],targ2[i]);
             }
             //// system("cat Addpt.plt");
             if (spread){
                 sprintf(command,"rm x25_%ds.plt",k1);
                 returnValue = system(command);
                 sprintf(command,"cp Addpt.plt x25_%ds.plt",k1);
             } else {
                 sprintf(command,"rm x25_%d.plt",k1);
                 returnValue = system(command);
                 sprintf(command,"cp Addpt.plt x25_%d.plt",k1);
             }
             returnValue = system(command);

             sprintf(command,"mv Addpt.plt set%d",i+1);
             returnValue = system(command);
             if (spread){
                 sprintf(command,"mv Addpt.in x25s_%d.ans",k1);
             } else {
                 sprintf(command,"mv Addpt.in x25_%d.ans",k1);
             }
             returnValue = system(command);

             if (vs[i] == 2) {
                if (spread){
                    sprintf(some,"x25s_%d.ans",k1);
                }else{
                    sprintf(some,"x25_%d.ans",k1);
                }

                xyswitch(some);
             }
                 if (spread){
                     sprintf(command,"mv Addpt.dat x25_%ds.dat",k1);
                 }else{
                     sprintf(command,"mv Addpt.dat x25_%d.dat",k1);
                 }
                returnValue = system(command);
              if (spread){
                  sprintf(command,"mv Addpt.plt0 x25_%ds.plt",k1);

              }else{

                  sprintf(command,"mv Addpt.plt0 x25_%d.plt",k1);
              }
             returnValue = system(command);

             Compare(numb);
          //sprintf(command,"%s %d %d",comparename,numb,k1);
         // system(command);
          fp=fopen("temp","r");
          returnValue = fscanf(fp,"%d",&comm3[k1]);
          fclose(fp);
          returnValue = system("rm temp");

          fprintf(fpp,"\n");

          fprintf(fp3,"  %d           %d            %d\n",k1,k1,comm3[k1]);
          fprintf(fpp,"   %d        %d          %3d          ",k1,k1,comm3[k1]);
          sprintf(command,"mv Cprpt.out com%d",k1);
          returnValue = system(command);
          sprintf(command,"mv Cprpt.out0 comm%d",k1);
          returnValue = system(command);

 i = 0;
             sprintf(command,"cp com%d commset",k1);
             returnValue = system(command);
             if (spread){
                 sprintf(command,"mv x25_%ds.dat dataset",k1);

              }else{
                 sprintf(command,"mv x25_%d.dat dataset",k1);
             }
             returnValue = system(command);
             Common();
          //   sprintf(command,"%s",commonname);
           //  system(command);
             if (spread){
                 sprintf(command,"mv dataset x25_%ds.dat",k1);

             }else {
                 sprintf(command,"mv dataset x25_%d.dat",k1);
             }
             returnValue = system(command);
              if (spread){
                  sprintf(command,"mv ansset x25_%ds.com",k1);

              } else {
                 sprintf(command,"mv ansset x25_%d.com",k1);
              }
             returnValue = system(command);
             returnValue = system("rm commset");

          sprintf(command,"rm com%d",k1);
          returnValue = system(command);
        if (spread)
        {
            sprintf(command,"cp x25_%ds.com set0",k1);
        }else{
           sprintf(command,"cp x25_%d.com set0",k1);
         }
       //   system(command);
       //   sprintf(command,"%s %f",weight1name,w[0]);
          returnValue = system(command);
           Weight1(w[0]);
          returnValue = system("rm set0");

       //   sprintf(command,"%s",weight2name);
       //   system(command);
          Weight2();
          sprintf(command,"mv min min%d",k1);
          returnValue = system(command);
          sprintf(command,"mv max max%d",k1);
          returnValue = system(command);
          returnValue = system("rm set1");
          sprintf(some,"ans");
          massort(comm3[k1],kprint,some);
          sprintf(command,"mv mins mins%d",k1);
          returnValue = system(command);
          sprintf(command,"mv maxs maxs%d",k1);
          returnValue = system(command);
          sprintf(command,"mv ans ans%d",k1);
          returnValue = system(command);
          if (comm3[k1]==0){
             fprintf(fpp,"         (   N/A   )            (   N/A   )\n");
          }  else {
             if (comm3[k1] < kprint)
               {l=comm3[k1];}
             else
               {l=kprint;}
             fp1=fopen("minsdat","r");
             fp2=fopen("maxsdat","r");
             returnValue = fscanf(fp1,"%f %f %f %f %f",&xx,&yy,&mm,&ss,&mmss);
      // sabina add 8 more spaces
             fprintf(fpp,"         (%.2f,%.2f)",xx,yy);
             returnValue   = fscanf(fp2,"%f %f %f %f %f",&xx,&yy,&mm,&ss,&mmss);

             fprintf(fpp,"            (%.2f,%.2f)\n",xx,yy);
             if (l > 1)
               {for (i=2;i<=l-1;i++)
                   {returnValue   = fscanf(fp1,"%f %f %f %f %f",&xx,&yy,&mm,&ss,&mmss);
                    fprintf(fpp,"                                             (%.2f,%.2f)",xx,yy);
                    returnValue   = fscanf(fp2,"%f %f %f %f %f",&xx,&yy,&mm,&ss,&mmss);
                    fprintf(fpp,"            (%.2f,%.2f)\n",xx,yy);
                   }
                returnValue = fscanf(fp1,"%f %f %f %f %f",&xx,&yy,&mm,&ss,&mmss);

                fprintf(fpp,"                                             (%.2f,%.2f)",xx,yy);
                returnValue   = fscanf(fp1,"%d",&k);

                fprintf(fpp,"  %2d%%",k);
                returnValue = fscanf(fp2,"%f %f %f %f %f",&xx,&yy,&mm,&ss,&mmss);

                fprintf(fpp,"       (%.2f,%.2f)",xx,yy);
                returnValue   = fscanf(fp2,"%d",&k);

                fprintf(fpp,"  %2d%%\n",k);
               }
             fclose(fp1);
             fclose(fp2);
            }

          returnValue = system("rm minsdat");
          returnValue =  system("rm maxsdat");
         }
    fclose(fp3);
       break;
/* end switch numbrv, case 3 */

/* start switch numbrv, case default ( numbrv > 3 ) */
   default:
       fp1=fopen("lv1","w");
       fp2=fopen("lv2","w");
       fp3=fopen("id","w");

       fprintf(fp3,"CASE #    Levels (");
       for (i=1; i<=numbrv-3; i++)
          {fprintf(fp3,"%s ",namerv0[v20[i]-1]);}
       fprintf(fp3,"%s)\n",namerv0[v20[numbrv-2]-1]);
       fprintf(fp3,"\n");

       l=0;
       for (kk[1]=1;kk[1]<=lv; kk[1]++)
        {i=1; if(i>=numbrv-2) goto s25;
         for (kk[2]=1;kk[2]<=lv; kk[2]++)
          {i=2; if(i>=numbrv-2) goto s25;
           for (kk[3]=1;kk[3]<=lv; kk[3]++)
            {i=3; if(i>=numbrv-2) goto s25;
             for (kk[4]=1;kk[4]<=lv; kk[4]++)
              {i=4; if(i>=numbrv-2) goto s25;
               for (kk[5]=1;kk[5]<=lv; kk[5]++)
                {i=5; if(i>=numbrv-2) goto s25;
                 for (kk[6]=1;kk[6]<=lv; kk[6]++)
                  {i=6; if(i>=numbrv-2) goto s25;
                   for (kk[7]=1;kk[7]<=lv; kk[7]++)
                    {i=7; if(i>=numbrv-2) goto s25;
                     for (kk[8]=1;kk[8]<=lv; kk[8]++)
                      {i=8; if(i>=numbrv-2) goto s25;
                       for (kk[9]=1;kk[9]<=lv; kk[9]++)
                        {i=9; if(i>=numbrv-2) goto s25;
                         for (kk[10]=1;kk[10]<=lv; kk[10]++)
                          {i=10; if(i>=numbrv-2) goto s25;
                           for (kk[11]=1;kk[11]<=lv; kk[11]++)
                            {i=11; if(i>=numbrv-2) goto s25;
                             for (kk[12]=1;kk[12]<=lv; kk[12]++)
                              {i=12; if(i>=numbrv-2) goto s25;
                               for (kk[13]=1;kk[13]<=lv; kk[13]++)
                                {i=13; if(i>=numbrv-2) goto s25;
                                 for (kk[14]=1;kk[14]<=lv; kk[14]++)
                                  {i=14; if(i>=numbrv-2) goto s25;
                                   for (kk[15]=1;kk[15]<=lv; kk[15]++)
                                    {i=15; if(i>=numbrv-2) goto s25;
                                     for (kk[16]=1;kk[16]<=lv; kk[16]++)
                                      {i=16; if(i>=numbrv-2) goto s25;
                                       for (kk[17]=1;kk[17]<=lv; kk[17]++)
                                        {i=17; if(i>=numbrv-2) goto s25;
                                         for (kk[18]=1;kk[18]<=lv; kk[18]++)
                                          {i=18; if(i>=numbrv-2) goto s25;
s25:
                                           for (j=1;j<=numbrv-2; j++)
                                              {fprintf(fp1,"%d",kk[numbrv-2+1-j]);}
                                           fprintf(fp1,"\n");

                                           for (j=1;j<=numbrv-2; j++)
                                              {if (lv == 3)
                                                 {if (kk[numbrv-2+1-j]==1) fprintf(fp2,"%d",kk[numbrv-2+1-j]);
                                                  if (kk[numbrv-2+1-j]==2) fprintf(fp2,"%d",kk[numbrv-2+1-j]+1);
                                                  if (kk[numbrv-2+1-j]==3) fprintf(fp2,"%d",kk[numbrv-2+1-j]+2);
                                                 }
                                               else
                                                 {fprintf(fp2,"%d",kk[numbrv-2+1-j]);}
                                              }
                                           fprintf(fp2,"\n");

                                        /*   l=l+1;
                                           fprintf(fp3,"  %d\t    ",l);
                                           for (j=1;j<=numbrv-2; j++)
                                              {if (lv == 3)
                                                 {if (kk[numbrv-2+1-j]==1) fprintf(fp3,"%d ",kk[numbrv-2+1-j]);
                                                  if (kk[numbrv-2+1-j]==2) fprintf(fp3,"%d ",kk[numbrv-2+1-j]+1);
                                                  if (kk[numbrv-2+1-j]==3) fprintf(fp3,"%d ",kk[numbrv-2+1-j]+2);
                                                 }
                                               else
                                                 {fprintf(fp3,"%d ",kk[numbrv-2+1-j]);}
                                              }
                                           fprintf(fp3," --- %d",comm[l]);
                                     //      printf("%d\n",comm[l]);
                                           fprintf(fp3," --- %d\n",comm[l]);*/
                                           if(i<18) break;
                                          }
                                         if(i<17) break;
                                        }
                                       if(i<16) break;
                                      }
                                     if(i<15) break;
                                    }
                                   if(i<14) break;
                                  }
                                 if(i<13) break;
                                }
                               if(i<12) break;
                              }
                             if(i<11) break;
                            }
                           if(i<10) break;
                          }
                         if(i<9) break;
                        }
                       if(i<8) break;
                      }
                     if(i<7) break;
                    }
                   if(i<6) break;
                  }
                 if(i<5) break;
                }
               if(i<4) break;
              }
             if(i<3) break;
            }
           if(i<2) break;
          }
         if(i<1) break;
        }

       fclose(fp1);
       fclose(fp2);

       l0 = ipow(lv,(numbrv-2));
       l1   = ivector(1,l0);
       l2   = ivector(1,l0);
       comm = ivector(1,l0);

       fp1=fopen("lv1","r");
       for (i=1; i<=l0; i++)
          {returnValue = fscanf(fp1,"%d",&l1[i]);}
       fclose(fp1);

       fp2=fopen("lv2","r");
       for (i=1; i<=l0; i++)
          {returnValue = fscanf(fp2,"%d",&l2[i]);}
       fclose(fp2);

       for (j=1; j<=l0; j++) {
i = 0;
             sprintf(command,"%d",l1[j]);
             sprintf(some,"_");
             for (k=1;k<=v2[i][0]-2; k++)
                {for (l=1;l<=numbrv-2; l++)
                    {chk=strcmp(namerv[i][v2[i][k]-1],namerv0[v20[l]-1]);
                     if (chk == 0)
                       {sprintf(file_chk,"%c",command[l-1]);
                        strcat(some,file_chk);
                        break;
                       }
                    }
                }
             if (spread){
                 sprintf(command,"cp x25s%s.ans y25_%ds.ans",some,l1[j]);
             }else{
                 sprintf(command,"cp x25%s.ans y25_%d.ans",some,l1[j]);
             }
             returnValue = system(command);

             if (vs[i] == 2)
               {
                  if (spread){
                      sprintf(some,"y25_%ds.ans",l1[j]);
                  }else{

                      sprintf(some,"y25_%d.ans",l1[j]);
                  }
                  xyswitch(some);
               }
          if (spread) {
            sprintf(command,"mv y25_%ds.ans Addpt.in",l1[j]);
          }else{
             sprintf(command,"mv y25_%d.ans Addpt.in",l1[j]);
          }
             returnValue = system(command);
             if (iptmm[i] == 1)
             {
                 AddPoint1(targ0[i],targ1[i],targ2[i]);
             } else {
                 AddPoint2(targ0[i],targ1[i],targ2[i]);

             }
             if (spread) {
             sprintf(command,"rm y25_%ds.plt",l1[j]);
             returnValue = system(command);
             sprintf(command,"cp Addpt.plt y25_%ds.plt",l1[j]);
         } else {
             sprintf(command,"rm y25_%d.plt",l1[j]);
             returnValue = system(command);
             sprintf(command,"cp Addpt.plt y25_%d.plt",l1[j]);
         }
         returnValue = system(command);
             sprintf(command,"mv Addpt.plt set%d",i+1);
             returnValue = system(command);

               if (spread) {
                    sprintf(command,"mv Addpt.in y25_%ds.ans",l1[j]);
               }else{
                    sprintf(command,"mv Addpt.in y25_%d.ans",l1[j]);
               }
              returnValue = system(command);
               if (vs[i] == 2) {
                   if (spread) {
                       sprintf(some,"y25_%ds.ans",l1[j]);
                   }else{
                       sprintf(some,"y25_%d.ans",l1[j]);
                   }
                   xyswitch(some);
               }
                if (spread){
                     sprintf(command,"mv Addpt.dat y25_%ds.dat",l1[j]);
                }else {
                     sprintf(command,"mv Addpt.dat y25_%d.dat",l1[j]);
                }
                returnValue = system(command);
                if (spread){
                    sprintf(command,"mv Addpt.plt0 y25_%ds.plt",l1[j]);
                }else{
                  sprintf(command,"mv Addpt.plt0 y25_%d.plt",l1[j]);
                }
             returnValue = system(command);
             Compare(numb);
       //   sprintf(command,"%s %d %d",comparename,numb,l2[j]);
         // system(command);
          fp=fopen("temp","r");
          returnValue = fscanf(fp,"%d",&comm[j]);
          fclose(fp);
          returnValue = system("rm temp");
          fprintf(fpp,"\n");
          fprintf(fp3,"  %d           ",j);
          fprintf(fpp,"   %d       ",j);
          sprintf(command,"%d",l2[j]);
          for (k=0;k<=numbrv-3; k++){
              fprintf(fp3,"%c ",command[k]);
              fprintf(fpp," %c  ",command[k]);
          }

          fprintf(fp3,"            %d\n",comm[j]);
          fprintf(fpp,"     %3d          ",comm[j]);
          sprintf(command,"mv Cprpt.out com%d",l1[j]);
          returnValue = system(command);
          sprintf(command,"mv Cprpt.out0 comm%d",l1[j]);
          returnValue = system(command);

i = 0;
             sprintf(command,"cp com%d commset",l1[j]);
             returnValue = system(command);

             sprintf(command,"mv y25_%d.dat dataset",l1[j]);
             returnValue = system(command);
         //    sprintf(command,"%s",commonname);
             Common();
          //   system(command);
              if (spread){
                   sprintf(command,"mv dataset y25_%ds.dat",l1[j]);
              }else{
                   sprintf(command,"mv dataset y25_%d.dat",l1[j]);
              }
             returnValue = system(command);
              if (spread){
                  sprintf(command,"mv ansset y25_%ds.com",l1[j]);

              }else{
                 sprintf(command,"mv ansset y25_%d.com",l1[j]);
              }
             returnValue =  system(command);
             returnValue = system("rm commset");

          sprintf(command,"rm com%d",l1[j]);
          returnValue = system(command);
          if (spread){
             sprintf(command,"cp y25_%ds.com set0",l1[j]);
          }else{
             sprintf(command,"cp y25_%d.com set0",l1[j]);
          }
          returnValue = system(command);
       //   sprintf(command,"%s %f",weight1name,w[0]);
       //   system(command);
           Weight1(w[0]);
          returnValue = system("rm set0");

      //    sprintf(command,"%s",weight2name);
     //     system(command);
          Weight2();
          sprintf(command,"mv min min%d",l1[j]);
          returnValue = system(command);
          sprintf(command,"mv max max%d",l1[j]);
          returnValue = system(command);
          returnValue = system("rm set1");
          sprintf(some,"ans");
          myfile = fopen("ans", "r");
          if (myfile){
             //file exists and can be opened
              fseek(myfile, 0 , SEEK_END);
              long fileSize = ftell(myfile);
             // close file when you're done
             fclose(myfile);
             if (fileSize > 0){
                 massort(comm[j],kprint,some);
             } else {
                 // zero length file
                 comm[j] = 0;
             }
          }else{
             //file doesn't exists or cannot be opened (es. you don't have access permission )
             comm[j] = 0;  // do not bother sorting
          }

       //   massort(comm[j],kprint,some);
          sprintf(command,"mv mins mins%d",l1[j]);
          returnValue = system(command);
          sprintf(command,"mv maxs maxs%d",l1[j]);
          returnValue = system(command);
          sprintf(command,"mv ans ans%d",l1[j]);
          returnValue = system(command);
          if (comm[j]==0){
             fprintf(fpp,"         (   N/A   )            (   N/A   )\n");
          } else {
             if (comm[j] < kprint)
               {l=comm[j];}
             else
               {l=kprint;}
             fp1=fopen("minsdat","r");
             fp2=fopen("maxsdat","r");
             returnValue = fscanf(fp1,"%f %f %f %f %f",&xx,&yy,&mm,&ss,&mmss);

             fprintf(fpp,"         (%.2f,%.2f)",xx,yy);                  // first line min sigma
             returnValue   = fscanf(fp2,"%f %f %f %f %f",&xx,&yy,&mm,&ss,&mmss);

             fprintf(fpp,"            (%.2f,%.2f)\n",xx,yy);     // first line max m/s
             if (l > 1){
                for (i=2;i<=l-1;i++){
                    returnValue = fscanf(fp1,"%f %f %f %f %f",&xx,&yy,&mm,&ss,&mmss);
          // sabina take away 6 spaces
                    fprintf(fpp,"                                      ");
                    for (k=1; k<=4*(numbrv-4); k++){
                        fprintf(fpp," ");
                    }
                    fprintf(fpp,"(%.2f,%.2f)",xx,yy);  // subsequent lines min sigma
                    returnValue   = fscanf(fp2,"%f %f %f %f %f",&xx,&yy,&mm,&ss,&mmss);

                    fprintf(fpp,"            (%.2f,%.2f)\n",xx,yy);  // subsequent lines max m/s
                }
                returnValue = fscanf(fp1,"%f %f %f %f %f",&xx,&yy,&mm,&ss,&mmss);
             // sabina take away 6 spaces
                fprintf(fpp,"                                      ");
                for (k=1; k<=4*(numbrv-4); k++){
                    fprintf(fpp," ");
                }

                fprintf(fpp,"(%.2f,%.2f)",xx,yy);      // last line min sigma
                returnValue   = fscanf(fp1,"%d",&k);

                fprintf(fpp,"  %2d%%",k);              // last line percent
                returnValue = fscanf(fp2,"%f %f %f %f %f",&xx,&yy,&mm,&ss,&mmss);

                fprintf(fpp,"       (%.2f,%.2f)",xx,yy);  // last line max m/s
                returnValue   = fscanf(fp2,"%d",&k);
                fprintf(fpp,"  %2d%%\n",k);           // last line percent
               }
             fclose(fp1);
             fclose(fp2);
            }
          returnValue   = system("rm minsdat");
          returnValue   = system("rm maxsdat");
         }
       fclose(fp3);
       break;
/* end switch numbrv, case default ( numbrv > 3 ) */
  }
/* end switch numbrv */

fp=fopen("OWRP","w");
fprintf(fp,"%d\n",numb);
fprintf(fp,"%d\n",numbrv);
fprintf(fp,"%s\n",ptx[0]);
fprintf(fp,"%s\n",pty[0]);
fprintf(fp,"%d\n",vs[0]);
for (i=0; i<=numbrv; i++)
   {fprintf(fp,"%d\n",v20[i]);}
for (i=1; i<=numbrv-2; i++)
   {fprintf(fp,"%s\n",namerv0[v20[i]-1]);}
for (i=1; i<=numbrv; i++)
   {fprintf(fp,"%s\n",namex[i]);}
if (numbrv == 2)
  {fprintf(fp,"%d\n",comm2);}
if (numbrv == 3){
    for (i=1; i<=5; i++){
       fprintf(fp,"%d\n",comm3[i]);
    }
}
if (numbrv > 3){
  fprintf(fp,"%d\n",l0);
   for (i=1; i<=l0; i++)
      {fprintf(fp,"%d       %d       %d\n",l1[i],l2[i],comm[i]);}
}
fclose(fp);
fprintf(fpp,"\n");
fprintf(fpp," -------------------------------------------------------------------------------------------------\n");
fprintf(fpp,"\n");
fclose(fpp);
if (!spread){
  fpp=fopen("Rpt2","w");
} else {
  fpp = fopen("Rpt4","w");
}
   switch (numbrv){
   case 2:
          sprintf(command,"cp ans Ans");
          returnValue = system(command);
          chk=comm2;

          d =ivector(1,chk);
          x =vector(1,chk);
          y =vector(1,chk);
          m =vector(1,chk);
          s =vector(1,chk);
          ms=vector(1,chk);

          fp=fopen("Ans","r");
          for (i=1;i<=chk;i++)
             {d[i]=i;
              returnValue = fscanf(fp,"%f %f %f %f %f",&x[i],&y[i],&m[i],&s[i],&ms[i]);
             }
          fclose(fp);

          hpsort(chk,s,d);

          fp1=fopen("Min","w");
          for (i=1;i<=chk;i++)
             {j=d[i];
              fprintf(fp1,"%.2f       %.2f       %.5f       ",x[j],y[j],m[j]);
              fprintf(fp1,"       %.5f       ",s[i]);
              fprintf(fp1,"       %.5f\n",ms[j]);
             }
          fclose(fp1);

          if (comm2 < maxNumberToPrint)  //sabina
            {l=comm2;}
          else
            {l= maxNumberToPrint;} // sabina

          fprintf(fpp," %d ORDERED solutions for small %s: \n",l, titleNameOne);

          fprintf(fpp," *************************************\n");
 //         fprintf(fpp,"\n");

          fprintf(fpp,"   solutions     at level               mean           %s       |mean|/%s\n",
                      titleNameOne, titleNameOne);

          if (vs[0] == 1)
          {
            fprintf(fpp,"  ( %s  %s )      \n",namex[v20[1]],namex[v20[2]]);
          }
          if (vs[0] == 2)
          {
            fprintf(fpp,"  ( %s  %s )      \n",namex[v20[2]],namex[v20[1]]);
          }
          fprintf(fpp,"\n");
          fp=fopen("Min","r");
          for (i=1;i<=l;i++){
            returnValue = fscanf(fp,"%f %f %f %f %f",&xx,&yy,&mm,&ss,&mmss);
            fprintf(fpp,"   %.2f  %.2f                        %8.5f        %8.5f         %8.5f\n",xx,yy,mm,ss,mmss);
          }
          fclose(fp);

          fprintf(fpp,"\n");
     //     fprintf(fpp,"\n");
     //     fprintf(fpp,"\n");

          fp=fopen("Ans","r");
          for (i=1;i<=chk;i++){
            d[i]=i;
            returnValue = fscanf(fp,"%f %f %f %f %f",&x[i],&y[i],&m[i],&s[i],&ms[i]);
            ms[i]=-ms[i];
          }
          fclose(fp);

          hpsort(chk,ms,d);

          fp1=fopen("Max","w");
          for (i=1;i<=chk;i++)
             {j=d[i];
              fprintf(fp1,"%.2f       %.2f       %.5f        %.5f       ",x[j],y[j],m[j],s[j]);
              fprintf(fp1,"       %.5f\n",-ms[i]);
             }
          fclose(fp1);

          fprintf(fpp," %d ORDERED solutions for large |mean|/%s: \n",l, titleNameOne);

          fprintf(fpp," ********************************************\n");
          fprintf(fpp,"   solutions     at level               mean            %s       |mean|/%s\n", titleNameOne, titleNameOne);
          if (vs[0] == 1){
             fprintf(fpp,"  ( %s  %s )      \n",namex[v20[1]],namex[v20[2]]);
          }
          if (vs[0] == 2){
             fprintf(fpp,"  ( %s  %s )      \n",namex[v20[2]],namex[v20[1]]);
          }

          fprintf(fpp,"\n");
          fp=fopen("Max","r");
          for (i=1;i<=l;i++){
             returnValue = fscanf(fp,"%f %f %f %f %f",&xx,&yy,&mm,&ss,&mmss);
              fprintf(fpp,"   %.2f  %.2f                         %8.5f        %8.5f         %8.5f\n",xx,yy,mm,ss,mmss);
          }
          fclose(fp);

          fprintf(fpp,"\n");
    //      fprintf(fpp,"\n");
    //      fprintf(fpp,"\n");

          free_ivector(d, 1);
          free_vector(x, 1);
          free_vector(y, 1);
          free_vector(m, 1);
          free_vector(s, 1);
          free_vector(ms,1);

          break;
      case 3:
          fp=fopen("Ans","w");
          fclose(fp);
          for (k1=1; k1<=5; k1++)
            {sprintf(command,"cp ans%d temp",k1);
             returnValue = system(command);
             fp=fopen("temp","r");
             i=0;
             while (!feof(fp))
               {returnValue = fscanf(fp,"%f %f %f %f %f",&xx,&yy,&mm,&ss,&mmss);
                i++;
               }
             chk=i-1;
             fclose(fp);

             fp=fopen("Ans","a");
             fp1=fopen("temp","r");
             for (i=0; i<=chk-1; i++)
                {returnValue = fscanf(fp1,"%f %f %f %f %f",&xx,&yy,&mm,&ss,&mmss);
                 fprintf(fp,"%d       %.2f       %.2f       %.5f    %.5f    %.5f\n",k1,xx,yy,mm,ss,mmss);
                }
             fclose(fp1);
             fclose(fp);

             returnValue = system("rm temp");
            }
          fp=fopen("Ans","r");
          i=0;
          while (!feof(fp))
            {returnValue = fscanf(fp,"%d %f %f %f %f %f",&k1,&xx,&yy,&mm,&ss,&mmss);
             i++;
            }
          chk=i-1;
          fclose(fp);

          p1=ivector(1,chk);
          d =ivector(1,chk);
          x =vector(1,chk);
          y =vector(1,chk);
          m =vector(1,chk);
          s =vector(1,chk);
          ms=vector(1,chk);

          fp=fopen("Ans","r");
          for (i=1;i<=chk;i++)
             {d[i]=i;
              returnValue = fscanf(fp,"%d %f %f %f %f %f",&p1[i],&x[i],&y[i],&m[i],&s[i],&ms[i]);
             }
          fclose(fp);

          hpsort(chk,s,d);

          fp1=fopen("Min","w");
          for (i=1;i<=chk;i++)
             {j=d[i];
              fprintf(fp1,"%d       %.2f       %.2f       %.5f       ",p1[j],x[j],y[j],m[j]);
              fprintf(fp1,"       %.5f       ",s[i]);
              fprintf(fp1,"       %.5f\n",ms[j]);
             }
          fclose(fp1);

          if (comm3[1]+comm3[2]+comm3[3]+comm3[4]+comm3[5] < maxNumberToPrint)  // sabina solutions to print
            {l=comm3[1]+comm3[2]+comm3[3]+comm3[4]+comm3[5];}
          else
            {l=maxNumberToPrint;}

          fprintf(fpp," %d ORDERED solutions for small %s: \n",l, titleNameOne);

          fprintf(fpp," *************************************\n");
   //       fprintf(fpp,"\n");

          fprintf(fpp,"   solutions     at level               mean           %s        |mean|/%s\n", titleNameOne, titleNameOne);

          if (vs[0] == 1) {
             fprintf(fpp,"  ( %s  %s )    %s\n",namex[v20[2]],namex[v20[3]],namex[v20[1]]);
          }
          if (vs[0] == 2){
              fprintf(fpp,"  ( %s  %s )    %s\n",namex[v20[3]],namex[v20[2]],namex[v20[1]]);
          }

          fprintf(fpp,"\n");
          fp=fopen("Min","r");
          for (i=1;i<=l;i++){
             returnValue = fscanf(fp,"%d %f %f %f %f %f",&k1,&xx,&yy,&mm,&ss,&mmss);
             fprintf(fpp,"   %.2f  %.2f         %d              %8.5f        %8.5f         %8.5f\n",xx,yy,k1,mm,ss,mmss);
           }
          fclose(fp);
          fprintf(fpp,"\n");
     //     fprintf(fpp,"\n");
     //     fprintf(fpp,"\n");

          fp=fopen("Ans","r");
          for (i=1;i<=chk;i++){
             d[i]=i;
             returnValue = fscanf(fp,"%d %f %f %f %f %f",&p1[i],&x[i],&y[i],&m[i],&s[i],&ms[i]);
             ms[i]=-ms[i];
          }
          fclose(fp);

          hpsort(chk,ms,d);

          fp1=fopen("Max","w");
          for (i=1;i<=chk;i++){
              j=d[i];
              fprintf(fp1,"%d       %.2f       %.2f       %.5f        %.5f       ",p1[j],x[j],y[j],m[j],s[j]);
              fprintf(fp1,"       %.5f\n",-ms[i]);
          }
          fclose(fp1);

          fprintf(fpp," %d ORDERED solutions for large |mean|/%s: \n",l, titleNameOne);

          fprintf(fpp," ********************************************\n");

          fprintf(fpp,"   solutions     at level               mean           %s       |mean|/%s\n", titleNameOne, titleNameOne);

          if (vs[0] == 1){
             fprintf(fpp,"  ( %s  %s )    %s\n",namex[v20[2]],namex[v20[3]],namex[v20[1]]);
          }
          if (vs[0] == 2){
             fprintf(fpp,"  ( %s  %s )    %s\n",namex[v20[3]],namex[v20[2]],namex[v20[1]]);
          }

          fprintf(fpp,"\n");
          fp=fopen("Max","r");
          for (i=1;i<=l;i++){
             returnValue = fscanf(fp,"%d %f %f %f %f %f",&k1,&xx,&yy,&mm,&ss,&mmss);
             fprintf(fpp,"   %.2f  %.2f         %d              %8.5f        %8.5f         %8.5f\n",xx,yy,k1,mm,ss,mmss);
          }
          fclose(fp);

          fprintf(fpp,"\n");
    //      fprintf(fpp,"\n");
    //      fprintf(fpp,"\n");

          free_ivector(p1,1);
          free_ivector(d, 1);
          free_vector(x, 1);
          free_vector(y, 1);
          free_vector(m, 1);
          free_vector(s, 1);
          free_vector(ms,1);

          break;
      default:
          fp=fopen("Ans","w");
          fclose(fp);
          for (j=1; j<=l0; j++){
             sprintf(command,"cp ans%d temp",l1[j]);
             returnValue = system(command);
             fp=fopen("temp","r");
             i=0;
             while (!feof(fp)){
               returnValue = fscanf(fp,"%f %f %f %f %f",&xx,&yy,&mm,&ss,&mmss);
               i++;
              }
             chk=i-1;
             fclose(fp);

             fp=fopen("Ans","a");
             fp1=fopen("temp","r");
             for (i=0; i<=chk-1; i++){
                returnValue = fscanf(fp1,"%f %f %f %f %f",&xx,&yy,&mm,&ss,&mmss);
                fprintf(fp,"%d       %.2f       %.2f       %.5f    %.5f    %.5f\n",j,xx,yy,mm,ss,mmss);
             }
             fclose(fp1);
             fclose(fp);

             returnValue = system("rm temp");
            }
          fp=fopen("Ans","r");
          i=0;
          while (!feof(fp)){
            returnValue = fscanf(fp,"%d %f %f %f %f %f",&j,&xx,&yy,&mm,&ss,&mmss);
             i++;
          }
          chk=i-1;
          fclose(fp);

          p1=ivector(1,chk);
          d =ivector(1,chk);
          x =vector(1,chk);
          y =vector(1,chk);
          m =vector(1,chk);
          s =vector(1,chk);
          ms=vector(1,chk);

          fp=fopen("Ans","r");
          for (i=1;i<=chk;i++){
              d[i]=i;
              returnValue = fscanf(fp,"%d %f %f %f %f %f",&p1[i],&x[i],&y[i],&m[i],&s[i],&ms[i]);
          }
          fclose(fp);

          hpsort(chk,s,d);

          fp1=fopen("Min","w");
          for (i=1;i<=chk;i++){
              j=d[i];
              fprintf(fp1,"%d       %.2f       %.2f       %.5f       ",p1[j],x[j],y[j],m[j]);
              fprintf(fp1,"       %.5f       ",s[i]);
              fprintf(fp1,"       %.5f\n",ms[j]);
          }
          fclose(fp1);

          l=0;
          for (i=1;i<=l0;i++)
            {l=l+comm[i];}
          if (l > maxNumberToPrint)
            {l= maxNumberToPrint;}

          fprintf(fpp," %d ORDERED solutions for small %s: \n",l, titleNameOne);

          fprintf(fpp," *************************************\n");

     //     fprintf(fpp,"\n");

          fprintf(fpp,"   solutions        ");
          for (i=1; i<=2*(numbrv-4)-1; i++){
              fprintf(fpp,"*");
          }
          if (2*(numbrv-4)-1 == -1){
             fprintf(fpp,"at level");
          }  else {
             fprintf(fpp," at level ");
          }
          for (i=1; i<=2*(numbrv-4); i++){
              fprintf(fpp,"*");
          }

          fprintf(fpp,"         mean            %s       |mean|/%s\n", titleNameOne,titleNameOne);

          if (vs[0] == 1){
             fprintf(fpp,"  ( %s  %s )      ",namex[v20[numbrv-1]],namex[v20[numbrv]]);
             for (i=1; i<=numbrv-2; i++){
                 fprintf(fpp,"%s ",namex[v20[i]]);
              }
          }
          if (vs[0] == 2){
             fprintf(fpp,"  ( %s  %s )      ",namex[v20[numbrv]],namex[v20[numbrv-1]]);
             for (i=1; i<=numbrv-2; i++){
                 fprintf(fpp,"%s ",namex[v20[i]]);
             }
          }

    //      fprintf(fpp,"\n");
          fprintf(fpp,"\n");
          fp=fopen("Min","r");
           for (i=1;i<=l;i++){
             returnValue = fscanf(fp,"%d %f %f %f %f %f",&j,&xx,&yy,&mm,&ss,&mmss);
             fprintf(fpp,"   %.2f  %.2f       ",xx,yy);
             sprintf(command,"%d",l2[j]);
             for (k=0;k<=numbrv-3; k++){
                   fprintf(fpp," %c  ",command[k]);
              }
              fprintf(fpp,"        %8.5f        %8.5f         %8.5f\n",mm,ss,mmss);
           }
          fclose(fp);

          fprintf(fpp,"\n");
   //       fprintf(fpp,"\n");
   //       fprintf(fpp,"\n");

          fp=fopen("Ans","r");
          for (i=1;i<=chk;i++){
              d[i]=i;
              returnValue = fscanf(fp,"%d %f %f %f %f %f",&p1[i],&x[i],&y[i],&m[i],&s[i],&ms[i]);
              ms[i]=-ms[i];
          }
          fclose(fp);

          hpsort(chk,ms,d);

          fp1=fopen("Max","w");
          for (i=1;i<=chk;i++){
              j=d[i];
              fprintf(fp1,"%d       %.2f       %.2f       %.5f        %.5f       ",p1[j],x[j],y[j],m[j],s[j]);
              fprintf(fp1,"       %.5f\n",-ms[i]);
             }
          fclose(fp1);

          fprintf(fpp," %d ORDERED solutions for large |mean|/%s: \n",l, titleNameOne);


          fprintf(fpp," ********************************************\n");
          fprintf(fpp,"   solutions        ");
          for (i=1; i<=2*(numbrv-4)-1; i++){
              fprintf(fpp,"*");
          }
          if (2*(numbrv-4)-1 == -1){
             fprintf(fpp,"at level");
          } else {
             fprintf(fpp," at level ");
          }
          for (i=1; i<=2*(numbrv-4); i++){
              fprintf(fpp,"*");
          }

          fprintf(fpp,"         mean            %s       |mean|/%s\n", titleNameOne, titleNameOne);

          if (vs[0] == 1){
             fprintf(fpp,"  ( %s  %s )      ",namex[v20[numbrv-1]],namex[v20[numbrv]]);
             for (i=1; i<=numbrv-2; i++){
                fprintf(fpp,"%s ",namex[v20[i]]);
             }
          }
          if (vs[0] == 2){
             fprintf(fpp,"  ( %s  %s )      ",namex[v20[numbrv]],namex[v20[numbrv-1]]);
             for (i=1; i<=numbrv-2; i++){
                 fprintf(fpp,"%s ",namex[v20[i]]);
             }
          }
          fprintf(fpp,"\n");
    //      fprintf(fpp,"\n");
          fp=fopen("Max","r");
          for (i=1;i<=l;i++){
             returnValue = fscanf(fp,"%d %f %f %f %f %f",&j,&xx,&yy,&mm,&ss,&mmss);
             fprintf(fpp,"   %.2f  %.2f       ",xx,yy);
             sprintf(command,"%d",l2[j]);
             for (k=0;k<=numbrv-3; k++) {
                  fprintf(fpp," %c  ",command[k]);
              }
              fprintf(fpp,"        %8.5f        %8.5f         %8.5f\n",mm,ss,mmss);
          }
          fclose(fp);
          fprintf(fpp,"\n");
   //       fprintf(fpp,"\n");
   //       fprintf(fpp,"\n");

          free_ivector(p1,1);
          free_ivector(d, 1);
          free_vector(x, 1);
          free_vector(y, 1);
          free_vector(m, 1);
          free_vector(s, 1);
          free_vector(ms,1);

          break;
   }
   // add lines to fpp

   fclose(fpp);
// printf(" *** End of results summary. The window now shows the expanded OW for your selected id #.\n");
s3:
  if ( numbrv != 2 )
    {
         fp1=fopen("case.id","r");
         returnValue = fscanf(fp1,"%d\n",&chk1);
         fclose(fp1);
    }

  switch (numbrv)
     {case 2:
          sprintf(command,"cp %s plot.g",plotParmname);
          returnValue = system(command);
          fp=fopen("plot.g","a");
          fprintf(fp,"\n@    string def \"Date: %s\" ",date);

    if ( iptmm[0] == 1 ) {
          fprintf(fp,"\n@   title \"Operating Window [ Method used : TAVA ]\" ");
                         }
    else {
        if ( lvv == 0 ) {
          fprintf(fp,"\n@    title \"Operating Window [ Method used : Direct cmpt. sigma ]\" ");
        } else {
          if ( mc == 1 ) {
               sprintf (path, "(CC Path)");
               fprintf(fp,"\n@    title \"Operating Window \" ");
          } else {
               sprintf (path, "(FF Ph)");
                fprintf(fp,"\n@    title \"Operating Window [ Method used : Direct cmpt. sigma (Mixed - %d level analysis)]\" ",lvv);
                }
             }
         }

    switch ( targ0[0] ) {
/* start switch 1 : 1 targ0[0], z > ? */
    case 1:
          fprintf(fp,"\n@    subtitle \"%s  %s  Run %s ( constraint : z > %g )\" ", path, name, runno, targ1[0]);
    break;
/* start switch 2 : 2 targ0[0], z < ? */
    case 2:
          fprintf(fp,"\n@    subtitle \"%s  %s  Run %s ( constraint : z < %g )\" ", path, name, runno, targ1[0]);
    break;
/* start switch 3 : 3 targ0[0], ? > z > ? */
    case 3:
          fprintf(fp,"\n@    subtitle \"%s  %s  Run %s ( constraint : %g < z < %g )\" ", path, name,
                             runno,targ1[0]-targ2[0],targ1[0]+targ2[0]);
    break;
/* start switch 4 : 4 targ0[0], ? > zmean > ? */
    case 4:
          fprintf(fp,"\n@    subtitle \"%s %s Run %s ( constraint : %g < zmean < %g )\" ", path, name,
                             runno,targ1[0]-targ2[0],targ1[0]+targ2[0]);
    break;
                     }
/*- end switch targ0[0] -*/

          fprintf(fp,"\n@    xaxis  label \"%s (level)\" ",ptx[0]);
          fprintf(fp,"\n@    yaxis  label \"%s (level)\" ",pty[0]);
          fprintf(fp,"\n");
          fclose(fp);

/*  fix files for xmgrace */

          fp3=fopen(plotFileName, "w");
          fprintf (fp3, "@target G0.S0 \n@type xy \n");
          fclose(fp3);

          sprintf(command, "cat comm >> %s", plotFileName);
          returnValue = system(command);

          fp3=fopen(plotFileName, "a");
          fprintf (fp3, "@target G0.S1 \n@type xy \n");
          fclose(fp3);

          sprintf(command, "cat min >> %s", plotFileName);
          returnValue = system(command);

          fp3=fopen(plotFileName, "a");

          fprintf (fp3, "@target G0.S2 \n@type xy \n");
          fclose(fp3);

          sprintf(command, "cat max >> %s", plotFileName );
          returnValue = system(command);

          fp3=fopen(plotFileName, "a");
          fprintf (fp3, "@target G0.S3 \n@type xy \n");
          fclose(fp3);

          sprintf(command, "cat mins >> %s", plotFileName );
          returnValue = system(command);

          fp3=fopen(plotFileName, "a");
          fprintf (fp3, "@target G0.S4 \n@type xy \n");
          fclose(fp3);

          sprintf(command, "cat maxs >> %s", plotFileName );
          returnValue = system(command);

          fp3=fopen(plotFileName, "a");
          fprintf (fp3, "@target G0.S5 \n@type xy \n");
          fclose(fp3);

          if (spread) {
              sprintf(command, "cat x25s.plt >> %s", plotFileName );
          } else {
              sprintf(command, "cat x25.plt >> %s", plotFileName );

          }
          returnValue = system(command);
          sprintf(command, "cat plot.g > %s", myplotdat);
          returnValue = system(command);
          sprintf(command, "cat %s >> %s", plotFileName, myplotdat);
          returnValue = system(command);

          sprintf(command,"xmgrace -hardcopy -hdevice PostScript -printfile %s %s",  myplotprnt, myplotdat );

          returnValue =  system(command);
          sprintf(command,"xmgrace -hardcopy -hdevice JPEG -printfile %s %s",  myplotjpeg, myplotdat );

          returnValue = system(command);

   //       system("rm plot.g");
 //         system("rm dmp");
 //         printf("\n");
          break;
      case 3:
          sprintf(command,"cp %s plot.g", plotParmname);
          returnValue = system(command);
          fp=fopen("plot.g","a");
          fprintf(fp,"\n@    string def \"Date: %s\" ",date);

    fprintf(fp,"\n@with string");
    fprintf(fp,"\n@    string on");
    fprintf(fp,"\n@    string loctype view");
    fprintf(fp,"\n@    string 0.95, 0.475");
    fprintf(fp,"\n@    string linewidth 1");
    fprintf(fp,"\n@    string color 1");
    fprintf(fp,"\n@    string rot 0");
    fprintf(fp,"\n@    string font 4");
    fprintf(fp,"\n@    string just 0");
    fprintf(fp,"\n@    string char size 0.6");
    fprintf(fp,"\n@    string def \"Fixed RV :\"");

    fprintf(fp,"\n@with string");
    fprintf(fp,"\n@    string on");
    fprintf(fp,"\n@    string loctype view");
    fprintf(fp,"\n@    string 1.00, 0.45");
    fprintf(fp,"\n@    string linewidth 1");
    fprintf(fp,"\n@    string color 1");
    fprintf(fp,"\n@    string rot 0");
    fprintf(fp,"\n@    string font 4");
    fprintf(fp,"\n@    string just 0");
    fprintf(fp,"\n@    string char size 0.6");
    fprintf(fp,"\n@    string def \" %s = level %d \"",namerv0[v20[1]-1],chk1);

    if ( iptmm[0] == 1 ) {
          fprintf(fp,"\n@    title \"Operating Window [ Method used : TAVA ]\" ");
                         }
    else {
        if ( lvv == 0 ) {
          fprintf(fp,"\n@    title \"Operating Window [ Method used : Direct cmpt. sigma ]\" ");
                        }
        else {
           if ( mc == 1 ) {
    sprintf (path, "(CC Path)");
    fprintf(fp,"\n@    title \"Operating Window \" ");
                          }
           else {
    sprintf (path, "(FF Path)");
    fprintf(fp,"\n@    title \"Operating Window \" ");
               }
            }
         }

    switch ( targ0[0] ) {
/* start switch 1 : 1 targ0[0], z > ? */
    case 1:
          fprintf(fp,"\n@    subtitle \"%s  %s  Run %s ( constraint : z > %g )\" ", path, name, runno,targ1[0]);
    break;
/* start switch 2 : 2 targ0[0], z < ? */
    case 2:
          fprintf(fp,"\n@    subtitle \"%s  %s  Run %s ( constraint : z < %g )\" ", path ,name, runno,targ1[0]);
    break;
/* start switch 3 : 3 targ0[0], ? > z > ? */
    case 3:
          fprintf(fp,"\n@    subtitle \"%s  %s  Run %s ( constraint : %g < z < %g )\" ", path ,name,
                             runno,targ1[0]-targ2[0],targ1[0]+targ2[0]);
    break;
/* start switch 4 : 4 targ0[0], ? > zmean > ? */
    case 4:
          fprintf(fp,"\n@    subtitle \"%s  %s  Run %s ( constraint : %g < zmean < %g )\" ", path ,name,
                             runno,targ1[0]-targ2[0],targ1[0]+targ2[0]);
    break;
                     }
/*- end switch targ0[0] -*/

          fprintf(fp,"\n@    xaxis  label \"%s (level)\" ",ptx[0]);
          fprintf(fp,"\n@    yaxis  label \"%s (level)\" ",pty[0]);
          fprintf(fp,"\n");
          fclose(fp);

/*  fix files for xmgrace */

          fp3=fopen(plotFileName, "w");
          fprintf (fp3, "@target G0.S0 \n@type xy \n");
          fclose(fp3);
          sprintf(command, "cat comm%d >> %s", chk1, plotFileName);
          returnValue = system(command);
          fp3=fopen(plotFileName, "a");
          fprintf (fp3, "@target G0.S1 \n@type xy \n");
          fclose(fp3);
          sprintf(command, "cat min%d >> %s", chk1, plotFileName);
          returnValue = system(command);
          fp3=fopen(plotFileName, "a");
          fprintf (fp3, "@target G0.S2 \n@type xy \n");
          fclose(fp3);
          sprintf(command, "cat max%d >> %s", chk1, plotFileName);
          returnValue = system(command);
          fp3=fopen(plotFileName, "a");
          fprintf (fp3, "@target G0.S3 \n@type xy \n");
          fclose(fp3);
          sprintf(command, "cat mins%d >> %s", chk1, plotFileName);
          returnValue = system(command);
          fp3=fopen(plotFileName, "a");
          fprintf (fp3, "@target G0.S4 \n@type xy \n");
          fclose(fp3);
          sprintf(command, "cat maxs%d >> %s", chk1, plotFileName );
          returnValue = system(command);
          fp3=fopen(plotFileName, "a");
          fprintf (fp3, "@target G0.S5 \n@type xy \n");
          fclose(fp3);
          sprintf(command, "cat x25_%d.plt >> %s", chk1, plotFileName);
          returnValue = system(command);
          sprintf(command, "cat plot.g > %s", myplotdat);
          returnValue = system(command);
          sprintf(command, "cat %s >> %s", plotFileName, myplotdat);
          returnValue = system(command);

          sprintf(command,"xmgrace -hardcopy -hdevice PostScript -printfile %s %s",  myplotprnt, myplotdat );

          returnValue = system(command);
          sprintf(command,"xmgrace -hardcopy -hdevice JPEG -printfile %s %s",  myplotjpeg, myplotdat );

          returnValue = system(command);
 //         system("rm plot.g");
 //         system("rm dmp");
 //         printf("\n");
          break;
      default:

          sprintf(command,"cp %s plot.g",plotParmname);
          returnValue = system(command);
          fp=fopen("plot.g","a");
          fprintf(fp,"\n@    string def \"Date: %s\" ",date);

    fprintf(fp,"\n@with string");
    fprintf(fp,"\n@   string on\n");
    fprintf(fp,"\n@   string loctype view");
    fprintf(fp,"\n@    string 0.95, 0.475");
    fprintf(fp,"\n@    string linewidth 1");
    fprintf(fp,"\n@    string color 1");
    fprintf(fp,"\n@    string rot 0");
    fprintf(fp,"\n@    string font 4");
    fprintf(fp,"\n@    string just 0");
    fprintf(fp,"\n@    string char size 0.6");
    fprintf(fp,"\n@    string def \"Fixed RV :\"");
      ylo = 0.45;
          sprintf(command,"%d",l2[chk1]);
      for ( i = 0; i <= numbrv-3; i++) {
    fprintf(fp,"\n@with string");
    fprintf(fp,"\n@    string on");
    fprintf(fp,"\n@    string loctype view");
    fprintf(fp,"\n@    string 1.0, %.3f",ylo);
    fprintf(fp,"\n@    string linewidth 1");
    fprintf(fp,"\n@    string color 1");
    fprintf(fp,"\n@    string rot 0");
    fprintf(fp,"\n@    string font 4");
    fprintf(fp,"\n@    string just 0");
    fprintf(fp,"\n@    string char size 0.6");
    fprintf(fp,"\n@    string def \" %s = level %c \"",namerv0[v20[i+1]-1],command[i]);
    ylo = ylo - 0.025;
                                        }

    if ( iptmm[0] == 1 ) {
          fprintf(fp,"\n@    title \"Operating Window [ Method used : TAVA ]\" ");
                         }
    else {
        if ( lvv == 0 ) {
          fprintf(fp,"\n@    title \"Operating Window [ Method used : Direct cmpt. sigma ]\" ");
                        }
       else {
           if ( mc == 1 ) {
 sprintf (path, "(CC Path)");
 fprintf(fp,"\n@    title \"Operating Window \" ");
                         }
           else {
 sprintf (path, "(FF Path)");
 fprintf(fp,"\n@    title \"Operating Window \" ");
                }
             }
         }
/* printf(" targ0[0] = %d \n",targ0[0]); */
    switch ( targ0[0] ) {
/* start switch 1 : 1 targ0[0], z > ? */
    case 1:
          fprintf(fp,"\n@    subtitle \"%s  %s  Run %s ( constraint : z > %g )\" ", path,name, runno, targ1[0]);
    break;
/* start switch 2 : 2 targ0[0], z < ? */
    case 2:
          fprintf(fp,"\n@    subtitle \"%s  %s  Run %s ( constraint : z < %g )\" ", path,name, runno, targ1[0]);
    break;
/* start switch 3 : 3 targ0[0], ? > z > ? */
    case 3:
          fprintf(fp,"\n@    subtitle \"%s  %s  Run %s ( constraint : %g < z < %g )\" ", path,name,
                             runno,targ1[0]-targ2[0],targ1[0]+targ2[0]);
    break;
/* start switch 4 : 4 targ0[0], ? > zmean > ? */
    case 4:
          fprintf(fp,"\n@    subtitle \"%s  %s  Run %s ( constraint : %g < zmean < %g )\" ", path,name,
                             runno,targ1[0]-targ2[0],targ1[0]+targ2[0]);
    break;
                     }
/*- end switch targ0[0] -*/

          fprintf(fp,"\n@    xaxis  label \"%s (level)\" ",ptx[0]);
          fprintf(fp,"\n@    yaxis  label \"%s (level)\" ",pty[0]);
          fprintf(fp,"\n");
          fclose(fp);

/*  fix files for xmgrace */
          fp3=fopen(plotFileName, "w");
          fprintf (fp3, "@target G0.S0 \n@type xy \n");
          fclose(fp3);
          sprintf(command, "cat comm%d >> %s", l1[chk1], plotFileName);
          returnValue = system(command);
          fp3=fopen(plotFileName, "a");
          fprintf (fp3, "@target G0.S1 \n@type xy \n");
          fclose(fp3);
          sprintf(command, "cat min%d >> %s", l1[chk1], plotFileName);
          returnValue = system(command);
          fp3=fopen(plotFileName, "a");
          fprintf (fp3, "@target G0.S2 \n@type xy \n");
          fclose(fp3);
          sprintf(command, "cat max%d >> %s", l1[chk1], plotFileName);
          returnValue = system(command);
          fp3=fopen(plotFileName, "a");
          fprintf (fp3, "@target G0.S3 \n@type xy \n");
          fclose(fp3);
          sprintf(command, "cat mins%d >> %s", l1[chk1], plotFileName);
          returnValue = system(command);
          fp3=fopen(plotFileName, "a");
          fprintf (fp3, "@target G0.S4 \n@type xy \n");
          fclose(fp3);
          sprintf(command, "cat maxs%d >> %s", l1[chk1], plotFileName);
          returnValue = system(command);
          fp3=fopen(plotFileName, "a");
          fprintf (fp3, "@target G0.S5 \n@type xy \n");
          fclose(fp3);
          sprintf(command, "cat y25_%d.plt >> %s", l1[chk1], plotFileName);
          returnValue = system(command);

          sprintf(command, "cat plot.g > %s", myplotdat);
          returnValue = system(command);
          sprintf(command, "cat %s >> %s", plotFileName, myplotdat);
          returnValue = system(command);

          sprintf(command,"xmgrace -hardcopy -hdevice PostScript -printfile %s %s",  myplotprnt, myplotdat );
          returnValue = system(command);
          sprintf(command,"xmgrace -hardcopy -hdevice JPEG -printfile %s %s",  myplotjpeg, myplotdat );
          returnValue = system(command);



        //  system("rm plot.g");
//          system("rm dmp");
 //         printf("\n");
          break;

     }
    if ( numbrv != 2 ) {
         fp1=fopen("case.id","w");
         fprintf(fp1,"%d\n",chk1);
         fclose(fp1);
    }

    return (0);
}

/***********************************************************************************************/


#if defined(__STDC__) || defined(ANSI) || defined(NRANSI) /* ANSI */

#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>
#define NR_END 1
#define FREE_ARG char*

void nrerror(char error_text[])
/* Numerical Recipes standard error handler */
{
    fprintf(stderr,"Numerical Recipes run-time error...\n");
    fprintf(stderr,"%s\n",error_text);
    fprintf(stderr,"...now exiting to system...\n");
    exit(1);
}

float *vector(long nl, long nh)
/* allocate a float vector with subscript range v[nl..nh] */
{
    float *v;

    v=(float *)malloc((size_t) ((nh-nl+1+NR_END)*sizeof(float)));
    if (!v) nrerror("allocation failure in vector()");
    return v-nl+NR_END;
}

int *ivector(long nl, long nh)
/* allocate an int vector with subscript range v[nl..nh] */
{
    int *v;

    v=(int *)malloc((size_t) ((nh-nl+1+NR_END)*sizeof(int)));
    if (!v) nrerror("allocation failure in ivector()");
    return v-nl+NR_END;
}

void free_vector(float *v, long nl)
/* free a float vector allocated with vector() */
{
    free((FREE_ARG) (v+nl-NR_END));
}

void free_ivector(int *v, long nl)
/* free an int vector allocated with ivector() */
{
    free((FREE_ARG) (v+nl-NR_END));
}


#else /* ANSI */
/* traditional - K&R */

#include <stdio.h>
#define NR_END 1
#define FREE_ARG char*

void nrerror(char error_text[])
/* Numerical Recipes standard error handler */
{
    void exit();

    fprintf(stderr,"Numerical Recipes run-time error...\n");
    fprintf(stderr,"%s\n",error_text);
    fprintf(stderr,"...now exiting to system...\n");
    exit(1);
}

float *vector(long nl, long nh)
/* allocate a float vector with subscript range v[nl..nh] */
{
    float *v;

    v=(float *)malloc((unsigned int) ((nh-nl+1+NR_END)*sizeof(float)));
    if (!v) nrerror("allocation failure in vector()");
    return v-nl+NR_END;
}

int *ivector(long nl, long nh)
/* allocate an int vector with subscript range v[nl..nh] */
{
    int *v;

    v=(int *)malloc((unsigned int) ((nh-nl+1+NR_END)*sizeof(int)));
    if (!v) nrerror("allocation failure in ivector()");
    return v-nl+NR_END;
}

void free_vector(float *v, long nl)
/* free a float vector allocated with vector() */
{
    free((FREE_ARG) (v+nl-NR_END));
}

void free_ivector(int *v, long nl)
/* free an int vector allocated with ivector() */
{
    free((FREE_ARG) (v+nl-NR_END));
}


#endif /* ANSI */

/**********************************************************************************************/

void hpsort(unsigned long n, float ra[], int id[])
{
    unsigned long i,ir,j,l;
    float rra;
    int iid;

    if (n < 2) return;
    l=(n >> 1)+1;
    ir=n;
    for (;;) {
        if (l > 1) {
            rra=ra[--l];
            iid=id[l];
        } else {
            rra=ra[ir];
            ra[ir]=ra[1];
            iid=id[ir];
            id[ir]=id[1];
            if (--ir == 1) {
                ra[1]=rra;
                id[1]=iid;
                break;
            }
        }
        i=l;
        j=l+l;
        while (j <= ir) {
            if (j < ir && ra[j] < ra[j+1]) j++;
            if (rra < ra[j]) {
                ra[i]=ra[j];
                id[i]=id[j];
                i=j;
                j <<= 1;
            } else j=ir+1;
        }
        ra[i]=rra;
        id[i]=iid;
    }
}
/* (C) Copr. 1986-92 Numerical Recipes Software V*!%#(1). */

/**********************************************************************************************/

void xyswitch(char filename[200])
{
   int i,j,x[25],y[25];
   float m[25],s[25],zmin[25],zmax[25];
   char command[200];
   FILE *fp1,*fp2;

   int returnValue;
   returnValue = 0;
   returnValue++;
   sprintf(command,"mv %s filein",filename);
   returnValue = system(command);
   fp1=fopen("filein","r");
   fp2=fopen("fileout","w");
   for (i=0; i<=24; i++)
      {returnValue = fscanf(fp1,"%d %d %f %f %f %f",&x[i],&y[i],&m[i],&s[i],&zmin[i],&zmax[i]);
      }
   for (i=0; i<=4; i++)
      {for (j=0; j<=4; j++)
          {fprintf(fp2,"   %d  %d  %10.5f %10.5f %10.5f %10.5f \n",y[5*j+i],x[5*j+i],m[5*j+i],s[5*j+i],zmin[5*j+i],zmax[5*j+i]);
          }
      }
   fclose(fp1);
   fclose(fp2);
   sprintf(command,"mv fileout %s",filename);
   returnValue = system(command);
   returnValue = system("rm filein");
}

/**********************************************************************************************/

void massort(int n, int k, char filename[256])
{
   int i,j,l,*d;
   float *x,*y,*m,*s,*ms;
   char command[300];
   FILE *fp,*fp1;
   int returnValue;
   unsigned long theLongInt;
   returnValue = 0;
   returnValue++;
   theLongInt = (unsigned long)n;
   d =ivector(1,n);
   x =vector(1,n);
   y =vector(1,n);
   m =vector(1,n);
   s =vector(1,n);
   ms=vector(1,n);

   if (n==0)
     {fp=fopen("mins","w");
      fprintf(fp,"none\n");
      fprintf(fp,"0       0");
      fclose(fp);
      fp=fopen("minsdat","w");
      fclose(fp);

      fp=fopen("maxs","w");
      fprintf(fp,"none\n");
      fprintf(fp,"0       0");
      fclose(fp);
      fp=fopen("maxsdat","w");
      fclose(fp);
      goto s1;
     }

   sprintf(command,"mv %s filein",filename);
   returnValue = system(command);
   fp=fopen("filein","r");
   for (i=1;i<=n;i++)
      {d[i]=i;
       returnValue = fscanf(fp,"%f %f %f %f %f",&x[i],&y[i],&m[i],&s[i],&ms[i]);
      }
   fclose(fp);

   hpsort(theLongInt,s,d);

   fp=fopen("minsdat","w");
   fp1=fopen("mins","w");
   if (n < k)
     {l=n;}
   else
     {l=k;}
   for (i=1;i<=l;i++)
      {j=d[i];
       fprintf(fp,"%.2f       %.2f       %.5f",x[j],y[j],m[j]);
       fprintf(fp,"       %.5f       ",s[i]);
       fprintf(fp,"       %.5f\n",ms[j]);
       fprintf(fp1,"%.2f       %.2f\n",x[j],y[j]);
      }
   fprintf(fp,"%.0f\n",100.0*(s[l]-s[1])/s[1]);
   fclose(fp);
   fclose(fp1);

   fp=fopen("filein","r");
   for (i=1;i<=n;i++)
      {d[i]=i;
       returnValue = fscanf(fp,"%f %f %f %f %f",&x[i],&y[i],&m[i],&s[i],&ms[i]);
       ms[i]=-ms[i];
      }
   fclose(fp);

   hpsort(theLongInt,ms,d);

   fp=fopen("maxsdat","w");
   fp1=fopen("maxs","w");
   if (n < k)
     {l=n;}
   else
     {l=k;}
   for (i=1;i<=l;i++)
      {j=d[i];
       fprintf(fp,"%.2f       %.2f       %.5f        %.5f       ",x[j],y[j],m[j],s[j]);
       fprintf(fp,"       %.5f\n",-ms[i]);
       fprintf(fp1,"%.2f       %.2f\n",x[j],y[j]);
      }
   fprintf(fp,"%.0f\n",100.0*(ms[l]-ms[1])/(-ms[1]));
   fclose(fp);
   fclose(fp1);
   sprintf(command,"mv filein %s",filename);
   returnValue = system(command);

s1:
   free_ivector(d, 1);
   free_vector(x, 1);
   free_vector(y, 1);
   free_vector(m, 1);
   free_vector(s, 1);
   free_vector(ms,1);

}
/**********************************************************************************************/

//Exponentiation by squaring.

int ipow(int base, int exp)
{
    int result = 1;
    for (;;)
    {
        if (exp & 1)
            result *= base;
        exp >>= 1;
        if (!exp)
            break;
        base *= base;
    
    }
    return result;
}
