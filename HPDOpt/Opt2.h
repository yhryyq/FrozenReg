// copyright 2019 Variability Associates

#ifndef OPT2_H
#define OPT2_H

// Provides interface to previously written C programs
int AddPoint1(int option, float a, float b);
int AddPoint2(int option, float a, float b);
int Common();
int Compare(int numb);
int Weight1(float a);
int Weight2();

float *vector(long nl, long nh);
int *ivector(long nl, long nh);
void free_vector(float *v, long nl);
void free_ivector(int *v, long nl);
void hpsort(unsigned long n, float ra[], int id[]);

int ow(char *name, char *fullname, int mc, char *runno, int spread, char *exeloc);
void massort(int n, int k, char filename[200]);
void xyswitch(char filename[200]);

int Opt2(char *hm, char *name, int mc, char* runno, int spread, char *exeloc);
#endif // OPT2_H
