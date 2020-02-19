#include <stdio.h>
#include <stdlib.h>
#include <string.h>

float aSub (float x[]);

// program assumes that the argv's [1 ]to [argc-2] contain the parameters
// and that argv[argc-1] contains the filename to which the z value is to be
// appended
int main(int argc, char *argv[])
{
  FILE * fp;
  float p[20]; float z;
  int i ;
  for ( i = 1; i < argc-1; i++){
     p[i-1] = atof(argv[i]);  
  }
   z = aSub(p);
   fp = fopen (argv[argc-1], "a");
   fprintf(fp," %e \n",z);
   fclose(fp);

   return 0;
}

