// copyright 2019 Variability Associates
#include "VariabilityWizard.h"
#include "HPDVA/HPDVAOutputVariablesPage.h"
#include "HPD_OW_NoWt/HPDOWNoWtModifyWeights.h"
#include "HPD_OW_NoWt/HPDOWNoWtToolsPage.h"
#include "HPD_OW_NoWt/HPDOWNoWtOptionsPage.h"
#include "HPD_OW_NoWt/HPDOWNoWtOldProject.h"

#include <QRegExp>
#include <QSyntaxHighlighter>
#include <QAbstractItemView>

extern HPDOWNoWtToolsPage * HPDOWNoWtToolsPagePtr;
extern HPDVAOutputVariablesPage * HPDVAOutputVariablesPagePtr;
extern HPDOWNoWtOptionsPage * HPDOWNoWtOptionsPagePtr;
extern HPDOWNoWtOldProjectPage *HPDOWNoWtOldProjectPagePtr;
extern HPDOWNoWtModifyWeights *HPDOWNoWtModifyWeightsPtr;

HPDOWNoWtModifyWeights::HPDOWNoWtModifyWeights(QWidget *parent)
    : QWizardPage(parent)
{
    homeDir            = QDir::homePath();
    weightsFile        = "weights.txt";
    runsFile           = "runs.txt";
    analyticalFile     = "option_a.dat";
    labFile            = "option_l.dat";
    targetDataFile     = "target.dat";
    V2DataFile         = "v2.dat";
    VSDataFile         = "vs.dat";
    Pt2DataFile        = "pt2.dat";
    varFileA           = "xv.dat";
    varFileB           = "rv.dat";
    varFileC           = "R000.var";
    theRunFile         = "R000.run";   // has the number of runs
    theRunListFile     = "R000.runs";  // has the list of runs
    spreadState        = false;
    otherPage          = false;
}

void HPDOWNoWtModifyWeights::defineLayout(){
    QVBoxLayout *layout = new QVBoxLayout;
    QScreen *screen = QGuiApplication::primaryScreen();
    QRect theDisplayRect = screen->availableGeometry();
    int theDisplayHeight = theDisplayRect.height();
    int theDisplayWidth = theDisplayRect.width();

    int aHeight;
    int aWidth;

    aHeight = (80*theDisplayHeight)/100; //int(0.80*theDisplayHeight);
    aWidth  = (85*theDisplayWidth)/100; //int(0.85*theDisplayWidth);

    QString theResults;
    layout->addWidget(directionsTable, 2);
    layout->addWidget(weightsTable, 10);
 //   if (spreadState){
        layout->addWidget(OWPlotInfoTable,10);
  //  }
    setLayout(layout);
    theResults  = tr("<font color=red>SELECT</font><font color=black> Runs      </font>");
    setTitle( theResults );
    setMinimumSize(aWidth,aHeight);
    resize(aWidth,aHeight);
}


void HPDOWNoWtModifyWeights::initializePage(){
     QString aSelectedProject;
     QString fileName;
     QString inputFileName;
     fileName = "x25s.ans";  // a spread file result for plots
     if (HPDOWNoWtToolsPagePtr->getProjectState() ==  HPDOWNoWtToolsPagePtr->newProject ){
         OWProjectName = HPDOWNoWtToolsPagePtr->getOWProjectName();
         projectNames  = HPDOWNoWtOptionsPagePtr->getProjectNames();
         selectedNames = HPDOWNoWtOptionsPagePtr->getProjectNames();

     } else {
         // old project
         OWProjectName = HPDOWNoWtOldProjectPagePtr->getOWProjectName();
         projectNames  = HPDOWNoWtOldProjectPagePtr->getOWOptProjectNames();
         selectedNames = HPDOWNoWtOldProjectPagePtr->getOWOptProjectNames();
         projectRuns   = getOWOptProjectRuns();
    }
    spreadState = true;
    for (int i = 0; i < selectedNames.size(); i++){

        aSelectedProject = selectedNames[i];
        origOptProject = homeDir.absoluteFilePath(aSelectedProject);
        inputFileName  = origOptProject + "/" + fileName;
        QFile inputFile(inputFileName);
        spreadState = spreadState &&  (inputFile.exists());
   }

    createDirectionsTable();
    createWeightsTable();  // no more weights, select the run
 //   if (spreadState){
        createOWPlotInfoTable();
        fillOWPlotInfoTable();
 //   }
    defineLayout();
    fillDirectionsTable();
    fillWeightsTable();
}

int HPDOWNoWtModifyWeights::nextId() const
{
    if ( HPDOWNoWtModifyWeightsPtr->otherPage){
        return VariabilityWizard::HPD_OW_NoWt_Plot_Display_Page;
    }

    return VariabilityWizard::HPD_OW_NoWt_Plot_Data_Page;
}

void HPDOWNoWtModifyWeights::createDirectionsTable()
{
    directionsTable = new QTableWidget(1,2);
    directionsTable->horizontalHeader()->hide();
    directionsTable->verticalHeader()->hide();
    directionsTable->setShowGrid(false);
    directionsTable->setMaximumHeight(120);
}

void HPDOWNoWtModifyWeights::createWeightsTable()
{
    QStringList labels;

    labels << " " <<  tr("Project Name") <<  " " << "Run" ;
    weightsTable = new QTableWidget(0, 4);
    weightsTable->horizontalHeader()->setDefaultSectionSize(90);
    weightsTable->setHorizontalHeaderLabels(labels);
    weightsTable->horizontalHeader()->setDefaultAlignment(Qt::AlignCenter);
    weightsTable->verticalHeader()->hide();
    weightsTable->setShowGrid(false);
    weightsTable->resizeColumnsToContents();
}

void HPDOWNoWtModifyWeights::fillDirectionsTable()
{
    QFont aFont;
    aFont.setItalic(true);

    QTableWidgetItem *projectDirectionItem1;

    QTableWidgetItem *dummyWidgetItem;
    projectDirectionItem1 = new QTableWidgetItem;
    projectDirectionItem1->setFlags(nullptr);  // clear all flags
    projectDirectionItem1->setTextColor(Qt::red);
    projectDirectionItem1->setFont(aFont);
    projectDirectionItem1->setText(tr("Below you will Select the Run Numbers.  "));

    dummyWidgetItem = new QTableWidgetItem("");
    dummyWidgetItem->setFlags(Qt::NoItemFlags);
    directionsTable->setItem(0, 0, dummyWidgetItem);

    directionsTable->setItem(0, 1, projectDirectionItem1);
    directionsTable->resizeColumnsToContents();
}

void HPDOWNoWtModifyWeights::fillWeightsTable()
{

    QTableWidgetItem *dummyWidgetItem;
    QTableWidgetItem *aName;

    int rows = 0;
    int anIndex;

     // First reset the table, then fill with project names and runs
    rows = weightsTable->rowCount();
    for (int i = 0; i < rows; i++){
        weightsTable->removeRow(i);
    }
    for (int i=0; i < projectNames.size(); i++){
        weightsTable->insertRow(i);
        aName =  new QTableWidgetItem(projectNames[i]);

        for (int j= 0; j < 4; j++){
              dummyWidgetItem = new QTableWidgetItem("");
              dummyWidgetItem->setFlags(Qt::NoItemFlags);
              weightsTable->setItem(i, j, dummyWidgetItem);
            }

        weightsTable->setItem ( i,1, aName);

    }

    // set the como boxes for the run numbers
    for (int i=0; i < projectNames.size(); i++){
        readRunList(projectNames[i]);
        theCurrentRun    = theRunList.last();
        thePreviousRun   = theCurrentRun;

        runsComboBox = new QComboBox();
        runsComboBox->addItems(theRunList);

        for (int j = 0; j < runsComboBox->count(); j++)
        {
            runsComboBox->setItemData(j, QColor(Qt::red), Qt::ForegroundRole);
        }
        runsComboBox->setEditable ( false );

        boxList<<runsComboBox;  // one combo box per selected project
        weightsTable->setCellWidget(i, 3, boxList[i]);

        anIndex = runsComboBox->count() - 1;
        runsComboBox->setCurrentIndex(anIndex);
    }

    weightsTable->resizeColumnsToContents();
}

bool HPDOWNoWtModifyWeights::validatePage(){
    int rowCount;
    QString aWeight;
    QString aLine;
    QString aRunNumber;
    QString projectRunName;
    bool opensOK;
    QString plotName;
    int numb;
    bool filesOK;
    QDir dir(homeDir.absoluteFilePath(OWProjectName));
    projectVariables = getVarNames( OWProjectName, selectedNames[0]);

    QFile outputFile(weightsFile);
    QFile output2File(runsFile);  // selected opt runs

    rowCount = weightsTable->rowCount();

    optionsList.clear();
    zHighsList.clear();
    zLowsList.clear();

    V2List.clear();
    V2SubList.clear();

    projectRuns.clear();
    pointsOrdered.clear();
    xList.clear();
    yList.clear();
    for (int i = 0; i < rowCount ; i++ ){

        // track weights
        aWeight = "1";
        // track run numbers
        aRunNumber = boxList[i]->currentText();
        // and in project runs list
        projectRuns << aRunNumber;
    }

    // save to weight.txt
    opensOK = outputFile.open(QIODevice::WriteOnly);
    if (opensOK){
       QTextStream output(&outputFile);

         aLine = aWeight + "\n";
         output<< aLine;

       outputFile.close();
    }

    // save runs
    opensOK = output2File.open(QIODevice::WriteOnly);
    if (opensOK){
       QTextStream output(&output2File);
       for (int i = 0; i < projectRuns.size(); i++ ){
         aLine = projectRuns[i] + "\n";
         output<< aLine;
       }
       output2File.close();
    }

    // copy files for each selected project's selected run

     for (int i = 0; i < selectedNames.size(); i++){

         QString aSelectedProject = selectedNames[i];
         QString aSelectedRun     = projectRuns[i];
         origOptProject = homeDir.absoluteFilePath(aSelectedProject);
         newProjectDirName = dir.path() + "/" + aSelectedProject + ".dat";
         projectRunName = ".run" + aSelectedRun;
         // establish computation method for each project
         setComputationMethodNumber(aSelectedProject);
         // set target data for each project
         setTargetLists(aSelectedProject, projectRunName);
         prepareXYLists(aSelectedProject, projectRunName);
         setV2List(aSelectedProject, projectRunName);
         setX25Files(projectRunName);
         setY25Files(projectRunName);
     }

     if (!testXYLists()){
         QString aLongMessage = tr("opt runs have different PLOTTING ARRANGEMENTS ! \n");
         QString aTitle = tr("  Project Names	x-axis	 y-axis \n");
         QString xName, yName;
         QStringList varNames;
         int     lena,lenb;
         QString spaces;

         aLongMessage = aLongMessage + aTitle;
         for (int i = 0; i < selectedNames.size(); i++){
             varNames = getVarNames(selectedNames[i]);
             xName = getXName(selectedNames[i], varNames);
             yName = getYName(selectedNames[i], varNames);
             aLongMessage = aLongMessage + selectedNames[i] ;
             lena = selectedNames[i].size();
             lenb = 30 - lena;
             spaces.fill(' ', lenb);

             aLongMessage.append(spaces);
             lena = xName.size();
             lenb = 25 - lena;
             spaces.fill(' ', lenb);
             aLongMessage = aLongMessage +  xName;

             aLongMessage.append(spaces);
             aLongMessage = aLongMessage  + yName + "\n";
         }
         QMessageBox::warning(this, "", aLongMessage);
         return false;
     }

     sigmaChecked = sigmaRadioButton->isChecked();
     if (sigmaChecked){
         writeSingleLineFile("theSigmaState.txt", "1", OWProjectName);
     } else {
         writeSingleLineFile("theSigmaState.txt", "0", OWProjectName);

     }

     if (sigmaChecked){
         filesOK = createSigmaFileNameList();  //x25.plt
     } else {
         filesOK = createSpreadFileNameList(); //x25s.plt must exist or error
     }
     if (!filesOK){
         QString aLongMessage = tr("opt runs have incompatible OWs ! \n");
         QString aTitle = tr("  Project Names	Spread OW Available	 \n");
         QString spreadAvailable;

         int     lena,lenb;
         QString spaces;

         aLongMessage = aLongMessage + aTitle;
         for (int i = 0; i < selectedNames.size(); i++){

             aLongMessage = aLongMessage + selectedNames[i] ;
             lena = selectedNames[i].size();
             lenb = (40 - lena)/10;
             spaces.fill('\t', lenb);

             aLongMessage.append(spaces);
            // lena = xName.size();
            // lenb = 25 - lena;
            // spaces.fill(' ', lenb);
             spreadAvailable = "No";
             if (x25sFilesExist(selectedNames[i])){
                 spreadAvailable = "Yes";
             }

             aLongMessage = aLongMessage +  spreadAvailable + "\n";;

         }
         QMessageBox::warning(this, "", aLongMessage);

          return false;
      }
     findCommonPoints();
     printReport();
     if (HPDOWNoWtToolsPagePtr->getProjectState() ==  HPDOWNoWtToolsPagePtr->newProject ){
     formResultsSimple();
     }
  //   printRobust();
// when number of design variables is 2, skip the cases page
     // so generate the plot files here
     if ( getNumberDesignVariables() == 2){
         otherPage = true;  // skip to display
         numb = selectedNames.size();
         generatePlot();  // only one case
         plotName = "x25.plt";
         fixForGrace(plotName, numb);
     }
  return true;
}

void HPDOWNoWtModifyWeights::printReport() {

    FILE *fpp;

    QDateTime theDateInfo = QDateTime::currentDateTime();

    QString  theDateString;
    QByteArray aDate;
    QString titleA, titleB, titleC;
    QByteArray aTitle, bTitle, cTitle;
    theDateString =   theDateInfo.toString("ddd MMMM d yyyy hh:mm:ss");
    aDate = QByteArray(theDateString.toLatin1());
    fpp = fopen("Rpt1","w");

fprintf(fpp,"\tDate: %s \n", aDate.constData());
fprintf(fpp,"                          *****************************************\n");
fprintf(fpp,"                          *    HPD_OW_Simpler PROJECT REPORT      *\n");
fprintf(fpp,"                          *                                       *\n");
fprintf(fpp,"                          *****************************************\n");
fprintf(fpp,"\n");
//fprintf(fpp,"\n");
//fprintf(fpp,"\n");
//fprintf(fpp,"\n");
fprintf(fpp,"\tHPD_OW Project Name			: %s\n", OWProjectName.toLatin1().constData());
fprintf(fpp,"\n");
fprintf(fpp,"\tProject Names of your Opt runs	:");
for (int i=0; i< projectNames.size(); i++)
{fprintf(fpp," %s  ",projectNames[i].toLatin1().constData());}
fprintf(fpp,"\n");
fprintf(fpp,"\n");
// fprintf(fpp,"\tWeights for your objective functions	:");
//for (int i=0; i<projectWeights.size(); i++)
//{
//    fprintf(fpp," %s   ", projectWeights[i].toLatin1().constData());
//}
//fprintf(fpp,"\n");
//fprintf(fpp,"\n");
fprintf(fpp,"\tHPD_Opt Runs for your projects  :\t");
for (int i=0; i<projectRuns.size(); i++)
{
    fprintf(fpp,"\t%s    ", projectRuns[i].toLatin1().constData());
}
fprintf(fpp,"\n");

int numbrv = getNumberDesignVariables();

fprintf(fpp,"\n");
fprintf(fpp," -------------------------------------------------------------------------------------------------\n");
fprintf(fpp," There are %d design variables in this project: \n", numbrv);
fprintf(fpp,"\n");
externalNames.clear();
projectVariables = getVarNames( OWProjectName, selectedNames[0]);
for (int i=0; i< numbrv; i++)
{
    externalNames << "x0" + QString::number(i+1);
    fprintf(fpp,"          x0%d = %s \n",i+1,projectVariables[i].toLatin1().constData());
}
xName = getXName(xList, selectedNames, selectedNames[0], projectVariables);
externalXName = getExternalXName(xList, selectedNames, selectedNames[0]);
yName = getYName(yList, selectedNames, selectedNames[0], projectVariables);
externalYName = getExternalYName(yList, selectedNames, selectedNames[0]);

if (numbrv > 2){
    fprintf(fpp,"\n You have chosen %s & %s to view your results \n", externalXName.toLatin1().constData(), externalYName.toLatin1().constData());
    fprintf(fpp," with ");
    fixedNames = getFixedNames();
    externalFixedNames = getExternalFixedNames();
   for (int i=0; i < externalFixedNames.size(); i++)
   {
       fprintf(fpp,"%s ", externalFixedNames[i].toLatin1().constData());
   }

   fprintf(fpp,"taking on FIXED levels. \n");
}

fprintf(fpp," -------------------------------------------------------------------------------------------------\n");

/* if (numbrv == 2 start */
if (numbrv == 2)
  {
   fprintf(fpp,"\n");
   fprintf(fpp,"          *****************************************************************************\n");
   fprintf(fpp,"          *                                                                           *\n");
   fprintf(fpp,"          *       The Optimization region is discretized into 17X17 gridpoints.       *\n");
   fprintf(fpp,"          *       The common points comprise the Operating Window.                    *\n");
   fprintf(fpp,"          *                                                                           *\n");
   fprintf(fpp,"          *****************************************************************************\n");
   fprintf(fpp,"\n");
  }
/* if (numbrv == 2 end */

/* if (numbrv > 2 start */
if (numbrv > 2)
  {
   fprintf(fpp,"\n");
   fprintf(fpp,"          *********************************************************************************\n");
   fprintf(fpp,"          *                                                                               *\n");
   fprintf(fpp,"          * At each (combo of) fixed level(s), the 2-D Optimization region is discretized *\n");
   fprintf(fpp,"          * into 17X17 gridpoints. The common points comprise the Operating Window.       *\n");
   fprintf(fpp,"          *                                                                               *\n");
   fprintf(fpp,"          *********************************************************************************\n");
   fprintf(fpp,"\n");
  }
/* if (numbrv > 2 end */

   titleA = "           Case #                        # of Common Pts. \n";
   titleB = "           Case #        At Level        # of Common Pts.  \n";
   titleC = "                                         ";
//    titleA = " Case #              # of Common Pts.  ********** The Most Robust Points **************\n";
//    titleB = " Case #   At Level   # of Common Pts.  ********** The Most Robust Points **************\n";
//   titleC = "                                       (min sigma)(%% fr. min)  (max |m|/s)(%% fr. max)\n";

   aTitle = titleA.toLatin1();
   bTitle = titleB.toLatin1();
   cTitle = titleC.toLatin1();

   fprintf(fpp," -------------------------------------------------------------------------------------------------\n");
   fprintf(fpp,"\n");

   if (numbrv == 2){
       fprintf(fpp," %s  ",aTitle.constData());
   } else {
       fprintf(fpp," %s  ",bTitle.constData());
   }

   if (numbrv > 2) {  // display the names
   int insertPoint = 25 - externalFixedNames.size();
   for (int i =0; i < externalFixedNames.size(); i++){
       titleC.replace(insertPoint,3,externalFixedNames[i]);
       cTitle = titleC.toLatin1();
       insertPoint = insertPoint + 4;
   }
   }
   fprintf(fpp," %s  ",cTitle.constData());

fclose(fpp);
}

void HPDOWNoWtModifyWeights::setComputationMethodNumber(QString aProjectName ){
    bool opensOK;
    QString aLine;
    QStringList a;

    QDir dir(homeDir.absoluteFilePath(aProjectName));
    QFile file(dir.absoluteFilePath(analyticalFile));
    QFile uFile(dir.absoluteFilePath(labFile));

    if (file.exists()){
        // analytical has 5 numbers
        opensOK = file.open(QIODevice::ReadOnly);

        if (opensOK){
           QTextStream input(&file);
           aLine = input.readLine();
           a = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
           // element 0 is the tool, always "1" for now
         //  theToolNumber = a[0];
           // element 1 is the analytical, always "1" for now
        //   typeNumber = a[1];
           // element 2 is always "1"
           // element 3 is "1" for no z target to start
           //              "2" for z target
       //    zTargetNumber = a[3];
           // element 4 is "1" for more computation, "2" for less
           computationMethods << a[4];
        //   analytical = true;
         }
         file.close();
    }

     if (uFile.exists()){
        opensOK = uFile.open(QIODevice::ReadOnly);

        if (opensOK){
           QTextStream input(&uFile);
           aLine = input.readLine();
           a = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);

           // element 0 is the tool, always 1 for now
        //    theToolNumber = a[0];
            // element 1 is the z type number
        //    typeNumber = a[1];
           //  element 2 is "1" for no z target to start
           //               "2" for z target range
       //    zTargetNumber = a[2];
     //      // element 3 is always "1"
           // element 5 is "1" for more computation, "2" for less
            computationMethods << a[5];
      //     analytical = false;
         }
         uFile.close();
     }
}

void HPDOWNoWtModifyWeights::setV2List(QString aProjectName, QString aRunNumber){
    bool opensOK;
    QString aLine;
    QStringList a;
    QString fileName = V2DataFile + aRunNumber;
    QString fileName2 = VSDataFile + aRunNumber;
    QString fileName3 = Pt2DataFile + aRunNumber;

    QDir dir(homeDir.absoluteFilePath(aProjectName));
    QFile file(dir.absoluteFilePath(fileName));

    if (file.exists()){

        opensOK = file.open(QIODevice::ReadOnly);

        if (opensOK){
           QTextStream input(&file);
           V2SubList.clear();
           while (!input.atEnd()){
             aLine = input.readLine();
             a = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
             V2SubList << a[0];
           }
           V2List << V2SubList;
        }
        file.close();
    }
    // also copy v2.dat file to one without the run number in the
    // selected project directory

     QString inputFileName  = origOptProject + "/" + fileName;
     QString outputFileName = newProjectDirName + "/" + V2DataFile;
     QFile inputFile(inputFileName);
     if (inputFile.exists()){
        copyFile(inputFileName, outputFileName);
     } // else error msg?
     // also copy vs.dat file to one without the run number in the
     // selected project directory
     inputFileName = origOptProject + "/" + fileName2;
     outputFileName = newProjectDirName + "/" + VSDataFile;
     copyFile(inputFileName, outputFileName);
     // also copy pt2.dat file to one without the run number in the
     // selected project directory
     inputFileName = origOptProject + "/" + fileName3;
     outputFileName = newProjectDirName + "/" + Pt2DataFile;
     copyFile(inputFileName, outputFileName);
     // copy the variable files
      inputFileName = origOptProject + "/" + "rv.dat";
      outputFileName = newProjectDirName + "/" + "rv.dat";
      copyFile(inputFileName, outputFileName);
      inputFileName = origOptProject + "/" + "R000.var";
      outputFileName = newProjectDirName + "/" + "R000.var";
      copyFile(inputFileName, outputFileName);

}
void HPDOWNoWtModifyWeights::xyswitch(QString fileName)
{
   int xIndex, yIndex;
   QChar xVal, yVal;
   QString aLine;
   bool opensOK;

    QString fileIn = fileName;
    QString fileOut =  "fileOut";
    QFile inputFile(fileIn);
    QFile outputFile(fileOut);

    if (inputFile.exists()){
        opensOK = inputFile.open(QIODevice::ReadOnly) &&
                  outputFile.open(QIODevice::WriteOnly);
        if (opensOK){

           QTextStream input(&inputFile);
           QTextStream output(&outputFile);

           while (!input.atEnd()) {
             aLine = input.readLine();
             // doing the switch
             xIndex = aLine.indexOf(QRegExp("[12345]"),0);
             xVal = aLine[xIndex];
             yIndex = aLine.indexOf(QRegExp("[12345]"),xIndex+1);
             yVal = aLine[yIndex];

             aLine[xIndex] = yVal;
             aLine[yIndex] = xVal;
             output << aLine + "\n";
           }

        inputFile.close();
        outputFile.close();
        copyFile(fileOut, fileIn);
        outputFile.remove();
        }
     }
}

void HPDOWNoWtModifyWeights::setTargetLists( QString aProjectName, QString aRunNumber ){
    bool opensOK;
    QString aLine;
    QStringList a;
    QString fileName = targetDataFile + aRunNumber;
    QDir dir(homeDir.absoluteFilePath(aProjectName));
    QFile file(dir.absoluteFilePath(fileName));

    if (file.exists()){

        opensOK = file.open(QIODevice::ReadOnly);

        if (opensOK){
           QTextStream input(&file);
           aLine = input.readLine();
           a = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);

           optionsList << a[0].toInt();
           zLowsList   << a[1].toFloat();
           zHighsList  << a[2].toFloat();
         }
         file.close();

         // also copy file to one without the run number in the
         // selected project directory

          QString inputFileName  = origOptProject + "/" + fileName;
          QString outputFileName = newProjectDirName + "/" + targetDataFile;
          QFile inputFile(inputFileName);
          if (inputFile.exists()){
             copyFile(inputFileName, outputFileName);
          } // else error msg?

    } // else error msg?
}

int HPDOWNoWtModifyWeights::getNumberDesignVariables(){
     QStringList V2SubList;
     V2SubList.clear();
     V2SubList = V2List[0];
     return V2SubList[0].toInt();
}

QStringList HPDOWNoWtModifyWeights::getFixedNames(){
         QStringList theNames;
         QStringList V2SubList;
         theNames.clear();
         V2SubList.clear();
         V2SubList = V2List[0];
         for (int i = 1; i < V2SubList.size(); i++){

         theNames << projectVariables[V2SubList[i].toInt() - 1];
         }
         return theNames;
 }

QStringList HPDOWNoWtModifyWeights::getExternalFixedNames(){
         QStringList theNames;
         QStringList V2SubList;
         theNames.clear();
         V2SubList.clear();
         V2SubList = V2List[0];
         for (int i = 1; i < V2SubList.size(); i++){

           theNames << "x0" + V2SubList[i];
         }
         return theNames;
 }

/*****************************************
*  Program for adding points. (new way)  *
*****************************************/
int HPDOWNoWtModifyWeights::AddPoint1(int option, float a, float b)
{
int i,j,ki,kj,nub1;

float x[10],y[10],m[10][10],s[10][10],u[10][10],v[10][10];

float xm[10],xs[10],xu[10],xv[10],ym[10],ys[10],yu[10],
      yv[10],xx,yy,mm,ss,uu,vv;

FILE *fp,*fp1,*fp2;

fp = fopen("Addpt.in","r");
for (j=0; j<=4; j++)
   {for (i=0; i<=4; i++)
       {fscanf(fp,"%f %f %f %f %f %f",&x[i],&y[j],&m[i][j],&s[i][j],
               &u[i][j],&v[i][j]);}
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
      yu[0]=(1-kj/4.0)*u[0][j]+(kj/4.0)*u[0][j+1];
      yu[1]=(1-kj/4.0)*u[1][j]+(kj/4.0)*u[1][j+1];
      yu[2]=(1-kj/4.0)*u[2][j]+(kj/4.0)*u[2][j+1];
      yu[3]=(1-kj/4.0)*u[3][j]+(kj/4.0)*u[3][j+1];
      yu[4]=(1-kj/4.0)*u[4][j]+(kj/4.0)*u[4][j+1];
      yv[0]=(1-kj/4.0)*v[0][j]+(kj/4.0)*v[0][j+1];
      yv[1]=(1-kj/4.0)*v[1][j]+(kj/4.0)*v[1][j+1];
      yv[2]=(1-kj/4.0)*v[2][j]+(kj/4.0)*v[2][j+1];
      yv[3]=(1-kj/4.0)*v[3][j]+(kj/4.0)*v[3][j+1];
      yv[4]=(1-kj/4.0)*v[4][j]+(kj/4.0)*v[4][j+1];
      for (i=0; i<=3; i++)
        {xm[0]=ym[i];
         xs[0]=ys[i];
         xu[0]=yu[i];
         xv[0]=yv[i];
         xm[4]=ym[i+1];
         xs[4]=ys[i+1];
         xu[4]=yu[i+1];
         xv[4]=yv[i+1];
         xm[2]=(xm[0]+xm[4])/2.0;
         xs[2]=(xs[0]+xs[4])/2.0;
         xu[2]=(xu[0]+xu[4])/2.0;
         xv[2]=(xv[0]+xv[4])/2.0;
         xm[1]=(xm[0]+xm[2])/2.0;
         xs[1]=(xs[0]+xs[2])/2.0;
         xu[1]=(xu[0]+xu[2])/2.0;
         xv[1]=(xv[0]+xv[2])/2.0;
         xm[3]=(xm[2]+xm[4])/2.0;
         xs[3]=(xs[2]+xs[4])/2.0;
         xu[3]=(xu[2]+xu[4])/2.0;
         xv[3]=(xv[2]+xv[4])/2.0;
         for (ki=0; ki<=3; ki++)
         {fprintf(fp,"%.2f  %.2f  %.5f  %.5f  %.5f  %.5f\n",
                    i+1+0.25*ki,j+1+0.25*kj,xm[ki],xs[ki],xu[ki],xv[ki]);}
         }
      fprintf(fp,"%.2f  %.2f  %.5f  %.5f  %.5f  %.5f\n",i+1.0,j+1+0.25*kj,xm[4],xs[4],xu[4],xv[4]);
     }
  }
  for (i=0; i<=3; i++)
  {xm[0]=m[i][4];
   xs[0]=s[i][4];
   xu[0]=u[i][4];
   xv[0]=v[i][4];
   xm[4]=m[i+1][4];
   xs[4]=s[i+1][4];
   xu[4]=u[i+1][4];
   xv[4]=v[i+1][4];
   xm[2]=(xm[0]+xm[4])/float(2.0);
   xs[2]=(xs[0]+xs[4])/float(2.0);
   xu[2]=(xu[0]+xu[4])/float(2.0);
   xv[2]=(xv[0]+xv[4])/float(2.0);
   xm[1]=(xm[0]+xm[2])/float(2.0);
   xs[1]=(xs[0]+xs[2])/float(2.0);
   xu[1]=(xu[0]+xu[2])/float(2.0);
   xv[1]=(xv[0]+xv[2])/float(2.0);
   xm[3]=(xm[2]+xm[4])/float(2.0);
   xs[3]=(xs[2]+xs[4])/float(2.0);
   xu[3]=(xu[2]+xu[4])/float(2.0);
   xv[3]=(xv[2]+xv[4])/float(2.0);
   for (ki=0; ki<=3; ki++)
   {fprintf(fp,"%.2f  %.2f  %.5f  %.5f  %.5f  %.5f\n",
              i+1+0.25*ki,j+1.0,xm[ki],xs[ki],xu[ki],xv[ki]);}
   }
fprintf(fp,"%.2f  %.2f  %.5f  %.5f  %.5f  %.5f\n",i+1.0,j+1.0,xm[4],
        xs[4],xu[4],xv[4]);
fclose(fp);

fp1 = fopen("Addpt.dat","w");
fp2 = fopen("Addpt.plt","w");
fp  = fopen("temp","r");
switch (option)
  {case 1: for (i=0; i<=288; i++)
             {fscanf(fp,"%f %f %f %f %f %f",&xx,&yy,&mm,&ss,&uu,&vv);
              if (uu > a)
                {fprintf(fp1,"%.2f       %.2f       %.5f    %.5f    %.5f\n",xx,yy,mm,ss,fabs(mm)/ss);
                 fprintf(fp2,"%.2f       %.2f\n",xx,yy);
                }
             }
           break;
   case 2: for (i=0; i<=288; i++)
             {fscanf(fp,"%f %f %f %f %f %f",&xx,&yy,&mm,&ss,&uu,&vv);
              if (vv < b)
                {fprintf(fp1,"%.2f       %.2f       %.5f    %.5f    %.5f\n",xx,yy,mm,ss,fabs(mm)/ss);
                 fprintf(fp2,"%.2f       %.2f\n",xx,yy);
                }
             }
           break;
   case 3: for (i=0; i<=288; i++)
             {fscanf(fp,"%f %f %f %f %f %f",&xx,&yy,&mm,&ss,&uu,&vv);
              if ((uu > a-b) && (vv < a+b))
                {fprintf(fp1,"%.2f       %.2f       %.5f    %.5f    %.5f\n",xx,yy,mm,ss,fabs(mm)/ss);
                 fprintf(fp2,"%.2f       %.2f\n",xx,yy);
                }
             }
           break;
   case 4: for (i=0; i<=288; i++)
             {fscanf(fp,"%f %f %f %f %f %f",&xx,&yy,&mm,&ss,&uu,&vv);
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
system("rm temp");

fp1 = fopen("Addpt.plt","r");
i=0;
while (!feof(fp1))
  {fscanf(fp1,"%f %f",&xx,&yy);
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
//  {system("cp Addpt.plt Addpt.plt0");}
{HPDOWNoWtOptionsPagePtr->copyFile( "Addpt.plt", "Addpt.plt0" );}
return(0);
}

/*****************************************
*  Program for adding points. (new way)  *
*****************************************/

int HPDOWNoWtModifyWeights::AddPoint2(int option, float a, float b)
{
int i,j,ki,kj,nub1;
float x[10],y[10],m[10][10],s[10][10],xm[10],xs[10],ym[10],
      ys[10],xx,yy,mm,ss,zmin,zmax;
FILE *fp,*fp1,*fp2;

fp = fopen("Addpt.in","r");
for (j=0; j<=4; j++)
   {for (i=0; i<=4; i++)
       {fscanf(fp,"%f %f %f %f %f %f",&x[i],&y[j],&m[i][j],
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
             {fscanf(fp,"%f %f %f %f",&xx,&yy,&mm,&ss);
              if (mm-3.0*ss > a)
                {fprintf(fp1,"%.2f       %.2f       %.5f    %.5f    %.5f\n",xx,yy,mm,ss,fabs(mm)/ss);
                 fprintf(fp2,"%.2f       %.2f\n",xx,yy);
                }
             }
           break;
   case 2: for (i=0; i<=288; i++)
             {fscanf(fp,"%f %f %f %f",&xx,&yy,&mm,&ss);
              if (mm+3.0*ss < b)
                {fprintf(fp1,"%.2f       %.2f       %.5f    %.5f    %.5f\n",xx,yy,mm,ss,fabs(mm)/ss);
                 fprintf(fp2,"%.2f       %.2f\n",xx,yy);
                }
             }
           break;
   case 3: for (i=0; i<=288; i++)
             {fscanf(fp,"%f %f %f %f",&xx,&yy,&mm,&ss);
              if ((mm-3.0*ss > a-b) && (mm+3.0*ss < a+b))
                {fprintf(fp1,"%.2f       %.2f       %.5f    %.5f    %.5f\n",xx,yy,mm,ss,fabs(mm)/ss);
                 fprintf(fp2,"%.2f       %.2f\n",xx,yy);
                }
             }
           break;
   case 4: for (i=0; i<=288; i++)
             {fscanf(fp,"%f %f %f %f",&xx,&yy,&mm,&ss);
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

system("rm temp");

fp1 = fopen("Addpt.plt","r");
i=0;
while (!feof(fp1))
  {fscanf(fp1,"%f %f",&xx,&yy);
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
//  {system("cp Addpt.plt Addpt.plt0");}
{
    HPDOWNoWtOptionsPagePtr->copyFile ("Addpt.plt", "Addpt.plt0");
}
return(0);

}

 /**********************************
 *  Program for comparing k sets.  *
 **********************************/
  void HPDOWNoWtModifyWeights::Compare( int k )
 {
 int i,nub1,j,nub2,numbcomm;
 int d1;
 float x,y,xx,yy;

 FILE *fp,*fp1,*fp2;
 QString setName;

 numbcomm = 0;

 if (k == 1)
   { HPDOWNoWtOptionsPagePtr->copyFile ("set1", "Cprpt.out");

    fp1 = fopen("Cprpt.out","r");
    i=0;
    while (!feof(fp1))
      {fscanf(fp1,"%f %f",&x,&y);
       i++;
      }
    numbcomm=i-1;
    fclose(fp1);
    fp=fopen("temp","w");
    fprintf(fp,"%d",numbcomm);
    fclose(fp);
    if (numbcomm==0)
      {fp1 = fopen("Cprpt.out0","w");
       fprintf(fp1,"none\n");
       fprintf(fp1,"0	0");
       fclose(fp1);
      }
    else
      { HPDOWNoWtOptionsPagePtr->copyFile ("Cprpt.out", "Cprpt.out0");

        return;
      }
 //   goto s100;
   }
 HPDOWNoWtOptionsPagePtr->copyFile ("set1", "Cprpt.in1");

 HPDOWNoWtOptionsPagePtr->copyFile ("set2", "Cprpt.in2");

 for (int d=2; d<=k; d++)
   {fp1 = fopen("Cprpt.in1","r");
    i=0;
    while (!feof(fp1))
      {fscanf(fp1,"%f %f",&x,&y);
       i++;
      }
    nub1=i-1;
    fclose(fp1);

    fp2 = fopen("Cprpt.in2","r");
    j=0;
    while (!feof(fp2))
      {fscanf(fp2,"%f %f",&xx,&yy);
       j++;
      }
    nub2=j-1;
    fclose(fp2);

    numbcomm=0;
    fp = fopen("Cprpt.out","w");
    fp1 = fopen("Cprpt.in1","r");
    for (int i=0; i<=nub1-1; i++)
      {fscanf(fp1,"%f %f",&x,&y);
       fp2 = fopen("Cprpt.in2","r");
       for (int j=0; j<=nub2-1; j++)
         {fscanf(fp2,"%f %f",&xx,&yy);
          if (fabs(x-xx)<=0.0001 && fabs(y-yy)<=0.0001)
            {fprintf(fp,"%.2f	%.2f\n",x,y);
             numbcomm++;}
         }
       fclose(fp2);
      }

    fclose(fp1);
    fclose(fp);

    fp=fopen("temp","w");
    fprintf(fp,"%d",numbcomm);
    fclose(fp);

    if (d <= k-1)
    {
       HPDOWNoWtOptionsPagePtr->copyFile( "Cprpt.out", "Cprpt.in1");
       d1 = d + 1;
       //sprintf(command,"cp set%d Cprpt.in2",d1);
       setName = "set" + QString::number(d1);
       HPDOWNoWtOptionsPagePtr->copyFile(setName, "Cprpt.in2");

   }
}

 if (numbcomm==0)
   {fp1 = fopen("Cprpt.out0","w");
    fprintf(fp1,"none\n");
    fprintf(fp1,"0	0");
    fclose(fp1);
   }
 else
   { HPDOWNoWtOptionsPagePtr->copyFile ("Cprpt.out", "Cprpt.out0");
   }
  }

  /***************************************
  *  Program for finding common points.  *
  ****************************************/

void HPDOWNoWtModifyWeights::hpsort(unsigned long n,float *ra, int *id)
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

void HPDOWNoWtModifyWeights::massort(int n,int k, QString filename)
{
   int j,l,*d;
   int iamtToMalloc;
   int famtToMalloc;
   float *x,*y,*m,*s,*ms;

   FILE *fp,*fp1;

   if (n==0)
     {fp=fopen("mins","w");
      fprintf(fp,"none\n");
      fprintf(fp,"0	0");
      fclose(fp);
      fp=fopen("minsdat","w");
      fclose(fp);

      fp=fopen("maxs","w");
      fprintf(fp,"none\n");
      fprintf(fp,"0	0");
      fclose(fp);
      fp=fopen("maxsdat","w");
      fclose(fp);

      return;
     }

   iamtToMalloc = (int)(n+1)*sizeof(int);
   famtToMalloc = (int)(n+1)*sizeof(float);

   d = (int *)malloc(iamtToMalloc);

   x = (float *)malloc(famtToMalloc);
   y = (float *)malloc(famtToMalloc);
   m = (float *)malloc(famtToMalloc);
   s = (float *)malloc(famtToMalloc);
   ms = (float *)malloc(famtToMalloc);

   copyFile(filename, "filein");

   fp=fopen("filein","r");
   for (int i=1;i<=n;i++)
      {d[i]=i;
       fscanf(fp,"%f %f %f %f %f",&x[i],&y[i],&m[i],&s[i],&ms[i]);
      }
   fclose(fp);

   hpsort(n,s,d);

   fp=fopen("minsdat","w");
   fp1=fopen("mins","w");
   if (n < k)
     {l=n;}
   else
     {l=k;}
   for (int i=1;i<=l;i++)
      {j=d[i];
       fprintf(fp,"%.2f	%.2f	%.5f",x[j],y[j],m[j]);
       fprintf(fp,"	%.5f	",s[i]);
       fprintf(fp,"	%.5f\n",ms[j]);
       fprintf(fp1,"%.2f	%.2f\n",x[j],y[j]);
      }
   fprintf(fp,"%.0f\n",100.0*(s[l]-s[1])/s[1]);
   fclose(fp);
   fclose(fp1);

   fp=fopen("filein","r");
   for (int i=1;i<=n;i++)
      {d[i]=i;
       fscanf(fp,"%f %f %f %f %f",&x[i],&y[i],&m[i],&s[i],&ms[i]);
       ms[i]=-ms[i];
      }
   fclose(fp);

   hpsort(n,ms,d);

   fp=fopen("maxsdat","w");
   fp1=fopen("maxs","w");
   if (n < k)
     {l=n;}
   else
     {l=k;}
   for (int i=1;i<=l;i++)
      {j=d[i];
       fprintf(fp,"%.2f	%.2f	%.5f 	%.5f	",x[j],y[j],m[j],s[j]);
       fprintf(fp,"	%.5f\n",-ms[i]);
       fprintf(fp1,"%.2f	%.2f\n",x[j],y[j]);
      }
   fprintf(fp,"%.0f\n",100.0*(ms[l]-ms[1])/(-ms[1]));
   fclose(fp);
   fclose(fp1);
   copyFile("filein", filename);
   free(d);
   free(x);
   free(y);
   free(m);
   free(s);
   free(ms);
}

QString HPDOWNoWtModifyWeights::getL2Digits(int j){
   return QString::number(l2[j]);
}

QString HPDOWNoWtModifyWeights::getL1Digit(int j){
   return QString::number(l1[j]);
}

 QStringList HPDOWNoWtModifyWeights::getOWProjectWeights(){

      QDir dir(homeDir.absoluteFilePath(OWProjectName));
      QFile file(dir.absoluteFilePath("weights.txt"));

      QString aLine;
      QStringList aSplit;
      bool opensOK;
      QStringList aList;

      aList.clear();
      if (file.exists()){
          // weights.txt has one number per line
          opensOK = file.open(QIODevice::ReadOnly);
          if (opensOK){
             QTextStream input(&file);
             while (!input.atEnd()){
                aLine = input.readLine();
                aSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
                aList << aSplit[0];
             }
             file.close();
          }
      }
      return aList;
 }

 QStringList HPDOWNoWtModifyWeights::getVarNames(QString OWProject, QString aProject)
 {
          QDir dir(homeDir.absoluteFilePath(OWProject));
          QString newProjectDirName;

          newProjectDirName = dir.absoluteFilePath(aProject) + ".dat";

          QFile aFile(newProjectDirName + "/rv.dat"); // the variable name
          QFile bFile(newProjectDirName + "/R000.var"); // the variable name)
          QString aLine;
          QStringList varNames;
          varNames.clear();
          if (aFile.open(QIODevice::ReadOnly) ){
              QTextStream inA(&aFile);
              while (!inA.atEnd()){
                  aLine = inA.readLine();
                  aLine.replace(" ", "");
                  varNames << aLine;
              }
              aFile.close();
          } else {
              bFile.open(QIODevice::ReadOnly);
              QTextStream inB(&bFile);
              while (!inB.atEnd()){
                  aLine = inB.readLine();
                  aLine.replace(" ", "");
                  varNames << aLine;
              }
              bFile.close();

          }
          return varNames;
 }

 QString HPDOWNoWtModifyWeights::getXName(QStringList theXs, QStringList theOptSelects, QString aProject, QStringList theNames){
      int anIndex, anotherIndex;
      anIndex = -1;
      anotherIndex = -1;
      if (aProject == ""){
          anotherIndex = theXs[0].toInt() - 1;
      } else {
        // find which list entry
        for (int i = 0; i < theOptSelects.size(); i++){
            if (aProject == theOptSelects[i]){
                anIndex = i;
            }
        }
        anotherIndex =  theXs[anIndex].toInt() - 1;
      }
      return theNames[anotherIndex];
 }

 QString HPDOWNoWtModifyWeights::getExternalXName(QStringList theXs, QStringList theOptProjects, QString aProject){
      int anIndex, anotherIndex;
      anIndex = -1;
      anotherIndex = -1;
      // find which list entry
      for (int i = 0; i < theOptProjects.size(); i++){
          if (aProject == theOptProjects[i]){
                 anIndex = i;
          }
      }
      anotherIndex =  theXs[anIndex].toInt();
      return "x0" + QString::number(anotherIndex);
 }

 QString HPDOWNoWtModifyWeights::getYName(QStringList theYs, QStringList theOptSelects, QString aProject, QStringList theNames){
     int anIndex, anotherIndex;
     anIndex = -1;
     anotherIndex = -1;
     if (aProject == ""){
         anotherIndex = theYs[0].toInt() - 1;
     } else {
        // find which list entry
        for (int i = 0; i < theOptSelects.size(); i++){
            if (aProject == theOptSelects[i]){
                anIndex = i;
            }
        }
        anotherIndex =  theYs[anIndex].toInt() - 1;
     }
     return theNames[anotherIndex];
 }

 QString HPDOWNoWtModifyWeights::getExternalYName(QStringList theYs, QStringList theOptSelects, QString aProject){
      int anIndex, anotherIndex;
      anIndex = -1;
      anotherIndex = -1;
      // find which list entry
      for (int i = 0; i < theOptSelects.size(); i++){
          if (aProject == theOptSelects[i]){
              anIndex = i;
          }
      }
      anotherIndex =  theYs[anIndex].toInt();
      return "x0" + QString::number(anotherIndex);
 }

 void  HPDOWNoWtModifyWeights::readRunList(QString projectName){
     QString aLine;

     QDir dir(homeDir.absoluteFilePath(projectName));
     QFile aListFile(dir.absoluteFilePath(theRunListFile));

     // if the run file exists, increment the run number and rewrite the file
     if (aListFile.exists()){
         if (aListFile.open(QIODevice::ReadOnly))
         {
          QTextStream input(&aListFile);

          aLine = input.readLine();

          theRunList = aLine.split(" ");
          aListFile.close();
         }
    }
 }

 void HPDOWNoWtModifyWeights::prepareXYLists(QString aProject, QString run){
     // read the visual file and the points file
  //   QDir dir(homeDir.absoluteFilePath(aProject));
     QString projectDirName = homeDir.absoluteFilePath(aProject);
     QFile aFile(projectDirName + "/vs.dat" + run);
     QFile bFile(projectDirName + "/pt2.dat" + run);
     QString aLine, bLine;
     QStringList a;

     if (aFile.open(QIODevice::ReadOnly) && bFile.open(QIODevice::ReadOnly)){
         QTextStream inA(&aFile);
         QTextStream inB(&bFile);

           aLine = inA.readLine();
           bLine = inB.readLine();
           a = bLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
           if (aLine.contains("1")){
               // pts in order

               pointsOrdered << true;

               xList << a[0];

               yList << a[1];
           } else {
               // pts reversed

               pointsOrdered << false;

               xList << a[1];

               yList << a[0];
           }
           aFile.close();
           bFile.close();
     }
 }

 bool HPDOWNoWtModifyWeights::testXYLists(){
     bool result = true;
     for (int i =  0; i < xList.size(); i ++){
         result = result && (xList[i] == xList[0]);
         result = result && (yList[i] == yList[0]);
     }
     return result;
 }

 QStringList HPDOWNoWtModifyWeights::getVarNames(QString aProject)
 {
     QDir dir(homeDir.absoluteFilePath(OWProjectName));

     QString newProjectDirName;

     if (aProject == ""){
         // take first selection
         newProjectDirName = selectedNames[0] + ".dat";
     } else {
         newProjectDirName = dir.absoluteFilePath(aProject) + ".dat";
     }

     QFile aFile(newProjectDirName + "/rv.dat"); // the variable name
     QFile bFile(newProjectDirName + "/R000.var"); // the variable name)
     QString aLine;
     QStringList varNames;
     varNames.clear();
     if (aFile.open(QIODevice::ReadOnly) ){
         QTextStream inA(&aFile);
         while (!inA.atEnd()){
             aLine = inA.readLine();
             aLine.replace(" ", "");
             varNames << aLine;
         }
         aFile.close();
     } else {
         bFile.open(QIODevice::ReadOnly);
         QTextStream inB(&bFile);
         while (!inB.atEnd()){
             aLine = inB.readLine();
             aLine.replace(" ", "");
             varNames << aLine;
         }
         bFile.close();

     }
     return varNames;
 }

 QString HPDOWNoWtModifyWeights::getXName(QString aProject, QStringList theNames){
      int anIndex, anotherIndex;
      anIndex = -1;
      anotherIndex = -1;
      if (aProject == ""){
           anotherIndex = xList[0].toInt() - 1;
          } else {
         // find which list entry
         for (int i = 0; i < selectedNames.size(); i++){
             if (aProject == selectedNames[i]){
                 anIndex = i;
             }
         }
          anotherIndex =  xList[anIndex].toInt() - 1;
      }
      return theNames[anotherIndex];
 }

 QString HPDOWNoWtModifyWeights::getYName(QString aProject, QStringList theNames){
     int anIndex, anotherIndex;
     anIndex = -1;
     anotherIndex = -1;
     if (aProject == ""){
         anotherIndex = yList[0].toInt() - 1;
     } else {
        // find which list entry
        for (int i = 0; i < selectedNames.size(); i++){
            if (aProject == selectedNames[i]){
                anIndex = i;
            }
        }
        anotherIndex =  yList[anIndex].toInt() - 1;
     }
     return theNames[anotherIndex];
 }

 void  HPDOWNoWtModifyWeights::setX25Files(QString aRun){
     QString aName = "x25";
     QStringList names;
     QString fileName;
     names.clear();
     X25Files.clear();

     names << ".ans" << ".com" << ".dat" << ".plt" <<
                  "s.ans" << "s.com" << "s.dat" << "s.plt";

     for (int j = 0; j < names.size(); j++){
         fileName = aName + names[j];
         X25Files << fileName;
     }

     for (int i = 1; i < 6; i++){
        for (int j = 0; j < names.size(); j++){

            fileName = aName + "_" + QString::number(i) + names[j];

            X25Files << fileName;
        }
     }

     for (int i = 1; i < 4; i++){
         for (int k = 1; k < 4; k++) {
             for (int j = 0; j < names.size(); j++) {
                 fileName = aName + "_" + QString::number(i) + QString::number(k) + names[j];
                 X25Files << fileName;
             }
         }
     }

     // and copy the x25 files to files without the run number
     for (int j = 0; j < X25Files.size(); j++){
         QString inputFileName = origOptProject + "/" + X25Files[j] + aRun;
         QString outputFileName = newProjectDirName + "/" + X25Files[j];

         copyFile(inputFileName, outputFileName);
          // add error check?
     }

 }

 void  HPDOWNoWtModifyWeights::setY25Files(QString aRun){
     QString aName = "y25";
     QStringList names;
     QString fileName;
     names.clear();
     Y25Files.clear();
     names << ".ans" << ".com" << ".dat" << ".plt" <<
                  "s.ans" << "s.com" << "s.dat" << "s.plt";

     for (int j = 0; j < names.size(); j++){
         fileName = aName + names[j];
         Y25Files << fileName;
     }

     for (int i = 0; i < 6; i++){
        for (int j = 0; j < names.size(); j++){

           fileName = aName + "_" + QString::number(i) + names[j];

           Y25Files << fileName;
        }
     }

     for (int i = 1; i < 4; i++){
         for (int k = 1; k < 4; k++) {
             for (int j = 0; j < names.size(); j++) {
                 fileName = aName + "_" + QString::number(i) + QString::number(k) + names[j];
                 Y25Files << fileName;
             }
         }
     }
     // and copy the y25 files to files without the run number
     for (int j = 0; j < Y25Files.size(); j++){
         QString inputFileName = origOptProject + "/" + Y25Files[j] + aRun;
         QString outputFileName = newProjectDirName + "/" + Y25Files[j];
         copyFile(inputFileName, outputFileName);
          // add error check?
     }

 }

 QStringList HPDOWNoWtModifyWeights::getOWOptProjectRuns(){

      QDir dir(homeDir.absoluteFilePath(OWProjectName));
      QFile file(dir.absoluteFilePath("runs.txt"));

      QString aLine;
      bool opensOK;
      QStringList aList;

      aList.clear();
      if (file.exists()){
          // runs.txt has one number per line
          opensOK = file.open(QIODevice::ReadOnly);
          if (opensOK){
             QTextStream input(&file);
             while (!input.atEnd()){
                aLine = input.readLine();
                aList << aLine;
             }
             file.close();
          }
      }
      return aList;
 }

QString HPDOWNoWtModifyWeights::createCommonPoints(QString commonPointsFile, QString pointsFileName){
     bool opensOK;
     QString aLine;
     QStringList aSplit;
     bool found;
     QStringList xCommon;
     QStringList yCommon;
     int pointCount;
     QString commonPointCount;
     QString pointsRunName;
     QString xVal, yVal;
     QStringList xFound;
     QStringList yFound;

     QDir dir(homeDir.absoluteFilePath(OWProjectName));

     QFile outFile(dir.absoluteFilePath(commonPointsFile));

     // initialize common points to info in first selected file
     QDir dirOpt(homeDir.absoluteFilePath(selectedNames[0]));
     pointsRunName = pointsFileName + ".run" + projectRuns[0];
     xFound.clear();
     yFound.clear();

     QFile inFile(dirOpt.absoluteFilePath(pointsRunName));
     if (inFile.exists()){
         opensOK = inFile.open(QIODevice::ReadOnly);

         if (opensOK){
            QTextStream input(&inFile);

            while ( !input.atEnd() ){
             aLine = input.readLine();
             if (aLine == "none"){
                 return "0";  // no common points
             }
             aSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
             xCommon << aSplit[0];
             yCommon << aSplit[1];
            }

            inFile.close();
         }

         // using the other files, determine the common points

         for (int i = 1; i < selectedNames.size(); i++){
             QStringList x,y;
             QDir dirOpt(homeDir.absoluteFilePath(selectedNames[i]));

              pointsRunName = pointsFileName + ".run" + projectRuns[i];

             QFile inFile2(dirOpt.absoluteFilePath(pointsRunName));
             opensOK = inFile2.open(QIODevice::ReadOnly);
             QTextStream input(&inFile2);
             pointCount = 0;
             x.clear(); y.clear();
             while ( !input.atEnd() ){
               aLine = input.readLine();
               if (aLine == "none"){
                   // no common points
                   return "0";
               }
               aSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
              // now test that the points exist in the common points list
               xVal = aSplit[0]; yVal = aSplit[1];
               found = false;
               for (int j = 0; (j < xCommon.size()) && !found; j++){
                   // search for common point
                   if (xVal == xCommon[j]){
                       // x matches, does y?
                       if (yVal == yCommon[j]){
                           // both match
                           found = true;
                           pointCount++;
                           xFound << xVal;
                           yFound << yVal;
                       }
                   }
             } // end for j
             } // end while input
               /*
               found = false;
                for (int k = 0; k < x.size() && !found; k++){
                    xsearch = x[k];  ysearch = y[k];
                    searchIndexK = k;
               for (int j = 0; (j < xCommon.size()) && !found; j++){
                  // search for common point
                 //  for (int k = 0; k < x.size() && !found; k++){
                   if (x[k] == xCommon[j]){
                       // x matches, does y?
                       if (y[k] == yCommon[j]){
                           // both match
                           found = true;
                       }
                   }
                   } // end for k
               } // end for j
               // search done
                   // if point not found, remove from common list
                   if (!found){
                       xCommon.removeAt(j);
                       yCommon.removeAt(j);
                       j--;
                    }

               found = false;
               pointCount++;

                 } // end for j
*/
             // reset xCommon and yCommon to xFound and yFound
             xCommon.clear(); yCommon.clear();
             for (int k= 0;k < xFound.size(); k++){
                 xCommon << xFound[k];  yCommon << yFound[k];
             }
             xFound.clear();  yFound.clear();
          } // end for i
          // output the common list
         outFile.open(QIODevice::WriteOnly);
         if (opensOK){

           QTextStream output(&outFile);
           for (int i = 0; i < xCommon.size(); i++){
               output << xCommon[i] + " " + yCommon[i] + "\n";
           }
           outFile.close();
     }
 } // end if exists
     commonPointCount = QString::number(xCommon.size());
     return commonPointCount;
 }

void HPDOWNoWtModifyWeights::findCommonPoints(){

    QString commonPointsFile;

    commonPointsFile = "commonFile";

    numberPointsList.clear();
    if (fileNameList.size() == 1){
        commonPointsFile = "commonFile";
        numberPointsList <<
        createCommonPoints( commonPointsFile, fileNameList[0]);
    }
    if (fileNameList.size() == 5){
      for (int i = 0; i < fileNameList.size(); i++){
        commonPointsFile = "commonFile" + QString::number(i+1);
        numberPointsList <<
        createCommonPoints( commonPointsFile, fileNameList[i]);
      }
    }
    int listCount = 0;
    if (fileNameList.size() == 9){
        for (int i = 1; i <= 3; i++){
            for (int j = 1; j <= 3; j++){
        //    commonPointsFile = "commonFile" + QString::number(i) + QString::number(j);
            commonPointsFile = "commonFile" + QString::number(j) + QString::number(i);
                numberPointsList <<
        createCommonPoints( commonPointsFile, fileNameList[listCount] );
        listCount++;
            }
        }
    }
 }

bool HPDOWNoWtModifyWeights::createSigmaFileNameList(){
   fileNameList.clear();
   QString pointsFileName;
   QString pointsRunName;
   bool opensOK;
   // use first project to determine plot file names
   QDir dirOpt(homeDir.absoluteFilePath(selectedNames[0]));
   // for 2 design variables and no fixed level
   pointsFileName = "x25.plt";
   pointsRunName = pointsFileName + ".run" + projectRuns[0];
   QFile inFile(dirOpt.absoluteFilePath(pointsRunName));
   if (inFile.exists()){

       opensOK = inFile.open(QIODevice::ReadOnly);
       // the file name is x25.plt
       if (opensOK){
       fileNameList << pointsFileName;
       inFile.close();
       }
   }

    pointsRunName = "x25_1.plt.run" +
                projectRuns[0];
    // trying for x25_1.plt

    QFile inFile2(dirOpt.absoluteFilePath(pointsRunName));
    opensOK = inFile2.open(QIODevice::ReadOnly);
    if (opensOK){
        for (int i = 1; i<=5; i++){
         // add 5 files to list
             pointsFileName = "x25_" + QString::number(i) + ".plt";
             fileNameList << pointsFileName;
        }
         inFile2.close();
     }

    pointsRunName = "x25_11.plt.run"  + projectRuns[0];
    // trying for x25_11.plt
    QFile inFile3(dirOpt.absoluteFilePath(pointsRunName));
    opensOK = inFile3.open(QIODevice::ReadOnly);
    if (opensOK){
        for (int i = 1; i<=3; i++){
            for (int j = 1; j<=3; j++){
         // add 9 files to list
             pointsFileName = "x25_" + QString::number(i) +
                  QString::number(j) + ".plt";
             fileNameList << pointsFileName;
        }
     }
        inFile3.close();
    }

  //  pointsRunName = "y25_11.plt.run"  + projectRuns[0];
    pointsRunName = "y25_11.plt";  // should have run
    // trying for y25_11.plt
    QFile inFile4(dirOpt.absoluteFilePath(pointsRunName));
    opensOK = inFile4.open(QIODevice::ReadOnly);
    if (opensOK){
        for (int i = 1; i<=3; i++){
            for (int j = 1; j<=3; j++){
         // add 9 files to list
   //          pointsFileName = "y25_" + QString::number(i) +
   //               QString::number(j) + ".plt";
                pointsFileName = "y25_" + QString::number(j) +
                                 QString::number(i) + ".plt";
             fileNameList << pointsFileName;
        }

     }
        inFile4.close();
    }
    return true;
}

bool HPDOWNoWtModifyWeights::createSpreadFileNameList(){
   fileNameList.clear();
   QString pointsFileName;
   QString pointsRunName;
   bool opensOK;
   bool filesOK;
   filesOK = false;
   // use first project to determine plot file names
   QDir dirOpt(homeDir.absoluteFilePath(selectedNames[0]));
   // for 2 design variables and no fixed level
   pointsFileName = "x25s.plt";
   pointsRunName = pointsFileName + ".run" + projectRuns[0];
   QFile inFile(dirOpt.absoluteFilePath(pointsRunName));
   if (inFile.exists()){
       opensOK = inFile.open(QIODevice::ReadOnly);
       // the file name is x25s.plt
       if (opensOK){
           // x25s.plt exists for the first project,
           // now check that it exists for the other project in the list too
           // now check that it exists and can be opened for the other projects in the list too
           filesOK = filesOK && checkOtherSelected("x25s.plt");
           fileNameList << pointsFileName;
           inFile.close();
       } else {
           filesOK = false;
       }
   }

    pointsRunName = "x25_1s.plt.run" +
                projectRuns[0];
    // trying for x25_1s.plt

    QFile inFile2(dirOpt.absoluteFilePath(pointsRunName));

    if (inFile2.exists()){

      opensOK = inFile2.open(QIODevice::ReadOnly);
      if (opensOK){
        filesOK = true;
        // now check that it exists and can be opened for the other projects in the list too
        filesOK = filesOK && checkOtherSelected("x25_1s.plt");

        for (int i = 1; i<=5; i++){
         // add 5 files to list
             pointsFileName = "x25_" + QString::number(i) + "s.plt";
             fileNameList << pointsFileName;
        }
         inFile2.close();
     } else {
        filesOK = false;
    }
    }
    pointsRunName = "x25_11s.plt.run"  + projectRuns[0];
    // trying for x25_11s.plt

    QFile inFile3(dirOpt.absoluteFilePath(pointsRunName));
    if (inFile3.exists()){
    opensOK = inFile3.open(QIODevice::ReadOnly);
    if (opensOK){
        filesOK = true;
        filesOK = filesOK && checkOtherSelected("x25_11s.plt");

        for (int i = 1; i<=3; i++){
            for (int j = 1; j<=3; j++){
         // add 9 files to list
             pointsFileName = "x25_" + QString::number(i) +
                  QString::number(j) + "s.plt";
             fileNameList << pointsFileName;
        }
     }
        inFile3.close();
    } else {
        filesOK = false;
    }
}
  //  pointsRunName = "y25_11s.plt.run"  + projectRuns[0];
    pointsRunName = "y25_11s.plt";  // should have run
    // trying for y25_11s.plt
    QFile inFile4(dirOpt.absoluteFilePath(pointsRunName));
    if (inFile4.exists()){
    opensOK = inFile4.open(QIODevice::ReadOnly);
    if (opensOK){
        filesOK = true;
        // now check that it exists and can be opened for the other projects in the list too
        filesOK = filesOK && checkOtherSelected("y25_11s.plt");


        for (int i = 1; i<=3; i++){
            for (int j = 1; j<=3; j++){
         // add 9 files to list
             pointsFileName = "y25_" + QString::number(i) +
                  QString::number(j) + "s.plt";
             fileNameList << pointsFileName;
        }

     }
        inFile4.close();
    } else{
        filesOK = false;
    }
    }
    return filesOK;
}

// creates OWRP file
void HPDOWNoWtModifyWeights::formResultsSimple()
{
   QDir dir(homeDir.absoluteFilePath(OWProjectName));
   QString  newProjectDirName;
   QString fullName;

   QString setName;

 //  int l, l0;

   int numbrv;
   FILE  *fp4;

   fullName = dir.path();

   numbrv = getNumberDesignVariables();

   dir.cd(fullName);
   QDir::setCurrent(fullName);
// write for new project
   fp4=fopen("OWRP","w");
   fprintf(fp4,"%d\n", selectedNames.size());
   for (int i=0; i< selectedNames.size(); i++)
   {fprintf(fp4,"%s\n",projectNames[i].toLatin1().constData());}
   for (int i=0; i< selectedNames.size(); i++)
      {   newProjectDirName = QDir::homePath() + "/" +
               HPDOWNoWtToolsPagePtr->getOWProjectName() + "/" + selectedNames[i]+ ".dat";

          fprintf(fp4,"%s\n",newProjectDirName.toLatin1().constData());}
   fprintf(fp4,"%d\n",numbrv);
   fprintf(fp4,"%s\n",xName.toLatin1().constData());
   fprintf(fp4,"%s\n",yName.toLatin1().constData());
   fprintf(fp4,"%d\n", pointsOrdered[0]);
   if (numbrv == 2){
        fprintf(fp4,"%d\n",1);
        fprintf(fp4,"%d\n",2);
   } else {
     for (int i=0; i< V2List.size(); i++){

      V2SubList = V2List[i];

       for (int j=0; j < V2SubList.size(); j++){
           fprintf(fp4,"%d\n", V2SubList[j].toInt());
       }
   }
   }// end if rv
   for (int i=0; i<externalFixedNames.size(); i++)
      {
       fprintf(fp4,"%s\n", externalFixedNames[i].toLatin1().constData());}
   for (int i=1; i<=numbrv; i++)
   {
       setName = "x0"+ QString::number(i);
       fprintf(fp4,"%s\n",setName.toLatin1().constData());
   }
   if (numbrv == 2)

   {fprintf(fp4,"%s\n",numberPointsList[0].toLatin1().constData());}

   if (numbrv > 2)
     {for (int i=0; i < numberPointsList.size(); i++)
         {fprintf(fp4,"%s\n",numberPointsList[i].toLatin1().constData());}
     }

   fclose(fp4);
}

void HPDOWNoWtModifyWeights::createOWPlotInfoTable()
{
    QFont aFont;
    aFont.setItalic(true);
    QStringList labels;
    labels << " " << tr("CHOOSE the OW Plot Option") << " ";

    QTableWidgetItem *titleDescriptionItem;
    OWPlotInfoTable = new QTableWidget(2,2);
    OWPlotInfoTable->horizontalHeader()->setDefaultSectionSize(90);
    OWPlotInfoTable->verticalHeader()->hide();
    OWPlotInfoTable->setShowGrid(false);

    titleDescriptionItem = new QTableWidgetItem;
    titleDescriptionItem->setTextColor(Qt::red);
    titleDescriptionItem->setFont(aFont);

    OWPlotInfoTable->setHorizontalHeaderLabels(labels);
    OWPlotInfoTable->horizontalHeaderItem(1)->setTextColor(Qt::red);
    OWPlotInfoTable->setItem(0,1, titleDescriptionItem );

    sigmaRadioButton  = new QRadioButton(tr("\"Sigma\" OW Plot "));
    spreadRadioButton = new QRadioButton(tr("\"Spread\" OW Plot "));
    OWPlotInfoTable->setCellWidget(0, 1, sigmaRadioButton);
    OWPlotInfoTable->setCellWidget(1, 1, spreadRadioButton);
    sigmaRadioButton->setChecked(true); // default
    OWPlotInfoTable->resizeColumnToContents(1);
}

void HPDOWNoWtModifyWeights::fillOWPlotInfoTable()
{
     QTableWidgetItem *dummyWidgetItem;
    // making column 0 not selectable
     for (int i = 0; i <= 2; i++) {
        dummyWidgetItem = new QTableWidgetItem("");
        dummyWidgetItem->setFlags(Qt::NoItemFlags);
        OWPlotInfoTable->setItem(i, 0, dummyWidgetItem);
     }
}
void HPDOWNoWtModifyWeights::copyFile(QString inputName, QString outputName){
   QFile inputFile(inputName);
   QFile outputFile(outputName);
   int len = 0;
   if (inputFile.exists()){
       if (outputFile.exists()){
           outputFile.remove();
       }

       len = QFile::copy(inputFile.fileName(),outputFile.fileName());
       if (!(len == 1)){
           QMessageBox::warning(this, "", "CopyFile error !");

       }
   }
}

void HPDOWNoWtModifyWeights::generatePlot() {
    int numb;

    QString chkString;
    QString plotParms;

    FILE *fp;

    QDateTime theDateInfo = QDateTime::currentDateTime();

    QString  theDateString;

    QString projectDirName;

    QStringList plotFiles;
    QString plotName;
    QString aLegend;

    projectDirName = homeDir.absoluteFilePath( OWProjectName );
    homeDir.cd(projectDirName);
    QDir::setCurrent(projectDirName);
    // standard plot parameters for Grace
    plotParms = QCoreApplication::applicationDirPath() + "/PlotParms/PlotOW.g";

    HPDOWNoWtOptionsPagePtr->copyFile(plotParms, "plotOW.g");

    fp=fopen("plotOW.g","a");
    theDateString = theDateInfo.toString("ddd MMMM d yyyy hh:mm:ss");

    fprintf(fp,"\n@    string def \"Date: %s\" ", theDateString.toLatin1().constData());

//    numbrv   = 2;
//    varNames = getVarNames();
    numb     = selectedNames.size();
//    theXName = theFileData[2*NumberProjects + 2];
//    theYName = theFileData[2*NumberProjects + 3];

 //   chk1 = 1;
    fprintf(fp,"\n@    title \"Operating Window\" ");
    fprintf(fp,"\n@    subtitle \"%s\" ", OWProjectName.toLatin1().constData());
    fprintf(fp,"\n@    xaxis  label \"%s (level)\" ",xName.toLatin1().constData());
    fprintf(fp,"\n@    yaxis  label \"%s (level)\" ",yName.toLatin1().constData());
            for (int i=0; i< numb; i++){
                aLegend = selectedNames[i]; // + "\n   Run  " +  selectedRuns[i];
                fprintf(fp,"\n@    legend string %d \"  %s ",i+5, aLegend.toLatin1().constData() );
                fprintf(fp, " \\n   Run  %s \" ", projectRuns[i].toLatin1().constData() );
            }
    fclose(fp);

    plotFiles.clear();

    for (int i=0; i < numb; i++){
         plotFiles << selectedNames[i] + ".dat/x25.plt ";
    }
            plotName = "x25.plt";
            /*  fix files for xmgrace */
            chkString = "";
            fixForGrace(plotName, numb);

       generateDisplayPlot();
}

  // add the string to the plot file
 void  HPDOWNoWtModifyWeights::addString(QString aFile, QString aString) {
        FILE *fp3;
        fp3 = fopen(aFile.toLatin1().constData(), "a");
        fprintf(fp3, "%s", aString.toLatin1().constData());
        fclose(fp3);
  }

 // Add the contents of aFileName to the resultFileName
 void  HPDOWNoWtModifyWeights::addFile(QString aFileName, QString resultFileName){
      QString aLines;
      QFile plotData(aFileName);
      QFile resultFile(resultFileName);
      plotData.open(QIODevice::ReadOnly);
      resultFile.open(QIODevice::Append);
      QTextStream input(&plotData);
      QTextStream output(&resultFile);

      aLines = input.readAll();
      output << aLines;
      plotData.close();
      resultFile.close();
 }

void HPDOWNoWtModifyWeights::fixForGrace( QString plotName, int numb ){
    FILE* fp3;
    QString fileName;
    fp3=fopen("myoptplot", "w");
    fclose(fp3);

    addString("myoptplot", "@target G0.S0 \n@type xy \n");
    addFile("commonFile" , "myoptplot");

    for (int i = 0; i < numb; i++){

        addString("myoptplot", "@target G0.S" + QString::number(i+5) +  "\n@type xy \n");

        fileName = QDir::homePath() + "/" + OWProjectName + "/" +
                   selectedNames[i] + ".dat/" + plotName;
        addFile( fileName, "myoptplot");
    }
}

void HPDOWNoWtModifyWeights::generateDisplayPlot(){
    // copy parameter file to myoptplot.dat
    QString  projectDirName;
    int len;  // for result of execution
    projectDirName = homeDir.absoluteFilePath(OWProjectName);
    homeDir.cd(projectDirName);
    QDir::setCurrent(projectDirName);

    if (QFile::exists("myoptplot.dat")) {
        QFile::remove("myoptplot.dat");
    }

    HPDOWNoWtOptionsPagePtr->copyFile ("plotOW.g", "myoptplot.dat");
    addFile  ("myoptplot", "myoptplot.dat");

    // use xmgrace to generate print and image
    QString plotCmd = "xmgrace -hardcopy -hdevice JPEG -autoscale xy -printfile myoptplot.jpeg myoptplot.dat";
    len = HPDVAOutputVariablesPagePtr->executeCommand(plotCmd, OWProjectName);
    plotCmd = "xmgrace -hardcopy -hdevice PostScript -autoscale xy -printfile myoptplot.ps myoptplot.dat";
    len = HPDVAOutputVariablesPagePtr->executeCommand(plotCmd, OWProjectName);

    len++;  // to avoid compiler warning, but need to add error check
}

void  HPDOWNoWtModifyWeights::writeSingleLineFile(QString fileName, QString theData, QString project){
    bool opensOK;
    QDir  homeDir = QDir::homePath();
    // write to the file in the project
    QDir dir(homeDir.absoluteFilePath(project));
    QFile aFile(dir.absoluteFilePath(fileName));

    opensOK = aFile.open(QIODevice::WriteOnly);

    if (opensOK){
       QTextStream output(&aFile);
       output << theData;
     }
     aFile.close();
}

bool HPDOWNoWtModifyWeights::checkOtherSelected(QString fileName) {
     bool filesOK;
     bool opensOK;
     QString pointsRunName;
     filesOK = true;
     for (int i = 1; i < selectedNames.size(); i++){
          QDir dirOpt(homeDir.absoluteFilePath(selectedNames[i]));

          pointsRunName = fileName + ".run" + projectRuns[i];
          QFile inFile(dirOpt.absoluteFilePath(pointsRunName));
          if (inFile.exists()){
              opensOK = inFile.open(QIODevice::ReadOnly);
              filesOK = filesOK && opensOK;
              inFile.close();
          } else {
              filesOK = false;
          }
     }
     return filesOK;
}

bool HPDOWNoWtModifyWeights::x25sFilesExist(QString aName){
    bool fileOK;

    QString fileName;


    QDir dirOpt(homeDir.absoluteFilePath(aName));

     fileName = "x25s.ans";
     QFile inFile(dirOpt.absoluteFilePath(fileName));
     fileOK = (inFile.exists());

    return fileOK;
}
