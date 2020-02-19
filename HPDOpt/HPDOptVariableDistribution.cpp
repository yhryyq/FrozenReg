// copyright 2019 Variability Associates

#include <QtGui>
#include "VariabilityWizard.h"
#include "HPDOpt/HPDOptVariableSelect.h"
#include "HPDOpt/HPDOptOptionsPage.h"
#include "HPDOpt/HPDOptZMeanResults.h"
#include "HPDOpt/HPDOptToolsPage.h"
//#include "HPDVA/HPDVAToolsPage.h"
#include "HPDOpt/HPDOptVariableDefine.h"
#include "HPDOpt/HPDOptVariableDistribution.h"
#include "HPDVA/HPDVAOutputVariablesPage.h"
#include "HPDOpt/HPDOptOldProject.h"
#include "HPDOpt/HPDOptCases.h"

extern HPDOptOptionsPage *HPDOptOptionsPagePtr;
extern HPDOptToolsPage *HPDOptToolsPagePtr;
extern HPDOptVariableSelect *HPDOptVariableSelectPtr;
//extern HPDVAToolsPage *HPDVAToolsPagePtr;
extern HPDOptVariableDefine *HPDOptVariableDefinePtr;
extern HPDOptVariableDistribution *HPDOptVariableDistributionPtr;
extern HPDVAOutputVariablesPage *HPDVAOutputVariablesPagePtr;
extern HPDOptOldProjectPage *HPDOptOldProjectPtr;
extern HPDOptCases *HPDOptCasesPtr;

HPDOptVariableDistribution::HPDOptVariableDistribution(QWidget *parent)
    : QWizardPage(parent)
{
    MaxNumberVariables = 20;
    NumberVariables    = 0;

    typeNames << tr("Normal")   << tr("Uniform") << tr("Exponential ")
              << tr("Datafile") << tr("Function");

    homeDir = QDir::homePath();

    theSSAnsFile                 = "optd.ans";
    anExeFile                    = "R000.exe";
    theVariableFile              = "R000.top";
    theDesignVariableFile        = "xv.dat";
    theDesignBoundsFile          = "xlv3.dat";
    theDesignDistributionsFile   = "sigma5.dat";
    theCCDesignDistributionsFile = "sigma7.dat";
    theCCDesignSigmasFile        = "sigma_d.dat";
    theCCLabDesignSigmasFile     = "sigma3.dat";
    aNumberFile                  = "wc.out";
    theTmpDataFile               = "tmp.dat";
    theTwoFile                   = "two.file";
    theDataFile                  = "R000.dat";
    aTmpFile                     = "R000_s.dat";
    aDataFile                    = "R000z1.file";
    theTmpAnsFile         = "tmp.ans";
    theTmpDatFile         = "tmp.dat";
    theVarFile            = "R000.var";
    anAnsFile             = "lv5.ans";
    aSigmaFile            = "zsigma.dat";
    aSub8File             = "tsub8s.ans";

    theCompiledTools  = QCoreApplication::applicationDirPath() + "/HPDOpt/Fortran/CompiledTools/Objects/";

    createProjectInfoTable();

    createVariablesTable();

    defineLayout();
}

void  HPDOptVariableDistribution::initializePage() {
    if (HPDOptToolsPagePtr->getProjectState() ==  HPDOptToolsPagePtr->newProject ){
       projectName = HPDOptToolsPagePtr->getOptProjectName();
       TAVAProjectName = HPDOptOptionsPagePtr->getTAVAProjectName();
       zNumber = HPDOptToolsPagePtr->getZTargetNumber() ;
       typeNumber = HPDOptToolsPagePtr->getTypeNumber();
       analytical = HPDOptToolsPagePtr->getTypeNumber() == "1";
       usingTava  = HPDOptToolsPagePtr->getComputationMethod() == "1";
       withTarget = HPDOptToolsPagePtr->getZTargetNumber() == "2";

    } else {
        // an old project
       projectName = HPDOptOldProjectPtr->getOptProjectName();
       TAVAProjectName = HPDOptOldProjectPtr->getTAVAProjectName();
       zNumber = HPDOptOldProjectPtr->getZTargetNumber() ;
       typeNumber = HPDOptOldProjectPtr->getTypeNumber();
       analytical = HPDOptOldProjectPtr->getTypeNumber() == "1";
       usingTava  = HPDOptOldProjectPtr->getComputationMethod() == "1";
       withTarget = HPDOptOldProjectPtr->getZTargetNumber() == "2";

       readDistributions ();
    }

    fillProjectInfoTable();

    getVariableInfo();    // Design Variables
    importVariableInfo(); // Random Variables
    fillVariablesTable();

    setButtonText(QWizard::CancelButton, "Cancel");
}

int HPDOptVariableDistribution::nextId() const {
  HPDOptVariableDistributionPtr->resetButtons();  // has back button

  HPDOptVariableDistributionPtr->refillVariablesTable();

  if (zNumber == "2"){  // with target
      return VariabilityWizard::HPD_Opt_ZMeanResults_Page;
  }
  return VariabilityWizard::HPD_Opt_Results_Page;
}

void  HPDOptVariableDistribution::resetButtons() {
    QList<QWizard::WizardButton> buttonlayout;
    buttonlayout << QWizard::Stretch  << QWizard::BackButton
           << QWizard::NextButton << QWizard::CancelButton ;
    wizard()->setButtonLayout(buttonlayout);
}

void HPDOptVariableDistribution::createProjectInfoTable() {
    projectInfoTable = new QTableWidget(1,6);
    projectInfoTable->horizontalHeader()->hide();
    projectInfoTable->verticalHeader()->hide();
    projectInfoTable->setShowGrid(false);
    projectInfoTable->setMaximumHeight(40);
}

void HPDOptVariableDistribution::fillProjectInfoTable() {
    QLabel *toolInfo;
    QLabel *projectInfo;
    QLabel *TAVAProjectInfo;

    QTableWidgetItem *blankInfo1;
    QTableWidgetItem *blankInfo2;
    QString toolInfoDescription;
    QString projectInfoDescription;
    QString TAVAProjectInfoDescription;
    QString blanks;
    QString twoNames;

    QString Spaces = QString(QChar::Nbsp) +
            QString(QChar::Nbsp) +
            QString(QChar::Nbsp) +
            QString(QChar::Nbsp);
    QTableWidgetItem *dummyWidgetItem;
    // first set all data not selectable
    for (int i = 0; i <= 5; i++){
         dummyWidgetItem = new QTableWidgetItem("");
         dummyWidgetItem->setFlags(Qt::NoItemFlags);
         projectInfoTable->setItem(0, i, dummyWidgetItem);
    }
    OptToolsName = HPDOptToolsPagePtr->getOptToolsName();
    toolInfoDescription = QString(tr("Path Selected:   ")) + Spaces + "<font color=red>" +
            OptToolsName + "</font>";
    projectInfoDescription = QString(tr("Project Name:")) + Spaces +
                             " <font color=red>" + projectName + "</font>";

    if (HPDOptToolsPagePtr->getProjectState() ==  HPDOptToolsPagePtr->newProject ){
        twoNames = HPDOptOptionsPagePtr->getDisplayNames();

    } else {
        // an old project
        twoNames = HPDOptOldProjectPtr->getDisplayNames();
    }

    if (OptToolsName == "CC" && typeNumber == "2") {
        TAVAProjectInfoDescription = QString(tr("Datafile Names:  <font color=red>")) + Spaces + twoNames + "</font>";
    }

    if (OptToolsName == "CC" && typeNumber == "3") {
        TAVAProjectInfoDescription = QString(tr("Datafile Name:  <font color=red>")) + Spaces + twoNames + "</font>";
    }

    if (OptToolsName == "FF" || typeNumber == "1") {
        TAVAProjectInfoDescription = QString(tr("TAVA Project Name:  <font color=red>")) + Spaces + twoNames + "</font>";
    }

    blanks = QString("    ");
    toolInfo= new QLabel(toolInfoDescription);
    toolInfo->setTextInteractionFlags(Qt::NoTextInteraction);

    projectInfo = new QLabel(projectInfoDescription);
    projectInfo->setTextInteractionFlags(Qt::NoTextInteraction);

    TAVAProjectInfo = new QLabel(TAVAProjectInfoDescription);
    TAVAProjectInfo->setTextInteractionFlags(Qt::NoTextInteraction);

    blankInfo1 = new QTableWidgetItem(blanks);
    blankInfo1->setFlags(Qt::NoItemFlags);

    blankInfo2 = new QTableWidgetItem(blanks);
    blankInfo2->setFlags(Qt::NoItemFlags);

    projectInfoTable->setCellWidget(0,1,toolInfo);
    projectInfoTable->setItem(0,2,blankInfo1);
    projectInfoTable->setCellWidget(0, 3, projectInfo);
    projectInfoTable->setItem(0, 4, blankInfo2);
    projectInfoTable->setCellWidget(0, 5, TAVAProjectInfo);

    projectInfoTable->resizeColumnsToContents();
}

void HPDOptVariableDistribution::getVariableInfo() {
    // read the design variables from the file in the project
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile varFile(dir.absoluteFilePath(theDesignBoundsFile));
    QFile numFile(dir.absoluteFilePath(aNumberFile));
    if (varFile.open(QIODevice::ReadOnly)) {
      QTextStream input(&varFile);
      QString aLine;
      QStringList firstSplit;

      theDesignVariableNames.clear();
      theDesignVariableLows.clear();
      theDesignVariableMids.clear();
      theDesignVariableHighs.clear();
      theDesignVariableTypes.clear();
      NumberVariables = 0;
      while (!input.atEnd()){
         aLine = input.readLine();
         firstSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);

         theDesignVariableLows << firstSplit[0];
         theDesignVariableMids << firstSplit[1];
         theDesignVariableHighs << firstSplit[2];
         theDesignVariableNames << firstSplit[3];

         NumberVariables++;
      }
     varFile.close();
    }

    if (typeNumber == "1"){
    if (numFile.open(QIODevice::ReadOnly))
    {
      QTextStream input(&numFile);
      QString aLine;
      QStringList firstSplit;

      theDesignVariableNumbers.clear();
      // first line has number of Design Variables
      aLine = input.readLine();
      while (!input.atEnd()){
         aLine = input.readLine();
         firstSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);

         theDesignVariableNumbers << firstSplit[0];
      }
     numFile.close();
    }
    }  else {
        //Lab Data
        if (OptToolsName == "CC"){
             theDesignVariableTypes.clear();
              for(int i=0; i< NumberVariables; i++){
                  theDesignVariableTypes <<  typeNames[0];
              }
        }
        theDesignVariableNumbers.clear();
        for (int i = 0; i < NumberVariables; i++){
            theDesignVariableNumbers << QString::number(i+1);
        }
    }
}

void HPDOptVariableDistribution::createVariablesTable() {
    QStringList labels;
    labels << " " << tr("Design \n Variable") << tr("     Type     ") << " " << tr("   xlow \n Distribution") << tr(" \nInformation   ")
           << " " << tr("   xmid \n Distribution") << tr(" \nInformation   ") << " " <<  tr("   xhigh \n Distribution") << tr(" \nInformation   ");
    variablesTable = new QTableWidget(1,12);
    variablesTable->horizontalHeader()->setDefaultSectionSize(45);
    variablesTable->setHorizontalHeaderLabels(labels);
    variablesTable->verticalHeader()->hide();
    variablesTable->setShowGrid(false);

    variablesTable->horizontalHeaderItem(4)->setTextAlignment(Qt::AlignRight);
    variablesTable->horizontalHeaderItem(5)->setTextAlignment(Qt::AlignLeft);
    variablesTable->horizontalHeaderItem(7)->setTextAlignment(Qt::AlignRight);
    variablesTable->horizontalHeaderItem(8)->setTextAlignment(Qt::AlignLeft);
    variablesTable->horizontalHeaderItem(10)->setTextAlignment(Qt::AlignRight);
    variablesTable->horizontalHeaderItem(11)->setTextAlignment(Qt::AlignLeft);
}

void HPDOptVariableDistribution::fillVariablesTable() {

    QTableWidgetItem *dummyWidgetItem;
    // display the design variables

    QString Sigma1  = tr("ENTER Sigma");
    QString Sigma2  = tr("ENTER Sigma");
    QString Sigma3  = tr("ENTER Sigma");
    QString Bound1  = tr("ENTER Lower Bound");
    QString Bound2  = tr("ENTER Lower Bound");
    QString Bound3  = tr("ENTER Lower Bound");
    QString DataFile1 = tr("ENTER Data File");
    QString DataFile2 = tr("ENTER Data File");
    QString DataFile3 = tr("ENTER Data File");
    QString DataFunction1 = tr("ENTER Function File");
    QString DataFunction2 = tr("ENTER Function File");
    QString DataFunction3 = tr("ENTER Function File");

    QTableWidgetItem *theName;
    QTableWidgetItem *theType;
    QTableWidgetItem *theXLow;
    QTableWidgetItem *theXLowDistribution;
    QTableWidgetItem *theXMid;
    QTableWidgetItem *theXMidDistribution;
    QTableWidgetItem *theXHigh;
    QTableWidgetItem *theXHighDistribution;

    int currentRowCt = variablesTable->rowCount();
    for (int i = currentRowCt - 1; i >= 0; i--) {
        variablesTable->removeRow(i);
    }

    for (int i = 0; i <  NumberVariables; i++) {

        variablesTable->insertRow(i);
        // initially set columns not selectable

        for (int j= 0; j <= 11; j++) {
             dummyWidgetItem = new QTableWidgetItem("");
             dummyWidgetItem->setFlags(Qt::NoItemFlags);
             variablesTable->setItem(i, j, dummyWidgetItem);
        }

        theName = new QTableWidgetItem(theDesignVariableNames[i]);
        theName->setFlags(Qt::NoItemFlags);
        theName->setTextColor(Qt::black);

        theXLow = new QTableWidgetItem(tr("Mean = ") + theDesignVariableLows[i]);
        theXLow->setFlags(Qt::NoItemFlags);
        theXLow->setTextColor(Qt::black);

        theXMid = new QTableWidgetItem(tr("Mean = ") + theDesignVariableMids[i]);
        theXMid->setFlags(Qt::NoItemFlags);
        theXMid->setTextColor(Qt::black);

        theXHigh = new QTableWidgetItem(tr("Mean = ") + theDesignVariableHighs[i]);
        theXHigh->setFlags(Qt::NoItemFlags);
        theXHigh->setTextColor(Qt::black);

        theType = new QTableWidgetItem("Normal");
        theType->setFlags(Qt::NoItemFlags);
        theType->setTextColor(Qt::black);

        theXLowDistribution  = new QTableWidgetItem(Sigma1);
        theXMidDistribution  = new QTableWidgetItem(Sigma2);
        theXHighDistribution = new QTableWidgetItem(Sigma3);

        variablesTable->setItem(i, 1, theName);

        variablesTable->setItem(i, 4, theXLow);
        variablesTable->setItem(i, 7, theXMid);
        variablesTable->setItem(i, 10, theXHigh);

        for (int j = 0; j < NumberRandomVariables; j++) {
            if (theVariableNames[j] == theDesignVariableNames[i]) {
                theDesignVariableTypes << theVariableTypes[j];
                theType->setText(theVariableTypes[j]);
               // theType = new QTableWidgetItem(theVariableTypes[j] );
               // theType->setFlags(Qt::NoItemFlags);
               // theType->setTextColor(Qt::black);

              ////  theDesignVariableTypes << theVariableTypes[j];
            }
        }

        if (OptToolsName == "CC" && (typeNumber == "2" || typeNumber == "3")){
            theType = new QTableWidgetItem(theDesignVariableTypes[i]);
            theType->setFlags(Qt::NoItemFlags);
            theType->setTextColor(Qt::black);

             variablesTable->setItem(i, 2, theType);
             variablesTable->item(i,2)->setTextAlignment(Qt::AlignCenter);
          // no color on name   variablesTable->item(i,1)->setBackgroundColor( Qt::cyan );
        }

        variablesTable->setItem(i, 2, theType);

        if (HPDOptToolsPagePtr->getProjectState() ==  HPDOptToolsPagePtr->newProject ){
        if ((theDesignVariableTypes[i]  == typeNames[0]) ||
            (theDesignVariableTypes[i]  == typeNames[2])){
            // normal distribution or exponential distribution
            theXLowDistribution->setText(Sigma1);
            theXMidDistribution->setText(Sigma2);
            theXHighDistribution->setText(Sigma3);
        }

        if (theDesignVariableTypes[i]  == typeNames[1]){
            // uniform distribution
            theXLowDistribution->setText(Bound1);
            theXMidDistribution->setText(Bound2);
            theXHighDistribution->setText(Bound3);
        }
        if (theDesignVariableTypes[i]  == typeNames[3]){
            // data file distribution
            theXLowDistribution->setText(DataFile1);
            theXMidDistribution->setText(DataFile2);
            theXHighDistribution->setText(DataFile3);
        }
        if (theDesignVariableTypes[i]  == typeNames[4]){
            // data file distribution
            theXLowDistribution->setText(DataFunction1);
            theXMidDistribution->setText(DataFunction2);
            theXHighDistribution->setText(DataFunction3);
        }
        } else {
            //old project
            theXLowDistribution->setText(sigmaLowStrings[i]);
            theXMidDistribution->setText(sigmaMidStrings[i]);
            theXHighDistribution->setText(sigmaHighStrings[i]);
        }
        variablesTable->setItem(i, 5, theXLowDistribution);
        variablesTable->setItem(i, 8, theXMidDistribution);
        variablesTable->setItem(i, 11, theXHighDistribution);

        variablesTable->item(i, 5)->setBackgroundColor( Qt::cyan );
        variablesTable->item(i, 8)->setBackgroundColor( Qt::cyan );
        variablesTable->item(i, 11)->setBackgroundColor( Qt::cyan );
    }
    variablesTable->resizeColumnsToContents ();
}

void HPDOptVariableDistribution::refillVariablesTable() {

    // display the design variables

    QTableWidgetItem *theXLow;

    QTableWidgetItem *theXMid;

    QTableWidgetItem *theXHigh;
    QTableWidgetItem *dummyWidgetItem;

    theRunNumber = HPDOptVariableDefinePtr->getRunNumber();
    // For with Target, use the Cases page run number
    if (zNumber == "2")
         theRunNumber = HPDOptCasesPtr->getCurrentToolRun();

    getVariableInfo();

    for (int i = 0; i <= 11; i++){
        for (int j= 0; j <  NumberVariables ; j++){
          dummyWidgetItem = new QTableWidgetItem("");
          dummyWidgetItem->setFlags(Qt::NoItemFlags);
          projectInfoTable->setItem(j, i, dummyWidgetItem);
        }
    }

    for (int i = 0; i <  NumberVariables; i++){

        theXLow  = new QTableWidgetItem(tr("Mean = ") + theDesignVariableLows[i]);
        theXLow->setFlags(Qt::NoItemFlags);
        theXLow->setTextColor(Qt::black);

        theXMid  = new QTableWidgetItem(tr("Mean = ") + theDesignVariableMids[i]);
        theXMid->setFlags(Qt::NoItemFlags);
        theXMid->setTextColor(Qt::black);

        theXHigh = new QTableWidgetItem(tr("Mean = ") + theDesignVariableHighs[i]);
        theXHigh->setFlags(Qt::NoItemFlags);
        theXHigh->setTextColor(Qt::black);

        variablesTable->setItem(i, 4, theXLow);
        variablesTable->setItem(i, 7, theXMid);
        variablesTable->setItem(i, 10, theXHigh);
     }
     variablesTable->resizeColumnsToContents ();
}

void HPDOptVariableDistribution::defineLayout() {
    QString theDefine;
    QString theOpt;
    QScreen *screen = QGuiApplication::primaryScreen();
    QRect theDisplayRect = screen->availableGeometry();
    int theDisplayHeight = theDisplayRect.height();
    int theDisplayWidth = theDisplayRect.width();

    int aHeight;
    int aWidth;

     aHeight = (80*theDisplayHeight)/100; //int(0.80*theDisplayHeight);
     aWidth  = (85*theDisplayWidth)/100; //int(0.85*theDisplayWidth);

    QVBoxLayout *layout = new QVBoxLayout;

    layout->addWidget( projectInfoTable , 1 );
    layout->addWidget( variablesTable   , 1 );

    setLayout(layout);

    theDefine = tr("<font color=red>DEFINE </font>");
    theOpt  = tr("<font color=black>the DISTRIBUTIONS for the Design Variables </font>");

    setTitle(theDefine+theOpt);
    setMinimumSize(aWidth,aHeight);
    resize(aWidth,aHeight);
}

bool HPDOptVariableDistribution::validatePage () {
    QDir project(homeDir.absoluteFilePath(projectName));
    QString aName = homeDir.absoluteFilePath(projectName);

    QFile multilineFile(project.absoluteFilePath("dopt.ans"));

    QFile filteredFile(project.absoluteFilePath("tsub8s.filtered"));
    QFile CClevel5Ans(project.absoluteFilePath("tsub7_5s.ans"));
    QString prog;  // execute command

    int len = 0;

    QString aCommand;
    QString theDDMean1_35d  = theCompiledTools + "ddmean1_35d.exe level.dat";
    QString theDDMean2_1    = "./ddmean2_1.exe level.dat";

    QString theDDMean2_1_3n = theCompiledTools + "ddmean2_1_3n.exe";

    QString theDDMean2_1_3d = theCompiledTools + "ddmean2_1_3d.exe";

    QString theDDMean2_1_5d = theCompiledTools + "ddmean2_1_5d.exe";

    QString theTSUB6s   = theCompiledTools + "tsub6s.exe > tsub6s.ans";
    QString theTSUB7_3s = theCompiledTools + "tsub7s_5.exe > tsub7_3s.ans";
    QString theTSUB7_5s = theCompiledTools + "tsub7s_5.exe > tsub7_5s.ans";
    QString tsubName;
    QDir::setCurrent(aName);

    if (multilineFile.exists()){
        // remove the file
        multilineFile.remove();
    }

    if (!writeDistributions()){

     //       QMessageBox::warning(this, "", "Please make sure every Lower Bound for a Uniform Distribution is < its Mean !");
            return false;
     }
     if (OptToolsName =="FF"){
           runTava();   // 3 level analysis
           if (!withTarget){  // No Target
               if (analytical){
                   runLevelAnalysis();
                   rewriteAns();
                   runSort();
               }
               if (typeNumber == "2") {  // Lab 2
                   runLevelAnalysis();
                   rewriteAns();
                   runSort();
               }
               if (typeNumber == "3") { // Lab 1
                   runLevelAnalysis();
                   rewriteAns();
                   runSort();
               }
           } else { // with Target

            if (typeNumber == "1"  || ((zNumber == "1") && ((typeNumber == "2") || typeNumber == "3"))){
                runLevelAnalysis();
                rewriteAns();
                runSort();
            }
             // with target lab 1
             if (withTarget && typeNumber == "3") { // lab 1 with target
                   chooseIndices(5);
                   rewriteTargetAns();
               }
               // with target lab 2
               if (withTarget && typeNumber == "2"){ // lab 2 with target
                   chooseIndices(5);
                   rewriteTargetAns();
                   runSort();
               }
            } // with Target
            // save tsub8s.ans ans Rpt3
            // Not saving because only the analytical has this file with
            // all the solutions in the right format
            // need to change tsub7... to have the save for lab data
      //      copyFileFromSource( aSub8File, aReportFile);  // save all solutions in Rpt3

            copyOutputs(projectName, theRunNumber);
            return true;
     }

     if (OptToolsName =="CC"){   //if CC
         if (typeNumber == "1"){  // analytical
            if (zNumber != "2"){   // no target

            chooseIndices(3);  // set for level 3 first
            prog = theDDMean2_1_3n;
            len = HPDVAOutputVariablesPagePtr->executeCommand(prog, projectName);

           // execute ddmean2_1_3d.exe
            prog = theDDMean2_1_3d;
            len = HPDVAOutputVariablesPagePtr->executeCommand(prog, projectName);

            // execute tsub7s_5.exe, result in tsub7_3s.ans
            prog = theTSUB7_3s;
            len = HPDVAOutputVariablesPagePtr->executeCommand(prog, projectName);

            // extract the 3 level analysis for printing
            // into lv3.ans -- same as for FF -- done in results page

            chooseIndices(5);  // set for level 5 second

            // execute ddmean2_1_5d.exe
            prog = theDDMean2_1_5d;
            len = HPDVAOutputVariablesPagePtr->executeCommand(prog, projectName);

            // execute tsub7s_5.exe again, result in tsub7_5s.ans
            prog = theTSUB7_5s;
            len = HPDVAOutputVariablesPagePtr->executeCommand(prog, projectName);

            // then copy the 5 level answers to tsub8s.filtered
            // for the printout
            if (filteredFile.exists()){
                // remove the file
                filteredFile.remove();
            }

            CClevel5Ans.copy(filteredFile.fileName());

           } else {  // analytical with target

               // analytical without target at first
                // execute ddmean1_35d.exe level.dat
                 prog = theDDMean1_35d;
                 len = HPDVAOutputVariablesPagePtr->executeCommand(prog, projectName);

                 // execute tsub6s.exe, result in tsub6.ans
                 prog = theTSUB6s;
                 len = HPDVAOutputVariablesPagePtr->executeCommand(prog, projectName);

            }
        } else {  // lab

                // CC lab data
             copyFileFromSource(theDesignDistributionsFile, theCCDesignDistributionsFile);
             copyFileFromSource(theCCDesignSigmasFile,theCCLabDesignSigmasFile);

                 if (zNumber == "2"){  //with target
           //     if (!writeVarNames()) return false;
           //     copyFile(theDesignDistributionsFile, theCCDesignDistributionsFile);
          //      copyFile(theCCDesignSigmasFile,theCCLabDesignSigmasFile);
                if (typeNumber == "2" || typeNumber == "3"){
                    // Changed to allow all cases for zmean to be used
                    tsubName = theCompiledTools + "LabData/tssub5s_2.exe > tsub5.ans";
                    aCommand = tsubName;
                    len = HPDVAOutputVariablesPagePtr->executeCommand(aCommand, projectName);

                    tsubName = theCompiledTools + "sddmean1_35.exe level.dat";
                    aCommand = tsubName;
                    len = HPDVAOutputVariablesPagePtr->executeCommand(aCommand, projectName);

                    tsubName = theCompiledTools + "tssub6s.exe > tsub6s.ans";
                    aCommand = tsubName;
                    len = HPDVAOutputVariablesPagePtr->executeCommand(aCommand, projectName);
                }

                } else { // no target

                chooseIndices(3);  // set for level 3 first
                prog = theDDMean2_1;
                len = HPDVAOutputVariablesPagePtr->executeCommand(prog, projectName);
                // execute tsub7s_3.exe, result in tsub7_3s.ans
                prog = theTSUB7_3s;
                len = HPDVAOutputVariablesPagePtr->executeCommand(prog, projectName);

                chooseIndices(5);  // set for level 5 second

                // execute ddmean2_1.exe
                prog = theDDMean2_1;
                len = HPDVAOutputVariablesPagePtr->executeCommand(prog, projectName);

                // execute tsub7s_5.exe again, result in tsub7_5s.ans
                prog = theTSUB7_5s;
                len = HPDVAOutputVariablesPagePtr->executeCommand(prog, projectName);
                }
            }  // end lab
        } // end CC
        len ++;
        copyOutputs(projectName, theRunNumber);
        return true;

}

bool HPDOptVariableDistribution::writeDistributions () {
    double xlow, xmid, xhigh;
    double sigmaLow, sigmaLowMid, sigmaMid, sigmaHighMid, sigmaHigh;
    bool lowSigmaOk, midSigmaOk, highSigmaOk;
    double t1, t2, t3, t4, t5;
    QString t1String, t2String, t3String, t4String, t5String;
    QString sigmaLowEString, sigmaLowMidEString, sigmaMidEString, sigmaHighMidEString, sigmaHighEString;
    QString type;
    QString name;
    bool result;
   // QString sigmaLowString, sigmaMidString, sigmaHighString;
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile varFile(dir.absoluteFilePath(theDesignDistributionsFile));
    QFile var2File(dir.absoluteFilePath(theCCDesignSigmasFile));
    QTextStream output(&varFile);
    QTextStream output2(&var2File);
    QString aLine,bLine;
    sigmaLowStrings.clear();
    sigmaMidStrings.clear();
    sigmaHighStrings.clear();
    result = true;
    if (varFile.open(QIODevice::WriteOnly) && var2File.open(QIODevice::WriteOnly))
    {
    for( int i = 0; i < NumberVariables; i++){
        sigmaLowStrings  << variablesTable->item(i, 5)->text();
        sigmaMidStrings  << variablesTable->item(i, 8)->text();
        sigmaHighStrings << variablesTable->item(i, 11)->text();
        bLine = sigmaLowStrings[i] + " " + sigmaMidStrings[i] + " " + sigmaHighStrings[i];
        xlow = theDesignVariableLows[i].toDouble();   //t1
        xmid = theDesignVariableMids[i].toDouble();    //t2
        xhigh = theDesignVariableHighs[i].toDouble();  //t3
        sigmaLow = sigmaLowStrings[i].toDouble(&lowSigmaOk);
        sigmaMid = sigmaMidStrings[i].toDouble(&midSigmaOk);
        sigmaHigh = sigmaHighStrings[i].toDouble(&highSigmaOk);

        if (!(lowSigmaOk && midSigmaOk && highSigmaOk)){
            QMessageBox::warning(this, "", tr ("At least one of the sigma values for ") +
                                 theDesignVariableNames[i] +
                                 tr (" is invalid.  Please correct!"));
             varFile.close();
             var2File.close();
            return false;
        }
        sigmaLowMid = 0.5*(sigmaLow + sigmaMid);  //t4
        sigmaHighMid = 0.5*(sigmaMid + sigmaHigh); //t5
        // store as E10.4 format
        sigmaLowEString = QString("%1").arg(sigmaLow, 10, 'E', 4);
        sigmaLowMidEString = QString("%1").arg(sigmaLowMid, 10, 'E', 4);
        sigmaMidEString = QString("%1").arg(sigmaMid, 10, 'E', 4);
        sigmaHighMidEString = QString("%1").arg(sigmaHighMid, 10, 'E', 4);
        sigmaHighEString  = QString("%1").arg(sigmaHigh, 10, 'E', 4);

        type = variablesTable->item(i,2)->text();
        name = variablesTable->item(i,1)->text();

        if (type == typeNames[0]  || type == typeNames[2] ||
                type == typeNames[1]) {

            aLine = name+ "\t" + type.remove(4,10) + " " +
                sigmaLowEString + " " +
                sigmaLowMidEString + " " +
                sigmaMidEString + " " +
                sigmaHighMidEString + " " +
                sigmaHighEString;
        output << aLine + "\n";
        output2 << bLine + "\n"; // for CC
        // for uniform distribution write an
        // additional line with bounds information
        if (type == "Unif"){
            if (sigmaLow >= xlow) result = false;
            t1 = 2.0*xlow - sigmaLow;
            if (sigmaMid >= xmid) result = false;
            t2 = xlow + xmid - 0.5*(sigmaLow + sigmaMid);
            t3 = 2.0*xmid - sigmaMid;
            if (sigmaHigh >= xhigh) result = false;
            t4 = xmid + xhigh - 0.5*(sigmaMid + sigmaHigh);
            t5 = 2.0*xhigh -sigmaHigh;
            t1String = QString("%1").arg(t1, 10, 'E', 4);
            t2String = QString("%1").arg(t2, 10, 'E', 4);
            t3String = QString("%1").arg(t3, 10, 'E', 4);
            t4String = QString("%1").arg(t4, 10, 'E', 4);
            t5String = QString("%1").arg(t5, 10, 'E', 4);
            aLine = "    \t     " + t1String + " " + t2String + " " +
                    t3String + " " + t4String + " " + t5String;
            output << aLine + "\n";
        }
      }
    }
    varFile.close();
    var2File.close();
    }
    if (!result){
    QMessageBox::warning(this, "", "Please make sure every Lower Bound for a Uniform Distribution is < its Mean !");
    }
    return result;  // need to add error detection
}

void HPDOptVariableDistribution::importVariableInfo() {

   NumberRandomVariables = 0;

    QDir  homeDir = QDir::homePath();
    QDir dir(homeDir.absoluteFilePath(projectName));

    QFile varFile(dir.absoluteFilePath(theVariableFile));

    if (!(OptToolsName == "CC" && (typeNumber == "2" || typeNumber == "3"))){

    if (!varFile.exists()) {
    QMessageBox::warning(this, "", "The variable File is not available for import!");
         exit(1);
    }
    if (varFile.open(QIODevice::ReadOnly))
    {
      QTextStream input(&varFile);
      QString aLine;
      QStringList firstSplit;

      theVariableNames.clear();
      theVariableTypes.clear();
      theVariableParameter1.clear();
      theVariableParameter2.clear();
      theVariableTypeInts.clear();

      while (!input.atEnd() ){
         aLine = input.readLine();
         firstSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
         if (firstSplit.size() ==9 ){

             theVariableNames << firstSplit[2];
             theVariableTypeInts << firstSplit[4].toInt();
             theVariableTypes << typeNames[theVariableTypeInts.last() - 1];
             theVariableParameter1  << firstSplit[6];
             theVariableParameter2 << firstSplit[8];
             NumberRandomVariables++;
      }
     }
     varFile.close();
    }
     if (NumberRandomVariables == 0)
         QMessageBox::warning(this, "", "The Variable File has a bad format !");
    }
 }

void HPDOptVariableDistribution::runTava() {
    // calculate number of level 3 cases and level 5 cases
    int levelThreeCases = 3;
    int levelFiveCases  = 5;
 //   QString casesFile = "target.ans"; // for when zmean target
    QString indexFile   = "i" + QString::number(NumberVariables) + ".dat";
    QString indexFile2  = "ii" + QString::number(NumberVariables) + ".dat";
    QString theData = QCoreApplication::applicationDirPath() + "/HPDOpt/IndexData/";
    QString fullNewPath, fullOldPath;

    QDir dir(theData);
    QFile varFile(dir.absoluteFilePath(indexFile));
    QFile varFile2(dir.absoluteFilePath(indexFile2));

    QDir project(homeDir.absoluteFilePath(projectName));
    QFile dataFile(project.absoluteFilePath(theDataFile));
 //   QFile zTargetFile(project.absoluteFilePath(casesFile));
    QFile tmpFile(project.absoluteFilePath(aTmpFile));
    QString aLine;
//    QStringList values;
    for (int i = 1; i < NumberVariables; i++){
        levelThreeCases = 3 * levelThreeCases;
        levelFiveCases  = 5 * levelFiveCases;
    }
    // copy data file with parameters
    // to a temp file  at the end copy back
    fullNewPath = QDir::homePath() + "/" + projectName + "/" + aTmpFile;
    fullOldPath = QDir::homePath() + "/" + projectName + "/" + theDataFile;

    tmpFile.remove();
    dataFile.copy(fullNewPath);
   if (zNumber ==  "2" && (typeNumber == "2" || typeNumber == "3" )){  // with target and lab
       // execute cases using the index file for 5 level

       if (varFile2.open(QIODevice::ReadOnly)){
           QTextStream input(&varFile2);
           for (int i = 0; i < levelFiveCases; i++ ){
               aLine= input.readLine();
               rewriteDat(aLine);
               runAnalysis();
           }
           varFile2.close();
       }
       dataFile.remove();
       tmpFile.copy(fullOldPath);
    }else{
    // execute cases using the index file for 3 levels
       // for analytical with or without target
    if (varFile.open(QIODevice::ReadOnly))
    {
        QTextStream input(&varFile);
        for (int i = 0; i < levelThreeCases; i++ ){
            aLine= input.readLine();
            rewriteDat(aLine);
            runAnalysis();
        }
        varFile.close();
    }
    dataFile.remove();
    tmpFile.copy(fullOldPath);
    }

}

void HPDOptVariableDistribution::rewriteDat(QString aLine) {
    QDir project(homeDir.absoluteFilePath(projectName));
    QFile dataFile(project.absoluteFilePath(theDataFile));
    QFile tmpFile(project.absoluteFilePath(aTmpFile));
    QTextStream input(&tmpFile);
    QTextStream output(&dataFile);
    QString newLine;
    QString genLine;
    QStringList aSplit;
    int varIndex;
    int varNum;
    QString type;
    QString name;
    double x, sigma, lb, ub;
    QString xEstring, sigmaEstring;
    // set up indices
    QStringList theIndices;
    QString anIndex;
    x     = 0.0;
    sigma = 0.0;
    lb    = 0.0;
    ub    = 0.0;
    // copy the first line back to the data
    if (tmpFile.open(QIODevice::ReadOnly) && dataFile.open(QIODevice::WriteOnly)){
        newLine = input.readLine();
        output << newLine + "\n";

    theIndices = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
  //  iMax = theIndices.size();
    for (int i = 0; i < NumberRandomVariables; i++){
        // read a line from the tmp file
        newLine = input.readLine();
        genLine = newLine;

        // is this a design variable line?
        aSplit = newLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
        for (int j = 0; j < theDesignVariableNumbers.size(); j++){
            varNum = i + 1;
            if (QString::number(varNum) == theDesignVariableNumbers[j]){
                // have a design variable
                // rewrite genLine
                type = aSplit[0];
                name = aSplit[3];
                anIndex = theIndices[j];
                varIndex = anIndex.toInt();
                if (zNumber == "2" && (typeNumber == "2" || typeNumber == "3")) {

                    switch(varIndex){
                    case 1: if ( type == "1"  || type == "3"){
                            x = theDesignVariableLows[j].toDouble();
                            sigma = sigmaLowStrings[j].toDouble();
                        }
                        if (type == "2") {
                            x = theDesignVariableLows[j].toDouble();  // the mean
                            lb = sigmaLowStrings[j].toDouble();    // the lower bound
                            ub = x + (x - lb);
                           }
                        break;
                    case 2: if ( type == "1"  || type == "3"){
                            x = 0.5*(theDesignVariableLows[j].toDouble() + theDesignVariableMids[j].toDouble()) ;
                            sigma = 0.5*(sigmaLowStrings[j].toDouble() + sigmaMidStrings[j].toDouble());
                        }
                        if (type == "2") {
                            x = 0.5*(theDesignVariableLows[j].toDouble() + theDesignVariableMids[j].toDouble());
                            lb =  0.5*(sigmaLowStrings[j].toDouble() + sigmaMidStrings[j].toDouble());    // the lower bound
                            ub = x + (x - lb);
                         }
                         break;

                    case 3: if ( type == "1"  || type == "3"){
                            x = theDesignVariableMids[j].toDouble();
                            sigma = sigmaMidStrings[j].toDouble();
                        }
                        if (type == "2") {
                            x = theDesignVariableMids[j].toDouble();
                            lb = sigmaMidStrings[j].toDouble();    // the lower bound
                            ub = x + (x - lb);
                          }
                         break;
                    case 4: if ( type == "1"  || type == "3"){
                            x = 0.5*(theDesignVariableMids[j].toDouble()+theDesignVariableHighs[j].toDouble());
                            sigma = 0.5*(sigmaMidStrings[j].toDouble()+sigmaHighStrings[j].toDouble());
                        }
                        if (type == "2") {
                            x = 0.5*(theDesignVariableMids[j].toDouble()+theDesignVariableHighs[j].toDouble());
                            lb = 0.5*(sigmaMidStrings[j].toDouble()+sigmaHighStrings[j].toDouble());
                           // the lower bound
                            ub = x + (x - lb);
                          }
                         break;
                    case 5: if ( type == "1"  || type == "3"){
                            x = theDesignVariableHighs[j].toDouble();
                            sigma = sigmaHighStrings[j].toDouble();
                        }
                        if (type == "2") {
                            x = theDesignVariableHighs[j].toDouble();
                            lb = sigmaHighStrings[j].toDouble();    // the lower bound
                            ub = x + (x - lb);
                          }
                         break;
                    default:
                        break;
                    }
                } else {
                switch(varIndex){
                case 1: if ( type == "1"  || type == "3"){
                        x = theDesignVariableLows[j].toDouble();
                        sigma = sigmaLowStrings[j].toDouble();
                    }
                    if (type == "2") {
                        x = theDesignVariableLows[j].toDouble();  // the mean
                        lb = sigmaLowStrings[j].toDouble();    // the lower bound
                        ub = x + (x - lb);
                       }
                    break;
                case 2: if ( type == "1"  || type == "3"){
                        x = theDesignVariableMids[j].toDouble();
                        sigma = sigmaMidStrings[j].toDouble();
                    }
                    if (type == "2") {
                        x = theDesignVariableMids[j].toDouble();
                        lb = sigmaMidStrings[j].toDouble();    // the lower bound
                        ub = x + (x - lb);
                     }
                     break;

                case 3: if ( type == "1"  || type == "3"){
                        x = theDesignVariableHighs[j].toDouble();
                        sigma = sigmaHighStrings[j].toDouble();
                    }
                    if (type == "2") {
                        x = theDesignVariableHighs[j].toDouble();
                        lb = sigmaHighStrings[j].toDouble();    // the lower bound
                        ub = x + (x - lb);
                      }
                     break;
                default:
                    break;
                }
                }
                if (type == "1"  || type == "3"){
                    xEstring = QString("%1").arg(x, 10, 'E', 4);
                    sigmaEstring = QString("%1").arg(sigma, 10, 'E', 4);
                }
                if (type == "2"){
                    xEstring = QString("%1").arg(lb, 10, 'E', 4);
                    sigmaEstring = QString("%1").arg(ub, 10, 'E', 4);
                }
                genLine = " " + type + " " + xEstring + " " +
                        sigmaEstring + " " + name;
            }
        }
        output << genLine + "\n";
      }
    }

    tmpFile.close(); dataFile.close();

}

void HPDOptVariableDistribution::runAnalysis() {
    QString aCommand;

    QString aName = homeDir.absoluteFilePath(projectName);
    int len;

    QString data2Name;
    QDir::setCurrent(aName);

    // execute the program, now using the tava exe

 if (typeNumber == "1"){
    //  ./R000.exe tmp.dat R000.var > tmp.ans
    aCommand = "./"+ anExeFile + " " + theTmpDatFile  + " " +
               theVarFile + " > " + theTmpAnsFile;
    len = HPDVAOutputVariablesPagePtr->executeCommand(aCommand, projectName);
    if (len !=  0){
        displayError();
    }

    data2Name = theCompiledTools + "data2.exe";

    aCommand = data2Name;
    len = HPDVAOutputVariablesPagePtr->executeCommand(aCommand, projectName);
    if (len !=  0){
        displayError();
    }
} else {
  // lab data case
   //  anExeFile = "R000_o.exe";
     anExeFile = "R000.exe";
     aCommand = "./"+ anExeFile + " " + theTmpDatFile  + " " +
//                 " > " + theSSAnsFile;
      " > " + theTmpAnsFile;  //put back for spread
     len = HPDVAOutputVariablesPagePtr->executeCommand(aCommand, projectName);
     if (len !=  0){
         displayError();
     }
// put back for spread
    data2Name = theCompiledTools + "data2.exe";

     aCommand = data2Name;
     len = HPDVAOutputVariablesPagePtr->executeCommand(aCommand, projectName);
     if (len !=  0){
         displayError();
     }
 }
    // add the single line as written -- no longer, we write
    // to optd.ans directly
    // by data 2 to the answer file for all cases
    addAns();
 //   len++; // need to add error checking -- should be zero
           // increment added only to avoid compiler warning
}

void HPDOptVariableDistribution::addAns() {
    // reads the single line file
    // formats and adds to answer file from TAVA
    // runs for all cases
    QDir project(homeDir.absoluteFilePath(projectName));
    QFile onelinedataFile(project.absoluteFilePath("optd.ans"));
    QFile multilineFile(project.absoluteFilePath("dopt.ans"));
    QFile denFile(project.absoluteFilePath("R000.den"));
    QTextStream input(&onelinedataFile);
    QTextStream input2(&denFile);
    QTextStream output(&multilineFile);
    QString newLine;

    QStringList theValues;
    QStringList theDenValues;

    // add the single line  to the multiline eliminating
    // extraneous spaces

    if (usingTava){
        denFile.open(QIODevice::ReadOnly);
        newLine = input2.readLine();
        theDenValues = newLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
    }
    if (onelinedataFile.open(QIODevice::ReadOnly) && multilineFile.open(QIODevice::Append)){
        newLine = input.readLine();

        theValues = newLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
        if (usingTava){
            /// new test for number values?
            if (theValues.count() < 3 || theDenValues.count() < 2){
                    QMessageBox::warning(this, "", "The Fortran Program R000.exe did not execute properly, exiting");
                    exit(3);
                }
            if (zNumber == "2" && (typeNumber == "2" || typeNumber == "3")){
                //with target and lab, output spread
                output << theValues[0] + " " + theValues[1] +
                          " " + theValues[2] + "\n";
            }else{
            // output xlow, xmid, lower bound, upper bound
               output << theValues[0] + " " + theValues[1] +
                      " " + theDenValues[1] + " " + theDenValues[2] + "\n";
            }
        } else {
        /// new test for 3 values?
            if (theValues.count() < 3){
                QMessageBox::warning(this, "", "The Fortran Program R000.exe did not execute properly, exiting");
                exit(3);
            }
            output << theValues[0] + " " + theValues[1] +
                      " " + theValues[2] + "\n";
        }
    }
    onelinedataFile.close();
    multilineFile.close();
}

void HPDOptVariableDistribution::runLevelAnalysis() {
    QString aCommand;
    QString aName = homeDir.absoluteFilePath(projectName);
    int len;

    QString csubName;
    QDir::setCurrent(aName);

    //  csub2_n.exe where n is the number of design variables
     if (typeNumber == "1"){
         csubName = theCompiledTools + "Analytical/csub2_" + QString::number(NumberVariables)  + ".exe > lv5.ans";
     } else {
         csubName = theCompiledTools + "LabData/csub2_" + QString::number(NumberVariables)  + ".exe > lv5.ans";
     }

    aCommand = csubName;
    len = HPDVAOutputVariablesPagePtr->executeCommand(aCommand, projectName);
    if (len !=  0){
        displayError();
    }
    len++; // need to add error checking -- should be zero
           // increment added only to avoid compiler warning
}

void HPDOptVariableDistribution::rewriteAns() {
    // rewrite the level 5 answer file to have
    // only the data values
    QDir project(homeDir.absoluteFilePath(projectName));
    QFile ansFile(project.absoluteFilePath(anAnsFile));
    QFile tmpFile(project.absoluteFilePath(theTmpAnsFile));

    QString aLine;

    bool done;
    QTextStream input(&tmpFile);
    QTextStream output(&ansFile);
    // copy the ansfile to a temp file
    tmpFile.remove();

    ansFile.copy(theTmpAnsFile);

    done = false;
    tmpFile.open(QIODevice::ReadOnly);
    ansFile.open(QIODevice::WriteOnly);

    while (!done){
        // search for first line of
        // level 5 results for non-target case
        aLine = input.readLine();

         if( aLine.startsWith(" 1 ")){
             done = true;
             output << aLine + "\n";

         }
      }

    done = false;
    while (!done){
        // copy all lines down to blank line skipping lines with ***
        aLine = input.readLine();
        if (!aLine.startsWith("  ") && !aLine.contains ("***"))
          output << aLine + "\n";
        if( aLine.startsWith("  ")){
            done = true;
        }
        if (input.atEnd()) done = true;
    }

    tmpFile.close();
    ansFile.close();
}

void HPDOptVariableDistribution::runSort() {
    QString aCommand;
    QString aName = homeDir.absoluteFilePath(projectName);
    int len;

    QString sortName;
    QDir::setCurrent(aName);

    //  tsub8s_1.exe
    if (typeNumber == "1"){
        sortName = theCompiledTools + "Analytical/tsub8s_1.exe > tsub8s.ans" ;
    } else {
        sortName = theCompiledTools + "LabData/tsub8s_1z.exe  > tsub8s.ans" ;
    }
    aCommand = sortName;
    len = HPDVAOutputVariablesPagePtr->executeCommand(aCommand, projectName);
    if (len !=  0){
        displayError();
    }
    len++; // need to add error checking -- should be zero
           // increment added only to avoid compiler warning
    //  tsub8.s into tsub8s.filtered file to have n solutions
 ////   if (withTarget || analytical)
    filterFile(10);
}

void HPDOptVariableDistribution::rewriteTargetAns() {
    // rewrite the level 5 answer file to have
    // various sigma values for lab data with ZTarget
    QDir project(homeDir.absoluteFilePath(projectName));
    QFile ansFile(project.absoluteFilePath(anAnsFile));
////    QFile sigmaFile (project.absoluteFilePath(aSigmaFile));
    QFile sigmaFile (project.absoluteFilePath("zsigma2.dat"));
    QFile multilineFile(project.absoluteFilePath("dopt.ans"));
    QFile levelFile(project.absoluteFilePath("ij.dat"));

    QString aLine;
    QString bLine;
    QString cLine;
    QStringList theSplit;
    QStringList anotherSplit;

    int caseNumber = 0;
    QString mean;

    QString xsigmaz;
    QStringList ysigmaz;
    QString sigmaz;
    QString ratio;
    QString genLine;
    double  tmp, tmp1, tmp2;
    int i;

    i=multilineFile.open(QIODevice::ReadOnly);
    i=ansFile.open(QIODevice::WriteOnly);
    i=sigmaFile.open(QIODevice::ReadOnly);
    i=levelFile.open(QIODevice::ReadOnly);
{
    QTextStream input(&sigmaFile);

    ysigmaz.clear();
    while (!input.atEnd()){
     bLine = input.readLine();

     anotherSplit = bLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
     caseNumber++;
     ysigmaz << anotherSplit[0];
    }
}
    {
        QTextStream input(&multilineFile);
        QTextStream input2(&levelFile);
        QTextStream output(&ansFile);
        caseNumber = 0;
    while (!input.atEnd()){
        aLine = input.readLine();
        cLine = input2.readLine();
        theSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
        caseNumber++;
        mean = theSplit[0];
        xsigmaz = theSplit[1];
  //      ysigmaz = theSplit[2];
        tmp1 = xsigmaz.toDouble();
        tmp2 = ysigmaz[caseNumber-1].toDouble();
        sigmaz = QString::number(sqrt(tmp1*tmp1 + tmp2*tmp2));

        tmp = mean.toDouble()/sigmaz.toDouble();
        if (tmp < 0.0) tmp = -tmp;  // for absolute value
        ratio = QString::number(tmp);

        genLine = cLine + " " + mean + " " + xsigmaz + " "
                + ysigmaz[caseNumber-1] + " " + sigmaz + " " + ratio;
        output << genLine + "\n";
    }
    }

    multilineFile.close();
    ansFile.close();
    sigmaFile.close();
    i++; // need to add error checking -- should be zero
           // increment added only to avoid compiler warning
}

bool HPDOptVariableDistribution::readDistributions() {
    double xlow, xmid, xhigh;
    QStringList aSplit;
    bool result;

    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile varFile(dir.absoluteFilePath(theDesignDistributionsFile));
    QTextStream input(&varFile);
    QString aLine;
    QString aString;

    sigmaLowStrings.clear();
    sigmaMidStrings.clear();
    sigmaHighStrings.clear();

    result = true;
    if (varFile.open(QIODevice::ReadOnly)) {
       while (!input.atEnd() ){
         aLine = input.readLine();
         aSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
         if (aSplit.size() == 7 ){

        xlow = aSplit[2].toDouble();

        aString = QString::number(xlow, 'g', 4);

        sigmaLowStrings << aString;

        xmid = aSplit[4].toDouble();

        aString = QString::number(xmid, 'g', 4);

        sigmaMidStrings << aString;

        xhigh = aSplit[6].toDouble();

        aString = QString::number(xhigh, 'g', 4);

        sigmaHighStrings << aString;

    }

    }
           varFile.close();
    } // end if
    return result;  // need to add error detection
}

void  HPDOptVariableDistribution::filterFile(int numberSolutions) {

    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile cFile(dir.absoluteFilePath("tsub8s.ans"));
    QFile filteredFile (dir.absoluteFilePath("tsub8s.filtered"));

    QString aLine;
    bool done;
    QString n;
    QString char12;

    done = false;   // done with solutions, possible gridpoints
    n = QString::number(numberSolutions);

    char12 = "          " + n;  // assumes sizeN is 2 for now

        if (cFile.open(QIODevice::ReadOnly)&& filteredFile.open(QIODevice::WriteOnly)){
             QTextStream input(&cFile);
             QTextStream output(&filteredFile);

             while ( !input.atEnd() && !done ){
               aLine = input.readLine();
               if (aLine.contains("gridpoints")){
                   done = true;
                   // add an extra line for FF spread?
                   output << "\n";
               }
               if (aLine.contains("ordered solutions")){
                  // rewrite line to have n ordered solutions
                  aLine = aLine.replace(0, 12, char12);
              //    done = true;
                  output << aLine +  "\n";
                  // read and write n+2 lines to get separator and title
                  for (int i = 0; i < numberSolutions + 2; i++) {
                      aLine = input.readLine();
                      output << aLine +  "\n";
                  }
                  // then search for separator
                  while (!aLine.contains("**************")){
                      // discard line
                      aLine = input.readLine();
                  }
                  // save separator
                  output << aLine +  "\n";

               } else {
                  output << aLine +  "\n";
               }
             }
             if (done){

               // at end search for gridpoints and just output
               while ( !input.atEnd()){

                   aLine = input.readLine();
                   output << aLine +  "\n";
             } // end while

             }// end if done

        cFile.close();
        filteredFile.close();
        }
 }

void HPDOptVariableDistribution::chooseIndices(int level) {
   // set up ij.dat
    QString theIndexData = QCoreApplication::applicationDirPath() + "/HPDOpt/IndexData/";

    QString index3File   =  theIndexData +"i" + QString::number(NumberVariables) + ".dat";
    QString index5File   =  theIndexData + "ii" + QString::number(NumberVariables) + ".dat";

 //   QDir dir(homeDir.absoluteFilePath(theIndexData));
    QFile var3File(index3File);
    QFile var5File(index5File);

    QDir project(homeDir.absoluteFilePath(projectName));
    QFile data3File(project.absoluteFilePath("ij3.dat"));
    QFile data5File(project.absoluteFilePath("ij5.dat"));
    QFile levelFile(project.absoluteFilePath("ij.dat"));
    // copy the index3File to ij3.dat
    var3File.copy(data3File.fileName());
    // copy the index5File to ij5.dat
    var5File.copy(data5File.fileName());
    // then copy ij3.dat or ij5.dat to ij.dat depending
    // on the level
    // remove ij.dat if exists
    if (levelFile.exists()){
        levelFile.remove();
    }
    if (level == 3){
        var3File.copy(levelFile.fileName());
        HPDOptToolsPagePtr->writeSingleLineFile("level.dat", "3", projectName);
    } else {
        var5File.copy(levelFile.fileName());
        HPDOptToolsPagePtr->writeSingleLineFile("level.dat", "5", projectName);
    }
}

QString HPDOptVariableDistribution::getDisplayNames() {
   QStringList theNames;
   QString Spaces = QString(QChar::Nbsp) +
           QString(QChar::Nbsp) +
           QString(QChar::Nbsp) +
           QString(QChar::Nbsp);
   QString displayNames;
   // read the names from the file in the project
   QDir dir(homeDir.absoluteFilePath(projectName));
   QFile varFile(dir.absoluteFilePath(theTwoFile));

   theNames.clear();

   if (varFile.open(QIODevice::ReadOnly))
   {
     QTextStream input(&varFile);
     QString aLine;
     QStringList firstSplit;

        aLine = input.readLine();
        firstSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);

        if (firstSplit.size()==2){
            displayNames = firstSplit[0] + Spaces + firstSplit[1];
        } else {
            displayNames = firstSplit[0];
        }

    varFile.close();
   }
   return displayNames;
}

void HPDOptVariableDistribution::copyFileFromSource(QString fileNameOld, QString fileNameNew) {
    // copy file with old name to the newname in the project
    // if the new name already exists, delete it before the copy

    QDir dir(homeDir.absoluteFilePath(projectName));

    QFile oldFile(dir.absoluteFilePath(fileNameOld));

    QFile newFile(dir.absoluteFilePath(fileNameNew));


    if (newFile.exists()){
        newFile.remove();
    }

    if (oldFile.exists()){
        oldFile.copy(newFile.fileName());
    }
}

void  HPDOptVariableDistribution::copyOutputs(QString project, QString aRunNumber) {
    // copy files to ones suffixed with the run number

    QStringList theFilesToCopy;

    theFilesToCopy << "R000.exe" << "R000.den" << "R000_s.dat"  <<
                      "ddmean2_1.exe"  << "tsub2.ans" <<
                      "sigma3.dat" << "sigma5.dat" << "level.dat" <<
                      "sigma7.dat" << "sigma_d.dat" << "zsigma.dat" << "zsigma2.dat" <<
                      "lv5.ans" << "dopt.ans" << "tsub6.ans" << "tsub6s.ans" <<
                      "tsub8.ans" << "tsub8s.ans" << "tsub8sx.ans" << "tsub8s.filtered" <<
                      "tsub7_5s.ans" << "tsub7_3s.ans" << "zrange.ans"  <<
                      "twoc.ans" << "lv3.ans" << "tsub5.ans" <<
                      "topt.ans" <<  "ckbd.dat" << "tmp.ans" << "Cases.txt";

    for (int i = 0 ; i < theFilesToCopy.size(); i++) {
        copyFile(theFilesToCopy[i], project, aRunNumber);
     }
}

void HPDOptVariableDistribution::copyFile(QString fileName, QString project, QString aRunNumber) {
    // copy file to one suffixed with the run number
    QString newName;
    QDir  homeDir = QDir::homePath();
    QString t;
    QDir dir(homeDir.absoluteFilePath(project));

    QFile aFile(dir.absoluteFilePath(fileName));
    int len = 0;
    newName = fileName + ".run" + aRunNumber;

    QFile bFile(dir.absoluteFilePath(newName));
    t = bFile.fileName();
    if (aFile.exists()){
        if (bFile.exists()) bFile.remove();
        len = aFile.copy(bFile.fileName());
    }
    len++;
}

void HPDOptVariableDistribution::displayError() {
// if R000.exit exists, the Fortran program returned an error,
// display the message in the file and stay on the page
// ?or an early exit
   QDir dir(homeDir.absoluteFilePath(projectName));
   QFile aFile(dir.absoluteFilePath("R000.exit"));
   QMessageBox msgBox;
   QString theErrors;

   if (aFile.exists()){

     aFile.open(QIODevice::ReadOnly);

     QTextStream in(&aFile);

     theErrors = tr(" The following execution error was found: \n") +
            in.readAll();

     msgBox.setIcon(QMessageBox::Critical);

     msgBox.setText(theErrors);
     msgBox.setStandardButtons(QMessageBox::Ok);
     msgBox.setDefaultButton(QMessageBox::Ok);
     msgBox.exec();
    // display error, and return to page
  }
}
