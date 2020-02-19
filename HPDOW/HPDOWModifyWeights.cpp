// copyright 2019 Variability Associates
#include "VariabilityWizard.h"
#include "HPDVA/HPDVAOutputVariablesPage.h"
#include "HPDOW/HPDOWModifyWeights.h"
#include "HPDOW/HPDOWToolsPage.h"
#include "HPDOW/HPDOWOptionsPage.h"
#include "HPDOW/HPDOWOldProject.h"
#include <QRegExp>
#include <QSyntaxHighlighter>
#include <QAbstractItemView>

extern HPDOWToolsPage * HPDOWToolsPagePtr;
extern HPDVAOutputVariablesPage * HPDVAOutputVariablesPagePtr;
extern HPDOWOptionsPage * HPDOWOptionsPagePtr;
extern HPDOWOldProjectPage *HPDOWOldProjectPagePtr;
extern HPDOWModifyWeights *HPDOWModifyWeightsPtr;
HPDOWModifyWeights::HPDOWModifyWeights(QWidget *parent)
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
 //   theRunFile         = "R000.run";   // has the number of runs
    theRunListFile     = "R000.runs";  // has the list of runs
//    sigmaSpreadFile    = "PlotType" ;  // has sigma or spread
//    spreadState        = false;
    otherPage          = false;
}

void HPDOWModifyWeights::defineLayout(){
    QVBoxLayout *layout = new QVBoxLayout;
    QString theResults;
    layout->addWidget(directionsTable, 2);
    layout->addWidget(weightsTable, 10);
//    if (spreadState){
//        layout->addWidget(OWPlotInfoTable,10);
//    }
    setLayout(layout);
    theResults  = tr("<font color=red>SELECT</font><font color=black> Runs      </font>");
    setTitle( theResults );
    setMinimumSize(1200, 600);
}

void HPDOWModifyWeights::initializePage(){
     QString aSelectedProject;
     QString fileName;
     QString inputFileName;
     fileName = "x25s.ans";  // a spread file result for plots
     if (HPDOWToolsPagePtr->getProjectState() ==  HPDOWToolsPagePtr->newProject ){
         OWProjectName = HPDOWToolsPagePtr->getOWProjectName();
         projectNames  = HPDOWOptionsPagePtr->getProjectNames();
         selectedNames = HPDOWOptionsPagePtr->getProjectNames();

         projectWeights.clear();
         for (int i = 0; i < projectNames.size(); i++){
           projectWeights<< "1.0";
         }
     } else {
         // old project
         OWProjectName = HPDOWOldProjectPagePtr->getOWProjectName();
         projectNames  = HPDOWOldProjectPagePtr->getOWOptProjectNames();
         selectedNames = HPDOWOldProjectPagePtr->getOWOptProjectNames();
         projectRuns   = getOWOptProjectRuns();
         projectWeights = getOWProjectWeights();
    }
//    spreadState = true;
//    spreadsList.clear();
    for (int i = 0; i < selectedNames.size(); i++){

        aSelectedProject = selectedNames[i];
        origOptProject = homeDir.absoluteFilePath(aSelectedProject);
        inputFileName  = origOptProject + "/" + fileName;
        QFile inputFile(inputFileName);
        spreadState = spreadState &&  (inputFile.exists());
 //       spreadsList << inputFile.exists();
   }

    createDirectionsTable();
    createWeightsTable();  // no more weights, select the run
 //   if (spreadState){
 //       createOWPlotInfoTable();
//        fillOWPlotInfoTable();
 //   }
    defineLayout();
    fillDirectionsTable();
    fillWeightsTable();
}

int HPDOWModifyWeights::nextId() const
{ 
 if ( HPDOWModifyWeightsPtr->otherPage){
        return VariabilityWizard::HPD_OW_Plot_Display_Page;
    }
    return VariabilityWizard::HPD_OW_Plot_Data_Page;
}

void HPDOWModifyWeights::createDirectionsTable()
{
    directionsTable = new QTableWidget(1,2);
    directionsTable->horizontalHeader()->hide();
    directionsTable->verticalHeader()->hide();
    directionsTable->setShowGrid(false);
    directionsTable->setMaximumHeight(120);
}

void HPDOWModifyWeights::createWeightsTable()
{
    QStringList labels;

    labels << " " <<  tr("Project Name") <<  " " << "Run" << " " << "Weight";
    weightsTable = new QTableWidget(0, 6);
    weightsTable->horizontalHeader()->setDefaultSectionSize(90);
    weightsTable->setHorizontalHeaderLabels(labels);
    weightsTable->horizontalHeader()->setDefaultAlignment(Qt::AlignCenter);
    weightsTable->verticalHeader()->hide();
    weightsTable->setShowGrid(false);
    weightsTable->resizeColumnsToContents();
}

void HPDOWModifyWeights::fillDirectionsTable()
{
    QFont aFont;
    aFont.setItalic(true);

    QTableWidgetItem *projectDirectionItem1;

    QTableWidgetItem *dummyWidgetItem;
    projectDirectionItem1 = new QTableWidgetItem;
    projectDirectionItem1->setFlags(nullptr);  // clear all flags
    projectDirectionItem1->setTextColor(Qt::red);
    projectDirectionItem1->setFont(aFont);
    projectDirectionItem1->setText(tr("Below you will Select the Run Numbers and Set the Weights.  "));

    dummyWidgetItem = new QTableWidgetItem("");
    dummyWidgetItem->setFlags(Qt::NoItemFlags);
    directionsTable->setItem(0, 0, dummyWidgetItem);

    directionsTable->setItem(0, 1, projectDirectionItem1);
    directionsTable->resizeColumnsToContents();
}

void HPDOWModifyWeights::fillWeightsTable()
{

    QTableWidgetItem *dummyWidgetItem;
    QTableWidgetItem *aName;
    QTableWidgetItem *aWeight;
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
        aWeight = new QTableWidgetItem(projectWeights[i]);

            for (int j= 0; j < 5; j++){
              dummyWidgetItem = new QTableWidgetItem("");
              dummyWidgetItem->setFlags(Qt::NoItemFlags);
              weightsTable->setItem(i, j, dummyWidgetItem);
            }

        weightsTable->setItem ( i,1, aName);
        weightsTable->setItem ( i,5, aWeight);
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

bool HPDOWModifyWeights::validatePage(){
    int rowCount;
    int lena;
    double dWeight, sumWeights;
    QString aWeight;
    QString aLine;
    QString aRunNumber;
    QString projectRunName;
    bool opensOK;
    QString plotName;
    int numb;

    QDir dir(homeDir.absoluteFilePath(OWProjectName));
    projectVariables = getVarNames( OWProjectName, selectedNames[0]);

    QFile outputFile(weightsFile);
    QFile output2File(runsFile);  // selected opt runs

    sumWeights = 0.0;
    rowCount = weightsTable->rowCount();

    optionsList.clear();
    zHighsList.clear();
    zLowsList.clear();

    V2List.clear();
    V2SubList.clear();
    projectWeights.clear();
    projectRuns.clear();
    pointsOrdered.clear();
    xList.clear();
    yList.clear();
    for (int i = 0; i < rowCount ; i++ ){

        // track weights
        aWeight = weightsTable->item(i,5)->text();
        // track run numbers
     //   aRunNumber = weightsTable->item(i,5)->text();
        aRunNumber = boxList[i]->currentText();
        // save in project weights list
        projectWeights << aWeight;
        // and in project runs list
        projectRuns << aRunNumber;
        dWeight = aWeight.toDouble();
        sumWeights = sumWeights + dWeight;
    }
    // check weights
    
    if ( fabs(sumWeights  - 1.0)  >  0.0000005 ) {
        QString aLongMessage = tr("  The sum of the ");
        QString aSum;
        QMessageBox msgBox;
        lena = projectNames.size();

        aLongMessage.append(QString::number(lena));

        aLongMessage.append(tr(" weights is %1 ").arg(sumWeights));

        aLongMessage.append(aSum);

         msgBox.setText("Do you want to edit the weights?");
         msgBox.setInformativeText(aLongMessage);
         msgBox.setStandardButtons(QMessageBox::Yes | QMessageBox::No );
         msgBox.setDefaultButton(QMessageBox::No);
         int ret = msgBox.exec();
         switch(ret){
         case QMessageBox::Yes:
                // Yes was clicked
             return false;  // to stay on page

            case QMessageBox::No:
                // No was clicked  // continue

                break;

            default:
                // should never be reached
                break;
         }
    }
    
     // save to weights.txt
    opensOK = outputFile.open(QIODevice::WriteOnly);
    if (opensOK){
       QTextStream output(&outputFile);
       for (int i = 0; i < projectWeights.size(); i++ ){
         aLine = projectWeights[i] + "\n";
         output<< aLine;
       }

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
      //   setCommFiles(projectRunName);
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

 //    sigmaChecked = false;
 //    spreadChecked = false;
  //  if (spreadState){
  //       if (sigmaRadioButton->isChecked()){
  //           sigmaChecked = true;
  //           createSigmaFileNameList();  //x25.plt
   //       } else {
   //          spreadChecked = true;
   //          createSpreadFileNameList(); //x25s.plt
   //     }
   //  } else {
       //      sigmaChecked = true;
             createSigmaFileNameList();  //x25.plt
    // }
     // save to plot type file
/*     opensOK = output3File.open(QIODevice::WriteOnly);
     if (opensOK){
         if (sigmaChecked){
             QTextStream output(&output3File);

               aLine = "Sigma";
               output<< aLine;
             }
         if (spreadChecked){
             QTextStream output(&output3File);
               aLine = "Spread";
               output<< aLine;
         }
             output3File.close();

         }

*/
   ////  findCommonPoints();
     printReport();
     formResults(); // using code from mass opt2_new
  //   formResultsSimple();
     printRobust();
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

void HPDOWModifyWeights::printReport() {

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
fprintf(fpp,"                          *        HPD_OW PROJECT REPORT          *\n");
fprintf(fpp,"                          *                                       *\n");
fprintf(fpp,"                          *****************************************\n");
fprintf(fpp,"\n");
//fprintf(fpp,"\n");
//fprintf(fpp,"\n");
//fprintf(fpp,"\n");
fprintf(fpp,"\tHPD_OW Project Name              : %s\n", OWProjectName.toLatin1().constData());
fprintf(fpp,"\n");
fprintf(fpp,"\tProject Names of your Opt runs	:");
for (int i=0; i< projectNames.size(); i++)
{fprintf(fpp," %s  ",projectNames[i].toLatin1().constData());}
fprintf(fpp,"\n");
fprintf(fpp,"\n");
fprintf(fpp,"\tWeights for your objective functions	:");
for (int i=0; i<projectWeights.size(); i++)
{
    fprintf(fpp," %s   ", projectWeights[i].toLatin1().constData());
}
fprintf(fpp,"\n");
fprintf(fpp,"\n");
fprintf(fpp,"\tHPD_Opt Runs for your projects  :      ");
for (int i=0; i<projectRuns.size(); i++)
{
    fprintf(fpp," %s    ", projectRuns[i].toLatin1().constData());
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

 //  titleA = "           Case #                        # of Common Pts. \n";
 //  titleB = "           Case #        At Level        # of Common Pts.  \n";
 //  titleC = "                                         ";
////   titleA = " Case #              # of Common Pts.  ********** The Most Robust Points **************\n";
////    titleB = " Case #   At Level   # of Common Pts.  ********** The Most Robust Points **************\n";
////    titleC = "                                       (min sigma)(%% fr. min)  (max |m|/s)(%% fr. max)\n";
/* if (numbrv == 2 start */
if (numbrv == 2)
  {
   fprintf(fpp, " -------------------------------------------------------------------------------------------------\n");
   fprintf(fpp, "\n");
   fprintf(fpp, " Case #   Level    # of Common Pts.  ********** The Most Robust Points ***********\n");
  }
/* if (numbrv == 2 end */

/* if (numbrv == 3 start */
if (numbrv == 3)
  { fprintf(fpp," -------------------------------------------------------------------------------------------------\n");
   fprintf(fpp,"\n");
   fprintf(fpp," Case #   Levels   # of Common Pts.  ********** The Most Robust Points ***********\n");
  }
/* if (numbrv == 3 end */

/* if (numbrv > start */
if (numbrv > 3)
  {
   fprintf(fpp," -------------------------------------------------------------------------------------------------\n");
   fprintf(fpp,"\n");
   fprintf(fpp,"\n     Case #  ");
   for (int i=1; i<=2*(numbrv-4)-1; i++)
      {
       fprintf(fpp,"*");
      }
   if (2*(numbrv-4)-1 == -1)
     {
      fprintf(fpp,"   Levels ");
     }
   else
     {
      fprintf(fpp,"   Levels ");
     }
   for (int i=1; i<=2*(numbrv-4); i++)
      {
       fprintf(fpp,"*");
      }
   fprintf(fpp,"  # of Common Pts.  ********** The Most Robust Points ***********\n");
  }
/* if (numbrv > 3 end */

if (numbrv == 2){
    fprintf(fpp,"                                     (min sigma)(%% fr. min) (max |m|/s)(%% fr. max)\n");
}
if (numbrv == 3)
  {   fprintf(fpp,"           %s 	             (min sigma)(%% fr. min) (max |m|/s)(%% fr. max)\n", externalFixedNames[0].toLatin1().constData());
  }
if (numbrv > 3){
    fprintf(fpp,"                ");
    for (int i=0; i < externalFixedNames.size(); i++){
        fprintf(fpp,"%s ",externalFixedNames[i].toLatin1().constData());
    }
    fprintf(fpp,"                   (min sigma)(%% fr. min) (max |m|/s)(%% fr. max)\n");
  }
/* if (numbrv > 3 end */

 //  aTitle = titleA.toLatin1();
//   bTitle = titleB.toLatin1();
 //  cTitle = titleC.toLatin1();

   fprintf(fpp," -------------------------------------------------------------------------------------------------\n");
   fprintf(fpp,"\n");
/*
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
*/
fclose(fpp);
}

void HPDOWModifyWeights::setComputationMethodNumber(QString aProjectName ){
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

void HPDOWModifyWeights::setV2List(QString aProjectName, QString aRunNumber){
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
void HPDOWModifyWeights::xyswitch(QString fileName)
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

void HPDOWModifyWeights::setTargetLists( QString aProjectName, QString aRunNumber ){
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

int HPDOWModifyWeights::getNumberDesignVariables(){
     QStringList V2SubList;
     V2SubList.clear();
     V2SubList = V2List[0];
     return V2SubList[0].toInt();
}

QStringList HPDOWModifyWeights::getFixedNames(){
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

QStringList HPDOWModifyWeights::getExternalFixedNames(){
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

void HPDOWModifyWeights::formResults(){

   QDir dir(homeDir.absoluteFilePath(OWProjectName));
   QString  newProjectDirName;

   QString fullName;

   QString y25AnsName, y25DatName, y25PltName, y25ComName;
   QString x25AnsName, x25DatName, x25PltName, x25ComName;
   QString x25AnsEarlierCaseName;
   QString setName, set1Name, set2Name;
   QString commsetName, datasetName, anssetName;

   FILE *fpp;  // for printing

   int kprint;
   int l, l0;
   int amtToMalloc;
  // QStringList l1List, l2List;
   float xx,yy,mm,ss,mmss;
   int lv = 3;
   int kk[20];
   int kkk;
   int numbrv;
   FILE *fp1, *fp2, *fp3, *fp4;
   FILE *fp;

   kprint = 5;
   l = 0;
   l0 = 0;
   fullName = dir.path();
   fpp = fopen("Rpt1","a");  // append to report file
 /* start switch numbrv */
   numbrv = getNumberDesignVariables();
   switch (numbrv)
   {

/* start switch numbrv, case 2 */
   case 2:
          for (int i=0; i< selectedNames.size(); i++)
          {
          // change to a selected directory

            newProjectDirName = selectedNames[i]+ ".dat";

            dir.cd(newProjectDirName);
            QDir::setCurrent(newProjectDirName);

            if (!pointsOrdered[i])
            {
                xyswitch("x25.ans");
            }

             copyFile("x25.ans", "Addpt.in");

             if (computationMethods[i] == "1")
             {
               OWAddPoint1( optionsList[i], zLowsList[i], zHighsList[i] );
             }else {
               OWAddPoint2( optionsList[i], zLowsList[i], zHighsList[i] );
             }
             setName = "../set" + QString::number(i+1);
             copyFile("Addpt.plt", setName);
             copyFile ("Addpt.in", "x25.ans");
             copyFile ("Addpt.dat", "x25.dat");
         // maybe this copy not needed
             copyFile ("Addpt0.plt", "x25.plt");

            } // end for i

          // change back to ow project directory
          dir.cd(fullName);
          QDir::setCurrent(fullName);

          OWCompare(selectedNames.size());
          fp=fopen("temp","r");
          fscanf(fp,"%d",&comm2);
          fclose(fp);
          fprintf(fpp,"\n");
          fprintf(fpp,"   1                   %3d          ", comm2);

          copyFile("Cprpt.out", "com");

          copyFile("Cprpt.out0", "comm");

          for (int i = 0; i < selectedNames.size(); i++){
              // change to a selected .dat subdirectory
              newProjectDirName = selectedNames[i]+ ".dat";

              dir.cd(newProjectDirName);
              QDir::setCurrent(newProjectDirName);
              copyFile ("../com", "commset");
              copyFile ("x25.dat", "dataset");

              OWCommon();
              // The next rwo are probably redundant
              copyFile("dataset", "x25.dat");
              copyFile("ansset", "x25.com");
          } // end for

          // change to project directory
          dir.cd(fullName);
          QDir::setCurrent(fullName);

          newProjectDirName = selectedNames[0]+ ".dat";
          setName = newProjectDirName + "/x25.com";
          copyFile (setName, "set0");

          OWWeight1(projectWeights[0].toFloat());

          for (int i = 1; i < selectedNames.size(); i++){
              newProjectDirName = selectedNames[i]+ ".dat";
              setName = newProjectDirName + "/x25.com";
              copyFile (setName, "set2");
              OWWeight2(projectWeights[i].toFloat());
              copyFile ("ansset", "set1");
          }  //end for

          OWWeight3();
          massort(comm2,kprint,"ans");



          if (someLen("ansset") || comm2 == 0){
             fprintf(fpp," (   N/A   )            (   N/A   )\n");
          } else {
            if (comm2 < kprint){
                l=comm2;
            } else {
                l=kprint;
            }
            fp1=fopen("minsdat","r");
            fp2=fopen("maxsdat","r");
            fscanf(fp1,"%f %f %f %f %f",&xx,&yy,&mm,&ss,&mmss);
            fprintf(fpp," (%.2f,%.2f)",double(xx),double(yy));
            fscanf(fp2,"%f %f %f %f %f",&xx,&yy,&mm,&ss,&mmss);
            fprintf(fpp,"            (%.2f,%.2f)\n",double(xx),double(yy));
            if (l > 1){
               for (int i = 2; i <= l-1; i++){
                   fscanf(fp1,"%f %f %f %f %f",&xx,&yy,&mm,&ss,&mmss);
                   fprintf(fpp,"  	                         (%.2f,%.2f)",double(xx),double(yy));
                   fscanf(fp2,"%f %f %f %f %f",&xx,&yy,&mm,&ss,&mmss);
                   fprintf(fpp,"            (%.2f,%.2f)\n",double(xx),double(yy));
               }
               fscanf(fp1,"%f %f %f %f %f",&xx,&yy,&mm,&ss,&mmss);
               fprintf(fpp,"  	                         (%.2f,%.2f)",double(xx),double(yy));
               fscanf(fp1,"%d",&kkk);
               fprintf(fpp,"  %2d%%",kkk);
               fscanf(fp2,"%f %f %f %f %f",&xx,&yy,&mm,&ss,&mmss);
               fprintf(fpp,"       (%.2f,%.2f)",double(xx),double(yy));
               fscanf(fp2,"%d",&kkk);
               fprintf(fpp,"  %2d%%\n",kkk);
             }
             fclose(fp1);
             fclose(fp2);
          } // end if on comm2

          break;
/* end switch numbrv, case 2 */

/* start switch numbrv, case 3 */
   case 3:
       fp3=fopen("id","w");
       fprintf(fp3," CASE #     Level (%s)\n", externalFixedNames[0].toLatin1().constData());
       fprintf(fp3,"\n");
       for (int k1 = 1; k1 <= 5; k1++){
            fprintf(fp3,"  %d         %d\n",k1, k1);
       }
       fclose(fp3);

       for (int k1 = 1; k1 <= 5; k1++){  // loop on levels
           x25AnsName = "x25_" + QString::number(k1) + ".ans";
           x25AnsEarlierCaseName = "x25_" + QString::number(k1-1) + ".ans";
           x25DatName = "x25_" + QString::number(k1) + ".dat";
           x25PltName = "x25_" + QString::number(k1) + ".plt";
           x25ComName = "x25_" + QString::number(k1) + ".com";


            for (int i = 0; i < selectedNames.size(); i++){
                // change to a selected .dat subdirectory
                newProjectDirName = fullName + "/" + selectedNames[i]+ ".dat";

                dir.cd(newProjectDirName);
                QDir::setCurrent(newProjectDirName);

                V2SubList.clear();  //?
                V2SubList = V2List[i]; 
 //              if (V2SubList[0] == 2){ // ?
                 //   if (k1 == 1){
                 //       HPDOWOptionsPagePtr->copyFile ("x25.ans", x25AnsName);
                 //   } else {
                 //       HPDOWOptionsPagePtr->copyFile (x25AnsEarlierCaseName, x25AnsName);
                 //   }
            //    }
                if (!pointsOrdered[i]){
                     xyswitch(x25AnsName);
                }
/*
                HPDOWOptionsPagePtr->copyFile(x25AnsName, "Addpt.in");

                if (computationMethods[i] == "1"){
                    OWAddPoint1( optionsList[i], zLowsList[i], zHighsList[i] );
                } else {
                    OWAddPoint2( optionsList[i], zLowsList[i], zHighsList[i] );
                }
*/
      ////          setName = "../set" + QString::number(i+1);
                setName = "../set" + QString::number(i+1);
            //    pltName = selectedPath + "/" + x25PltName;
 //
                copyFile(x25PltName, setName);

 //               HPDOWOptionsPagePtr->copyFile("Addpt.in", x25AnsName);

 //               HPDOWOptionsPagePtr->copyFile("Addpt.dat", x25DatName);

 //               // probably redundant
 //               HPDOWOptionsPagePtr->copyFile("Addpt.plt0", x25PltName);

            }  // end for i

           // change to project directory
           dir.cd(fullName);
           QDir::setCurrent(fullName);

           OWCompare (selectedNames.size());

           fp=fopen("temp","r");
           fscanf(fp,"%d",&comm3[k1-1]);
           fclose(fp);

           fprintf(fpp,"\n");
           fprintf(fpp,"   %d        %d          %3d          ",k1,k1,comm3[k1-1]);

          setName = "com" + QString::number(k1);
          copyFile("Cprpt.out", setName);

          setName = "comm" + QString::number(k1);
          copyFile("Cprpt.out0", setName);

          for (int i = 0; i < selectedNames.size(); i++){
              // change to a selected subdirectory
               newProjectDirName = fullName + "/" + selectedNames[i]+ ".dat";
           //    selectedPath =  newProjectDirName;

               dir.cd(newProjectDirName);
               QDir::setCurrent(newProjectDirName);
               setName = "com" + QString::number(k1);
               // copy com from OW project back to selected project commset
               // copy  in selected project , the x25_n.dat to dataset
               commsetName = newProjectDirName +  "/commset";
               datasetName = newProjectDirName +  "/dataset";
               setName = fullName + "/com" + QString::number(k1);

               copyFile(setName,commsetName);
               setName = newProjectDirName + "/" +  x25DatName;
               copyFile(setName, datasetName);

               OWCommon();
               // next line redundant
           ////    HPDOWOptionsPagePtr->copyFile ("dataset", x25DatName);
               // copy in the selected path ansset to x25_n.com
               anssetName = newProjectDirName  + "//ansset";
               setName = newProjectDirName + "/" + x25ComName;
               copyFile (anssetName, setName);
          }
          // change to OW project directory
         dir.cd(fullName);
         QDir::setCurrent(fullName);

          newProjectDirName = selectedNames[0]+ ".dat";
          setName = newProjectDirName + "/" + x25ComName;
          copyFile (setName, "set0");

          OWWeight1(projectWeights[0].toFloat());

          for (int i = 1; i < selectedNames.size(); i++)
          {
              newProjectDirName = selectedNames[i]+ ".dat";
              setName = newProjectDirName + "/" + x25ComName;
              set2Name = fullName +  "//set2";
              copyFile (setName, set2Name);

              OWWeight2(projectWeights[i].toFloat());
              set1Name = fullName +  "//set1";
              anssetName = fullName +  "//ansset";

              copyFile(anssetName, set1Name);

          }

          OWWeight3();

          setName = "min" + QString::number(k1);
          copyFile ("min", setName);

          setName = "max" + QString::number(k1);
          copyFile ("max", setName);

          massort(comm3[k1-1],kprint,"ans");

          setName = "mins" + QString::number(k1);
          copyFile ("mins", setName);

          setName = "maxs" + QString::number(k1);
          copyFile ("maxs", setName);

          setName = "ans" + QString::number(k1);
          copyFile ("ans", setName);

          setName = "ansset" + QString::number(k1);
          copyFile ("ansset", setName);

          // check ansset

          if (comm3[k1-1] == 0 || !someLen("ansset")){
              fprintf(fpp," (   N/A   )            (   N/A   )\n");
          } else {
              if (comm3[k1-1] < kprint){
                  l=comm3[k1-1];
              } else {
                  l=kprint;
              }
             fp1=fopen("minsdat","r");
             fp2=fopen("maxsdat","r");
             fscanf(fp1,"%f %f %f %f %f",&xx,&yy,&mm,&ss,&mmss);
             fprintf(fpp," (%.2f,%.2f)",double(xx),double(yy));
             fscanf(fp2,"%f %f %f %f %f",&xx,&yy,&mm,&ss,&mmss);
             fprintf(fpp,"            (%.2f,%.2f)\n",double(xx),double(yy));
             if (l > 1){
                for (int i=2;i<=l-1;i++){
                    fscanf(fp1,"%f %f %f %f %f",&xx,&yy,&mm,&ss,&mmss);
                    fprintf(fpp,"  	                         (%.2f,%.2f)",double(xx),double(yy));
                    fscanf(fp2,"%f %f %f %f %f",&xx,&yy,&mm,&ss,&mmss);
                    fprintf(fpp,"            (%.2f,%.2f)\n",double(xx),double(yy));
                }
                fscanf(fp1,"%f %f %f %f %f",&xx,&yy,&mm,&ss,&mmss);
                fprintf(fpp,"  	                         (%.2f,%.2f)",double(xx),double(yy));
                fscanf(fp1,"%d",&kkk);
                fprintf(fpp,"  %2d%%",kkk);
                fscanf(fp2,"%f %f %f %f %f",&xx,&yy,&mm,&ss,&mmss);
                fprintf(fpp,"       (%.2f,%.2f)",double(xx),double(yy));
                fscanf(fp2,"%d",&kkk);
                fprintf(fpp,"  %2d%%\n",kkk);
             }
             fclose(fp1);
             fclose(fp2);
            }
         }  // end for k1

       break;
/* end switch numbrv, case 3 */

/* start switch numbrv, case default ( numbrv > 3 ) */
   default:
       fp1=fopen("lv1","w");
       fp2=fopen("lv2","w");
       fp3=fopen("id", "w");

       fprintf(fp3," CASE #     Levels  (");
       for (int i = 0; i < externalFixedNames.size(); i++){
           fprintf(fp3,"%s ", externalFixedNames[i].toLatin1().constData());
       }
       fprintf(fp3,"\n");
       l=0;
       int i = 0;
       for ( kk[1] = 1; kk[1] <= lv; kk[1]++){
         i=1; if(i>=numbrv-2) goto s25;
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
                                           for (int j=1;j<=numbrv-2; j++)
                                              {fprintf(fp1,"%d", kk[numbrv-2+1-j]);}
                                           fprintf(fp1,"\n");

                                           for (int j=1;j<=numbrv-2; j++)
                                              {if (lv == 3)
                                                 {if (kk[numbrv-2+1-j]==1) fprintf(fp2,"%d",kk[numbrv-2+1-j]);
                                                  if (kk[numbrv-2+1-j]==2) fprintf(fp2,"%d",kk[numbrv-2+1-j]+1);
                                                  if (kk[numbrv-2+1-j]==3) fprintf(fp2,"%d",kk[numbrv-2+1-j]+2);
                                                 }
                                               else
                                                 {fprintf(fp2,"%d",kk[numbrv-2+1-j]);}
                                              }
                                           fprintf(fp2,"\n");

                                           l=l+1;
                                           fprintf(fp3,"  %d\t    ",l);
                                           for (int j=1;j<=numbrv-2; j++)
                                              {if (lv == 3)
                                                 {if (kk[numbrv-2+1-j]==1) fprintf(fp3,"%d ",kk[numbrv-2+1-j]);
                                                  if (kk[numbrv-2+1-j]==2) fprintf(fp3,"%d ",kk[numbrv-2+1-j]+1);
                                                  if (kk[numbrv-2+1-j]==3) fprintf(fp3,"%d ",kk[numbrv-2+1-j]+2);
                                                 }
                                               else
                                                 {fprintf(fp3,"%d ",kk[numbrv-2+1-j]);}
                                              }
                                           fprintf(fp3,"\n");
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
       fclose(fp3);

       /* lv is 3 always in this case */
       l0 = int(pow(double(lv),double(numbrv-2)));
       amtToMalloc = (l0+1)*sizeof(int);

       l1 = (int *)malloc(amtToMalloc);

       l2 = (int *)malloc(amtToMalloc);

       comm = (int *)malloc(amtToMalloc);

       l1List = readLevel("lv1");
       l2List = readLevel("lv2");

       fp1=fopen("lv1","r");
       for (int i = 0; i < l0; i++)
          {fscanf(fp1, "%d", &l1[i]);}
       fclose(fp1);

       fp2=fopen("lv2","r");
       for (i = 0; i < l0; i++)
          {fscanf(fp2,"%d",&l2[i]);}
       fclose(fp2);

       for (int j = 0; j < l0; j++){  //loop on levels
           x25AnsName = "x25_" + l1List[j] + ".ans";
           y25AnsName = "y25_" + l1List[j] + ".ans";
           x25DatName = "x25_" + l1List[j] + ".dat";
           y25DatName = "y25_" + l1List[j] + ".dat";
           x25PltName = "x25_" + l1List[j] + ".plt";
           y25PltName = "y25_" + l1List[j] + ".plt";
           x25ComName = "x25_" + l1List[j] + ".com";
           y25ComName = "y25_" + l1List[j] + ".com";


         for (int i = 0; i < selectedNames.size(); i++){
               // change to a selected project subdirectory
             newProjectDirName = fullName + "/" + selectedNames[i]+ ".dat";

             dir.cd(newProjectDirName);
             QDir::setCurrent(newProjectDirName);

            //   x25Ans = "x25_" + QString::number(l1[j]) + lvFileName
            //   y25Ans = "y25_" + QString::number(l1[j]) + ".ans";
          //   x25AnsName = "x25_" + l1List[j] + ".ans";
            // y25AnsName = "y25_" + l1List[j] + ".ans";

             copyFile(x25AnsName, y25AnsName);

             if (!pointsOrdered[i]){
                xyswitch(x25AnsName);
                xyswitch(y25AnsName);
              }

           //   y25Name = "y25_" + QString::number(l1[j]) + ".ans";
             /*
             copyFile(y25AnsName, "Addpt.in");

              if (computationMethods[i] == "1")
              {
                 OWAddPoint1( optionsList[i], zLowsList[i], zHighsList[i] );
              }
              else
              {
                 OWAddPoint2( optionsList[i], zLowsList[i], zHighsList[i] );
              }
*/
           setName = "../set" + QString::number(i+1);
        //   copyFile("Addpt.plt", setName);
           copyFile(y25PltName, setName);
        //   copyFile("Addpt.in", y25AnsName);

         //  y25DatName = "y25_" + l1List[j] + ".dat";
        //   copyFile("Addpt.dat", y25DatName);

         //  y25PltName = "y25_" + l1List[j] + ".plt";
         //  copyFile("Addpt.plt0", y25PltName);

         //  y25ComName = "y25_" + l1List[j] + ".com";

         }  // end for i

           // change to project directory
            dir.cd(fullName);
            QDir::setCurrent(fullName);

            OWCompare(selectedNames.size());
            fp=fopen("temp","r");
            fscanf(fp,"%d",&comm[j]);
            fclose(fp);
            fprintf(fpp,"\n");
            fprintf(fpp,"       %d	  ", j+1);  //print case number
// check this
          l2Digits = l2List[j];
          //QString::number(l2[j]);
          for (int k = 0; k < l2Digits.size(); k++){
              QString sval = QString(l2Digits[k]);

              int val = sval.toInt();
              fprintf(fpp," %d  ", val);
          }

          fprintf(fpp,"     %d          ", comm[j]);

          setName = "com" + l1List[j];
          copyFile("Cprpt.out", setName);
          setName = "comm" + l1List[j];
          copyFile("Cprpt.out0", setName);

          for (int i = 0; i < selectedNames.size(); i++){
              newProjectDirName = fullName + "/" + selectedNames[i]+ ".dat";
               // change to a selected subdirectory
               dir.cd(newProjectDirName);
               QDir::setCurrent(newProjectDirName);

               setName = fullName + "/com" + l1List[j];
               commsetName = newProjectDirName + "/commset";
               copyFile (setName, commsetName);

               setName = newProjectDirName + "/" + y25DatName;
               datasetName = newProjectDirName + "/dataset";
               copyFile (setName, datasetName);

               OWCommon();
               // next  line redundant
            //   copyFile ("dataset", y25DatName);

         //      setName = "y25_" + QString::number(l1[j]) + ".com";
               anssetName = newProjectDirName + "//anset";
               setName   = newProjectDirName + "/" + y25ComName;
               copyFile (anssetName, setName);
            }
           dir.cd(fullName);
           QDir::setCurrent(fullName);

           // change to project directory

           newProjectDirName = selectedNames[0]+ ".dat";

           setName = newProjectDirName + "/" + y25ComName;
           copyFile (setName, "set0");

           OWWeight1(projectWeights[0].toFloat());  //

          for (int i = 1; i <  selectedNames.size(); i++){

              newProjectDirName = selectedNames[i]+ ".dat";
              setName = newProjectDirName + "/" + y25ComName;
              set2Name = fullName + "//set2";
              copyFile (setName, set2Name);

              OWWeight2(projectWeights[i].toFloat());
  
              set1Name = fullName + "//set1";
              anssetName = fullName + "//ansset";
              copyFile (anssetName, set1Name);
          }

          commonPointsFilePath = fullName + "/com" + l1List[j];

          OWWeight3A();

          setName =  "min" + l1List[j];
          copyFile ("min", setName);

          setName =  "max" + l1List[j];
          copyFile ("max", setName);

          massort(comm[j], kprint,"ans");

          setName =  "mins" + l1List[j];
          copyFile ("mins", setName);

          setName =  "maxs" + l1List[j];
          copyFile ("maxs", setName);

          setName = "ansset" + l1List[j];
          copyFile ("ansset", setName);

          setName = "ans" + l1List[j];
          copyFile ("ans", setName);

          if (comm[j]==0  || !someLen("ansset")){  // no common points
              fprintf(fpp,"    (   N/A   )            (   N/A   )\n");
          } else {
              if (comm[j] < kprint){
                  l=comm[j];
              } else {
                  l=kprint;
              }
             fp1=fopen("minsdat","r");
             fp2=fopen("maxsdat","r");
             fscanf(fp1,"%f %f %f %f %f",&xx,&yy,&mm,&ss,&mmss);
             fprintf(fpp,"   (%.2f,%.2f)",xx,yy);
             fscanf(fp2,"%f %f %f %f %f",&xx,&yy,&mm,&ss,&mmss);
             fprintf(fpp,"            (%.2f,%.2f)\n",xx,yy);
             if (l > 1){
                for (int i = 2; i <= l-1; i++){
                    fscanf(fp1,"%f %f %f %f %f",&xx,&yy,&mm,&ss,&mmss);
                    fprintf(fpp,"  	                              ");
                    for (int k=1; k<=4*(numbrv-4); k++){
                        fprintf(fpp," ");
                    }
                    fprintf(fpp,"(%.2f,%.2f)",xx,yy);
                    fscanf(fp2,"%f %f %f %f %f",&xx,&yy,&mm,&ss,&mmss);
                    fprintf(fpp,"            (%.2f,%.2f)\n",xx,yy);
                }
                fscanf(fp1,"%f %f %f %f %f",&xx,&yy,&mm,&ss,&mmss);
      //          fprintf(fpp,"  	       ");
                fprintf(fpp,"  	                         ");
                for (int k=1; k<=4*(numbrv-4); k++){
                    fprintf(fpp," ");
                }
                fprintf(fpp,"    (%.2f,%.2f)",xx,yy);
                fscanf(fp1,"%d",&kkk);
                fprintf(fpp,"  %2d%%",kkk);
                fscanf(fp2,"%f %f %f %f %f",&xx,&yy,&mm,&ss,&mmss);
                fprintf(fpp,"       (%.2f,%.2f)",xx,yy);
                fscanf(fp2,"%d",&kkk);
                fprintf(fpp,"  %2d%%\n",kkk);
             }
             fclose(fp1);
             fclose(fp2);
          }

       } // end for j

       break;
/* end switch numbrv, case default ( numbrv > 3 ) */
  }  // end case
/* end switch numbrv */

   dir.cd(fullName);
   QDir::setCurrent(fullName);

   fp4=fopen("OWRP","w");
   fprintf(fp4,"%d\n", selectedNames.size());
   for (int i=0; i< selectedNames.size(); i++)
   {fprintf(fp4,"%s\n",projectNames[i].toLatin1().constData());}
   for (int i=0; i< selectedNames.size(); i++)
      {   newProjectDirName = QDir::homePath() + "/" +
               HPDOWToolsPagePtr->getOWProjectName() + "/" + selectedNames[i]+ ".dat";

          fprintf(fp4,"%s\n",newProjectDirName.toLatin1().constData());}
   fprintf(fp4,"%d\n",numbrv);
   fprintf(fp4,"%s\n",xName.toLatin1().constData());
   fprintf(fp4,"%s\n",yName.toLatin1().constData());
   fprintf(fp4,"%d\n", pointsOrdered[0]);
   if (numbrv == 2){
        fprintf(fp4,"%d\n",1);
        fprintf(fp4,"%d\n",2);
   } else {
     for (int i =0; i < 2; i++){
 //  for (int i=0; i < V2SubList.size(); i++)
      V2SubList = V2List[i];

       for (int j=0; j<2; j++){
   //    for (int j=0; j < V2SubList.size(); j++){
          fprintf(fp4,"%d\n", V2SubList[j].toInt());
       }
   }
   }// end if rv
   for (int i=0; i<externalFixedNames.size(); i++){
       fprintf(fp4,"%s\n", externalFixedNames[i].toLatin1().constData());
   }
   for (int i=1; i<=numbrv; i++){
       setName = "x0"+ QString::number(i);
       fprintf(fp4,"%s\n",setName.toLatin1().constData());
   }
   if (numbrv == 2){
       // number common points for 2 rvs
       fprintf(fp4,"%d\n",comm2);
   }
   if (numbrv == 3){
      for (int i=0; i<5; i++){
           fprintf(fp4,"%d\n",comm3[i]);
      }
   }
   if (numbrv > 3){
  //    fprintf(fp4,"%d\n",l0);
      for (int i=0; i < l0; i++){
           fprintf(fp4,"%d\n", comm[i]);
      }
   }
   fclose(fp4);

   fprintf(fpp,"\n");
   fprintf(fpp," -------------------------------------------------------------------------------------------------\n");
 //  fprintf(fpp,"\n");
   fclose(fpp);
}

void HPDOWModifyWeights::hpsort(unsigned long n,float *ra, int *id)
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

void HPDOWModifyWeights::massort(int n,int k, QString filename)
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
       fprintf(fp,"%.2f	%.2f	%.5f 	%.5f	",double(x[j]),double(y[j]),double(m[j]),double(s[j]));
       fprintf(fp,"	%.5f\n",double(-ms[i]));
       fprintf(fp1,"%.2f	%.2f\n",double(x[j]),double(y[j]));
      }
   fprintf(fp,"%.0f\n",100.0*((double)ms[l]-(double)ms[1])/(-(double)ms[1]));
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

void HPDOWModifyWeights::printRobust(){

     FILE *fpp;  // for printing
     FILE *fp;   // for reading Ans file
     FILE *fp1;  // for reading Min file
     int numbrv;
     int chk;

     int *d, *p1;
     int l;
     int ii, jj, kk1;
     int jjj;
     int iamtToMalloc;
     int famtToMalloc;
     float *x,*y,*m,*s,*ms;
     float xx,yy,mm,ss,mmss;

      fpp=fopen("Rpt2","w");
      numbrv = getNumberDesignVariables();
      switch (numbrv){
      case 2:
         copyFile("ans", "Ans");
         chk=comm2;

         iamtToMalloc = (int)(chk+1)*sizeof(int);
         famtToMalloc = (int)(chk+1)*sizeof(float);

         d = (int *)malloc(iamtToMalloc);
         x = (float *)malloc(famtToMalloc);
         y = (float *)malloc(famtToMalloc);
         m = (float *)malloc(famtToMalloc);
         s = (float *)malloc(famtToMalloc);
        ms = (float *)malloc(famtToMalloc);

        fp=fopen("Ans","r");
        for (int i=1; i<=chk; i++){
          d[i]=i;
          fscanf(fp,"%f %f %f %f %f",&x[i],&y[i],&m[i],&s[i],&ms[i]);
        }
        fclose(fp);

        hpsort(chk,s,d);

        fp1=fopen("Min","w");
        for ( int i=1; i<=chk; i++){
             jjj=d[i];
             fprintf(fp1,"%.2f	%.2f	%.5f	",x[jjj],y[jjj],m[jjj]);
             fprintf(fp1,"	%.5f	",s[i]);
             fprintf(fp1,"	%.5f\n",ms[jjj]);
         }
         fclose(fp1);

         if (comm2 < 10)  // for up to 10 ordered solutions
           {l=comm2;}
         else
           {l=10;}

            fprintf(fpp," %d ORDERED solutions for small sigma: \n",l);
            fprintf(fpp," *************************************\n");
            fprintf(fpp," -------------------------------------------------------------------------------------------------\n");
            fprintf(fpp,"\n");
            fprintf(fpp,"   solutions           levels               mean          sigma          |mean|/sigma\n");
  //    Print x name and y name
            fprintf(fpp, "  ( %s  %s )      \n", externalXName.toLatin1().constData(), externalYName.toLatin1().constData());
    
            fprintf(fpp,"\n");

            fp=fopen("Min","r");
             for (int i=1;i<=l;i++)
               {
                fscanf(fp,"%f %f %f %f %f",&xx,&yy,&mm,&ss,&mmss);
             //   printf("  %.2f  %.2f	   	       %8.5f        %8.5f         %8.5f\n",xx,yy,mm,ss,mmss);
                fprintf(fpp,"   %.2f  %.2f	   	       %8.5f        %8.5f         %8.5f\n",xx,yy,mm,ss,mmss);
               }
            fclose(fp);

            fprintf(fpp,"\n");
            fprintf(fpp," -------------------------------------------------------------------------------------------------\n");
            fprintf(fpp,"\n");
            fprintf(fpp,"\n");

            fp=fopen("Ans","r");
            for (int i=1; i<=chk; i++)
            {
                d[i]=i;
                fscanf(fp,"%f %f %f %f %f",&x[i],&y[i],&m[i],&s[i],&ms[i]);
                ms[i]=-ms[i];
             }
            fclose(fp);

            hpsort(chk,ms,d);

            fp1=fopen("Max","w");
            for (int i=1;i<=chk;i++)
            {
                jjj=d[i];
                fprintf(fp1,"%.2f	%.2f	%.5f 	%.5f	",x[jjj],y[jjj],m[jjj],s[jjj]);
                fprintf(fp1,"	%.5f\n",-ms[i]);
            }
            fclose(fp1);

  //          fprintf(fpp,"\n");
            fprintf(fpp," %d ORDERED solutions for large |mean|/sigma: \n",l);
            fprintf(fpp," ********************************************\n");
            fprintf(fpp," -------------------------------------------------------------------------------------------------\n");
            fprintf(fpp,"\n");
            fprintf(fpp,"   solutions           levels               mean          sigma          |mean|/sigma\n");
  //    Print x name and y name
            fprintf(fpp,"  ( %s  %s )      \n", externalXName.toLatin1().constData(), externalYName.toLatin1().constData());


            fprintf(fpp,"\n");

            fp=fopen("Max","r");
            for (int i=1;i<=l;i++)
            {
                 fscanf(fp,"%f %f %f %f %f",&xx,&yy,&mm,&ss,&mmss);
                 fprintf(fpp,"   %.2f  %.2f	    	       %8.5f        %8.5f         %8.5f\n",xx,yy,mm,ss,mmss);
            }
            fclose(fp);
             fprintf(fpp,"\n");
            fprintf(fpp," -------------------------------------------------------------------------------------------------\n");
            fprintf(fpp,"\n");
            fprintf(fpp,"\n");

            free(d);
            free(x);
            free(y);
            free(m);
            free(s);
            free(ms);

            break;
        case 3:
            fp=fopen("Ans","w");
            fclose(fp);
            for (int k1=1; k1<=5; k1++)
            {
               copyFile( "ans"+ QString::number(k1), "temp");
               fp=fopen("temp","r");
               ii=0;
               while (!feof(fp))
                 {
                  fscanf(fp,"%f %f %f %f %f",&xx,&yy,&mm,&ss,&mmss);
                  ii++;
                 }
               chk=ii-1;
               fclose(fp);

               fp=fopen("Ans","a");
               fp1=fopen("temp","r");
               for (int i=0; i<=chk-1; i++)
               {
                 fscanf(fp1,"%f %f %f %f %f",&xx,&yy,&mm,&ss,&mmss);
                 fprintf(fp,"%d	%.2f	%.2f	%.5f    %.5f    %.5f\n",k1,xx,yy,mm,ss,mmss);
               }
               fclose(fp1);
               fclose(fp);

            }  //end for k1

            fp=fopen("Ans","r");
            ii=0;
            while (!feof(fp))
            {
               fscanf(fp,"%d %f %f %f %f %f",&kk1,&xx,&yy,&mm,&ss,&mmss);
               ii++;
            }
            chk=ii-1;
            fclose(fp);


         iamtToMalloc = (int)(chk+1)*sizeof(int);
         famtToMalloc = (int)(chk+1)*sizeof(float);
        p1 = (int *)malloc(iamtToMalloc);
         d = (int *)malloc(iamtToMalloc);
         x = (float *)malloc(famtToMalloc);
         y = (float *)malloc(famtToMalloc);
         m = (float *)malloc(famtToMalloc);
         s = (float *)malloc(famtToMalloc);
        ms = (float *)malloc(famtToMalloc);


         fp=fopen("Ans","r");
         for (int i=1; i<=chk; i++)
         {
             d[i]=i;
             fscanf(fp,"%d %f %f %f %f %f",&p1[i],&x[i],&y[i],&m[i],&s[i],&ms[i]);
         }
         fclose(fp);

         hpsort(chk,s,d);

          fp1=fopen("Min","w");
          for (int i=1; i<=chk; i++)
          {
            jjj=d[i];
            fprintf(fp1,"%d	%.2f	%.2f	%.5f	",p1[jjj],x[jjj],y[jjj],m[jjj]);
            fprintf(fp1,"	%.5f	",s[i]);
            fprintf(fp1,"	%.5f\n",ms[jjj]);
          }
          fclose(fp1);
           // for up to 10 ordered solutions
           if (comm3[1]+comm3[2]+comm3[3]+comm3[4]+comm3[5] < 10)
              {l=comm3[1]+comm3[2]+comm3[3]+comm3[4]+comm3[5];}
           else
           {l=10;}

      //      fprintf(fpp,"\n");
      //      fprintf(fpp,"\n");
            fprintf(fpp," %d ORDERED solutions for small sigma: \n",l);
            fprintf(fpp," *************************************\n");
            fprintf(fpp,"  -------------------------------------------------------------------------------------------------\n");
            fprintf(fpp,"\n");
            fprintf(fpp,"   solutions           levels               mean          sigma          |mean|/sigma\n");
            //print xname, yname, and one fixed name
            fprintf(fpp,"  ( %s  %s )          %s\n",externalXName.toLatin1().constData(),
                                                externalYName.toLatin1().constData(),
                                                externalFixedNames[0].toLatin1().constData());

            fprintf(fpp,"\n");

            fp=fopen("Min","r");
             for (int i=1; i<=l; i++)
             {
                fscanf(fp,"%d %f %f %f %f %f",&kk1,&xx,&yy,&mm,&ss,&mmss);

                fprintf(fpp,"   %.2f  %.2f	  %d	       %8.5f        %8.5f         %8.5f\n",xx,yy,kk1,mm,ss,mmss);
               }
            fclose(fp);

            fprintf(fpp,"\n");
            fprintf(fpp," -------------------------------------------------------------------------------------------------\n");
            fprintf(fpp,"\n");
            fprintf(fpp,"\n");

            fp=fopen("Ans","r");
            for (int i=1; i<=chk; i++)
            {
                d[i]=i;
                fscanf(fp,"%d %f %f %f %f %f",&p1[i],&x[i],&y[i],&m[i],&s[i],&ms[i]);
                ms[i]=-ms[i];
            }
            fclose(fp);

            hpsort(chk,ms,d);

            fp1=fopen("Max","w");
            for (int i=1; i<=chk; i++)
            {
                jjj=d[i];
                fprintf(fp1,"%d	%.2f	%.2f	%.5f 	%.5f	",p1[jjj],x[jjj],y[jjj],m[jjj],s[jjj]);
                fprintf(fp1,"	%.5f\n",-ms[i]);
             }
            fclose(fp1);

        //    fprintf(fpp,"\n");
            fprintf(fpp," %d ORDERED solutions for large |mean|/sigma: \n",l);
            fprintf(fpp," ********************************************\n");
            fprintf(fpp," -------------------------------------------------------------------------------------------------\n");
            fprintf(fpp,"\n");
            fprintf(fpp,"   solutions           levels               mean          sigma          |mean|/sigma\n");
            fprintf(fpp,"  ( %s  %s )          %s\n",externalXName.toLatin1().constData(),
                                                externalYName.toLatin1().constData(),
                                                externalFixedNames[0].toLatin1().constData());
            fprintf(fpp,"\n");

            fp=fopen("Max","r");
            for (int i=1; i<=l; i++)
            {
               fscanf(fp,"%d %f %f %f %f %f",&kk1,&xx,&yy,&mm,&ss,&mmss);
               fprintf(fpp,"   %.2f  %.2f	  %d	       %8.5f        %8.5f         %8.5f\n",xx,yy,kk1,mm,ss,mmss);
            }
            fclose(fp);
            fprintf(fpp,"\n");
            fprintf(fpp," -------------------------------------------------------------------------------------------------\n");
      //      fprintf(fpp,"\n");
      //      fprintf(fpp,"\n");

            free(p1);
            free(d);
            free(x);
            free(y);
            free(m);
            free(s);
            free(ms);

            break;    // end case 3
        default:
            fp=fopen("Ans","w");
            fclose(fp);

            for (int j=0; j < l1List.size(); j++)
            {
              l1Digits = QString::number(l1[j]);
           
               copyFile("ans" + l1List[j], "temp");

               fp=fopen("temp","r");
               ii=0;
               while (!feof(fp))
               {
                  fscanf(fp,"%f %f %f %f %f",&xx,&yy,&mm,&ss,&mmss);
                  ii++;
               }
               chk=ii-1;

               fclose(fp);

               fp=fopen("Ans","a");
               fp1=fopen("temp","r");
               for (int i=0; i<=chk-1; i++)
               {
                   fscanf(fp1,"%f %f %f %f %f",&xx,&yy,&mm,&ss,&mmss);
                   fprintf(fp,"%d	%.2f	%.2f	%.5f    %.5f    %.5f\n",j,xx,yy,mm,ss,mmss);
               }
               fclose(fp1);
               fclose(fp);

            }
            fp=fopen("Ans","r");
            ii=0;
            while (!feof(fp))
            {
               fscanf(fp,"%d %f %f %f %f %f",&jj,&xx,&yy,&mm,&ss,&mmss);
               ii++;
            }
            chk=ii-1;
            fclose(fp);

           iamtToMalloc = (int)(chk+1)*sizeof(int);
           famtToMalloc = (int)(chk+1)*sizeof(float);
           p1 = (int *)malloc(iamtToMalloc);
           d = (int *)malloc(iamtToMalloc);
           x = (float *)malloc(famtToMalloc);
           y = (float *)malloc(famtToMalloc);
           m = (float *)malloc(famtToMalloc);
           s = (float *)malloc(famtToMalloc);
          ms = (float *)malloc(famtToMalloc);


            fp=fopen("Ans","r");
            for (int i=1; i<=chk; i++)
            {
                d[i]=i;
                fscanf(fp,"%d %f %f %f %f %f",&p1[i],&x[i],&y[i],&m[i],&s[i],&ms[i]);
            }
            fclose(fp);

            hpsort(chk,s,d);

            fp1=fopen("Min","w");
            for (int i=1; i<=chk; i++)
            {
                jjj=d[i];
                fprintf(fp1,"%d	%.2f	%.2f	%.5f	",p1[jjj],x[jjj],y[jjj],m[jjj]);
                fprintf(fp1,"	%.5f	",s[i]);
                fprintf(fp1,"	%.5f\n",ms[jjj]);
            }
            fclose(fp1);
            // for 10 ordered solutions
            l=0;

            for (int i=0; i<l1List.size(); i++)
            {
              l=l+comm[i];
            }
            if (l > 10)
              {l=10;}

     //       fprintf(fpp,"\n");
      //      fprintf(fpp,"\n");
            fprintf(fpp," %d ORDERED solutions for small sigma: \n",l);
            fprintf(fpp," *************************************\n");
            fprintf(fpp," -------------------------------------------------------------------------------------------------\n");

            fprintf(fpp,"\n");

            fprintf(fpp,"   solutions     ");
            for (int i=1; i<=2*(numbrv-4)-1; i++)
            {
                fprintf(fpp,"*");
            }
            if (2*(numbrv-4)-1 == -1)
            {
               //printf("levels ");
               fprintf(fpp,"At Levels ");
            }
            else
            {
               fprintf(fpp,"At Levels ");
            }
            for (int i=1; i<=2*(numbrv-4); i++)
            {
                fprintf(fpp,"*");
            }
            fprintf(fpp,"         mean            sigma          |mean|/sigma\n");
            // print xName and yName followed by fixed Names
            fprintf(fpp,"  ( %s  %s )   ", externalXName.toLatin1().constData(),
                                            externalYName.toLatin1().constData());
            for (int i = 0; i < externalFixedNames.size(); i++) {
                  fprintf(fpp," %s  ", externalFixedNames[i].toLatin1().constData());
             }

            fprintf(fpp,"\n");
      //      fprintf(fpp,"\n");

            fp=fopen("Min","r");
            for (int i=1; i<=l; i++)
            {
                fscanf(fp,"%d %f %f %f %f %f",&jjj,&xx,&yy,&mm,&ss,&mmss);
                fprintf(fpp,"   %.2f  %.2f     ",xx,yy);
             //   sprintf(command,"%d",l2[j]);  now l2Digits
                l2Digits = QString::number(l2[jjj]);
                for (int k=0; k<=numbrv-3; k++)
                {
                   fprintf(fpp," %c  ", l2Digits[k].toLatin1());
                }
                fprintf(fpp,"        %8.5f        %8.5f         %8.5f\n",mm,ss,mmss);
             }
            fclose(fp);

            fprintf(fpp,"\n");
            fprintf(fpp," -------------------------------------------------------------------------------------------------\n");
            fprintf(fpp,"\n");
            fprintf(fpp,"\n");

            fp=fopen("Ans","r");
            for (int i=1; i<=chk; i++)
            {
                d[i]=i;
                fscanf(fp,"%d %f %f %f %f %f",&p1[i],&x[i],&y[i],&m[i],&s[i],&ms[i]);
                ms[i]=-ms[i];
             }
            fclose(fp);

            hpsort(chk,ms,d);

            fp1=fopen("Max","w");
            for (int i=1; i<=chk; i++)
            {
                jjj=d[i];
                fprintf(fp1,"%d	%.2f	%.2f	%.5f 	%.5f	",p1[jjj],x[jjj],y[jjj],m[jjj],s[jjj]);
                fprintf(fp1,"	%.5f\n",-ms[i]);
            }
            fclose(fp1);

      //      fprintf(fpp,"\n");
            fprintf(fpp," %d ORDERED solutions for large |mean|/sigma: \n",l);
            fprintf(fpp," ********************************************\n");
            fprintf(fpp," -------------------------------------------------------------------------------------------------\n");
            fprintf(fpp,"\n");
  
            fprintf(fpp,"   solutions     ");
            for (int i=1; i<=2*(numbrv-4)-1; i++)
            {
                fprintf(fpp,"*");
            }
            if (2*(numbrv-4)-1 == -1)
            {
               fprintf(fpp," At Levels ");
            }
            else
            {
               fprintf(fpp," At Levels ");
            }
            for (int i=1; i<=2*(numbrv-4); i++)
            {
                // printf("*");
                fprintf(fpp,"*");
            }
            fprintf(fpp,"        mean            sigma          |mean|/sigma\n");
            fprintf(fpp,"  ( %s  %s )   ",  externalXName.toLatin1().constData(),
                                             externalYName.toLatin1().constData());
            for (int i = 0; i < externalFixedNames.size(); i++) {
                  fprintf(fpp," %s  ", externalFixedNames[i].toLatin1().constData());
             }

            fprintf(fpp,"\n");
            fprintf(fpp,"\n");
            fp=fopen("Max","r");
            for (int i=1; i<=l; i++)
            {
                fscanf(fp,"%d %f %f %f %f %f",&jjj,&xx,&yy,&mm,&ss,&mmss);
                fprintf(fpp,"   %.2f  %.2f     ",xx,yy);
             //   sprintf(command,"%d",l2[j]);
                l2Digits = QString::number(l2[jjj]);
                for (int k=0; k<=numbrv-3; k++)
                {
                      fprintf(fpp," %c  ",l2Digits[k].toLatin1());
                 }
                fprintf(fpp,"        %8.5f        %8.5f         %8.5f\n",mm,ss,mmss);
            }
            fclose(fp);
            fprintf(fpp,"\n");
            fprintf(fpp," -------------------------------------------------------------------------------------------------\n");
        //    fprintf(fpp,"\n");
        //    fprintf(fpp,"\n");

            free(p1);
            free(d);
            free(x);
            free(y);
            free(m);
            free(s);
            free(ms);

            break;
     }
     fclose(fpp);
}

QString HPDOWModifyWeights::getL2Digits(int j){
   return QString::number(l2[j]);
}

QString HPDOWModifyWeights::getL1Digit(int j){
   return QString::number(l1[j]);
}

QStringList HPDOWModifyWeights::getOWProjectWeights(){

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

 void HPDOWModifyWeights::preparePointsOrdered(QString aProject, QString aRunNumber){
     // read the visual file and the points file
 //    QDir dir(homeDir.absoluteFilePath(aProject));

     QString projectDirName = homeDir.absoluteFilePath(aProject);

//     if (aProject == ""){
         // take first selection
//         newProjectDirName = selectedNames[0] + ".dat";
//     } else {
//         newProjectDirName = dir.absoluteFilePath(aProject) + ".dat";
//     }
     QFile aFile(projectDirName + "/vs.dat"  + aRunNumber);
     QFile bFile(projectDirName + "/pt2.dat" + aRunNumber);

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


 QStringList HPDOWModifyWeights::getVarNames(QString OWProject, QString aProject)
 {
     QDir dir(homeDir.absoluteFilePath(OWProject));
     QString newProjectDirName;

     newProjectDirName = dir.absoluteFilePath(aProject) + ".dat";

     QFile aFile(newProjectDirName + "/rv.dat"); // the variable names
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
     }
     return varNames;
 }

 QString HPDOWModifyWeights::getXName(QStringList theXs, QStringList theOptSelects, QString aProject, QStringList theNames){
      int anIndex, anotherIndex;
      anIndex = 0;
      anotherIndex = 0;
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

 QString HPDOWModifyWeights::getExternalXName(QStringList theXs, QStringList theOptProjects, QString aProject){
      int anIndex, anotherIndex;
      anIndex = 0;
      anotherIndex = 0;
      // find which list entry
      for (int i = 0; i < theOptProjects.size(); i++){
          if (aProject == theOptProjects[i]){
                 anIndex = i;
          }
      }
      anotherIndex =  theXs[anIndex].toInt();
      return "x0" + QString::number(anotherIndex);
 }

 QString HPDOWModifyWeights::getYName(QStringList theYs, QStringList theOptSelects, QString aProject, QStringList theNames){
     int anIndex, anotherIndex;
     anIndex = 0;
     anotherIndex = 0;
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

 QString HPDOWModifyWeights::getExternalYName(QStringList theYs, QStringList theOptSelects, QString aProject){
      int anIndex, anotherIndex;
      anIndex = 0;
      anotherIndex = 0;
      // find which list entry
      for (int i = 0; i < theOptSelects.size(); i++){
          if (aProject == theOptSelects[i]){
              anIndex = i;
          }
      }
      anotherIndex =  theYs[anIndex].toInt();
      return "x0" + QString::number(anotherIndex);
 }

 void  HPDOWModifyWeights::readRunList(QString projectName){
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

 void HPDOWModifyWeights::prepareXYLists(QString aProject, QString run){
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

 bool HPDOWModifyWeights::testXYLists(){
     bool result = true;
     for (int i =  0; i < xList.size(); i ++){
         result = result && (xList[i] == xList[0]);
         result = result && (yList[i] == yList[0]);
     }
     return result;
 }

 QStringList HPDOWModifyWeights::getVarNames(QString aProject)
 {
     QDir dir(homeDir.absoluteFilePath(OWProjectName));

     QString newProjectDirName;

     if (aProject == ""){
         // take first selection
         newProjectDirName = selectedNames[0] + ".dat";
     } else {
         newProjectDirName = dir.absoluteFilePath(aProject) + ".dat";
     }
     QFile aFile(newProjectDirName + "/" + varFileB); // the variable names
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
     }
     return varNames;
 }

 QString HPDOWModifyWeights::getXName(QString aProject, QStringList theNames){
      int anIndex, anotherIndex;
      anIndex = 0;
      anotherIndex = 0;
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

 QString HPDOWModifyWeights::getYName(QString aProject, QStringList theNames){
     int anIndex, anotherIndex;
     anIndex = 0;
     anotherIndex = 0;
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

 void  HPDOWModifyWeights::setCommFiles(QString aRun){


     QString fileName;

     commFiles.clear();


     for (int i = 1; i < 4; i++){
        for (int j = 1; j < 4; j++){

            fileName = "comm" + QString::number(i) + QString::number(j);

            commFiles << fileName;
        }
     }



     // and copy the  files to the ow project
     for (int j = 0; j < commFiles.size(); j++){
         QString inputFileName = origOptProject + "/" + commFiles[j];
         QString outputFileName = newProjectDirName + "/" + commFiles[j];
 //        if (inputFile.exists()){
         copyFile(inputFileName, outputFileName);
          // add error check?
//          }
     }

 }

 void  HPDOWModifyWeights::setX25Files(QString aRun){
     QString aName = "x25";
     QStringList names;
     QString fileName;
     names.clear();
     X25Files.clear();

  //   names << ".ans" << ".com" << ".dat" << ".plt";

     if (spreadState){
         names << ".ans" << ".com" << ".dat" << ".plt" <<
                  "s.ans" << "s.com" << "s.dat" << "s.plt";
     } else {
         names << ".ans" << ".com" << ".dat" << ".plt" ;
     }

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
 //        if (inputFile.exists()){
         copyFile(inputFileName, outputFileName);
          // add error check?
//          }
     }

 }

 void  HPDOWModifyWeights::setY25Files(QString aRun){
     QString aName = "y25";
     QStringList names;
     QString fileName;
     names.clear();
     Y25Files.clear();
     if (spreadState){
         names << ".ans" << ".com" << ".dat" << ".plt" <<
                  "s.ans" << "s.com" << "s.dat" << "s.plt";
     } else {
         names << ".ans" << ".com" << ".dat" << ".plt" ;
     }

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
 //        if (inputFile.exists()){
         copyFile(inputFileName, outputFileName);
          // add error check?
//          }
     }

 }

 QStringList HPDOWModifyWeights::getOWOptProjectRuns(){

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

QString HPDOWModifyWeights::createCommonPoints(QString commonPointsFile, QString pointsFileName, QString sigsFileName){
     bool opensOK;
     QString aLine;
     QStringList aSplit;
     bool found;
     QStringList xCommon;
     QStringList yCommon;
     QStringList sigCommon;
     int pointCount;
     int sigCount;
     QString commonPointCount;

     QString pointsRunName;
     QString sigsRunName;
     QString xVal, yVal, sigVal;
     QStringList xFound;
     QStringList yFound;
     QStringList otherSigsFound;
     QStringList minsFound;
     QStringList sigFound;
     QString minPointsFile;
     minPointsFile ="minSigs";

     QDir dir(homeDir.absoluteFilePath(OWProjectName));

     QFile outFile(dir.absoluteFilePath(commonPointsFile));

     QFile minFile(dir.absoluteFilePath(minPointsFile));
     // initialize common points to info in first selected file
     QDir dirOpt(homeDir.absoluteFilePath(selectedNames[0]));

     pointsRunName = pointsFileName + ".run" + projectRuns[0];
     sigsRunName   = sigsFileName + ".run" + projectRuns[0];
     xFound.clear();
     yFound.clear();
     minsFound.clear();
     sigCommon.clear();
     sigCommon << sigsFrom(sigsRunName);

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
         // read in the sigmas for the other file
         for (int i = 1; i < selectedNames.size(); i++){
             QStringList x,y,sig;
             QDir dirOpt(homeDir.absoluteFilePath(selectedNames[i]));

             pointsRunName = pointsFileName + ".run" + projectRuns[i];
             sigsRunName   = sigsFileName + ".run" + projectRuns[i];

             otherSigsFound.clear();
             otherSigsFound << sigsFrom(sigsRunName);

             QFile inFile(dirOpt.absoluteFilePath(pointsRunName));
             opensOK = inFile.open(QIODevice::ReadOnly);
             QTextStream input(&inFile);
             pointCount = 0; sigCount = 0;
             x.clear(); y.clear(); sig.clear();
             while ( !input.atEnd() ){
               aLine = input.readLine();
               if (aLine == "none"){
                   // no common points
                   return "0";
               }
               aSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
              // now test that the points exist in the common points list

               xVal = aSplit[0]; yVal = aSplit[1]; sigVal = otherSigsFound[sigCount];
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

                           // now determine which has the minium sigma
                           if (sigVal.toFloat() < sigCommon[j].toFloat()){
                               sigFound << sigVal;
                           }else {
                               sigFound << sigCommon[j];
                           }
                       }
                   }
             } // end for j
                 sigCount++;
             } // end while input
             inFile.close();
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
             // reset the common with the found info before loop
             if (i< selectedNames.size()-1){
             xCommon.clear();
             yCommon.clear();
             sigCommon.clear();
             xCommon << xFound;
             yCommon << yFound;
             sigCommon << sigFound;
             pointCount = 0;
             sigCount   = 0;
             xFound.clear();
             yFound.clear();
             sigFound.clear();
             }

          } // end for i
          // output the common list
         outFile.open(QIODevice::WriteOnly);
         if (opensOK){

           QTextStream output(&outFile);
           for (int i = 0; i < xFound.size(); i++){
               output << xFound[i] + " " + yFound[i] + "\n";
           }
           outFile.close();
     }
 } // end if exists
     commonPointCount = QString::number(xFound.size());
     return commonPointCount;
 }


void HPDOWModifyWeights::findCommonPoints(){

    QString commonPointsFile;

    commonPointsFile = "commonFile";

    numberPointsList.clear();
    if (fileNameList.size() == 1){
        commonPointsFile = "commonFile";
        numberPointsList <<
        createCommonPoints( commonPointsFile, fileNameList[0], sigsNameList[0]);
    }
    if (fileNameList.size() == 5){
      for (int i = 0; i < fileNameList.size(); i++){
        commonPointsFile = "commonFile" + QString::number(i+1);
        numberPointsList <<
        createCommonPoints( commonPointsFile, fileNameList[i], sigsNameList[i]);
      }
    }
    int listCount = 0;
    if (fileNameList.size() == 9){
        for (int i = 1; i <= 3; i++){
            for (int j = 1; j <= 3; j++){
            commonPointsFile = "commonFile" + QString::number(i) + QString::number(j);
        numberPointsList <<
        createCommonPoints( commonPointsFile, fileNameList[listCount], sigsNameList[listCount]);
        listCount++;
            }
        }
    }
 }

void HPDOWModifyWeights::createSigmaFileNameList(){
   fileNameList.clear();
   sigsNameList.clear();
   QString pointsFileName;
   QString pointsRunName;
   QString sigsFileName;
   QString sigsRunName;
   bool opensOK;
   // use first project to determine plot file names
   QDir dirOpt(homeDir.absoluteFilePath(selectedNames[0]));
   // for 2 design variables and no fixed level
   pointsFileName = "x25.plt";
   sigsFileName   = "x25.com";
   pointsRunName = pointsFileName + ".run" + projectRuns[0];
   sigsRunName   = sigsFileName + ".run" + projectRuns[0];
   QFile inFile(dirOpt.absoluteFilePath(pointsRunName));
   if (inFile.exists()){

       opensOK = inFile.open(QIODevice::ReadOnly);
       // the file name is x25.plt
       if (opensOK){
       fileNameList << pointsFileName;
       inFile.close();
       }
   }
   QFile inFile2(dirOpt.absoluteFilePath(pointsRunName));
   if (inFile2.exists()){

       opensOK = inFile2.open(QIODevice::ReadOnly);
       // the file name is x25.com
       if (opensOK){
       sigsNameList << sigsFileName;
       inFile2.close();
       }
   }


    pointsRunName = "x25_1.plt.run" + projectRuns[0];
    // trying for x25_1.plt

    QFile inFile3(dirOpt.absoluteFilePath(pointsRunName));
    opensOK = inFile3.open(QIODevice::ReadOnly);
    if (opensOK){
        for (int i = 1; i<=5; i++){
         // add 5 files to list
             pointsFileName = "x25_" + QString::number(i) + ".plt";
             fileNameList << pointsFileName;
        }
         inFile3.close();
     }

    sigsRunName = "x25_1.com.run" + projectRuns[0];
    QFile inFile4(dirOpt.absoluteFilePath(sigsRunName));
    opensOK = inFile4.open(QIODevice::ReadOnly);
    if (opensOK){
        for (int i = 1; i<=5; i++){
         // add 5 files to list
             sigsFileName = "x25_" + QString::number(i) + ".com";
             sigsNameList << sigsFileName;
        }
         inFile4.close();
     }


    pointsRunName = "x25_11.plt.run"  + projectRuns[0];
    // trying for x25_11.plt
    QFile inFile5(dirOpt.absoluteFilePath(pointsRunName));
    opensOK = inFile5.open(QIODevice::ReadOnly);
    if (opensOK){
        for (int i = 1; i<=3; i++){
            for (int j = 1; j<=3; j++){
         // add 9 files to list
             pointsFileName = "x25_" + QString::number(i) +
                  QString::number(j) + ".plt";
             fileNameList << pointsFileName;
        }
     }
        inFile5.close();
    }

    sigsRunName = "x25_11.com.run"  + projectRuns[0];
    // trying for x25_11.com
    QFile inFile6(dirOpt.absoluteFilePath(sigsRunName));
    opensOK = inFile6.open(QIODevice::ReadOnly);
    if (opensOK){
        for (int i = 1; i<=3; i++){
            for (int j = 1; j<=3; j++){
         // add 9 files to list
             sigsFileName = "x25_" + QString::number(i) +
                  QString::number(j) + ".com";
             sigsNameList << pointsFileName;
        }
     }
        inFile6.close();
    }


  //  pointsRunName = "y25_11.plt.run"  + projectRuns[0];
    pointsRunName = "y25_11.plt";  // should have run
    // trying for y25_11.plt
    QFile inFile7(dirOpt.absoluteFilePath(pointsRunName));
    opensOK = inFile7.open(QIODevice::ReadOnly);
    if (opensOK){
        for (int i = 1; i<=3; i++){
            for (int j = 1; j<=3; j++){
         // add 9 files to list
             pointsFileName = "y25_" + QString::number(i) +
                  QString::number(j) + ".plt";
             fileNameList << pointsFileName;
        }

     }
        inFile7.close();
    }
}

void HPDOWModifyWeights::createSpreadFileNameList(){
   fileNameList.clear();
   QString pointsFileName;
   QString pointsRunName;
   bool opensOK;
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
       fileNameList << pointsFileName;
       inFile.close();
       }
   }

    pointsRunName = "x25_1s.plt.run" +
                projectRuns[0];
    // trying for x25_1s.plt

    QFile inFile2(dirOpt.absoluteFilePath(pointsRunName));
    opensOK = inFile2.open(QIODevice::ReadOnly);
    if (opensOK){
        for (int i = 1; i<=5; i++){
         // add 5 files to list
             pointsFileName = "x25_" + QString::number(i) + "s.plt";
             fileNameList << pointsFileName;
        }
         inFile2.close();
     }

    pointsRunName = "x25_11s.plt.run"  + projectRuns[0];
    // trying for x25_11s.plt
    QFile inFile3(dirOpt.absoluteFilePath(pointsRunName));
    opensOK = inFile3.open(QIODevice::ReadOnly);
    if (opensOK){
        for (int i = 1; i<=3; i++){
            for (int j = 1; j<=3; j++){
         // add 9 files to list
             pointsFileName = "x25_" + QString::number(i) +
                  QString::number(j) + "s.plt";
             fileNameList << pointsFileName;
        }
     }
        inFile3.close();
    }

  //  pointsRunName = "y25_11s.plt.run"  + projectRuns[0];
    pointsRunName = "y25_11s.plt";  // should have run
    // trying for y25_11s.plt
    QFile inFile4(dirOpt.absoluteFilePath(pointsRunName));
    opensOK = inFile4.open(QIODevice::ReadOnly);
    if (opensOK){
        for (int i = 1; i<=3; i++){
            for (int j = 1; j<=3; j++){
         // add 9 files to list
             pointsFileName = "y25_" + QString::number(i) +
                  QString::number(j) + "s.plt";
             fileNameList << pointsFileName;
        }

     }
        inFile4.close();
    }
}

// creates OWRP file
void HPDOWModifyWeights::formResultsSimple()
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

   fp4=fopen("OWRP","w");
   fprintf(fp4,"%d\n", selectedNames.size());
   for (int i=0; i< selectedNames.size(); i++)
   {fprintf(fp4,"%s\n",projectNames[i].toLatin1().constData());}
   for (int i=0; i< selectedNames.size(); i++)
      {   newProjectDirName = QDir::homePath() + "/" +
               HPDOWToolsPagePtr->getOWProjectName() + "/" + selectedNames[i]+ ".dat";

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
 //  for (int i=0; i < V2SubList.size(); i++)
      V2SubList = V2List[i];

    //   for (int j=0; j<2; j++){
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
 ////    {fprintf(fp4,"%d\n",comm2);}
   {fprintf(fp4,"%s\n",numberPointsList[0].toLatin1().constData());}

   if (numbrv > 2)
     {for (int i=0; i < numberPointsList.size(); i++)
         {fprintf(fp4,"%s\n",numberPointsList[i].toLatin1().constData());}
     }
 //  if (numbrv > 3)
 //    {fprintf(fp4,"%d\n",l0);
  //    for (int i=1; i<=l0; i++)
  //       {fprintf(fp4,"%d	%d	%d\n",l1[i],l2[i],comm[i]);}
  //   }
   fclose(fp4);
}
/*
void HPDOWModifyWeights::createOWPlotInfoTable()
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
*/
/*
void HPDOWModifyWeights::fillOWPlotInfoTable()
{
     QTableWidgetItem *dummyWidgetItem;
    // making column 0 not selectable
     for (int i = 0; i <= 2; i++) {
        dummyWidgetItem = new QTableWidgetItem("");
        dummyWidgetItem->setFlags(Qt::NoItemFlags);
        OWPlotInfoTable->setItem(i, 0, dummyWidgetItem);
     }
}
*/
QStringList HPDOWModifyWeights::sigsFrom(QString sigsRunName){
   QStringList sigResult;
   QString aLine;
   QStringList aSplit;
   sigResult.clear();
   bool opensOK;
   QDir dirOpt(homeDir.absoluteFilePath(selectedNames[0]));

   QFile inFile(dirOpt.absoluteFilePath(sigsRunName));
   if (inFile.exists()){
       opensOK = inFile.open(QIODevice::ReadOnly);

       if (opensOK){
          QTextStream input(&inFile);

          while ( !input.atEnd() ){

           aSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
           sigResult << aSplit[3];
          }

          inFile.close();
       }
}
   return sigResult;
}

QStringList HPDOWModifyWeights::readLevel(QString lvFileName){
    QDir dir(homeDir.absoluteFilePath(OWProjectName));

    QFile inFile(dir.absoluteFilePath(lvFileName));
    QString aLine;
    QStringList aSplit;
    QStringList result;
    bool opensOK;

    if (inFile.exists()){
        opensOK = inFile.open(QIODevice::ReadOnly);

        if (opensOK){
           QTextStream input(&inFile);

           while ( !input.atEnd() ){
            aLine = input.readLine();
            aSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
            result << aSplit[0];
           }

           inFile.close();
        }
     }
     return result;
}

void HPDOWModifyWeights::OWAddPoint1(int option, float a, float b){

int i,j,ki,kj,nub1;

float x[10],y[10],m[10][10],s[10][10],u[10][10],v[10][10];

float xm[10],xs[10],xu[10],xv[10],ym[10],ys[10],yu[10],
      yv[10],xx,yy,mm,ss,uu,vv;

FILE *fp,*fp1,*fp2;

int len;
len = 0;
//option=atoi(argv[1]);
//a=atof(argv[2]);
//b=atof(argv[3]);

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
  {system("cp Addpt.plt Addpt.plt0");}
}

void HPDOWModifyWeights::OWAddPoint2(int option, float a, float b){

int i,j,ki,kj,nub1;
//float x[5],y[5],m[5][5],s[5][5],xm[5],xs[5],ym[5],ys[5],xx,yy,mm,ss,zmin,zmax,a,b;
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
  {system("cp Addpt.plt Addpt.plt0");}

}

void HPDOWModifyWeights::OWCommon()
{
int i,nub1,j,nub2;
float x,y,xx,yy,mm,ss,ms;

FILE *fp,*fp1,*fp2;

fp1 = fopen("commset","r");
i=0;
while (!feof(fp1))
  {fscanf(fp1,"%f %f",&x,&y);
   i++;
  }
nub1=i-1;
fclose(fp1);

fp2 = fopen("dataset","r");
j=0;
while (!feof(fp2))
  {fscanf(fp2,"%f %f %f %f %f",&xx,&yy,&mm,&ss,&ms);
   j++;
  }
nub2=j-1;
fclose(fp2);

fp = fopen("ansset","w");
fp1 = fopen("commset","r");
for (i=0; i<=nub1-1; i++)
   {fscanf(fp1,"%f %f",&x,&y);
    fp2 = fopen("dataset","r");
    for (j=0; j<=nub2-1; j++)
       {fscanf(fp2,"%f %f %f %f %f",&xx,&yy,&mm,&ss,&ms);
        if (fabs(x-xx)<=0.0001 && fabs(y-yy)<=0.0001)
          {fprintf(fp,"%.2f       %.2f       %.5f    %.5f    %.5f\n",xx,yy,mm,ss,ms);
           break;
          }
       }
    fclose(fp2);
   }
fclose(fp1);
fclose(fp);

}

void HPDOWModifyWeights::OWCompare(int k){

int d,i,nub1,j,nub2,numbcomm;
int d1;
float x,y,xx,yy;
//char command[200];
FILE *fp,*fp1,*fp2;
QString setName;

numbcomm = 0;
if (k == 1){

   //     system("mv set1 Cprpt.out");
   copyFile("set1", "Cprpt.out" );
   fp1 = fopen("Cprpt.out","r");
   i=0;
   while (!feof(fp1)){
     fscanf(fp1,"%f %f",&x,&y);
      i++;
   }
   numbcomm=i-1;
   fclose(fp1);
   fp=fopen("temp","w");
   fprintf(fp,"%d",numbcomm);
   fclose(fp);
   goto s100;
  }
    copyFile("set1", "Cprpt.in1" );
    copyFile("set2", "Cprpt.in2" );

for (d=2; d<=k; d++){
   fp1 = fopen("Cprpt.in1","r");
   i=0;
   while (!feof(fp1)){
      fscanf(fp1,"%f %f",&x,&y);
      i++;
   }
   nub1=i-1;
   fclose(fp1);

   fp2 = fopen("Cprpt.in2","r");
   j=0;
   while (!feof(fp2)){
      fscanf(fp2,"%f %f",&xx,&yy);
      j++;
   }
   nub2=j-1;
   fclose(fp2);

   numbcomm=0;
   fp  = fopen("Cprpt.out","w");
   fp1 = fopen("Cprpt.in1","r");
   for (i=0; i<=nub1-1; i++){
      fscanf(fp1,"%f %f",&x,&y);
      fp2 = fopen("Cprpt.in2","r");
      for (j=0; j<=nub2-1; j++){
          fscanf(fp2,"%f %f",&xx,&yy);
         if (fabs(x-xx)<=0.0001 && fabs(y-yy)<=0.0001){
            fprintf(fp,"%.2f       %.2f\n",x,y);
            numbcomm++;
         }
        }  //end for
      fclose(fp2);
     }

   fclose(fp1);
   fclose(fp);

   fp=fopen("temp","w");
   fprintf(fp,"%d",numbcomm);
   fclose(fp);

 ////  system("rm Cprpt.in1");
////   system("rm Cprpt.in2");
   if (d <= k-1){
       copyFile("Cprpt.out", "Cprpt.in1");
       ////system("cp Cprpt.out Cprpt.in1");
      d1 = d + 1;
      setName = "set" + QString::number(d1);
      copyFile(setName, "Cprpt.in2");
 //     sprintf(command,"cp set%d Cprpt.in2",d1);
 //     system(command);
 //     sprintf(command,"rm set%d",d1);
 //     system(command);}
    }
 }

s100:

if (numbcomm==0){
   fp1 = fopen("Cprpt.out0","w");
   fprintf(fp1,"none\n");
   fprintf(fp1,"0       0");
   fclose(fp1);
   copyFile("Cprpt.out0", "Cprpt.out");
  } else{

    copyFile("Cprpt.out", "Cprpt.out0");

 //   system("cp Cprpt.out Cprpt.out0");
    }

}

void HPDOWModifyWeights::OWWeight1(float a){

int i,nub1;
float x,y,m,s,ms;

FILE *fp1,*fp2;


fp1 = fopen("set0","r");
i=0;
while (!feof(fp1))
{  fscanf(fp1,"%f %f %f %f %f",&x,&y,&m,&s,&ms);
   i++;
}
nub1=i-1;
fclose(fp1);

fp1 = fopen("set0","r");
fp2 = fopen("set1","w");
for (i=0; i<=nub1-1; i++)
{  fscanf(fp1,"%f %f %f %f %f",&x,&y,&m,&s,&ms);
   fprintf(fp2,"%.2f       %.2f       %.5f    %.10f    %.5f\n",x,y,a*m,a*a*s*s,ms);
}
fclose(fp1);
fclose(fp2);

}

void HPDOWModifyWeights::OWWeight2(float b){

int i,nub1;
float x,y,m,s,ms,xx,yy,mm,ss,mmss;

FILE *fp,*fp1,*fp2;

fp1 = fopen("set1","r");
i=0;
while (!feof(fp1))
  {fscanf(fp1,"%f %f %f %f %f",&x,&y,&m,&s,&ms);
   i++;
  }
nub1=i-1;
fclose(fp1);

fp = fopen("ansset","w");
fp1 = fopen("set1","r");
fp2 = fopen("set2","r");
for (i=0; i<=nub1-1; i++)
   {fscanf(fp1,"%f %f %f %f %f",&x,&y,&m,&s,&ms);
    fscanf(fp2,"%f %f %f %f %f",&xx,&yy,&mm,&ss,&mmss);
    fprintf(fp,"%.2f	%.2f	%.5f    %.10f    %.5f\n",x,y,m+b*mm,s+b*b*ss*ss,ms);
   }
fclose(fp1);
fclose(fp2);
fclose(fp);

}

void HPDOWModifyWeights::OWWeight3(){

int i,nub1,nubmin,nubmax;
float xx,yy,mm,ss,ms,s,min_ss,max_ms;

FILE *fp,*fp1,*fp2;
fp1 = fopen("set1","r");
i=0;
while (!feof(fp1))
  {fscanf(fp1,"%f %f %f %f %f",&xx,&yy,&mm,&ss,&ms);
   i++;
  }
nub1=i-1;
fclose(fp1);


fp2 = fopen("ans","w");
fp1 = fopen("set1","r");

for (i=0; i<=nub1-1; i++)
{fscanf(fp1,"%f %f %f %f %f",&xx,&yy,&mm,&ss,&ms);
    s=sqrt(ss);
    fprintf(fp2,"%.2f	%.2f	%.5f    %.5f    %.5f\n",xx,yy,mm,s,fabs(mm)/s);
 }
fclose(fp1);
fclose(fp2);

fp2 = fopen("ans","r");
fscanf(fp2,"%f %f %f %f %f",&xx,&yy,&mm,&ss,&ms);

min_ss=ss;

max_ms=ms;
for (i=1; i<=nub1-1; i++)
   {fscanf(fp2,"%f %f %f %f %f",&xx,&yy,&mm,&ss,&ms);
    if (ss < min_ss)
      {
       min_ss=ss;
      }
    if (ms > max_ms)
      {
       max_ms=ms;
      }
   }
fclose(fp2);

fp1 = fopen("min","w");
fp2 = fopen("max","w");
if (nub1==0)
  {fprintf(fp1,"none\n");
   fprintf(fp1,"0	0");
   fprintf(fp2,"none\n");
   fprintf(fp2,"0	0");}
else
  {nubmin=0;
   fp = fopen("ans","r");
   for (i=0; i<=nub1-1; i++)
      {fscanf(fp,"%f %f %f %f %f",&xx,&yy,&mm,&ss,&ms);
       if (fabs(min_ss-ss)<=0.000001)
         {fprintf(fp1,"%.2f	%.2f\n",xx,yy);
          nubmin++;}
      }
   fclose(fp);

   nubmax=0;
   fp = fopen("ans","r");
   for (i=0; i<=nub1-1; i++)
      {fscanf(fp,"%f %f %f %f %f",&xx,&yy,&mm,&ss,&ms);
       if (fabs(max_ms-ms)<=0.000001)
         {fprintf(fp2,"%.2f	%.2f\n",xx,yy);
          nubmax++;}
      }
   fclose(fp);
  }
fclose(fp1);
fclose(fp2);

}
int HPDOWModifyWeights::aCommonPoint(float x, float y) {

   int result = 0;
   bool opensOK;
   float xx, yy;
   QString aLine;
   QStringList aSplit;
   QFile commonFile(commonPointsFilePath);
   if (commonFile.exists()){
       opensOK = commonFile.open(QIODevice::ReadOnly);

       if (opensOK){
          QTextStream input(&commonFile);

          while ( !input.atEnd() ){
           aLine = input.readLine();
           aSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
           xx = float(aSplit[0].toFloat());
           yy = float(aSplit[1].toFloat());
           if (fabs( xx-x)<=0.000001 && fabs( yy-y)<=0.000001)
                result = true;
          } // end while

          commonFile.close();
       } // end if
   }
   return result;

}

// altered to test for common points
void HPDOWModifyWeights::OWWeight3A(){

int i,nub1,nub2,nubmin,nubmax;
float xx,yy,mm,ss,ms,s,min_ss,max_ms;

FILE *fp,*fp1,*fp2;
fp1 = fopen("set1","r");
i=0;
while (!feof(fp1))
  {fscanf(fp1,"%f %f %f %f %f",&xx,&yy,&mm,&ss,&ms);
   i++;
  }
nub1=i-1;
fclose(fp1);


fp2 = fopen("ans","w");
fp1 = fopen("set1","r");
nub2 = 0;
for (i=0; i<=nub1-1; i++)
{fscanf(fp1,"%f %f %f %f %f",&xx,&yy,&mm,&ss,&ms);
    if (aCommonPoint(xx,yy)){
    nub2++;
    s=sqrt(ss);
    fprintf(fp2,"%.2f	%.2f	%.5f    %.5f    %.5f\n",xx,yy,mm,s,fabs(mm)/s);
 //   if (aCommonPoint(xx,yy)){
        // initialize min_ss and max_ms
    //    min_ss=s; max_ms=fabs(mm)/s;
    }
 }
fclose(fp1);
fclose(fp2);

fp2 = fopen("ans","r");
fscanf(fp2,"%f %f %f %f %f",&xx,&yy,&mm,&ss,&ms);

min_ss=ss;

max_ms=ms;
for (i=0; i<nub2; i++)
   {fscanf(fp2,"%f %f %f %f %f",&xx,&yy,&mm,&ss,&ms);
         //  if (aCommonPoint(xx,yy)){
    if (ss < min_ss)
      {
       min_ss=ss;
      }
    if (ms > max_ms)
      {
       max_ms=ms;
      }
//}
   }
fclose(fp2);

fp1 = fopen("min","w");
fp2 = fopen("max","w");
if (nub1==0 || nub2==0)
  {fprintf(fp1,"none\n");
   fprintf(fp1,"0	0");
   fprintf(fp2,"none\n");
   fprintf(fp2,"0	0");}
else
  {nubmin=0;
   fp = fopen("ans","r");
   for (i=0; i< nub2; i++)
      {fscanf(fp,"%f %f %f %f %f",&xx,&yy,&mm,&ss,&ms);
     //  if (aCommonPoint(xx,yy)){
       if (fabs(min_ss-ss)<=0.000001)
         {fprintf(fp1,"%.2f	%.2f\n",xx,yy);
          nubmin++;}
     //  }
      }
   fclose(fp);

   nubmax=0;
   fp = fopen("ans","r");
   for (i=0; i< nub2; i++)
      {fscanf(fp,"%f %f %f %f %f",&xx,&yy,&mm,&ss,&ms);
    //   if (aCommonPoint(xx,yy)){
       if (fabs(max_ms-ms)<=0.000001)
         {fprintf(fp2,"%.2f	%.2f\n",xx,yy);
          nubmax++;}
     // }
   }
   fclose(fp);
  }
fclose(fp1);
fclose(fp2);

}

bool HPDOWModifyWeights::someLen(QString inputName){
       QFile inputFile(inputName);
       long long len = 0;
       len= inputFile.size();
       return len > 0;
}

void HPDOWModifyWeights::copyFile(QString inputName, QString outputName){
   QFile inputFile(inputName);
   QFile outputFile(outputName);
 //  QString outputFileName = outputName;
   int len = 0;
   if (inputFile.exists()){
       if (outputFile.exists()){
           outputFile.remove();
       }
    //len = inputFile.copy(outputFileName);
       len = QFile::copy(inputFile.fileName(),outputFile.fileName());
       if (!(len == 1)){
           QMessageBox::warning(this, "", "CopyFile error !");

       }
   }
}


void HPDOWModifyWeights::generatePlot() {
    int numb;
 //   int chk1;
    QString chkString;
    QString plotParms;

    FILE *fp;

    QDateTime theDateInfo = QDateTime::currentDateTime();

    QString  theDateString;

//    QStringList varNames;
    QString projectDirName;
 //   QString theXName, theYName;
    QStringList plotFiles;
    QString plotName;
    QString aLegend;

    projectDirName = homeDir.absoluteFilePath( OWProjectName );
    homeDir.cd(projectDirName);
    QDir::setCurrent(projectDirName);
    // standard plot parameters for Grace
    plotParms = QCoreApplication::applicationDirPath() + "/PlotParms/PlotOW.g";

    copyFile(plotParms, "plotOW.g");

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
 void  HPDOWModifyWeights::addString(QString aFile, QString aString) {
        FILE *fp3;
        fp3 = fopen(aFile.toLatin1().constData(), "a");
        fprintf(fp3, "%s", aString.toLatin1().constData());
        fclose(fp3);
  }

 // Add the contents of aFileName to the resultFileName
 void  HPDOWModifyWeights::addFile(QString aFileName, QString resultFileName){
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

void HPDOWModifyWeights::fixForGrace( QString plotName, int numb ){
    FILE* fp3;
    QString fileName;
    fp3=fopen("myoptplot", "w");
    fclose(fp3);
    if (projectVariables.size() == 2){
       addString("myoptplot", "@target G0.S0 \n@type xy \n");
       addFile("com" , "myoptplot");
    }
 //   } else {
 //       addString("myoptplot", "@target G0.S0 \n@type xy \n");
  //      addFile("commonFile" + chkString, "myoptplot");
//    }

    addString("myoptplot", "@target G0.S1 \n@type xy \n");
    addFile("min" , "myoptplot");

    addString("myoptplot", "@target G0.S2 \n@type xy \n");
    addFile("max" , "myoptplot");

    addString("myoptplot", "@target G0.S3 \n@type xy \n");
    addFile("mins" , "myoptplot");

    addString("myoptplot", "@target G0.S4 \n@type xy \n");
    addFile("maxs" , "myoptplot");


    for (int i = 0; i < numb; i++){

        addString("myoptplot", "@target G0.S" + QString::number(i+5) +  "\n@type xy \n");

        fileName = QDir::homePath() + "/" + OWProjectName + "/" +
                   selectedNames[i] + ".dat/" + plotName;
        addFile( fileName, "myoptplot");
    }

 }

void HPDOWModifyWeights::generateDisplayPlot(){
    // copy parameter file to myoptplot.dat
    QString  projectDirName;
    int len;  // for result of execution
    projectDirName = homeDir.absoluteFilePath(OWProjectName);
    homeDir.cd(projectDirName);
    QDir::setCurrent(projectDirName);

    if (QFile::exists("myoptplot.dat")) {
        QFile::remove("myoptplot.dat");
    }

    copyFile ("plotOW.g", "myoptplot.dat");
    addFile  ("myoptplot", "myoptplot.dat");

    // use xmgrace to generate print and image
    QString plotCmd = "xmgrace -hardcopy -hdevice JPEG -autoscale xy -printfile myoptplot.jpeg myoptplot.dat";
    len = HPDVAOutputVariablesPagePtr->executeCommand(plotCmd, OWProjectName);
    plotCmd = "xmgrace -hardcopy -hdevice PostScript -autoscale xy -printfile myoptplot.ps myoptplot.dat";
    len = HPDVAOutputVariablesPagePtr->executeCommand(plotCmd, OWProjectName);

    len++;  // to avoid compiler warning, but need to add error check
}

