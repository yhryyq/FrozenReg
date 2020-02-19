// copyright 2019 Variability Associates

#include <QtGui>
#include "VariabilityWizard.h"
#include "HPDOpt/HPDOptVariableSelect.h"
#include "HPDOpt/HPDOptOptionsPage.h"
#include "HPDOpt/HPDOptToolsPage.h"
//#include "HPDVA/HPDVAToolsPage.h"
#include "HPDOpt/HPDOptTargetPage.h"
#include "HPDOpt/HPDOptVariableDefine.h"
#include "HPDVA/HPDVAOutputVariablesPage.h"
#include "HPDOpt/HPDOptZMeanResults.h"
#include "HPDOpt/HPDOptOldProject.h"
#include "HPDOpt/HPDOptCases.h"
#include "HPDOpt/MyTableWidgetItem.h"
#include <QPrinterInfo>

#include <QRegExp>
#include <QSyntaxHighlighter>
#include <QAbstractItemView>

extern HPDOptOptionsPage *HPDOptOptionsPagePtr;
extern HPDOptToolsPage *HPDOptToolsPagePtr;
extern HPDOptTargetPage *HPDOptTargetPagePtr;

extern HPDOptVariableSelect *HPDOptVariableSelectPtr;
//extern HPDVAToolsPage *HPDVAToolsPagePtr;
extern HPDVAOutputVariablesPage *HPDVAOutputVariablesPagePtr;
extern HPDOptZMeanResults *HPDOptZMeanResultsPtr;
extern HPDOptOldProjectPage *HPDOptOldProjectPtr;

HPDOptZMeanResults::HPDOptZMeanResults(QWidget *parent)
    : QWizardPage(parent)
{
    homeDir = QDir::homePath();
    theAnsFile = "dopt.ans";
    aSigmaFile = "zsigma.dat";
    indexFile  = "ij.dat";
    anAnsFile  = "lv5.ans";
    theSubFile = "tsub2.ans";
    CCAnsFile  = "tsub6s.ans";
    errorFile  = "errorfile.txt";

    variableInfo = "wc.out"; // has number of design variables for analytical
    varFile    = "xlv3.dat";
    parmFile   = "R000.dat";
    nameFile   = "R000.var";
    thePe1File = "R000.pe1";  // has number of design variables for lab data
    theTwoFile      = "two.file";
    theCasesFile    = "Cases.txt";  // has cases that meet ztarget
    theRunFile      = "R000.run";   // has the number of runs
    theRunListFile  = "R000.runs";  // has the list of runs
    totalNumberMeetingConstraint = "0";  // has count of z's meeting constraint
}

void HPDOptZMeanResults::initializePage() {

    if (HPDOptToolsPagePtr->getProjectState() ==  HPDOptToolsPagePtr->newProject ){
       projectName = HPDOptToolsPagePtr->getOptProjectName();
       TAVAProjectName = HPDOptOptionsPagePtr->getTAVAProjectName();
       typeNumber = HPDOptToolsPagePtr->getTypeNumber();
       readRunList();
       theCurrentRun    = theRunList.last();
       thePreviousRun   = theCurrentRun;
    } else {
       // an old project
       projectName = HPDOptOldProjectPtr->getOptProjectName();
       TAVAProjectName = HPDOptOldProjectPtr->getTAVAProjectName();
       typeNumber = HPDOptOldProjectPtr->getTypeNumber();
       readRunList();
       theCurrentRun    = theRunList.last();
       thePreviousRun   = theCurrentRun;
       createCaseSummaryTable();
       fillCaseSummaryTable();
    }
    OptToolsName = HPDOptToolsPagePtr->getOptToolsName();

    theTypes  << tr("Normal") << tr("Uniform") << tr("Exponential")
              <<  tr("Data")  << tr("Function");

    createProjectInfoTable();
    createCaseTotalNumberTable();
    createCasesTable();
    createCaseHeadingTable();
    createCaseHeadingSpreadTable();
    createCaseSortTable();
    createButtonOptions();
    defineLayout();
    askReload          = true;  // to load the last run's results
                                // done at start and when a new run

    fillProjectInfoTable();
    fillButtonOptions();
    connect(runComboBox, SIGNAL(currentIndexChanged( int )), this, SLOT(comboChange(int)));
}

void  HPDOptZMeanResults::resetButtons() {
    QList<QWizard::WizardButton> buttonlayout;
    //no back
    buttonlayout << QWizard::Stretch  // << QWizard::BackButton
           << QWizard::NextButton << QWizard::CancelButton ;

    wizard()->setButtonLayout(buttonlayout);
    setButtonText(QWizard::CancelButton, "Exit");
}

int HPDOptZMeanResults::nextId() const {
   HPDOptZMeanResultsPtr->resetButtons();
   HPDOptZMeanResultsPtr->reloadRunNumber();
   HPDOptZMeanResultsPtr->reinitTables();
   if (DeleteRadioButton->isChecked()){
       DeleteRadioButton->setAutoExclusive(false);
       DeleteRadioButton->setChecked(false);
       DeleteRadioButton->setAutoExclusive(true);
   }

   if (EditRadioButton->isChecked()){
       EditRadioButton->setAutoExclusive(false);
       EditRadioButton->setChecked(false);
       EditRadioButton->setAutoExclusive(true);

      return VariabilityWizard::HPD_Opt_VariableDefinition_Page;
   }
   return VariabilityWizard::HPD_Opt_ZMeanResults_Page;
}

void HPDOptZMeanResults::createProjectInfoTable() {
    projectInfoTable = new QTableWidget(2,6);
    projectInfoTable->horizontalHeader()->setDefaultSectionSize(90);
    projectInfoTable->horizontalHeader()->hide();
    projectInfoTable->verticalHeader()->hide();
    projectInfoTable->setShowGrid(false);
    // create the combo box for the run number
    runComboBox = new QComboBox();
}

void HPDOptZMeanResults::fillProjectInfoTable() {
    QLabel *toolInfo;
    QLabel *projectInfo;
    QLabel *TAVAProjectInfo;

    QTableWidgetItem *blankInfo1;
    QTableWidgetItem *blankInfo2;
    QTableWidgetItem *projectRunItem = new QTableWidgetItem( tr("Run Number:"));       // row 1, col 1
                      projectRunItem->setFlags(Qt::NoItemFlags);
                      projectRunItem->setTextColor(Qt::black);
    QString toolInfoDescription;
    QString projectInfoDescription;
    QString TAVAProjectInfoDescription;
    QString blanks;
    QString Spaces = QString(QChar::Nbsp) +
                QString(QChar::Nbsp) +
                QString(QChar::Nbsp) +
                QString(QChar::Nbsp);

    QTableWidgetItem *dummyWidgetItem;

    twoNames = getDisplayNames();
    for (int i = 0; i <= 5; i++){
        for (int j= 0; j <= 1; j++){
          dummyWidgetItem = new QTableWidgetItem("");
          dummyWidgetItem->setFlags(Qt::NoItemFlags);
          projectInfoTable->setItem(j, i, dummyWidgetItem);
        }
    }

    toolInfoDescription = QString(tr("Tool Selected:   ")) + Spaces + "<font color=red>" +
        OptToolsName + "</font>";
    projectInfoDescription = QString(tr("Project Name:")) + Spaces +
                                 " <font color=red>" + projectName + "</font>";
    if ( typeNumber == "2" ) {
        TAVAProjectInfoDescription = QString(tr("Datafile Names:  <font color=red>")) + Spaces + twoNames + "</font>";
    }

    if ( typeNumber == "3" ) {
        TAVAProjectInfoDescription = QString(tr("Datafile Name:  <font color=red>")) + Spaces + twoNames + "</font>";
    }

    if (OptToolsName == "FF" || typeNumber == "1") {
         TAVAProjectInfoDescription = Spaces + QString(tr("TAVA Project Name:  <font color=red>")) + Spaces + twoNames + "</font>";
    }

    blanks = QString("    ");
    blankInfo1 = new QTableWidgetItem(blanks);
    blankInfo1->setFlags(Qt::NoItemFlags);
    blankInfo2 = new QTableWidgetItem(blanks);
    blankInfo2->setFlags(Qt::NoItemFlags);
    toolInfo= new QLabel(toolInfoDescription);
    toolInfo->setTextInteractionFlags(Qt::NoTextInteraction);
    projectInfo = new QLabel(projectInfoDescription);
    projectInfo->setTextInteractionFlags(Qt::NoTextInteraction);

    TAVAProjectInfo = new QLabel(TAVAProjectInfoDescription);
    TAVAProjectInfo->setTextInteractionFlags(Qt::NoTextInteraction);

    projectInfoTable->setItem(1, 1, projectRunItem);
    projectInfoTable->setCellWidget(1,2, runComboBox);
    runComboBox->addItems(theRunList);
    for (int i = 0; i < runComboBox->count(); i++)
    {
        runComboBox->setItemData(i, QColor(Qt::red), Qt::ForegroundRole);
    }
    int anIndex = runComboBox->count() - 1;
    runComboBox->setCurrentIndex(anIndex);

    projectInfoTable->setCellWidget(0,1,toolInfo);
    projectInfoTable->setItem(0,2,blankInfo1);
    projectInfoTable->setCellWidget(0, 3, projectInfo);
    projectInfoTable->setItem(0, 4, blankInfo2);
    projectInfoTable->setCellWidget(0, 5, TAVAProjectInfo);

    projectInfoTable->cellWidget(1,2)->setEnabled(true);
    projectInfoTable->resizeColumnsToContents();
}

void HPDOptZMeanResults::createCasesTable() {
    QStringList labels;

    if (HPDOptToolsPagePtr->getProjectState() ==  HPDOptToolsPagePtr->newProject ){
       analytical = HPDOptToolsPagePtr->getTypeNumber() == "1";
       usingTava  = HPDOptToolsPagePtr->getComputationMethod() == "1";
       withTarget = HPDOptToolsPagePtr->getZTargetNumber() == "2";
    } else {
       analytical = HPDOptOldProjectPtr->getTypeNumber() == "1";
       usingTava  = HPDOptOldProjectPtr->getComputationMethod() == "1";
       withTarget = HPDOptOldProjectPtr->getZTargetNumber() == "2";
    }
    withLab    = !analytical;
    labels.clear();
    sortCol3 = 0;
    sortCol4 = 0;
    if ( usingTava && withLab && OptToolsName == "FF"){

        labels << "" << tr("Case #") << tr("level") << tr("mean") <<
                   tr("xsigz") << tr("ysigz")  << tr("sigmaz") << tr("|mean|/sigmaz") ;

        sortCol1 = 6; // sigmaz
        sortCol2 = 7; // mean/sigmaz
        sortCol3 = 0;
        sortCol4 = 0;

    }
    if ( usingTava && !withLab){

        labels << "" << tr("Case #") << tr("level") << tr("mean") <<
                  tr("sigmaz") << tr("spread") << tr("|mean|/sigmaz") <<
                  tr("|mean|/spread");
        sortCol1 = 4; // sigmaz
        sortCol2 = 6; // mean/sigmaz
        sortCol3 = 5; // spread
        sortCol4 = 7; // mean/spread
    }

    if (!usingTava && withTarget && analytical) {
        labels << "" << tr("Case #") << tr("level") << tr("mean") <<
                        tr("sigmaz")  << tr("|mean|/sigmaz") << " " << " ";
        sortCol1 = 4; // sigmaz
        sortCol2 = 5; // mean/sigmaz
    }

    if (!usingTava && withTarget && !analytical && OptToolsName == "FF"){
         labels << "" << tr("Case #") << tr("level") << tr("mean") <<
                    tr("xsigz") << tr("ysigz")  << tr("sigmaz") << tr("|mean|/sigmaz") ;

         sortCol1 = 6; // sigmaz
         sortCol2 = 7; // mean/sigmaz
     }
    if (!usingTava && withTarget && !analytical && OptToolsName == "CC"){
        if (typeNumber == "2"){
         labels << "" << tr("Case #") << tr("level") << tr("mean") <<
                   tr("xsigz") << tr("ysigz")  << tr("sigmaz") << tr("|mean|/sigmaz") ;

        sortCol1 = 6; // sigmaz
        sortCol2 = 7; // mean/sigmaz
        }
        if (typeNumber == "3"){
            labels << "" << tr("Case #") << tr("level") << tr("mean") <<
                      tr("sigma") << tr("|mean|/sigma") << " " << " " ;
            sortCol1 = 4; // sigmaz
            sortCol2 = 5; // mean/sigmaz
        }
     }
    if (labels.size()==0){
            labels << "" << tr("Case #") << tr("level") << tr("mean") <<
                  tr("sigmaz") << tr("|mean|/sigmaz") << " " << " ";
            sortCol1 = 6; // sigmaz
            sortCol2 = 7; // mean/sigmaz
    }
    labels << labels;  //double up
    casesTable = new QTableWidget(5,16);
    casesTable->setHorizontalHeaderLabels(labels);
    casesTable->verticalHeader()->hide();
    casesTable->setShowGrid(false);

    // creating another table with the same labels if spread is available
    // as indicated by sortCol3 != 0
    if (sortCol3 !=0){
       caseSpreadTable = new QTableWidget(5,16);
       caseSpreadTable->setHorizontalHeaderLabels(labels);
       caseSpreadTable->verticalHeader()->hide();
       caseSpreadTable->setShowGrid(false);
    }
}

void HPDOptZMeanResults::fillCasesTable() {
    QTableWidgetItem *dummyWidgetItem;
    QTableWidgetItem *caseSortNumber;
    QTableWidgetItem *sortLevel;
    QTableWidgetItem *sortMean;
    QTableWidgetItem *sortSigmax;
    QTableWidgetItem *sortSigmay;

    QStringList aSplit;

    double currentMean, currentSigma, currentSpread, currentSigmaRatio;
    double currentSpreadRatio;
    double currentSigmaX;
    double currentSigmaY;
    double currentSigmaZ;

    QString currentCase;
    QString currentLevel;

    int caseNo = 1;
    currentMean = 0.0;
    currentSigma = 0.0;
    currentSpread = 0.0;
    currentSigmaRatio = 1.0;
    currentSpreadRatio = 1.0;
    currentSigmaX = 0.0;
    currentSigmaY = 0.0;
    currentSigmaZ = 0.0;


    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile targetAnsFile( dir.absoluteFilePath(anAnsFile + ".run" + theCurrentRun));
    QFile ccAnsFile( dir.absoluteFilePath(CCAnsFile + ".run" + theCurrentRun));
    QString NumberVariables = getNumberVariables();
    int  theNumberVariables = NumberVariables.toInt();

    // set up ijFile
    QString theIndexData = QCoreApplication::applicationDirPath() + "/HPDOpt/IndexData/";
    QString index5File   =  theIndexData + "ii" + NumberVariables + ".dat";

    QFile ijFile(index5File);

    QTableWidgetItem *item;  // to treat sort on numbers
    QString aLine;
    QString bLine;
    int currentRowCt;
    int row  = 0;
    int rowc = 0;
    int colc = 0;
    bool ready = false;

  //  casesTable->clearContents();
    // set cases table to no select
    //    if (sortCol3 !=0){
  if(casesTable != nullptr) {
      casesTable->clearContents();
      rowc = 5; colc = 16;
      for (int i = 0; i < colc; i++){
        for (int j= 0; j < rowc; j++){
          dummyWidgetItem = new QTableWidgetItem("");
          dummyWidgetItem->setFlags(Qt::NoItemFlags);
          casesTable->setItem(j, i, dummyWidgetItem);
        }
    }
    }
    // set caseSpreadTable table to no select
   if (sortCol3 != 0){
    if(caseSpreadTable != nullptr){
       caseSpreadTable->clearContents();
    rowc = 5; //caseSpreadTable->rowCount();
    colc = 16; //caseSpreadTable->columnCount();
    for (int i = 0; i < colc; i++){
        for (int j= 0; j < rowc; j++){
          dummyWidgetItem = new QTableWidgetItem("");
          dummyWidgetItem->setFlags(Qt::NoItemFlags);
          caseSpreadTable->setItem(j, i, dummyWidgetItem);
        }
    }
    }
   }
    caseSortTable->clearContents();
    // filling caseSortTable
    currentRowCt = caseSortTable->rowCount();
    for (int i = currentRowCt - 1; i >= 0; i--){
        caseSortTable->removeRow(i);
    }

    findTargetData();
    // using lv5.ans

    if ( OptToolsName == "FF" && withLab && targetAnsFile.exists() ){  // file with case results

        if (targetAnsFile.open(QIODevice::ReadOnly)){
            // set up ijFile
            caseNo = 1;

            ijFile.open(QIODevice::ReadOnly);
            QTextStream input(&targetAnsFile);
            QTextStream input2(&ijFile);
            while (! input.atEnd() ){
                    aLine = input.readLine();
                    bLine = input2.readLine();
                    aSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);

                    currentMean   = aSplit[NumberVariables.toInt()].toDouble();
                    currentCase = QString::number(caseNo);
                    currentSigmaX  = aSplit[NumberVariables.toInt() + 1].toDouble();
                    currentSigmaY  = aSplit[NumberVariables.toInt() + 2].toDouble();
                    currentSigmaZ  = aSplit[NumberVariables.toInt() + 3].toDouble();

                    if (currentMean < 0.0){
                        currentSigmaRatio = -currentMean / currentSigmaZ;

                    } else {
                        currentSigmaRatio = currentMean / currentSigmaZ;
                    }
                    // target range test
                    if (currentMean >= lb && currentMean <= ub){

                    caseSortTable->insertRow(row);
                    caseSortNumber = new QTableWidgetItem(currentCase);

                    caseSortTable->setItem(row,1,caseSortNumber);
                    currentLevel = bLine;

                    item     = new QTableWidgetItem;
                    item->setData(Qt::EditRole, currentLevel);
                    caseSortTable->setItem(row,2,item);

                    item     = new QTableWidgetItem;
                    item->setData(Qt::EditRole, currentMean);
                    caseSortTable->setItem(row,3,item);

                    item     = new QTableWidgetItem;
                    item->setData(Qt::EditRole, currentSigmaX);
                    caseSortTable->setItem(row,4,item);

                    item     = new QTableWidgetItem;
                    item->setData(Qt::EditRole, currentSigmaY);
                    caseSortTable->setItem(row,5,item);

                    item     = new QTableWidgetItem;
                    item->setData(Qt::EditRole, currentSigmaZ);
                    caseSortTable->setItem(row,6,item);

                     // Display |mean|/sigma

                     item     = new QTableWidgetItem;
                     item->setData(Qt::EditRole, currentSigmaRatio);
                     caseSortTable->setItem(row,7,item);
                     row++;

                     caseNo++;
                    }  // end if mean within bounds
                }
                targetAnsFile.close();
                ijFile.close();

            } // end if open
            } // end if exists ans file -- lv5.ans for with target and with lab

    if ( OptToolsName == "FF" && !withLab && targetAnsFile.exists() ){  // file with case results for analytical
                                                 // assumes spread when lv5.ans, otherwise dopt.ans

         if (targetAnsFile.open(QIODevice::ReadOnly)){
             ijFile.open(QIODevice::ReadOnly);
             QTextStream input(&targetAnsFile);

             caseNo = 1;
             QTextStream input2(&ijFile);
             while (! input.atEnd() ){
                     aLine = input.readLine();
                     bLine = input2.readLine();
                     aSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);

                     currentMean   = aSplit[NumberVariables.toInt()].toDouble();
                     currentCase = QString::number(caseNo);

                     currentSigmaZ  = aSplit[NumberVariables.toInt() + 1].toDouble();

                     if (currentMean < 0.0){
                         currentSigmaRatio = -currentMean / currentSigmaZ;

                     } else {
                         currentSigmaRatio = currentMean / currentSigmaZ;
                     }

                     if (aSplit.size () >= NumberVariables.toInt() + 5){
                     currentSpread  = aSplit[NumberVariables.toInt() + 3].toDouble() - aSplit[NumberVariables.toInt() + 2].toDouble();
                     currentSpreadRatio = aSplit[NumberVariables.toInt() + 5].toDouble();
                     }
                     // target range test
                     if (currentMean >= lb && currentMean <= ub){

                     caseSortTable->insertRow(row);
                     caseSortNumber = new QTableWidgetItem(currentCase);

                     caseSortTable->setItem(row,1,caseSortNumber);
                     currentLevel = bLine;

                     sortLevel = new QTableWidgetItem (currentLevel);

                     caseSortTable->setItem(row,2,sortLevel);

                     item     = new QTableWidgetItem;
                     item->setData(Qt::EditRole, currentMean);
                     caseSortTable->setItem(row,3,item);

                     item     = new QTableWidgetItem;
                     item->setData(Qt::EditRole, currentSigmaZ);
                     caseSortTable->setItem(row,4,item);

                  if (usingTava){ // have sigma and spread
                     item     = new QTableWidgetItem;
                     item->setData(Qt::EditRole, currentSpread);
                     caseSortTable->setItem(row,5,item);

                      // Display |mean|/sigma

                      item     = new QTableWidgetItem;
                      item->setData(Qt::EditRole, currentSigmaRatio);
                      caseSortTable->setItem(row,6,item);

                     // Display |mean|/spread
                     item     = new QTableWidgetItem;
                      item->setData(Qt::EditRole, currentSpreadRatio);
                      caseSortTable->setItem(row,7,item);

                } else { //sigma case
                      // Display |mean|/sigma

                      item     = new QTableWidgetItem;
                      item->setData(Qt::EditRole, currentSigmaRatio);
                      caseSortTable->setItem(row,5,item);

                      }// end if

                      row++;

                      caseNo++;
                     }  // end if mean within bounds
                 }
                 targetAnsFile.close();
                 ijFile.close();

             } // end if open
             }

     // CC with target case

    if (OptToolsName == "CC") {
        // For CC
          QFile ijFile( dir.absoluteFilePath(indexFile));

        if (ccAnsFile.exists()){
            QString dLine;
            if (ccAnsFile.open(QIODevice::ReadOnly)){
         //       ijFile.close();
                ijFile.open(QIODevice::ReadOnly);

                QTextStream input(&ccAnsFile);
                QTextStream input2(&ijFile);
                 ready = false;
                while (! input.atEnd() ){
                    aLine = input.readLine();

                    aSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
                    if (aSplit.size() > 1){
                    if (aSplit[0].contains("case")){ // read next line
                            ready = true; // can start reading data
                            aLine = input.readLine();
                         //    if ( typeNumber == "2"){
                         //         dLine = input2.readLine();
                         //    }
                            aSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
                    }
                    }
                    if ( aSplit.size() > 3 ){
                       if ( aSplit[3].contains("cases")){
                        ready = false;
                    }
                    }

                    if (ready  && aSplit.size() > 4) {

                 //       dLine = input2.readLine();
                        if (typeNumber == "2"){
                            // the lab2 case
                          dLine = input2.readLine();
                            currentLevel = dLine;
                        } else {
                            // the AN case and the lab1 case
                            currentLevel = "";
                            if (typeNumber == "1"){  // analytical case
                            for (int i = 0; i < theNumberVariables ; i++){
                                currentLevel = currentLevel + " " + aSplit[i+4];
                            }
                            }
                            if (typeNumber == "3"){  // lab1
                            for (int i = 0; i < theNumberVariables ; i++){
                                currentLevel = currentLevel + " " + aSplit[i+4];
                            }
                            }
                        }

                        currentMean   = aSplit[1].toDouble();
                        if (typeNumber == "1")
                            currentSigma = aSplit[2].toDouble();
                        if (typeNumber == "2")
                            currentSigma  = aSplit[4].toDouble();
                        if (typeNumber == "3")
                            currentSigma  = aSplit[2].toDouble();
                        currentSigmaRatio  = fabs(currentMean/currentSigma);

                        if (currentMean >= lb && currentMean <= ub){

                            caseSortTable->insertRow(row);

                            caseSortNumber = new QTableWidgetItem(QString::number(caseNo));

                            caseSortTable->setItem(row,1,caseSortNumber);

                            item     = new QTableWidgetItem;
                            item->setData(Qt::EditRole, currentLevel);
                            caseSortTable->setItem(row,2,item);

                            if (analytical){
                                sortMean = new QTableWidgetItem(aSplit[1]);
                                caseSortTable->setItem(row,3,sortMean);
                                item     = new QTableWidgetItem;
                                item->setData(Qt::EditRole, currentSigma);
                                caseSortTable->setItem(row,4,item);
                                // Display |mean|/sigma

                               item     = new QTableWidgetItem;
                               item->setData(Qt::EditRole, currentSigmaRatio);
                               caseSortTable->setItem(row,5,item);

                                currentMean = aSplit[1].toDouble();

                                currentSigma  = aSplit[2].toDouble();

                                currentSigmaRatio  = fabs(currentMean/currentSigma);

                        } else {
                            // with lab

                            sortMean = new QTableWidgetItem(aSplit[1]);
                            caseSortTable->setItem(row,3,sortMean);

                            if (typeNumber == "2"){
                                currentMean = aSplit[1].toDouble();

                                currentSigma  = aSplit[4].toDouble();

                                currentSigmaRatio  = aSplit[5].toDouble();
                                sortSigmax = new QTableWidgetItem(aSplit[2]);
                                caseSortTable->setItem(row,4,sortSigmax);
                                sortSigmay = new QTableWidgetItem(aSplit[3]);

                                caseSortTable->setItem(row,5,sortSigmay);

                               item     = new QTableWidgetItem;
                               item->setData(Qt::EditRole, currentSigma);
                                caseSortTable->setItem(row,6,item);
                             // Display |mean|/sigma
                                item     = new QTableWidgetItem;
                                item->setData(Qt::EditRole, currentSigmaRatio);
                                caseSortTable->setItem(row,7,item);
                           }
                            if (typeNumber == "3"){

                                currentMean = aSplit[1].toDouble();

                                currentSigma  = aSplit[2].toDouble();

                                currentSigmaRatio  = aSplit[3].toDouble();

                            item     = new QTableWidgetItem;
                            item->setData(Qt::EditRole, currentSigma);

                            caseSortTable->setItem(row,4,item);

                             // Display |mean|/sigma

                             item     = new QTableWidgetItem;
                             item->setData(Qt::EditRole, currentSigmaRatio);

                             caseSortTable->setItem(row,5,item);

                           }

                        }
                         caseNo++;
                         row++;
                     }
                    }
                }
                ccAnsFile.close();
                ijFile.close();
           }
        }
    } // end if CC tool
     // set up sorts
     // smallest sigma  first in first set of columns
    //  largest mean/ sigma in second set of columns
    QString x;
    QVariant y;
    double d;

    row = caseSortTable->rowCount();
    totalNumberMeetingConstraint = QString::number(row);
    if ( row > 5){
        imax = 5;
    } else {
        imax = row;
    }
    if (row > 0){
     caseSortTable->sortByColumn(sortCol1,Qt::AscendingOrder);
    }

    // create file with sorted values
    createSortFile();

     // insert upto 5 smallest sigma cases

     for (int i = 0; i < imax; i++){
         for (int j = 0; j < 8; j++){
             item = caseSortTable->item(i,j);
             if (caseSortTable->item(i,j) != nullptr){

                 if ( ((j == sortCol1 || j == sortCol2) && sortCol3 == 0) ||
                      ((j == sortCol1 || j == sortCol2 || j == sortCol3 || j== sortCol4 )&& sortCol3 != 0))
                 {
                 // variant case
                 y =  caseSortTable->item(i,j)->data(Qt::EditRole);
                 x = y.toString();
                 d = x.toDouble();
                 x = QString::number(d);  // to reduce precision
             } else {
                 // string case
                 x = caseSortTable->item(i,j)->text();

                 if (j == 1){
                     // the case number is the row
                     x = QString::number(i+1);
                 }
                 if (j > 2){
                     // reduce precision
                     d = x.toDouble();
                     x = QString::number(d);
                 }
             }

         item = new QTableWidgetItem(x);
         item->setFlags(Qt::NoItemFlags);
         item->setTextColor(Qt::black);
         casesTable->setItem(i,j, item);
         }
        }
     }
     if (row > 0){
      caseSortTable->sortByColumn(sortCol2,Qt::DescendingOrder);
     }

     // insert up to 5 largest cases

     for (int i = 0; i < imax ; i++){
         for (int j = 0; j < 8; j++){
             item = caseSortTable->item(i,j);
             if (item != nullptr){

                 if ( ((j == sortCol1 || j == sortCol2) && sortCol3 == 0) ||
                      ((j == sortCol1 || j == sortCol2 || j == sortCol3 || j== sortCol4 )&& sortCol3 != 0))
            {
                 // variant case
                 y =  caseSortTable->item(i,j)->data(Qt::EditRole);
                 x = y.toString();
                 d = x.toDouble();
                 x = QString::number(d);  // to reduce precision
             } else {
                 // string case
                 x = caseSortTable->item(i,j)->text();
                 if (j == 1){
                     // the case number is the row
                     x = QString::number(i+1);
                 }
                 if (j > 2){
                     // reduce precision
                     d = x.toDouble();
                     x = QString::number(d);
                 }
             }

         item = new QTableWidgetItem(x);
         item->setFlags(Qt::NoItemFlags);
         item->setTextColor(Qt::black);

         casesTable->setItem(i,j+8, item);
         }
      }
   }

     if (row > 0  && sortCol3 !=0){
      caseSortTable->sortByColumn(sortCol3,Qt::AscendingOrder);

     // insert upto 5 smallest spread cases

     for (int i = 0; i < imax ; i++){
         for (int j = 0; j < 8; j++){
             item = caseSortTable->item(i,j);
             if (caseSortTable->item(i,j) != nullptr){

             if (j==sortCol1 || j== sortCol2 ||j == sortCol3 || j == sortCol4){
                 // variant case
                 y =  caseSortTable->item(i,j)->data(Qt::EditRole);
                 x = y.toString();
                 d = x.toDouble();
                 x = QString::number(d);  // to reduce precision
             } else {
                 // string case
                 x = caseSortTable->item(i,j)->text();

                 if (j == 1){
                     // the case number is the row
                     x = QString::number(i+1);
                 }
                 if (j > 2){
                     // reduce precision
                     d = x.toDouble();
                     x = QString::number(d);
                 }
             }

         item = new QTableWidgetItem(x);
         item->setFlags(Qt::NoItemFlags);
         item->setTextColor(Qt::black);
         caseSpreadTable->setItem(i,j, item);
         }
        }
     }
}
     if (row > 0  && sortCol4 !=0){
      caseSortTable->sortByColumn(sortCol4,Qt::DescendingOrder);

     // insert upto 5 largest spread ratio cases

     for (int i = 0; i < imax; i++){
         for (int j = 0; j < 8; j++){
             item = caseSortTable->item(i,j);
             if (caseSortTable->item(i,j) != nullptr){

             if (j==sortCol1 || j== sortCol2 ||j == sortCol3 || j == sortCol4){
                 // variant case
                 y =  caseSortTable->item(i,j)->data(Qt::EditRole);
                 x = y.toString();
                 d = x.toDouble();
                 x = QString::number(d);  // to reduce precision
             } else {
                 // string case
                 x = caseSortTable->item(i,j)->text();

                 if (j == 1){
                     // the case number is the row
                     x = QString::number(i+1);
                 }
                 if (j > 2){
                     // reduce precision
                     d = x.toDouble();
                     x = QString::number(d);
                 }
             }
         item = new QTableWidgetItem(x);
         item->setFlags(Qt::NoItemFlags);
         item->setTextColor(Qt::black);
         caseSpreadTable->setItem(i,j+8, item);
         }
        }
     }
  }
     if (row == 0){
         casesTable->clearContents();
         item = new QTableWidgetItem("NO SOLUTIONS!");
         item->setFlags(Qt::NoItemFlags);
         item->setTextColor(Qt::black);

         casesTable->insertRow(0);
         casesTable->setItem(0,0, item);
     }
     casesTable->resizeColumnsToContents();
     if (sortCol3 != 0){  // test for spread

     caseSpreadTable->resizeColumnsToContents();
     }
}

void HPDOptZMeanResults::defineLayout() {
    QString theDefine;
    QScreen *screen = QGuiApplication::primaryScreen();
    QRect theDisplayRect = screen->availableGeometry();
    int theDisplayHeight = theDisplayRect.height();
    int theDisplayWidth = theDisplayRect.width();

    int aHeight;
    int aWidth;

    aHeight = (80*theDisplayHeight)/100; //int(0.80*theDisplayHeight);
    aWidth  = (85*theDisplayWidth)/100; //int(0.85*theDisplayWidth);

    QVBoxLayout *layout = new QVBoxLayout;

    layout->addWidget(projectInfoTable , 10);
    layout->addWidget(caseTotalNumberTable,1);
    layout->addWidget(caseHeadingTable,1);
    layout->addWidget(casesTable, 25);
    if (sortCol3 != 0){  // test for spread
        layout->addWidget(caseHeadingSpreadTable,1);
        layout->addWidget(caseSpreadTable, 25);
    }

    layout->addWidget(buttonOptionsTable, 10);

    setLayout(layout);

    theDefine = tr("<font color=red>Results (Comprehends BOTH INoise and ENoise) </font>");
    setTitle(theDefine);

    setMinimumSize(aWidth,aHeight);
    resize(aWidth,aHeight);
}

bool HPDOptZMeanResults::validatePage () {
    QDir dir(homeDir.absoluteFilePath(projectName));

    QString aName = homeDir.absoluteFilePath(projectName);
    QDir::setCurrent(aName);

    theSelectedFile = theSelectedFile = buttonOptionsTable->item(FileNameRow,FileNameColumn)->text();

    if (DeleteRadioButton->isChecked()){
        DeleteRadioButton->setChecked(false);
        deleteOneRun();
        if (dir.exists()){
            return true;  //stay on page
        } else {
          exit(1000);
      //       return true;  // start new project
        }
     }

    if (DeleteAllRadioButton ->isChecked()){
         deleteAllFiles();
                exit(1000);
         //       return true;  // start new project
    }

    if ( SendToOtherPrinterRadioButton ->isChecked() ){
        fileSelected = false;
        // choose the other printer
        thePrinter = theOtherPrinter;
        printReport();
        SendToOtherPrinterRadioButton->setAutoExclusive(false);
        SendToOtherPrinterRadioButton->setChecked(false);
        SendToOtherPrinterRadioButton->setAutoExclusive(true);
    }
    if ( SendToDefaultPrinterRadioButton->isChecked()  ){
        fileSelected = false;
        // set the printer to the default printer
        QPrinterInfo myPrinterInfo = QPrinterInfo::defaultPrinter();
        thePrinter = new QPrinter(myPrinterInfo);
        printReport();
        SendToDefaultPrinterRadioButton->setAutoExclusive(false);
        SendToDefaultPrinterRadioButton->setChecked(false);
        SendToDefaultPrinterRadioButton->setAutoExclusive(true);
    }

   if ( PrintToFileRadioButton->isChecked()){

        // print full report  to specified file
        fileSelected = true;
        theSelectedFile = buttonOptionsTable->item(FileNameRow,FileNameColumn)->text();
        if ( theSelectedFile != "< ENTER the Folder Name >" ){
             PrintToFileSelected();
        } else {
             QMessageBox::warning(this, "", "Please enter a Folder Name !");
             return false;
        }
        PrintToFileRadioButton->setAutoExclusive(false);
        PrintToFileRadioButton->setChecked(false);
        PrintToFileRadioButton->setAutoExclusive(true);
        fileSelected = false;

       return true;
   }    if ( SendToOtherPrinterRadioButton ->isChecked() ){
       fileSelected = false;
       // choose the other printer

       thePrinter = theOtherPrinter;
       printReport();
       SendToOtherPrinterRadioButton->setAutoExclusive(false);
       SendToOtherPrinterRadioButton->setChecked(false);
       SendToOtherPrinterRadioButton->setAutoExclusive(true);
   }
   if ( SendToDefaultPrinterRadioButton->isChecked()  ){

       fileSelected = false;
       // set the printer to the default printer
       QPrinterInfo myPrinterInfo = QPrinterInfo::defaultPrinter();
       thePrinter = new QPrinter(myPrinterInfo);

       printReport();
       SendToDefaultPrinterRadioButton->setAutoExclusive(false);
       SendToDefaultPrinterRadioButton->setChecked(false);
       SendToDefaultPrinterRadioButton->setAutoExclusive(true);
   }

  if ( PrintToFileRadioButton->isChecked()){

       // print full report  to specified file
       fileSelected = true;
       theSelectedFile = buttonOptionsTable->item(FileNameRow,FileNameColumn)->text();
       if ( theSelectedFile != "< ENTER the Folder Name >" ){
            PrintToFileSelected();
       } else {
            QMessageBox::warning(this, "", "Please enter a Folder Name !");
            return false;
       }
       PrintToFileRadioButton->setAutoExclusive(false);
       PrintToFileRadioButton->setChecked(false);
       PrintToFileRadioButton->setAutoExclusive(true);
       fileSelected = false;

       return true;
  }

    if (EditRadioButton->isChecked()){
        askReload          = true;  // to load the last run's results
                                    // done at start and
        setRunNumber();  // put the new run number in the file
        resetRuns();     // and then in the combo box
        //  for the old project, we go to a new page rather than going back
        if(HPDOptToolsPagePtr->getProjectState() == HPDOptToolsPagePtr->testOldState()){
            return true; // to go to the variable Define page, allowing bounds to change
        } else {
            // return false to have wizard go back to the
            // define the bounds
            askReload=true;  // to have a new run's answers
            return false; // let wizard go back to variable define page
        }
    }
    askReload=true;
    return true;
}

QString HPDOptZMeanResults::getCaseLevels(QString theCase) {
// find case levels using the generated target.ans file
    QString casesFile = "target.ans.run" + theCurrentRun ; // for when zmean target
    QDir project(homeDir.absoluteFilePath(projectName));
    QFile zTargetFile(project.absoluteFilePath(casesFile));
    QString aLine;
 if (zTargetFile.open(QIODevice::ReadOnly))
 {
    QTextStream input(&zTargetFile);
    QStringList values;
    int numberToSkip;
    // first item in the file is the number of cases
    aLine = input.readLine();
    values = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
    numberToSkip = theCase.toInt();
    for (int i = 0; i < numberToSkip; i++ ){
        aLine= input.readLine();
    }
    zTargetFile.close(); // this line has the case levels
}
 return aLine;
}

QString HPDOptZMeanResults::getCaseLevel(QString theCaseNo) {
   // find case levels using the table of filtered cases
   int rowNo = theCaseNo.toInt() - 1;
   QString anItem;
   // third item in the row of cases is the level string
   anItem = casesTable->item(rowNo, 2)->text();
   return anItem;
}

void HPDOptZMeanResults::createButtonOptions() {
    QString toolInfo;
    QString Spaces = QString(QChar::Nbsp) +
            QString(QChar::Nbsp) +
            QString(QChar::Nbsp) +
            QString(QChar::Nbsp);

    toolInfo = QString(tr("Modify")) + Spaces +
            QString(tr("Distribution Info,")) + Spaces +
            QString(tr("zTarget Range")) + Spaces +
            QString(tr("or")) + Spaces +
            QString(tr("Design Regions"));
    QTableWidgetItem *dummyWidgetItem;

      aLabel = new QTableWidgetItem(tr(" Print Report"));
      aLabel->setTextColor(Qt::red);

      buttonOptionsTable = new QTableWidget(4,7);
       for (int i = 0; i <= 6; i++){
              for (int j= 0; j <= 3; j++){
                dummyWidgetItem = new QTableWidgetItem("");
                dummyWidgetItem->setFlags(Qt::NoItemFlags);
                buttonOptionsTable->setItem(j, i, dummyWidgetItem);
              }
          }

      buttonOptionsTable->horizontalHeader()->setDefaultSectionSize(90);
      buttonOptionsTable->horizontalHeader()->hide();
      buttonOptionsTable->verticalHeader()->hide();
      buttonOptionsTable->setShowGrid(false);

    // create the buttons
    EditRadioButton = new QRadioButton(toolInfo);
    EditRadioButton->setAutoFillBackground(true);
    EditRadioButton->setStyleSheet("background-color: rgb(255, 255, 255); color: rgb(255,0, 0)");

    DeleteRadioButton      = new QRadioButton(tr("Delete Run    "));
    DeleteRadioButton->setAutoFillBackground(true);
    DeleteRadioButton->setStyleSheet("background-color: rgb(255, 255, 255); color: rgb(255,0, 0)");

    DeleteAllRadioButton      = new QRadioButton(tr("Delete All Runs "));
    DeleteAllRadioButton->setAutoFillBackground(true);
    DeleteAllRadioButton->setStyleSheet("background-color: rgb(255, 255, 255); color: rgb(255,0, 0)");

    PrintToFileRadioButton   = new QRadioButton(tr("   Print to Folder"));
    PrintToFileRadioButton->setAutoFillBackground(true);
    PrintToFileRadioButton->setStyleSheet("background-color: rgb(255, 255, 255); color: rgb(255,0, 0)");

    SendToDefaultPrinterRadioButton  = new QRadioButton(tr("   Send to Default Printer"));
    SendToDefaultPrinterRadioButton->setAutoFillBackground(true);
    SendToDefaultPrinterRadioButton->setStyleSheet("background-color: rgb(255, 255, 255); color: rgb(255,0, 0)");

    SendToOtherPrinterRadioButton = new QRadioButton(tr("   Send to Other Printer"));
    SendToOtherPrinterRadioButton->setAutoFillBackground(true);
    SendToOtherPrinterRadioButton->setStyleSheet("background-color: rgb(255, 255, 255); color: rgb(255,0, 0)");

    connect(PrintToFileRadioButton, SIGNAL(clicked(bool)), this, SLOT(PrintToFileButtonSelected(bool)));

    connect(SendToOtherPrinterRadioButton, SIGNAL(clicked()),
            this, SLOT(otherPrinter()));
    connect(SendToDefaultPrinterRadioButton , SIGNAL(clicked()),
            this, SLOT(myDefaultPrinter()));
}

void HPDOptZMeanResults::fillButtonOptions() {
    QPalette *paletteButton = new QPalette();

    paletteButton->setColor(QPalette::Text, Qt::red);

    QTableWidgetItem *dummyWidgetItem;
    for (int i = 0; i <= 6; i++){
        for (int j= 0; j <= 1; j++){
          dummyWidgetItem = new QTableWidgetItem("");
          dummyWidgetItem->setFlags(Qt::NoItemFlags);
          buttonOptionsTable->setItem(j, i, dummyWidgetItem);
        }
    }

    QTableWidgetItem *aLabel = new QTableWidgetItem(tr("Print Report"));
    aLabel->setTextColor(Qt::red);

    FileNameRow = 3;
    FileNameColumn = 6;

    buttonOptionsTable->setCellWidget(0,1, EditRadioButton); // row 0, col 1

    buttonOptionsTable->setCellWidget(0,3, DeleteRadioButton);  // row 0, col 3
    buttonOptionsTable->setCellWidget(1,3, DeleteAllRadioButton); // row 1, col 3

    buttonOptionsTable->setItem(0,5, aLabel);      // row 0, col 5
    buttonOptionsTable->setCellWidget(FileNameRow ,5, PrintToFileRadioButton );     // row 3, col 5
    buttonOptionsTable->setCellWidget(1,5, SendToDefaultPrinterRadioButton);     // row 1, col 5
    buttonOptionsTable->setCellWidget(2,5, SendToOtherPrinterRadioButton);   // row 2, col 5
    buttonOptionsTable->resizeRowsToContents();
    buttonOptionsTable->resizeColumnsToContents();

    buttonOptionsTable->resizeColumnsToContents();
}

void HPDOptZMeanResults::printReport() {
    QTextDocument *someResults1;
    QTextDocument *someResults2;
    QString casesComment =
                "\n\nAll cases are stored in the file named \"sortedCases.run" + theCurrentRun + "\"";
    QString  printerName = thePrinter->printerName();
             thePrinter->setOutputFileName("print0.pdf");

    AnalysisResults = new QTextEdit;
    const qreal PT_MM = 25.4/72.0;
    QString page0, page1;
    char command[300];
    int len;

    QByteArray ba;

    const char * str;

    int j1;
    QString printerOptions = " -o page-left=72 -o page-right=0 -o page-top=0 -o page-bottom=0 -o PrintoutMode=Draft -o InputSlot=Default -o PageSize=Letter -o PageRegion=Letter -o Duplex=None -o Quality=FromPrintoutMode ";
    QFont myFont;

    QString printerCommand;

    myFont = getMonospaceFont();
    myFont.setPointSize(8);

    thePrinter->setOutputFormat(QPrinter::PdfFormat);

    thePrinter->setOrientation(QPrinter::Landscape);
    thePrinter->setPageMargins(1.0,0.0,0.0,0.0,QPrinter::Inch);

    printResults();

    page1 = AnalysisResults->toPlainText();

    j1 = page1.indexOf("Input Variability Information", 0);

    page0 = page1;
    page0.chop(page1.size()-j1);

    page1.remove(0,j1);
    page1 = page1 + casesComment;

    someResults1 = new QTextDocument(page0);
    someResults1->setDefaultFont(myFont);

    someResults1->setDocumentMargin(15.0/PT_MM);

    thePrinter->setOutputFileName("print0.pdf");
    someResults1->print(thePrinter);

    thePrinter->setOutputFileName("print1.pdf");
    someResults2 = new QTextDocument(page1);
    someResults2->setDefaultFont(myFont);
    someResults2->setDocumentMargin(15.0/PT_MM);
    someResults2->print(thePrinter);

    printerCommand = "lp -d" + printerName + printerOptions + "print0.pdf";
    ba = printerCommand.toLatin1();
    str = ba.data();
    sprintf(command, "%s", str);
    len = system(command);  //
    printerCommand = "lp -d" + printerName + printerOptions + "print1.pdf";
    ba = printerCommand.toLatin1();
    str = ba.data();
    sprintf(command, "%s", str);
    len = system(command);  //
    len++;
}

QString HPDOptZMeanResults::getNoiseParameters() {
QString p1 = tr("Noise Parameter(s) : \n\n");
QString p2;
QString p3 = "";
QStringList theNames;
QStringList theTypes;
QStringList theMeans;
QStringList theSigmas;
if (HPDOptToolsPagePtr->getProjectState() ==  HPDOptToolsPagePtr->newProject ){
    theNames = HPDOptVariableSelectPtr->getNoiseNames();
    theTypes = HPDOptVariableSelectPtr->getNoiseTypes();
    theMeans = HPDOptVariableSelectPtr->getNoiseMeans();
    theSigmas = HPDOptVariableSelectPtr->getNoiseSigmas();
} else { // old project
    theNames = getNoiseNames();
    theTypes = getNoiseTypes();
    theMeans = getNoiseMeans();
    theSigmas = getNoiseSigmas();
}

if (theNames.count() > 0) {

    p3 = p1;
    p2 = tr("                 Type       mean (or Xmin)   sigma (or Xmax) \n");
    p3 = p3 + p2;

for (int i = 0; i < theNames.count(); i++){

    p3 = p3 + " "   + theNames[i] + "\t     "
                    + theTypes[i] + "        "
                    + convertToE(theMeans[i]) + "        "
                    + convertToE(theSigmas[i]);
    p3 = p3 + "\n";
}

} else {
    p3 = "";
}
return p3;
}

QString HPDOptZMeanResults::getDesignRegionParameters() {
QString p1 = tr("Design Region Levels : ");
QString p2;
QString p3 = "";
double aLevel2;
double aLevel4;

theNames = getNames();
QStringList theLows  = getLows();
QStringList theMids  = getMids();
QStringList theHighs = getHighs();

if (theNames.count() > 0) {

    p3 = p1 + "\n\n" ;
    p2 = tr("                   Low                         Mid                        High \n");
    p3 = p3 + p2;
    p2 = "                    1             2             3             4             5 \n";
    p3 = p3 + p2;
for (int i = 0; i < theNames.count(); i++){
    aLevel2 = 0.5*(theLows[i].toDouble() + theMids[i].toDouble());
    aLevel4 = 0.5*(theMids[i].toDouble() + theHighs[i].toDouble());

    p3 = p3 + " "   + theNames[i] + "\t     "
                     + convertToE4(theLows[i]) + "     "
                     + QString("%1").arg(aLevel2,0,'E',4) + "     "
                     + convertToE4(theMids[i]) + "     "
                     + QString("%1").arg(aLevel4,0,'E',4) + "     "
                     + convertToE4(theHighs[i]) ;
    p3 = p3 + "\n";
}
p3 = p3 + "\n";
} else {
    p3 = "";
}
return p3;
}

QString HPDOptZMeanResults::getzRange(){
    QDir dir(homeDir.absoluteFilePath(projectName));
    QString aLine;
    QStringList aSplit;
    QFile aFile(dir.absoluteFilePath("zrange.ans.run" + theCurrentRun));
    QString p1 = tr("Deterministic value of z lies in ( ");
    QString p3;
    QString thezLow; //  = HPDOptTargetPagePtr->getZMeanLB();
    QString thezHigh; // = HPDOptTargetPagePtr->getZMeanUB();
    if (aFile.open(QIODevice::ReadOnly)){
        QTextStream input(&aFile);
        aLine = input.readLine();
        aSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);

        thezLow = aSplit[0];
        thezHigh = aSplit[1];
        aFile.close();
    }

    p3 =  p1 + thezLow + " , " + thezHigh + " ) \n" ;

    return p3;
}

QString HPDOptZMeanResults::getzTargetRange() {

 QDir dir(homeDir.absoluteFilePath(projectName));

 QFile aFile(dir.absoluteFilePath("target.dat.run" + theCurrentRun));
 QString p1 = tr(" zTarget Range:  ");
 QString p3;
 QString thezLow;// = HPDOptTargetPagePtr->getZLowText();
 QString thezHigh; // = HPDOptTargetPagePtr->getZHighText();
 double thezMid;
 double thezDelta;
 QString aLine;
 QStringList aSplit;

 if (aFile.open(QIODevice::ReadOnly)){
    QTextStream input(&aFile);
    aLine = input.readLine();
    aSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);

     thezMid = aSplit[0].toDouble();
     thezDelta = aSplit[1].toDouble();
     aFile.close();

     thezLow = QString::number(thezMid - thezDelta);
     thezHigh = QString::number(thezMid + thezDelta);
 }
 p3 =  p1 + thezLow + " < zmean < " + thezHigh  + "\n";

 return p3;
}

void HPDOptZMeanResults::printResults() {
    QString theHeader = tr("                                   HPD_Opt PROJECT REPORT  ");

    QString aSubheader = tr("\n             Path used: ") + OptToolsName;
    QString labSuffix;
    QString lab1Suffix = tr("_Lab1");
    QString lab2Suffix = tr("_Lab2");
    QString bSubheader;
    QString cSubheader = tr("with Specified zTarget Range (zMean only)");
    QString dSubheader = tr("\n***********************************************************************************************");
    QString VaribilityInfo = tr("\nInput Variability Information (e.g., if Normal or Exp., sigma at each level; for Uniform, min & max at each level) :\n\n");
    QString CCVariabilityInfo = tr("\nInput Variability Information (sigma at each level) :\n\n");
    QString numberOfCasesText = totalNumberMeetingConstraint + tr(" Cases meet zTarget Constraint (AFTER having addressed Input Variability)       ");

    QString fileSeparator = " ******************************************************************";
    QString fileSeparator2 = "*******************************************************************";
    QString a1Title;
    QString a2Title;
    QString a3Title;
    QString a4Title;
    QString aTitle;
    QString bTitle = tr("                        1            2            3           4           5 \n");
    QString cTitle =  tr("                       Low                       Mid                    High \n");
    QStringList aSplit;
    QString projectHeader = tr("HPD_Opt Project Name:        ") + projectName;

    // results are in answer files, a sigma file

    QStringList multiNames;
    QString results = "";
    QString aLine = "";

    QDir dir(homeDir.absoluteFilePath(projectName));

    QFile bFile(dir.absoluteFilePath("sigma5.dat.run" + theCurrentRun));

    QDateTime theDateInfo = QDateTime::currentDateTime ();
    QString  theDateString;
    QString  tavaLines;
    QString  sigmaLines;
    QString  noiseLines;
    QString  runLines;

    QString  varBlanks, varBlanks2, varBlanks3 , varBlanks4;
    int numBlanks;
    theNames = getNames();
    int      numDesignParameters = theNames.size();

    varBlanks = QString ( numDesignParameters, ' ' );

    if (OptToolsName == "CC"){
        varBlanks4 = QString ( 2*numDesignParameters, ' ' );
    } else {
        varBlanks4 = QString ( numDesignParameters, ' ' );
    }
    multiNames = twoNames.split(QRegExp("\\s+"),QString::SkipEmptyParts);
    runLines = tr("          Run: ") + theCurrentRun + "\n\n";
    int   caseSize;
    a1Title = tr("\n case#")  + varBlanks + tr("  levels") + varBlanks4 +
            tr("     mean         sigmaz       |mean|/sigmaz)");
    a2Title = tr("\n case#")  + varBlanks + tr("  levels") + varBlanks4 +
            tr("     mean         xsigz        ysigz       sigmaz    |mean|/sigmaz");
    a3Title =  tr("\n case#") + varBlanks + tr("  levels") + varBlanks4 +
            tr("     mean         sigma        |mean|/sigma");
    a4Title =  tr("\n case#") + varBlanks + tr("  levels") + varBlanks4 +
            tr("     mean         sigmaz      spread      |mean|/sigmaz |mean|/spread");

    if ( typeNumber == "1"){
        labSuffix = "";
        bSubheader = tr(" Analytical Version, ");
        noiseLines = tr("Noise Parameter(s) :\n");
        tavaLines  = tr("TAVA Project Name:           ") + TAVAProjectName + "\n\n";
        sigmaLines = "";
        if (sortCol3 == 0){
            aTitle = a1Title;
        } else {
            aTitle = a4Title;
        }
    }
    if ( typeNumber == "2"){
        aTitle = a2Title;
        labSuffix = lab2Suffix;
        bSubheader = tr(" Version, ");
        noiseLines = "";
        if (OptToolsName == "CC"){
            tavaLines  = tr("Datafile for Mean:  ") + multiNames[0] +  "\n\n";
            sigmaLines = tr("Datafile for Sigma: ") + multiNames[1]  + "\n\n";

        } else {
            tavaLines  = tr("TAVA Project Name for Mean:  ") + multiNames[0] +  "\n\n";
            sigmaLines = tr("TAVA Project Name for Sigma: ") + multiNames[1]  + "\n\n";
        }
    }

    if ( typeNumber == "3"){
        aTitle = a2Title;
        labSuffix = lab1Suffix;
        bSubheader =   tr(" Version, ");
        noiseLines = "";
        if (OptToolsName == "CC"){
            aTitle = a3Title;
            tavaLines  = tr("Datafile for Mean:  ") + multiNames[0]  + "\n\n";
        } else {
            aTitle = a2Title;
            tavaLines  = tr("TAVA Project Name for Mean:  ") + multiNames[0] + "\n\n";
        }
         sigmaLines = "";
    }

    results = theHeader + "\n";
    results = results + aSubheader  + labSuffix +  bSubheader + cSubheader
              + "\n                   "  +  dSubheader + "\n\n\n";

    theDateString =   tr("                             Date :  ") + theDateInfo.toString("ddd MMMM d yyyy hh:mm:ss") + "\n\n";

    results = results + theDateString;

    results = results + projectHeader + runLines;

    results = results + tavaLines + sigmaLines ;

    results = results + getNoiseParameters() + "\n";

    results = results + getDesignRegionParameters() + "\n";

    results = results + getzRange() + "\n";

    results = results + getzTargetRange() + "\n";

    results = results + getNumberText() ;

    results = results + dSubheader + "\n";

    results = results + getCasesText() + "\n";

    if (bFile.exists()){  // The file with the sigmas for the design variables
        if (OptToolsName == "CC"){
         results = results + CCVariabilityInfo;
        } else {
         results = results + VaribilityInfo;
        }

         results = results + cTitle;
         results = results + bTitle;

         if (bFile.open(QIODevice::ReadOnly)){
             QTextStream input(&bFile);

             while ( !input.atEnd() ){
               aLine = input.readLine();
               aSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);

               if (aSplit.size() == 7){  // normal and exponential
                   numBlanks = 10 - aSplit[0].size();
                   varBlanks3 = QString ( numBlanks, ' ' );
                   results = results + "  " +
                   aSplit[0] + varBlanks3 +
                   aSplit[1] + "     " +
                   aSplit[2] + "   " +
                   aSplit[3] + "   " +
                   aSplit[4] + "   " +
                   aSplit[5] + "   " +
                   aSplit[6]
                       + "\n";
               }
               if (aSplit.size() == 5){ // uniform
                   results = results + "                     " +
                   aSplit[0] + "   " +
                   aSplit[1] + "   " +
                   aSplit[2] + "   " +
                   aSplit[3] + "   " +
                   aSplit[4]
                       + "\n";
               }
             } // end while
             bFile.close();
         }
    }
    results = results + "\n\n" + numberOfCasesText + fileSeparator + "\n";

    results = results + "                    " + caseHeadingTable->horizontalHeaderItem(1)->text() ;

    results = results + aTitle  + "\n";
    for (int i = 0; i < imax ; i++  ){
 //   for (int i = 0; i < casesTable->rowCount()+1; i++  ){
         if (casesTable->item(i,1) != nullptr){
             if (aTitle == a1Title || aTitle == a2Title || aTitle == a3Title || aTitle == a4Title){
                 caseSize =  casesTable->item(i,1)->text().size();
                 varBlanks2 = QString(5- caseSize, ' ');
                 results = results + "   " + casesTable->item(i,1)->text() +  varBlanks2 + varBlanks +
                 casesTable->item(i,2)->text()  + varBlanks +  "     " +
                 convertToE( casesTable->item(i,3)->text())  + "     " +
                 convertToE( casesTable->item(i,4)->text())  + "     " +
                 convertToE( casesTable->item(i,5)->text());
                if (aTitle == a2Title || aTitle == a4Title){
                    results  = results + "    " + convertToE(casesTable->item(i,6)->text());
                    results  = results + "    " + convertToE(casesTable->item(i,7)->text());
                }

             }  // end title test
         results  = results + "\n";

       }  // end protect on casesTable
   }  //end for
    // second set
    results = results  + "\n                " + caseHeadingTable->horizontalHeaderItem(5)->text() ;  // extra spaces out
    results = results + aTitle  + "\n";
    for (int i = 0; i < imax; i++  ){
        if (casesTable->item(i,1) != nullptr){
        if (aTitle == a1Title || aTitle == a2Title || aTitle == a3Title || aTitle == a4Title){
            caseSize =  casesTable->item(i,9)->text().size();
            varBlanks2 = QString(5-caseSize, ' ');
        results = results + "   " + casesTable->item(i,1)->text() +  varBlanks2 + varBlanks +
                casesTable->item(i,10)->text()  + varBlanks +  "     " +
                convertToE( casesTable->item(i,11)->text())  + "     " +
                convertToE( casesTable->item(i,12)->text())  + "     " +
                convertToE( casesTable->item(i,13)->text());
        if (aTitle == a2Title || aTitle == a4Title){
        results  = results + "    " + convertToE(casesTable->item(i,14)->text());
        results  = results + "    " + convertToE(casesTable->item(i,15)->text());
        }

       }  // end title test
        results  = results + "\n";
    }  // end protect on casesTable
    }  // end for

    if (usingTava && analytical){
    // Third set
    results = results  + "\n                    " + caseHeadingSpreadTable->horizontalHeaderItem(1)->text() ;  // extra spaces out
    results = results + aTitle  + "\n";
    for (int i = 0; i < imax; i++  ){
//    for (int i = 0; i < caseSpreadTable->rowCount(); i++  ){
        if (caseSpreadTable->item(i,1) != nullptr){
        if (aTitle == a1Title || aTitle == a2Title || aTitle == a3Title || aTitle == a4Title){
            caseSize =  caseSpreadTable->item(i,1)->text().size();
            varBlanks2 = QString(5-caseSize, ' ');
        results = results + "   " + caseSpreadTable->item(i,1)->text() +  varBlanks2 + varBlanks +
                caseSpreadTable->item(i,2)->text()  + varBlanks +  "     " +
                convertToE( caseSpreadTable->item(i,3)->text())  + "     " +
                convertToE( caseSpreadTable->item(i,4)->text())  + "     " +
                convertToE( caseSpreadTable->item(i,5)->text());
        if (aTitle == a2Title || aTitle == a4Title){
        results  = results + "    " + convertToE(caseSpreadTable->item(i,6)->text());
        results  = results + "    " + convertToE(caseSpreadTable->item(i,7)->text());
        }

       }
        results  = results + "\n";
            }  // end protect on caseSpreadTable
    } // end for

    // Fourth set
    results = results  + "\n                " +caseHeadingSpreadTable->horizontalHeaderItem(5)->text() ;  // extra spaces out
    results = results + aTitle  + "\n";
    for (int i = 0; i < imax; i++  ){

          if (caseSpreadTable->item(i,1) != nullptr){
        if (aTitle == a1Title || aTitle == a2Title || aTitle == a3Title || aTitle == a4Title){
            caseSize =  caseSpreadTable->item(i,1)->text().size();
            varBlanks2 = QString(5-caseSize, ' ');
        results = results + "   " + caseSpreadTable->item(i,9)->text() +  varBlanks2 + varBlanks +
                caseSpreadTable->item(i,10)->text()  + varBlanks +  "     " +
                convertToE( caseSpreadTable->item(i,11)->text())  + "     " +
                convertToE( caseSpreadTable->item(i,12)->text())  + "     " +
                convertToE( caseSpreadTable->item(i,13)->text());
        if (aTitle == a2Title || aTitle == a4Title){
        results  = results + "    " + convertToE(caseSpreadTable->item(i,14)->text());
        results  = results + "    " + convertToE(caseSpreadTable->item(i,15)->text());
        }

       }
        results  = results + "\n";
         }  // end protect on caseSpreadTable
    }  // end for

    }

    results = results + fileSeparator2;
    AnalysisResults->setReadOnly(false);
    AnalysisResults->setFont(getMonospaceFont());
    AnalysisResults->setFontPointSize(9);

    AnalysisResults->setText(results);
    AnalysisResults->setReadOnly(true);
 }

QString HPDOptZMeanResults::convertToE(QString str) {
    double value;
    value = str.toDouble();
    return QString("%1").arg(value,0,'E',3);
}

QString HPDOptZMeanResults::convertToE4(QString str) {
    double value;
    QString myString;
    value = str.toDouble();
    myString = QString("%1").arg(value,0,'E',4);
    return myString;
}
QFont HPDOptZMeanResults::getMonospaceFont() {
    QFont font("monospace");
    if (isFixedPitch(font)) return font;
    font.setStyleHint(QFont::Monospace);
    if (isFixedPitch(font)) return font;
    font.setStyleHint(QFont::TypeWriter);
    if (isFixedPitch(font)) return font;
    font.setFamily("courier");
    if (isFixedPitch(font)) return font;
    return font;
}

bool HPDOptZMeanResults::isFixedPitch(const QFont & font) {
    const QFontInfo fi(font);
    qDebug() << fi.family() << fi.fixedPitch();
    return fi.fixedPitch();
}

// Deletes a project -- the directory and all files in the directory
void HPDOptZMeanResults::deleteAllFiles() {

    QDir dir(homeDir.absoluteFilePath(projectName));
    QFileInfoList list = dir.entryInfoList();
    QFileInfo fileInfo;
    QString fileName;
    for (int i = 0; i < list.size(); ++i) {
         fileInfo = list.at(i);
         fileName = fileInfo.fileName();
          QFile::remove(fileInfo.filePath());
    }
    dir.rmdir(dir.absolutePath());

    // otherwise message to user that no project selected?
    // update the project display
}

// input case that meets zTarget constraint
// to output level using tsub2.ans
QString  HPDOptZMeanResults::getCurrentLevel(QString caseNumber) {
    QString theLevel;
    QString aLine;
    QStringList aSplit;
    bool done = false;
    QDir dir(homeDir.absoluteFilePath(projectName));

    QFile targetSubFile ( dir.absoluteFilePath(theSubFile + ".run" + theCurrentRun));
    theLevel = "";

    if (targetSubFile.exists()){  // The file with the cases in the target

         if (targetSubFile.open(QIODevice::ReadOnly)){
             QTextStream input(&targetSubFile);
             // first line has the number of cases
             aLine = input.readLine();
             while ( !input.atEnd() && !done){
                 aLine = input.readLine();
                 aSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);

                 if (!aLine.contains("***") ){
                     aSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
                     if (aSplit[0]  == caseNumber){
                         done = true;
                         int levelSize = aSplit.size() - 2;
                         theLevel = aSplit[1];
                         for (int i = 1; i < levelSize; i++){
                             theLevel = theLevel + " " + aSplit[i+1];
                         }
                     //    theLevel = aSplit[6] + " " + aSplit[7] + " " + aSplit[8];
                     }
                 } // end if

             } // end while
             targetSubFile.close();
         }
    }
    return theLevel;
}

QStringList  HPDOptZMeanResults::getNames() {
    QString aLine;
    QStringList aSplit;
    QStringList result;
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile designVars ( dir.absoluteFilePath(varFile + ".run" + theCurrentRun));

    result.clear();

    if (designVars.exists()){  // The file with the 3 level variable info
         if (designVars.open(QIODevice::ReadOnly)){
             QTextStream input(&designVars);

             while ( !input.atEnd() ){
                 aLine = input.readLine();

                 aSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);

                 result << aSplit[3];

             } // end while
             designVars.close();
         }
    }
    return result;
}

QStringList  HPDOptZMeanResults::getLows() {
    QString aLine;
    QStringList aSplit;
    QStringList result;
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile designVars ( dir.absoluteFilePath(varFile + ".run" + theCurrentRun));

    result.clear();

    if (designVars.exists()){  // The file with the 3 level variable info
         if (designVars.open(QIODevice::ReadOnly)){
             QTextStream input(&designVars);

             while ( !input.atEnd() ){
                 aLine = input.readLine();

                 aSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);

                 result << aSplit[0];

             } // end while
             designVars.close();
         }
    }
    return result;
}

QStringList  HPDOptZMeanResults::getMids() {
    QString aLine;
    QStringList aSplit;
    QStringList result;
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile designVars ( dir.absoluteFilePath(varFile + ".run" + theCurrentRun));

    result.clear();

    if (designVars.exists()){  // The file with the 3 level variable info
         if (designVars.open(QIODevice::ReadOnly)){
             QTextStream input(&designVars);

             while ( !input.atEnd() ){
                 aLine = input.readLine();

                 aSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);

                 result << aSplit[1];

             } // end while
             designVars.close();
         }
    }
    return result;
}

QStringList  HPDOptZMeanResults::getHighs() {
    QString aLine;
    QStringList aSplit;
    QStringList result;
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile designVars ( dir.absoluteFilePath(varFile + ".run" + theCurrentRun));

    result.clear();

     if (designVars.exists()){  // The file with the 3 level variable info
         if (designVars.open(QIODevice::ReadOnly)){
             QTextStream input(&designVars);

             while ( !input.atEnd() ){
                 aLine = input.readLine();

                 aSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);

                 result << aSplit[2];

             } // end while
             designVars.close();
         }
      }
    return result;
}

QStringList  HPDOptZMeanResults::getNoiseNames() {
    QStringList allNames =    getAllNames();
    QStringList designNames = getNames();
    QStringList noiseNames;
    noiseIndices.clear();
    designIndices.clear();
    bool found;
    for (int j = 0; j < allNames.size(); j++){
        found = false;
      for (int i = 0; i < designNames.size(); i++){
          if (allNames[j] == designNames[i]){
              found = true;
          }
      }
      if (!found){
         // have a noise name
          noiseNames << allNames[j];
          // add to the noise indices
          noiseIndices <<  j;
      } else {
          // add to the design indices
          designIndices << j;
      }
    }
    return noiseNames;
}

QStringList  HPDOptZMeanResults::getNoiseTypes() {
    QString aLine;
    QStringList aSplit;
    QStringList result;
    int lineCt;
    int type;
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile parms ( dir.absoluteFilePath(parmFile));
    if (parms.exists()){  // The file with the variable information
        if (parms.open(QIODevice::ReadOnly)){
            QTextStream input(&parms);
            lineCt = 0;
            aLine = input.readLine();  //swollow a line

            while ( !input.atEnd() ){
                aLine = input.readLine();

                for (int i = 0; i < noiseIndices.size(); i++){
                if (noiseIndices[i] == lineCt){
                aSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
                type = aSplit[0].toInt();
                result << theTypes[type - 1];
                }  //end if
                }  // end for i
                lineCt++;
            } // end while

            parms.close();
        }
     }
      return result;
}

QStringList  HPDOptZMeanResults::getAllNames() {
    QString aLine;
    QStringList aSplit;
    QStringList result;

    QString aName;
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile parms ( dir.absoluteFilePath(nameFile));
    if (parms.exists()){  // The file with the variable information
        if (parms.open(QIODevice::ReadOnly)){
            QTextStream input(&parms);
            //lineCt = 0;
            while ( !input.atEnd() ){
                aLine = input.readLine();

                aSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
                aName = aSplit[0];
                result << aName;


            } // end while
            parms.close();
        }
     }
      return result;
}

QStringList  HPDOptZMeanResults::getNoiseMeans() {
    QString aLine;
    QStringList aSplit;
    QStringList result;
    int lineCt;
    QString aMean;
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile parms ( dir.absoluteFilePath(parmFile + ".run" + theCurrentRun));
    if (parms.exists()){  // The file with the variable information
        if (parms.open(QIODevice::ReadOnly)){
            QTextStream input(&parms);
            lineCt = 0;
            aLine = input.readLine();  //swollow a line
            while ( !input.atEnd() ){
                aLine = input.readLine();

                for (int i = 0; i < noiseIndices.size(); i++){
                if (noiseIndices[i] == lineCt){
                aSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
                aMean = aSplit[1];
                result << aMean;
                }  //end if
                }  // end for i
                lineCt++;
            } // end while
            parms.close();
        }
     }
      return result;
}

QStringList  HPDOptZMeanResults::getNoiseSigmas() {
    QString aLine;
    QStringList aSplit;
    QStringList result;
    int lineCt;
    QString aSigma;
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile parms ( dir.absoluteFilePath(parmFile+ ".run" + theCurrentRun));
    if (parms.exists()){  // The file with the variable information
        if (parms.open(QIODevice::ReadOnly)){
            QTextStream input(&parms);
            lineCt = 0;
            aLine = input.readLine();  //swollow a line
            while ( !input.atEnd() ){
                aLine = input.readLine();

                for (int i = 0; i < noiseIndices.size(); i++){
                if (noiseIndices[i] == lineCt){
                aSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
                aSigma = aSplit[2];
                result << aSigma;
                }  //end if
                }  // end for i
                lineCt++;
            } // end while
            parms.close();
        }
     }
      return result;
}

void  HPDOptZMeanResults::comboChange(int i) {
    theCurrentRun = runComboBox->itemText(i);
    fillCasesTable();
    fillCaseTotalNumberTable();
    reload();
}

void  HPDOptZMeanResults::resetRuns() {
    runComboBox->blockSignals(true);
    readRunList();
    runComboBox->clear();
    runComboBox->insertItems(0,theRunList);
    for (int i = 0; i < runComboBox->count(); i++) {
        runComboBox->setItemData(i, QColor(Qt::red), Qt::ForegroundRole);
    }
    int anIndex = runComboBox->count() - 1;

    theCurrentRun = runComboBox->itemText(anIndex);  // last value
    runComboBox->setCurrentIndex(anIndex);


    runComboBox->blockSignals(false);
 //   theCurrentRun = runComboBox->currentText();
}

bool HPDOptZMeanResults::deleteOneRun() {
     readRunList();

    QDir dir(homeDir.absoluteFilePath(projectName));
    QFileInfoList theFileList = dir.entryInfoList();
    QFileInfo fileInfo;
    QString fileName;

    // test the number of runs for the selected project
    // if only one run or no runs, delete everything
    // delete the project directory
    // and all the files in the directory
    // then go back to the tools page to allow a new project
    if (theRunList.count() <= 1){

            int ret = QMessageBox::warning(this, tr("Delete Project?"),
                                            tr("This project has only one run.\n"
                                               "Do you want to delete the entire project?"),                                QMessageBox::Yes | QMessageBox::No);
            switch (ret) {
               case QMessageBox::Yes:
                   // Yes was clicked
                   deleteAllFiles();
                   return false;

               case QMessageBox::No:
                   return false;  // no deletion

               case QMessageBox::Cancel:
                   return false;

               default:
                   // should never be reached
                   return false;

             }  // end switch

        } else {
            // delete current run
            QString   nameFilter;

            nameFilter = ".run" + theCurrentRun;
            for (int i=0; i< theFileList.size(); i++){
                fileInfo = theFileList.at(i);
                fileName = fileInfo.fileName();
                if (fileName.contains(nameFilter)){
                     QFile::remove(fileInfo.filePath());
                }
            }
            // delete the run from the run list
            int anIndex = theRunList.indexOf(theCurrentRun);
            theRunList.removeAt(anIndex);

            int aCount = theRunList.count();
            // save run count
            QFile aFile(dir.absoluteFilePath(theRunFile));

            aFile.open(QIODevice::WriteOnly);
            QTextStream output(&aFile);

            output << aCount;
            aFile.close();

            // save the run list
            QString theList = theRunList.join(" ");
            QFile bFile(dir.absoluteFilePath(theRunListFile));

            bFile.open(QIODevice::WriteOnly);
            QTextStream outputb(&bFile);

            outputb << theList;
            bFile.close();

            // update the list of runs on the display

            readRunList();

            theCurrentRun    = theRunList.last();
            thePreviousRun   = theCurrentRun;
            runComboBox->clear();
            runComboBox->addItems(theRunList);
            for (int i = 0; i < runComboBox->count(); i++)
           {
                runComboBox->setItemData(i, QColor(Qt::red), Qt::ForegroundRole);
           }
            anIndex = runComboBox->count() - 1;
            runComboBox->setCurrentIndex(anIndex);

     //       return true;

        }  // end else
      return true;
}

QString HPDOptZMeanResults::readRunNumber() {
    QDir dir(homeDir.absoluteFilePath(projectName));
    QString aRunNumber;
    QFile runFile(dir.absoluteFilePath(theRunFile));
    QString aLine;
    if (runFile.exists()){
        if (runFile.open(QIODevice::ReadOnly))
        {
         QTextStream input(&runFile);
          aLine = input.readLine();
          aRunNumber = aLine.remove(' ');
          runFile.close();
        }
    }
    return aRunNumber;
}

// copy all files with the run number to the files without the run number
void HPDOptZMeanResults::reload() {
    QStringList files;
    QStringList toFiles;
    QStringList filters;
    QDir dir(homeDir.absoluteFilePath(projectName));

    filters << "*.run" + theCurrentRun;
    dir.setNameFilters(filters);
    files = dir.entryList(filters,QDir::Files);
    toFiles = files;
     for (int i = 0; i < toFiles.size(); i++){
         toFiles[i].remove(".run" + theCurrentRun);
     }
     for (int i = 0 ; i < files.size(); i++){
         copyFile(files[i],toFiles[i]);
     }
}

void HPDOptZMeanResults::copyFile(QString sourceFileName, QString destFilename) {
    // copy file in sourceFilename to destFilename
    QDir  homeDir = QDir::homePath();
    QString t;
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile aFile(dir.absoluteFilePath(sourceFileName));
    QFile bFile(dir.absoluteFilePath(destFilename));
    t = bFile.fileName();
    if (aFile.exists()){
        if (bFile.exists()) bFile.remove();
        aFile.copy(bFile.fileName());
    }
}

QString  HPDOptZMeanResults::readCases() {
    QString aLine;
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile aListFile(dir.absoluteFilePath(theCasesFile + ".run" + theCurrentRun));
    QString aResult;
    aResult = "";
    // if the  file exists, read the file
        if (aListFile.open(QIODevice::ReadOnly))
        {
         QTextStream input(&aListFile);
         while (!input.atEnd()){
         aLine = input.readLine();

         aResult = aResult + aLine + "\n";
         }
         aListFile.close();
        }
    return aResult;
}

void  HPDOptZMeanResults::readRunList() {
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

void HPDOptZMeanResults::reinitTables() {
    resetRuns();
    reload();
    fillCasesTable();
    fillCaseTotalNumberTable();
}

QString  HPDOptZMeanResults::getDisplayLevel(QString displayCase) {
    int theRow;
    QString theLevel;
    theRow = displayCase.toInt() - 1;
    theLevel = caseSortTable->item(theRow,2)->text();
    return theLevel;
}

void HPDOptZMeanResults::createCaseSortTable() {
    caseSortTable = new QTableWidget(1,8);  // just create because only used to sort
}

void HPDOptZMeanResults::createCaseHeadingTable() {
    QStringList labels;

    QTableWidgetItem *col1;
    QTableWidgetItem *col2;

    col1 = new QTableWidgetItem(tr(" Cases with Smallest Sigma      "));
    col2 = new QTableWidgetItem(tr("     Cases with Largest |Mean|/Sigma"));

    col1->setForeground(Qt::red);
    col2->setForeground(Qt::red);

    caseHeadingTable = new QTableWidget(1,7);
    labels << " " << " " << " " << " " << " " << " "
           << " ";
    caseHeadingTable->horizontalHeader()->setDefaultSectionSize(90);
    caseHeadingTable->setHorizontalHeaderLabels(labels);
    caseHeadingTable->setHorizontalHeaderItem(1,col1);
    caseHeadingTable->setHorizontalHeaderItem(5,col2);
    caseHeadingTable->verticalHeader()->hide();
    caseHeadingTable->setShowGrid(false);
    caseHeadingTable->setFont(HPDOptZMeanResultsPtr->getMonospaceFont());
    caseHeadingTable->resizeColumnToContents(1);
    caseHeadingTable->resizeColumnToContents(5);
    caseHeadingTable->setMaximumHeight(20);
}

void HPDOptZMeanResults::createCaseHeadingSpreadTable() {
    QStringList labels;

    QTableWidgetItem *col1;
    QTableWidgetItem *col2;

    col1 = new QTableWidgetItem(tr(" Cases with Smallest Spread      "));
    col2 = new QTableWidgetItem(tr("     Cases with Largest |Mean|/Spread"));

    col1->setForeground(Qt::red);
    col2->setForeground(Qt::red);

    caseHeadingSpreadTable = new QTableWidget(1,7);
    labels << " " << " " << " " << " " << " " << " "
           << " ";
    caseHeadingSpreadTable->horizontalHeader()->setDefaultSectionSize(90);
    caseHeadingSpreadTable->setHorizontalHeaderLabels(labels);
    caseHeadingSpreadTable->setHorizontalHeaderItem(1,col1);
    caseHeadingSpreadTable->setHorizontalHeaderItem(5,col2);
    caseHeadingSpreadTable->verticalHeader()->hide();
    caseHeadingSpreadTable->setShowGrid(false);
    caseHeadingSpreadTable->setFont(HPDOptZMeanResultsPtr->getMonospaceFont());
    caseHeadingSpreadTable->resizeColumnToContents(1);
    caseHeadingSpreadTable->resizeColumnToContents(5);
    caseHeadingSpreadTable->setMaximumHeight(20);
}

void HPDOptZMeanResults::createCaseTotalNumberTable(){
    QStringList labels;

    QTableWidgetItem *col1;

    col1 = new QTableWidgetItem(tr("Cases that meet zTarget Constraint      "));
    col1->setForeground(Qt::red);

    caseTotalNumberTable = new QTableWidget(1,2);
    labels << " " << " ";
    caseTotalNumberTable->horizontalHeader()->setDefaultSectionSize(90);
    caseTotalNumberTable->setHorizontalHeaderLabels(labels);
    caseTotalNumberTable->setHorizontalHeaderItem(1,col1);
    caseTotalNumberTable->verticalHeader()->hide();
    caseTotalNumberTable->setShowGrid(false);
    caseTotalNumberTable->setFont(HPDOptZMeanResultsPtr->getMonospaceFont());
    caseTotalNumberTable->setMaximumHeight(20);
}

void HPDOptZMeanResults::fillCaseTotalNumberTable() {
    // using the sorted table
    // change the label to list the number of cases
    QString numberOfCasesText;

    numberOfCasesText = totalNumberMeetingConstraint + tr(" Cases meet zTarget Constraint (AFTER having addressed Input Variability)       ");

    caseTotalNumberTable->horizontalHeaderItem(1)->setText(numberOfCasesText);
    caseTotalNumberTable->resizeColumnToContents(1);
}

void HPDOptZMeanResults::createSortFile() {
    QString numberOfCasesText;
    numberOfCasesText = totalNumberMeetingConstraint + tr(" Cases that meet zTarget Constraint (AFTER having addressed Input Variability)       ");
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile sortedCasesFile ( dir.absoluteFilePath("sortedCases"));
    QString header;
    int aNumber = totalNumberMeetingConstraint.toInt();
    QString caseNumber, levels, mean, sigmaz, ratio;
    QStringList blankcase, blanklevel,blankmean,blanksig;
    QString x,z;
    QVariant y;
    double d;
    blankcase << "" << "     " << "    " <<  "   " << "  " << " " << "" << "";
    blanklevel << "" << "            " << "          " << "        " << "      " << "    " << "  " << "  " << "   ";
    blankmean << "" << "        " << "       " << "      " << "     " <<
                 "    " << "   " << "  " << " " << "" << "" << "";
    blanksig << "" << "         " << "        " << "       " << "      " <<
                "     " << "    " << "   " << "  " << " "<< "" << "" << "";
    header = "\ncase #     levels   mean     sigmaz  |mean|/sigmaz \n";
    sortedCasesFile.open(QIODevice::WriteOnly);
    QTextStream output(&sortedCasesFile);
    output << numberOfCasesText;
    output << header;

    // insert all cases in the file
    if (aNumber > 0){
    for (int i = 0; i < aNumber; i++){
        for (int j = 0; j <= sortCol2; j++){
               if (caseSortTable->item(i,j) != nullptr){

                // variant case
                y =  caseSortTable->item(i,j)->data(Qt::EditRole);
                x = y.toString();
                d = x.toDouble();
                z = QString::number(d);  // to reduce precision

                if (j == 1){
                    // the case number is the row
                    x = QString::number(i+1);
                    caseNumber = x;
                }
                if (j == 2){
                    // strip off the blanks at the end of the levels
                    int k = x.size() - 1;
                    while (k > 0 && x[k] == ' '){
                        x.chop(1);
                        k--;
                    }
                    // remove double blanks in the levels
                    for (int k = 0; k < x.size() - 1; k++){
                        if (x[k] == ' ' && x[k+1] == ' '){
                            x.remove(k+1,1);
                        }
                    }

                    levels = x;
                }
                if (j == 3){
                    // reduce precision
                    d = x.toDouble();
                    mean = QString::number(d);
                }
                if (j == 4){
                    // reduce precision
                    d = x.toDouble();
                    sigmaz = QString::number(d);
                }
                if (j == sortCol2){
                    // reduce precision
                    d = x.toDouble();
                    ratio = QString::number(d);
                }

                if (j > 2){
                    // reduce precision
                    d = x.toDouble();
                    x = QString::number(d);
                }
            }
       } // j
        output << blankcase[caseNumber.size()] + caseNumber + "     " +
                levels + blanklevel[levels.size()] + mean + blankmean[mean.size()]+ sigmaz + blanksig[sigmaz.size()]+ ratio + "\n";
    } // i
    } else {
        output << "\nNo cases meet the constraint\n";
    }

    sortedCasesFile.close();
    copyFile("sortedCases","sortedCases.run" + theCurrentRun );
}

void HPDOptZMeanResults::myDefaultPrinter() {
     QPrinterInfo myPrinterInfo = QPrinterInfo::defaultPrinter();
     thePrinter = new QPrinter(myPrinterInfo);
     fileSelected = false;
}

void HPDOptZMeanResults::otherPrinter(){
    fileSelected = false;
    ExecuteFileUnSelected();

    if (myPrintDialog()){
        thePrinter= theOtherPrinter;
    } else {
        // printer problem
    }
}

bool HPDOptZMeanResults::myPrintDialog() {
    int ret;
    ExecuteFileUnSelected();
    QPrintDialog *dialog = new QPrintDialog(theOtherPrinter, this);
    dialog->setWindowTitle(tr("Print Analysis Results"));

    ret = dialog->exec();
    theOtherPrinter = dialog->printer();

    return (ret == QDialog::Accepted);
}

void HPDOptZMeanResults::ExecuteFileUnSelected() {

    // clear file selected button
    QString theText;
    QBrush *theBrush;
    theBrush = new QBrush(Qt::white);
    // and the print to file gets cleared if there was no entry
    //, but if it has a file name, it becomes unselected
    if (buttonOptionsTable->item(FileNameRow,FileNameColumn)){
        theText = buttonOptionsTable->item(FileNameRow,FileNameColumn)->text();
        if (theText == tr("< ENTER the Folder Name >")){
        buttonOptionsTable->item(FileNameRow,FileNameColumn)->setText("");
        buttonOptionsTable->item(FileNameRow,FileNameColumn)->setBackgroundColor(Qt::white);
        buttonOptionsTable->item(FileNameRow,FileNameColumn)->setForeground(*theBrush);
          //  buttonOptionsTable->setColumnHidden(FileNameColumn,true);
        buttonOptionsTable->item(FileNameRow,FileNameColumn)->setSelected(false);

        }
        theText = buttonOptionsTable->item(FileNameRow,FileNameColumn)->text();
        if (theText.size() > 0){
            buttonOptionsTable->item(FileNameRow,FileNameColumn)->setTextColor(Qt::black);
            buttonOptionsTable->item(FileNameRow,FileNameColumn)->setBackgroundColor(Qt::white);
            buttonOptionsTable->item(FileNameRow,FileNameColumn)->setSelected(false);
        }
     }
}

void HPDOptZMeanResults::PrintToFileButtonSelected( bool b ) {
    QTableWidgetItem *aLabel;

    aLabel = new QTableWidgetItem(tr("< ENTER the Folder Name >"));

    if (b){
        // and the line edit appears only when the button
        // is selected
        aLabel->setTextColor(Qt::red);
        aLabel->setBackgroundColor(Qt::cyan);

        buttonOptionsTable->setItem(FileNameRow,FileNameColumn, aLabel);      // row 3, col 5
        buttonOptionsTable->setColumnHidden(FileNameColumn,false);
        buttonOptionsTable->resizeColumnsToContents();
        if (FileNameColumn != 0){
            int aSize = 210;
            buttonOptionsTable->setColumnWidth(FileNameColumn,aSize);
        }

    } else {
        // on unselect, remove the line edit
        aLabel->setTextColor(Qt::black);
        aLabel->setBackgroundColor(Qt::white);
    }
}

void HPDOptZMeanResults::PrintToFileSelected() {
    fileSelected = true;
    theSelectedFile = buttonOptionsTable->item(FileNameRow,FileNameColumn)->text();
    int len;
    len = 0;
    len++;
    QPrinterInfo myPrinterInfo = QPrinterInfo::defaultPrinter();
    thePrinter = new QPrinter(myPrinterInfo);
    // make a folder for the report files in HPDReports
    // if directory does not exist, it will be created
    QString myPath = QDir::homePath() + "/HPDReports/" + theSelectedFile;
    QString userPath = "Home/HPDReports" ;
    // make a folder for the report files in HPDReports
    QString aPath = "HPDReports/" + theSelectedFile;
    QDir myDir = homeDir;
    myDir.QDir::mkdir(aPath);
    // sends Results.pdf to HPDReports, just to initialize
    thePrinter->setOutputFormat(QPrinter::PdfFormat);
    thePrinter->setOutputFileName(myPath + "/5_Results.pdf");

    printReport();
    copyFiles();

    QMessageBox::information(this, tr("Print to Folder"),
                                   tr("Your report is located in  %1.").arg(userPath));
    // remove file name

    ExecuteFileUnSelected();
}

void HPDOptZMeanResults::copyFiles() {
    // copy pdf files to HPDReports
  copySelectedFile("print0.pdf", "Cover.pdf");
  copySelectedFile("print1.pdf", "Analysis.pdf");
}

void HPDOptZMeanResults::copySelectedFile(QString oldFileName, QString newFileName) {
// copy file to HPDReports with new name
    QString bPath = QDir::homePath() + "/HPDReports/" + theSelectedFile;
    QDir bDir (bPath);

    QDir  homeDir = QDir::homePath();
    QString t;
    QDir dir(homeDir.absoluteFilePath(projectName));

    QFile aFile(dir.absoluteFilePath(oldFileName));
    QFile bFile(bDir.absoluteFilePath(newFileName));
    int len = 0;
    t = bFile.fileName();
    if (aFile.exists()){
       if (bFile.exists()) bFile.remove();
       len = aFile.copy(bFile.fileName());
    }
    len++;  // to remove compiler warning, should do error check
}

void  HPDOptZMeanResults::setRunNumber() {

    QString aLine;
    int theCount;
    QString theRunNumber;

    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile aFile(dir.absoluteFilePath(theRunFile));
    QFile aListFile(dir.absoluteFilePath(theRunListFile));

    theCount = 1;
    // if the run list file exists, add the run number to the file list and rewrite the file
    if (aListFile.exists()){
        if (aListFile.open(QIODevice::ReadOnly))
        {
         QTextStream input(&aListFile);

         aLine = input.readLine();

         theRunList = aLine.split(" "); // = aLine + " " + theRunNumber;

         aFile.close();

         int aNum = theRunList.last().toInt();
         aNum++;  // the next number
         theRunNumber = QString::number(aNum);
         aLine = aLine + " " + theRunNumber;
         theCount = theRunList.count() + 1;
        }
    } else{
        aLine = "1" ;
        theRunNumber = "1";
        theCount = 1;
    // if the run file does not exist set the run number to 1 and write the file
    }
    HPDOptToolsPagePtr->writeSingleLineFile(theRunListFile, aLine, projectName);
    //  rewrite the file with the count of runs
    HPDOptToolsPagePtr->writeSingleLineFile(theRunFile, QString::number(theCount), projectName);
}

void HPDOptZMeanResults::reloadRunNumber() {

    QString aLine;
    QStringList theRunList;

    QString theRunNumber;
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile aFile(dir.absoluteFilePath(theRunFile));
    QFile aListFile(dir.absoluteFilePath(theRunListFile));

    if (aListFile.exists()){
        if (aListFile.open(QIODevice::ReadOnly))
        {
         QTextStream input(&aListFile);

         aLine = input.readLine();

         theRunList = aLine.split(" "); // = aLine + " " + theRunNumber;

         aFile.close();

         int aNum = theRunList.last().toInt();

         theRunNumber = QString::number(aNum);

        }

 } else {
        theRunNumber = "1";
    }
    theCurrentRun = theRunNumber;
    thePreviousRun = theRunNumber;
}


void HPDOptZMeanResults::createCaseSummaryTable() {
    QStringList labels;
    QTableWidgetItem *col1;
    QTableWidgetItem *col2;

    col1 = new QTableWidgetItem(tr(" Cases with Smallest zMean      "));
    col2 = new QTableWidgetItem(tr(" Cases with Largest zMean      "));
    caseSummaryResults = new QTableWidget(8,4);  //  5 results and 1 title

    col1->setForeground(Qt::red);
    col2->setForeground(Qt::red);

    labels << " " << " " << " " << " ";
    caseSummaryResults->horizontalHeader()->setDefaultSectionSize(90);
    caseSummaryResults->setHorizontalHeaderLabels(labels);
    caseSummaryResults->setHorizontalHeaderItem(1,col1);
    caseSummaryResults->setHorizontalHeaderItem(3,col2);
    caseSummaryResults->verticalHeader()->hide();
    caseSummaryResults->setShowGrid(false);
    caseSummaryResults->setFont(getMonospaceFont());
}

QString HPDOptZMeanResults::getNumberText() {
    // read number from first line in target.ans
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile targetSummaryFile( dir.absoluteFilePath("target.ans") + ".run" + theCurrentRun);
    QString numberOfCasesText;
    QString inLine;
    QStringList theValues;
    if (targetSummaryFile.open(QIODevice::ReadOnly))
    {
        QTextStream input(&targetSummaryFile);

        inLine = input.readLine();
        theValues =   inLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);

        targetSummaryFile.close();

    }
    numberOfCasesText = theValues[0] + tr(" Cases meet zTarget Constraint (BEFORE addressing INoise)       ");

    return numberOfCasesText;
}

void HPDOptZMeanResults::fillCaseSummaryTable() {
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile caseSummaryFile( dir.absoluteFilePath(theSubFile) + ".run" + theCurrentRun);

    QString aLine;
    QString bLine;
    QString inLine;

    QTableWidgetItem *someData;

    QTableWidgetItem *moreData;
    // clear out what exists
    caseSummaryResults->clearContents();

    if (caseSummaryFile.exists()){  // The file with the case summary results

          if (caseSummaryFile.open(QIODevice::ReadOnly))
          {
              QTextStream input(&caseSummaryFile);
              QStringList theValues;
              inLine = input.readLine(); // discard first 2 lines
              inLine = input.readLine();

              inLine = input.readLine();

              if (inLine.size() == 0){  // because CC has empty file for ans
                  theValues << "" << "No";
              } else {
              theValues =   inLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
              }
              if (theValues[1] == "No"){
                  // display no solution
               //   caseSummaryResults->insertRow(row);
                  someData = new QTableWidgetItem ("NO SOLUTION EXISTS");
                  someData->setFlags(Qt::NoItemFlags);
                  someData->setTextColor(Qt::black);

                  caseSummaryResults->setItem(1,1, someData);
                  caseSummaryResults->resizeColumnToContents(1);
                  caseSummaryResults->resizeRowsToContents();
                  return;
              }
               //// list number of successful cases in first row

               someData = new QTableWidgetItem(aLine);
               someData->setFlags(Qt::NoItemFlags);
               someData->setTextColor(Qt::black);

               caseSummaryResults->setItem(1,1, someData);

               aLine = tr("All cases that meet zTarget constraints are stored in in_target.ans.run") + theCurrentRun ;

               bLine = tr("All points that meet zTarget constraints will be displayed in the Operating Window plots");
               someData = new QTableWidgetItem(aLine);
               someData->setFlags(Qt::NoItemFlags);
               someData->setTextColor(Qt::black);

               moreData = new QTableWidgetItem(bLine);
               moreData->setFlags(Qt::NoItemFlags);
               moreData->setTextColor(Qt::black);

               caseSummaryResults->setItem(2,1, someData);

               caseSummaryResults->setItem(3,1, moreData);
             }
             caseSummaryFile.close();
          }  else {
             // display no solution

              someData = new QTableWidgetItem ("NO SOLUTION EXISTS");
              someData->setFlags(Qt::NoItemFlags);
              someData->setTextColor(Qt::black);

              caseSummaryResults->setItem(1,1, someData);
          }
         caseSummaryResults->resizeColumnToContents(1);

}

QString HPDOptZMeanResults::getCasesText() {
    QString result;

    result = readCases();

    return result;
}

void HPDOptZMeanResults::findTargetData() {

    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile file(dir.absoluteFilePath("target.dat.run" + theCurrentRun));

    QString aLine;
    QStringList aSplit;
    bool opensOK;
    QString ZMid;
    QString ZDelta;

    if (file.exists()){
        // target.dat has 3 numbers for the no target case
        // two numbers for the with target case
        opensOK = file.open(QIODevice::ReadOnly);

        if (opensOK){
           QTextStream input(&file);
           aLine = input.readLine();
           aSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);

           ZMid = aSplit[0];
           ZDelta = aSplit[1];
           lb = ZMid.toDouble() - ZDelta.toDouble();
           ub = ZMid.toDouble() + ZDelta.toDouble();
           file.close();
           }
    }
}

QString HPDOptZMeanResults::getDisplayNames() {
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

QString HPDOptZMeanResults::getNumberVariables() {
    QDir dir(homeDir.absoluteFilePath( projectName ) );
    QFile varFile(dir.absoluteFilePath( variableInfo ) );
    QFile pe1File(dir.absoluteFilePath( thePe1File ) );
    QFile parms ( dir.absoluteFilePath(nameFile));

    QString aLine;
    QStringList aSplit;
    QString result;
    int aNumber = 0;
    if ( !withLab && varFile.open( QIODevice::ReadOnly ) ) {
      QTextStream input(&varFile);
      result = input.readLine();
    }
    if ( withLab && parms.open( QIODevice::ReadOnly ) ) {
   //   QTextStream input(&varFile);
   //   result = input.readLine();


       QTextStream input(&parms);
                 //lineCt = 0;
         while ( !input.atEnd() ){
               aLine = input.readLine();

                aNumber++;


         } // end while
           result = QString::number(aNumber);
                 parms.close();
             }

//    if ( withLab && pe1File.open( QIODevice::ReadOnly ) ) {
//      QTextStream input(&pe1File);
//      aLine = input.readLine();
 //     aSplit = aLine.split( QRegExp( "\\s+" ), QString::SkipEmptyParts );
 //     result = aSplit[0];

    return result;
}
