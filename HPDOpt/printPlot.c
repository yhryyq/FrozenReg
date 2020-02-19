// copyright 2017 Variability Associates
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

// Print a plot that is in file aPlot on the printer
// Delete the file after printing if aRemove is true
void printPlot(char aPlot[], int aRemove)
{
   char some[256];
   char * command;
   FILE* fp;
   command = some;
// check that the file exists, if not show a warning
if ((fp=fopen(aPlot,"r")) != NULL ) {
   if (fp != NULL){fclose(fp); fp = NULL;}     // close fp

//  if the file exists, print the file and tell the user that
//  the plot was made
     printf("\n ****** Your plot has been sent to the printer ******\n");
     sprintf(command,"lpr %s ", aPlot);
     system(command);
//   Remove the plot file so as to send plot to jean
     if (aRemove) {
     sprintf(command,"rm -f %s", aPlot);
     system(command);
     }
} else
   printf("\n ****** Your plot, %s, was not available for the printer ******\n", aPlot);
;
}
