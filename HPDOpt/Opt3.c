int Opt3() {
      QDir  homeDir = QDir::homePath();

    
   QString fullname;
   QString PlotParms;

//   int l0; // total number cases
     int totalNumberCases;
//   l1 and l2 are vectors dependent on the number of cases
   
   QFile fpp, fp, fp1, fp2, fp3;
   QFile myFile;

  int i,j,k, k1, l, lv, kk[20], lvv;
  int *l1;
  int * l2;

  int returnValue;
  int maxNumberToPrint;

  /*
  hm =  home directory name
  name = project name

 
  mc = package code
     = 0, full factorial
     = 1, central composite
     = 2, Mixed
  runno = the run number;  theCurrentRunNumber
  spread = the spread code
         = false => no spread  theSpreadCondition
         = true  => use spread

*/
     totalNumberCases = 0;
     returnValue = 0;
     maxNumberToPrint = 10;
     fullname = hm + projectName;


    if (spreadCondition){

    } else {

    }
return(0);
}
