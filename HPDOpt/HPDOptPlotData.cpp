// copyright 2019 Variability Associates

#include "VariabilityWizard.h"
#include "HPDOpt/HPDOptOptionsPage.h"
#include "HPDOpt/HPDOptToolsPage.h"
#include "HPDOpt/HPDOptVariableDefine.h"
#include "HPDOpt/HPDOptVariableDistribution.h"
#include "HPDOpt/HPDOptPlotSetup.h"
#include "HPDOpt/HPDOptPlotData.h"
#include "HPDVA/HPDVAOutputVariablesPage.h"
#include "HPDOpt/HPDOptOldProject.h"
#include "HPDOpt/HPDOptCases.h"

#include <QRegExp>
#include <QSyntaxHighlighter>
#include <QAbstractItemView>

extern HPDOptOptionsPage *HPDOptOptionsPagePtr;
extern HPDOptToolsPage *HPDOptToolsPagePtr;
extern HPDOptVariableDefine *HPDOptVariableDefinePtr;
extern HPDOptVariableDistribution *HPDOptVariableDistributionPtr;
extern HPDOptPlotSetup *HPDOptPlotSetupPtr;
extern HPDVAOutputVariablesPage *HPDVAOutputVariablesPagePtr;
extern HPDOptOldProjectPage *HPDOptOldProjectPtr;
extern HPDOptPlotData *HPDOptPlotDataPtr;
extern HPDOptCases *HPDOptCasesPtr;
extern "C" {
#include "Opt2.h"
}
HPDOptPlotData::HPDOptPlotData(QWidget *parent)
    : QWizardPage(parent)
{
    homeDir = QDir::homePath();

    thePlotVarFile         = "pt2.dat";
    theFixedVarFile        = "v2.dat";
    theVarOrderFile        = "vs.dat";
    theLevelFile           = "lv2.dat";
    anotherLevelFile       = "level.dat";
    theCompiledTools  = QCoreApplication::applicationDirPath() + "/HPDOpt/Fortran/CompiledTools/Objects/";
    theNumberSolutionsFile = "ncs2.ans";
    theCaseIdFile          = "case.id";  // Filename
    theFinalValue          = false;
    theRunNumber           = "1";
    plotControlFile        = "OWRP";
    levelDatFile           = "level.dat";
    savedCaseId            = "";
}

// Layout for 3, 4, 5 design variables
// add no graph for >5 design variables
void HPDOptPlotData::defineLayout() {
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

    layout->addWidget(projectInfoTable, 1);

    layout->addWidget(plotDirectionsTable, 2);

    // No case selection for 2 design variables  or more than 5 design variables
    // when 2, just go plot the data

    layout->addWidget(caseSelectionTable, 10);

    setLayout(layout);

    theResults  = tr("<font color=red>SELECT</font><font color=black> Plot Case      </font>");

    setTitle( theResults );

    setMinimumSize(aWidth,aHeight);
    resize(aWidth,aHeight);
}

void HPDOptPlotData::initializePage() {

     OptToolsName = HPDOptToolsPagePtr->getOptToolsName();

     if (HPDOptToolsPagePtr->getProjectState() ==  HPDOptToolsPagePtr->newProject ){
       projectName = HPDOptToolsPagePtr->getOptProjectName();
       TAVAProjectName = HPDOptOptionsPagePtr->getTAVAProjectName();
       compTypeNumber = HPDOptToolsPagePtr->getComputationMethod();
       typeNumber = HPDOptToolsPagePtr->getTypeNumber();
       theUnselectedVariables = HPDOptPlotSetupPtr->getUnselected();

       if (OptToolsName == "CC"&& (typeNumber== "2" || typeNumber == "3")){
           NumberVariables = HPDOptVariableDistributionPtr->getNumberVariables();
           theVariableNames = HPDOptVariableDistributionPtr->getVariableNames();
       } else {
          NumberVariables = HPDOptVariableDefinePtr->getNumberVariables();
          theVariableNames = HPDOptVariableDefinePtr->getDesignVariables();
       }
    } else {
        projectName = HPDOptOldProjectPtr->getOptProjectName();
        TAVAProjectName = HPDOptOldProjectPtr->getTAVAProjectName();
        compTypeNumber = HPDOptOldProjectPtr->getComputationMethod();
        typeNumber = HPDOptOldProjectPtr->getTypeNumber();
        NumberVariables = HPDOptPlotSetupPtr->getNumberVariables();
        theVariableNames = HPDOptPlotSetupPtr->getDesignVariables();
        theUnselectedVariables = HPDOptPlotSetupPtr->getUnselected();
    }
    createProjectInfoTable();
    createDirectionsTable();
    createCasesTable();
    fillWizardButtons();
    defineLayout();

    fillProjectInfoTable();
    fillDirectionsTable();

    if (compTypeNumber == "1") {
        spreadCondition = 1;
    } else {
        spreadCondition = 0;
    }

    theFinalValue = false;

    fillCasesTable();
    genData();
    generate17Plot(projectName);
    refillCasesTable(); // display the number of points

}

int HPDOptPlotData::nextId() const {

    //     HPDOptPlotDataPtr->fillCasesTable();
         HPDOptPlotDataPtr->genData();
         HPDOptPlotDataPtr->generate17Plot(projectName);
         HPDOptPlotDataPtr->refillCasesTable(); // display the number of points

         if (savedCaseId != ""){ HPDOptPlotDataPtr->doOne();}

    return VariabilityWizard::HPD_Opt_Plot_Page;
}

void HPDOptPlotData::fillWizardButtons() {

   QList<QWizard::WizardButton> buttonlayout;

   buttonlayout.clear();

   buttonlayout << QWizard::Stretch  << QWizard::BackButton << QWizard::NextButton
                 << QWizard::CancelButton ;
   // Change text on Cancel button to "Exit"
   setButtonText(QWizard::CancelButton, "Exit");

   wizard()->setButtonLayout(buttonlayout);
}

void HPDOptPlotData::createProjectInfoTable() {
    projectInfoTable = new QTableWidget(1,6);
    projectInfoTable->horizontalHeader()->hide();
    projectInfoTable->verticalHeader()->hide();
    projectInfoTable->setShowGrid(false);
    projectInfoTable->setMaximumHeight(40);
}

void HPDOptPlotData::createDirectionsTable() {
    plotDirectionsTable = new QTableWidget(2,2);
    plotDirectionsTable->horizontalHeader()->hide();
    plotDirectionsTable->verticalHeader()->hide();
    plotDirectionsTable->setShowGrid(false);
    plotDirectionsTable->setMaximumHeight(120);
}

void HPDOptPlotData::createCasesTable() {
    QStringList labels;
    int varNum;

    QTableWidgetItem *col = new QTableWidgetItem(tr("Case ID     "));
    col->setForeground(Qt::red);
    labels << " " << " " << " " << " " << " " << " ";
    caseSelectionTable = new QTableWidget(1, 6);
    caseSelectionTable->horizontalHeader()->setDefaultSectionSize(90);
    caseSelectionTable->setHorizontalHeaderLabels(labels);
    caseSelectionTable->setHorizontalHeaderItem(1,col);
    caseSelectionTable->horizontalHeader()->setDefaultAlignment(Qt::AlignCenter);
    caseSelectionTable->verticalHeader()->hide();
    caseSelectionTable->setShowGrid(false);

    for (int i = 0; i < theUnselectedVariables.length(); i++){
        // label columns
        varNum = theUnselectedVariables[i].toInt();
        col = new QTableWidgetItem(tr("Level of\n Fixed Design Variable\n") + theVariableNames[varNum - 1]);
        col->setForeground(Qt::red);
        caseSelectionTable->setHorizontalHeaderItem(i+2,col);
    }

    varNum = theUnselectedVariables.length() + 2;
    col = new QTableWidgetItem(tr("Number Points Satisfying \n the zTarget Constraint"));
    col->setForeground(Qt::red);
    caseSelectionTable->setHorizontalHeaderItem(varNum, col);
    caseSelectionTable->resizeColumnsToContents();
    caseSelectionTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    connect(caseSelectionTable, SIGNAL(pressed (const QModelIndex &)), this, SLOT(rowSelected(const QModelIndex &)));

}

void HPDOptPlotData::fillDirectionsTable() {
    QFont aFont;
    aFont.setItalic(true);
    QTableWidgetItem *dummyWidgetItem;
    QTableWidgetItem *projectDirectionItem1;
    QTableWidgetItem *projectDirectionItem2;

    projectDirectionItem1 = new QTableWidgetItem;
    projectDirectionItem1->setFlags(nullptr);  // clear all flags
    projectDirectionItem1->setTextColor(Qt::red);
    projectDirectionItem1->setFont(aFont);
    projectDirectionItem1->setText(tr("Below you will CHOOSE a case for viewing.  The PLOTS will appear when you CLICK Next. "));

    plotDirectionsTable->setItem(0, 1, projectDirectionItem1);

    projectDirectionItem2 = new QTableWidgetItem;
    projectDirectionItem2->setFlags(nullptr);  // clear all flags
    projectDirectionItem2->setTextColor(Qt::red);
    projectDirectionItem2->setFont(aFont);
    projectDirectionItem2->setText(tr("The printed report will also show the Most Robust Points. "));

    // no select for col 0
    dummyWidgetItem = new QTableWidgetItem("");
    dummyWidgetItem->setFlags(Qt::NoItemFlags);
    plotDirectionsTable->setItem(0, 0, dummyWidgetItem);
    dummyWidgetItem = new QTableWidgetItem("");
    dummyWidgetItem->setFlags(Qt::NoItemFlags);
    plotDirectionsTable->setItem(1, 0, dummyWidgetItem);

    plotDirectionsTable->setItem(0, 1, projectDirectionItem1);
    plotDirectionsTable->setItem(1, 1, projectDirectionItem2);

    plotDirectionsTable->resizeColumnsToContents();
}

void HPDOptPlotData::refillCasesTable() {
    int CaseId, MaxNoCases;
    int numberLevels;
    int varNum;  // integer of number unselected Variables
    QString  levelString;
    QString  levels;
    QString  theNumber;
    QString  fileNumber;
    QString  stxyNumber;
    QString  zNumber;
    CaseId = 1;

    MaxNoCases = 5;
    numberLevels = 5;
    int row = 0;

    QString aFileName;

    int len;

    len = NumberVariables;
    if ( NumberVariables < 4  ) {
        numberLevels = 5;
    } else {
        numberLevels = 3;
    }
    if ( NumberVariables < 4) { MaxNoCases = 5;}
    else { MaxNoCases = 9;
       for (int i = 1; i < NumberVariables-3; i++){
           MaxNoCases = 3 * MaxNoCases;
       }
    }

    for (int k = 0; k < 3; k++) {

        for (int j = 0; j < 3; j++) {

            for (int i = 0; i < numberLevels; i ++) {

                // Display Levels  for 3,4,5 design variables
                switch ( len - 2 ){
                // for one fixed variable level
                case 0:
                    levelString = QString::number(i+1);
                    levels      = QString::number(i+1);
                    break;
                case 1:
                    levelString = QString::number(i+1);
                    levels      = QString::number(i+1);

                     break;
                // for two fixed variable levels
                case 2:
                    levelString = QString::number(i+i+1) + "\n" + QString::number(j+j+1);
                    levels = QString::number(i+i+1) +  QString::number(j+j+1);

                    break;
                // for three fixed variable levels
                case 3:
                    levelString = QString::number(i+i+1) + "\n" + QString::number(j+j+1) + "\n" + QString::number(k+1);
                    levels =QString::number(i+i+1) +  QString::number(j+j+1)  + QString::number(k+1);

                    break;

                default: break;  // add error handling
                }


                switch (len-2){
                case 0:
                    fileNumber = "";
                    aFileName = "x25.plt";
                    break;
                // for one fixed variable level
                case 1:
                    // read files based on one dimension

                    fileNumber = "_" + QString::number(i+1);

                    aFileName = "x25"+ fileNumber + ".plt";

                    break;

                // files based on  two dimensions
                case 2:
                    fileNumber = "_" + QString::number(i+1) + QString::number(j+1);
                    aFileName = "y25"+ fileNumber + ".plt";

                    break;

                // for three fixed variable levels
                case 3:
                    fileNumber = "_" + QString::number(i+1) + QString::number(j+1)
                            + QString::number(k+1);

                    aFileName = "y25"+ fileNumber + ".plt";

                    break;
                default: break;  // add error handling
                }

                // display number points
                theNumber = getNumberPoints(aFileName);
                theNumberSolutionsList  << theNumber;

                varNum = theUnselectedVariables.length() + 2;
                caseSelectionTable->item(row, varNum)->setText(theNumber);

                if (CaseId < MaxNoCases)
                {CaseId ++;
                 row ++;}
                else { return; }
            }
        }
    }
   caseSelectionTable->setSelectionBehavior(QAbstractItemView::SelectRows);
   caseSelectionTable->resizeColumnsToContents ();
   caseSelectionTable->resizeRowsToContents();
   caseSelectionTable->setSelectionBehavior(QAbstractItemView::SelectRows);
}

QString HPDOptPlotData::getNumberPoints(QString aFileName) {
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile thePoints(dir.absoluteFilePath(aFileName));
    QString aLine;
    int aCount =0;
    if (thePoints.open(QIODevice::ReadOnly)) {
      QTextStream input(&thePoints);

      aLine = input.readLine();
      if (aLine.contains("none")){
          return "0";
      } else {
          aCount = 1;
          while (!input.atEnd()){
              aLine=input.readLine();
              aCount++;  // counting the lines
          }

     }
   }
   return QString::number(aCount);
}

void HPDOptPlotData::fillCasesTable() {
    int CaseId, MaxNoCases;
    int numberLevels;

    int varNum;  // integer of number unselected Variables
    QString  levelString;
    QString  levels;
    QString  theNumber;
    QString  fileNumber;
    QString  stxyNumber;
    QString  zNumber;
    CaseId = 1;

    MaxNoCases = 5;
    numberLevels = 5;
    int row = 0;
    QTableWidgetItem* theCaseIdItem;
    QTableWidgetItem* theLevelId;
    QTableWidgetItem* theNumberId;
    QString aFileName;

    int len;
    theNumberSolutionsList.clear();
    len = NumberVariables;
    if ( NumberVariables < 4  ) {
        numberLevels = 5;
    } else {
        numberLevels = 3;
     //   numberLevels = 5;
    }
    if ( NumberVariables < 4) { MaxNoCases = 5;}
    else { MaxNoCases = 9;
       for (int i = 1; i < NumberVariables-3; i++){
           MaxNoCases = 3 * MaxNoCases;
       }
    }

    int currentRowCt = caseSelectionTable->rowCount();
    for (int i = currentRowCt - 1; i >= 0; i--){
        caseSelectionTable->removeRow(i);
    }
    for (int k = 0; k < 3; k++) {

        for (int j = 0; j < 3; j++) {

            for (int i = 0; i < numberLevels; i ++) {
                caseSelectionTable->insertRow(row);

                // Display Case Id

                theCaseIdItem = new QTableWidgetItem(QString::number(CaseId));
                theCaseIdItem->setTextAlignment( Qt::AlignCenter );

                caseSelectionTable->setItem(row, 1, theCaseIdItem);

                // Display Levels  for 3,4,5 design variables
                switch (len-2){
                // for one fixed variable level
                case 1:
                    levelString = QString::number(i+1);
                    levels      = QString::number(i+1);
                    theLevelId = new QTableWidgetItem(QString::number(i+1));
                    theLevelId->setTextAlignment( Qt::AlignCenter );
                    caseSelectionTable->setItem(row, 2, theLevelId);
                    break;
                // for two fixed variable levels
                case 2:
                    levelString = QString::number(i+i+1) + "\n" + QString::number(j+j+1);
                    levels = QString::number(i+i+1) +  QString::number(j+j+1);
                    theLevelId = new QTableWidgetItem(QString::number(i+i+1));
                    theLevelId->setTextAlignment( Qt::AlignCenter );
                    caseSelectionTable->setItem(row, 2, theLevelId);
                    theLevelId = new QTableWidgetItem(QString::number(j+j+1));
                    theLevelId->setTextAlignment( Qt::AlignCenter );
                    caseSelectionTable->setItem(row, 3, theLevelId);

                    break;
                // for three fixed variable levels
                case 3:
                    levelString = QString::number(i+i+1) + "\n" + QString::number(j+j+1) + "\n" + QString::number(k+1);
                    levels =QString::number(i+i+1) +  QString::number(j+j+1)  + QString::number(k+1);
                    theLevelId = new QTableWidgetItem(QString::number(i+i+1));
                    theLevelId->setTextAlignment( Qt::AlignCenter );
                    caseSelectionTable->setItem(row, 2, theLevelId);
                    theLevelId = new QTableWidgetItem(QString::number(j+j+1));
                    theLevelId->setTextAlignment( Qt::AlignCenter );
                    caseSelectionTable->setItem(row, 3, theLevelId);
                    theLevelId = new QTableWidgetItem(QString::number(k+k+1));
                    theLevelId->setTextAlignment( Qt::AlignCenter );
                    caseSelectionTable->setItem(row, 4, theLevelId);

                    break;

                default: break;  // add error handling
                }
                HPDOptToolsPagePtr->writeSingleLineFile( theLevelFile, levelString, projectName);
                HPDOptToolsPagePtr->writeSingleLineFile( anotherLevelFile, levelString, projectName);

                // calculate number points
                // generating files
                executePlotFile();

                switch (len-2){
                // for one fixed variable level
                case 1:
                    // copy files based on one dimension

                    fileNumber = "_" + QString::number(i+1);

                    aFileName = "case2"+ fileNumber + ".ans";
                    if (QFile::exists(aFileName)) {
                        QFile::remove(aFileName);
                    }
                    QFile::copy ( "case2.ans", "case2" + fileNumber + ".ans" );

                    aFileName = "ncs2"+ fileNumber + ".ans";
                    if (QFile::exists(aFileName)) {
                        QFile::remove(aFileName);
                    }
                    QFile::copy ( "ncs2.ans", "ncs2" + fileNumber  + ".ans" );

                    aFileName = "x25" + fileNumber + ".ans";
                    if (QFile::exists(aFileName)) {
                        QFile::remove(aFileName);
                    }
                    QFile::copy ( "x25.ans", "x25" + fileNumber  + ".ans" );

                    aFileName = "x25s" + fileNumber + ".ans";
                    if (QFile::exists(aFileName)) {
                        QFile::remove(aFileName);
                    }
                    QFile::copy ( "x25s.ans", "x25s" + fileNumber  + ".ans" );

                    aFileName = "plot.dat" + fileNumber + ".dat";
                    if (QFile::exists(aFileName)) {
                        QFile::remove(aFileName);
                    }
                    QFile::copy ( "plot.dat", "plot" + fileNumber  + ".dat" );

                    for (int jj = 1; jj < 6; jj++){
                        zNumber = "z" + QString::number(jj);

                        aFileName = zNumber + fileNumber + ".dat";
                        if (QFile::exists(aFileName)) {
                            QFile::remove(aFileName);
                        }
                         QFile::copy ( zNumber + ".dat", zNumber  + fileNumber + ".dat" );
                    }

                    for (int jj = 1; jj < 4; jj++){
                        stxyNumber = "stxy" + QString::number(jj);
                        aFileName = stxyNumber + fileNumber + ".txt";
                        if (QFile::exists(aFileName)) {
                            QFile::remove(aFileName);
                        }

                        QFile::copy ( stxyNumber + ".txt", stxyNumber + fileNumber + ".txt" );

                    }

                    break;
                // copy files based on  two dimensions
                case 2:
                    fileNumber = "_" + QString::number(i+1) + QString::number(j+1);
                    aFileName = "case2"+ fileNumber + ".ans";
                    if (QFile::exists(aFileName)) {
                        QFile::remove(aFileName);
                    }
                    QFile::copy ( "case2.ans", "case2" + fileNumber + ".ans" );

                    aFileName = "ncs2"+ fileNumber + ".ans";
                    if (QFile::exists(aFileName)) {
                        QFile::remove(aFileName);
                    }
                    QFile::copy ( "ncs2.ans", "ncs2" + fileNumber  + ".ans" );

                    aFileName = "x25" + fileNumber + ".ans";
                    if (QFile::exists(aFileName)) {
                        QFile::remove(aFileName);
                    }
                    QFile::copy ( "x25.ans", "x25" + fileNumber  + ".ans" );

                    aFileName = "x25s" + fileNumber + ".ans";
                    if (QFile::exists(aFileName)) {
                        QFile::remove(aFileName);
                    }
                    QFile::copy ( "x25s.ans", "x25s" + fileNumber  + ".ans" );

                    aFileName = "plot.dat" + fileNumber + ".dat";
                    if (QFile::exists(aFileName)) {
                        QFile::remove(aFileName);
                    }
                    QFile::copy ( "plot.dat", "plot" + fileNumber  + ".dat" );

                    for (int jj = 1; jj < 6; jj++){
                        zNumber = "z" + QString::number(jj);
                        aFileName = zNumber + fileNumber + ".dat";
                        if (QFile::exists(aFileName)) {
                            QFile::remove(aFileName);
                        }
                        QFile::copy ( zNumber + ".dat", zNumber  + fileNumber + ".dat" );
                    }

                    for (int jj = 1; jj < 4; jj++){
                        stxyNumber = "stxy" + QString::number(jj);
                        aFileName = stxyNumber + fileNumber + ".txt";
                        if (QFile::exists(aFileName)) {
                            QFile::remove(aFileName);
                        }
                        QFile::copy ( stxyNumber + ".txt", stxyNumber + fileNumber + ".txt" );
                    }

                    break;

                // for three fixed variable levels
                case 3:
                    fileNumber = "_" + QString::number(i+1) + QString::number(j+1)
                            + QString::number(k+1);

                    aFileName = "case2"+ fileNumber + ".ans";
                    if (QFile::exists(aFileName)) {
                        QFile::remove(aFileName);
                    }

                    QFile::copy ( "case2.ans", "case2" + fileNumber + ".ans" );

                    aFileName = "ncs2"+ fileNumber + ".ans";
                    if (QFile::exists(aFileName)) {
                        QFile::remove(aFileName);
                    }
                    QFile::copy ( "ncs2.ans", "ncs2" + fileNumber  + ".ans" );

                    aFileName = "x25" + fileNumber + ".ans";
                    if (QFile::exists(aFileName)) {
                        QFile::remove(aFileName);
                    }
                    QFile::copy ( "x25.ans", "x25" + fileNumber  + ".ans" );

                    aFileName = "x25s" + fileNumber + ".ans";
                    if (QFile::exists(aFileName)) {
                        QFile::remove(aFileName);
                    }
                    QFile::copy ( "x25s.ans", "x25s" + fileNumber  + ".ans" );

                    aFileName = "plot.dat" + fileNumber + ".dat";
                    if (QFile::exists(aFileName)) {
                        QFile::remove(aFileName);
                    }

                    QFile::copy ( "plot.dat", "plot" + fileNumber  + ".dat" );

                    for (int jj = 1; jj < 6; jj++){
                        zNumber = "z" + QString::number(jj);
                        aFileName = zNumber + fileNumber + ".dat";
                        if (QFile::exists(aFileName)) {
                            QFile::remove(aFileName);
                        }

                        QFile::copy ( zNumber + ".dat", zNumber  + fileNumber + ".dat" );

                    }

                    for (int jj = 1; jj < 4; jj++){
                        stxyNumber = "stxy" + QString::number(jj);
                        aFileName = stxyNumber + fileNumber + ".txt";
                        if (QFile::exists(aFileName)) {
                            QFile::remove(aFileName);
                        }
                        QFile::copy ( stxyNumber + ".txt", stxyNumber + fileNumber + ".txt" );
                    }
                    break;
                default: break;  // add error handling
                }

                // display number solutions
                theNumber = getNumberSolutions();
                theNumberSolutionsList  << theNumber;
                theNumberId = new QTableWidgetItem(theNumber);
                theNumberId->setTextAlignment( Qt::AlignCenter );
                varNum = theUnselectedVariables.length() + 2;
                caseSelectionTable->setItem(row, varNum, theNumberId);

                if (CaseId < MaxNoCases)
                {CaseId ++;
                 row ++;}
                else { return; }
            }
        }
    }
   caseSelectionTable->setSelectionBehavior(QAbstractItemView::SelectRows);
   caseSelectionTable->resizeColumnsToContents ();
   caseSelectionTable->resizeRowsToContents();
   caseSelectionTable->setSelectionBehavior(QAbstractItemView::SelectRows);
}

bool HPDOptPlotData::validatePage() {
    int theRow;
    QString levelString;
 //   QString caseId;
    int len;
    len = theUnselectedVariables.length();
//    theRow = caseSelectionTable->currentRow();

    if (savedCaseId == ""){ // set via connect
        QMessageBox::warning(this, "", "Please make a case selection !");
        return false;
    }
 //   theSelectedNumberSolutions = caseSelectionTable->item(theRow,len+2)->text().toInt();
 //   caseId = savedCaseId;
    theRow = savedCaseId.toInt() - 1;

    HPDOptToolsPagePtr->writeSingleLineFile( theCaseIdFile, savedCaseId, projectName);

    // regenerate data for selected case
    // when the number of unselected variables
    // is > 0
    levelString = "";
    theUnselectedLevels.clear();
    if (len > 0){
        for (int i = 0; i < len; i++){
            levelString = levelString + caseSelectionTable->item(theRow, i+2)->text() + "\n";
            theUnselectedLevels << caseSelectionTable->item(theRow, i+2)->text();
        }
       HPDOptToolsPagePtr->writeSingleLineFile( theCaseIdFile, savedCaseId, projectName);
       HPDOptToolsPagePtr->writeSingleLineFile( theLevelFile, levelString, projectName);
       HPDOptToolsPagePtr->writeSingleLineFile( anotherLevelFile, levelString, projectName);
       executePlotFile();
       theFinalValue = true;
    }
    return true;
}

void HPDOptPlotData::fillProjectInfoTable() {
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

    for (int i = 0; i <= 5; i++){
         dummyWidgetItem = new QTableWidgetItem("");
         dummyWidgetItem->setFlags(Qt::NoItemFlags);
         projectInfoTable->setItem(0, i, dummyWidgetItem);
    }
    if (HPDOptToolsPagePtr->getProjectState() ==  HPDOptToolsPagePtr->newProject ){
        twoNames = HPDOptOptionsPagePtr->getDisplayNames();

    } else {
        // an old project
        twoNames = HPDOptOldProjectPtr->getDisplayNames();
    }
    toolInfoDescription = QString(tr("Path Selected:   ")) + Spaces + "<font color=red>" +
            OptToolsName + "</font>";

    projectInfoDescription = QString(tr("Project Name:")) + Spaces +
                                 " <font color=red>" + projectName + "</font>";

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

void HPDOptPlotData::executePlotFile() {

    int len;

    QString aName = homeDir.absoluteFilePath(projectName);

    QString aLine;
    QStringList firstSplit;
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile optiona(dir.absoluteFilePath("option_a.dat"));
    QFile optionl(dir.absoluteFilePath("option_l.dat"));
    QString prog;  // execute command
    QString anotherProg;  // for spread
    QDir::setCurrent(aName);
    prog = theCompiledTools + "plot_new.exe > plot.dat";
    anotherProg = theCompiledTools + "plot_spread.exe > morePlot.dat";
    // if the CC tool -- which uses option_l.dat, create option_a.dat
    // for the plot program to use
    // copy the first 3 numbers and the last two numbers from option_l.dat
    // to option_a.dat
    if(OptToolsName == "CC"){
    if (optionl.open(QIODevice::ReadOnly))
    {
      QTextStream input(&optionl);
      QTextStream output(&optiona);

      aLine = input.readLine();
      firstSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
      optionl.close();

      optiona.open(QIODevice::WriteOnly);
      aLine = firstSplit[0] + " " + firstSplit[1] + " " +
              firstSplit[2] + " " + firstSplit[4] + " 2" ; //??
             // firstSplit[5];
      output << aLine;
      optiona.close();
    }
  }
    // execute
    len = HPDVAOutputVariablesPagePtr->executeCommand(prog, projectName);
     if (len != 0){
         // display error, and return to page
     }
     // execute to save spread data info in the x25s... files when spread has
     // been calculated
     // Do not compute plot_spread for CC
     if (OptToolsName != "CC"){
     len = HPDVAOutputVariablesPagePtr->executeCommand(anotherProg, projectName);
     if (len != 0){
         // display error, and return to page
     }
     }
}

QString HPDOptPlotData::getNumberSolutions() {
    // read the number of solutions from the file in the project
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile varFile(dir.absoluteFilePath(theNumberSolutionsFile));
    QString aLine;
    QStringList firstSplit;
    if (varFile.open(QIODevice::ReadOnly))
    {
      QTextStream input(&varFile);

      aLine = input.readLine();
      firstSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
      varFile.close();
    }
    return(firstSplit[0]);
}

void HPDOptPlotData::regenData() {
    int theRow;
    QString levelString;
 //   QString caseId;
    int len;
    QTableWidgetItem *col;
    int varNum;
    QString colText;
    // put in from initialize

    if ( HPDOptToolsPagePtr->getProjectState() ==  HPDOptToolsPagePtr->newProject ){

          theUnselectedVariables = HPDOptPlotSetupPtr->getUnselected();

          if (OptToolsName == "CC"&& (typeNumber== "2" || typeNumber == "3")){
              NumberVariables = HPDOptVariableDistributionPtr->getNumberVariables();
              theVariableNames = HPDOptVariableDistributionPtr->getVariableNames();
          } else {
              NumberVariables = HPDOptVariableDefinePtr->getNumberVariables();
              theVariableNames = HPDOptVariableDefinePtr->getDesignVariables();
          }
       } else {
           NumberVariables = HPDOptPlotSetupPtr->getNumberVariables();
           theVariableNames = HPDOptPlotSetupPtr->getDesignVariables();
           theUnselectedVariables = HPDOptPlotSetupPtr->getUnselected();
       }

  //     theFinalValue = false;
       // initialize

       // reset the column labels

       for (int i = 0; i < theUnselectedVariables.length(); i++){
           // label columns
           varNum = theUnselectedVariables[i].toInt();
           colText = tr("Level of\n Fixed Design Variable\n") + theVariableNames[varNum - 1];
           col = caseSelectionTable->horizontalHeaderItem(i+2);
           col->setText(colText);
           col->setForeground(Qt::red);
           caseSelectionTable->setHorizontalHeaderItem(i+2,col);
       }

    len = theUnselectedVariables.length();
 ////   theRow = caseSelectionTable->currentRow();

  if (savedCaseId != ""){

     // row is selected
     theFinalValue = true;
  ////    caseId = caseSelectionTable->item(theRow,1)->text();

//      theCaseId = savedCaseId;
      HPDOptToolsPagePtr->writeSingleLineFile( theCaseIdFile, savedCaseId, projectName);
// ?()
    // regenerate data for selected case
    // when the number of unselected variables    
    // is > 0
    theUnselectedLevels.clear();
    theRow = savedCaseId.toInt() - 1;
    levelString = "";
    if (len > 0){
        for (int i = 0; i < len; i++){
            levelString = levelString + caseSelectionTable->item(theRow, i+2)->text() + "\n";
            theUnselectedLevels << caseSelectionTable->item(theRow, i+2)->text();
        }

       HPDOptToolsPagePtr->writeSingleLineFile( theLevelFile , levelString, projectName);
       HPDOptToolsPagePtr->writeSingleLineFile( anotherLevelFile, levelString, projectName);
       executePlotFile();
       theFinalValue = true;

    } else {
        theFinalValue = false;
    }
  }  else {
      // need to generate for all rows
      genData();
}
}

void HPDOptPlotData::genData() {

    QString levelString;
    QString caseId;
    int len;
    QTableWidgetItem *col;
    int varNum;
    QString colText;
    // put in from initialize
    levelString = "";


    if (HPDOptToolsPagePtr->getProjectState() ==  HPDOptToolsPagePtr->newProject ){

          theUnselectedVariables = HPDOptPlotSetupPtr->getUnselected();

          if (OptToolsName == "CC"&& (typeNumber== "2" || typeNumber == "3")){
              NumberVariables = HPDOptVariableDistributionPtr->getNumberVariables();
              theVariableNames = HPDOptVariableDistributionPtr->getVariableNames();
          } else {
              NumberVariables = HPDOptVariableDefinePtr->getNumberVariables();
              theVariableNames = HPDOptVariableDefinePtr->getDesignVariables();
          }

       } else {

           NumberVariables = HPDOptPlotSetupPtr->getNumberVariables();
           theVariableNames = HPDOptPlotSetupPtr->getDesignVariables();
           theUnselectedVariables = HPDOptPlotSetupPtr->getUnselected();
       }

       theFinalValue = false;
       // initialize

       // reset the column labels

       for (int i = 0; i < theUnselectedVariables.length(); i++){
           // label columns
           varNum = theUnselectedVariables[i].toInt();
           colText = tr("Level of\n Fixed Design Variable\n") + theVariableNames[varNum - 1];
           col = caseSelectionTable->horizontalHeaderItem(i+2);
           col->setText(colText);
           col->setForeground(Qt::red);
           caseSelectionTable->setHorizontalHeaderItem(i+2,col);
       }

    len = theUnselectedVariables.length();
  //  theRow = savedCaseId.toInt() - 1;
    int theRowCount = caseSelectionTable->rowCount();
    for (int theRow = 0; theRow < theRowCount; theRow++){

     // row is selected
        theFinalValue = true;
        caseId = caseSelectionTable->item(theRow,1)->text();

      HPDOptToolsPagePtr->writeSingleLineFile( theCaseIdFile, caseId, projectName);

    // regenerate data for selected case
    // when the number of unselected variables
    // is > 0
    theUnselectedLevels.clear();
    if (len > 0){
        for (int i = 0; i < len; i++){
            levelString = levelString + caseSelectionTable->item(theRow, i+2)->text() + "\n";
            theUnselectedLevels << caseSelectionTable->item(theRow, i+2)->text();
        }
    //   HPDOptToolsPagePtr->writeSingleLineFile( theCaseIdFile, savedCaseId, projectName);

       HPDOptToolsPagePtr->writeSingleLineFile( theLevelFile , levelString, projectName);
       HPDOptToolsPagePtr->writeSingleLineFile( anotherLevelFile, levelString, projectName);
       executePlotFile();
       theFinalValue = true;
    }
    }
}

// use xmgrace to generate a jpeg  and a ps file of the 17x17 plot
void  HPDOptPlotData::generate17Plot(QString project) {

    QString theHome = QDir::homePath();

    QByteArray HomeBytes = theHome.toLocal8Bit();
    QByteArray projectBytes = project.toLocal8Bit();
    QByteArray runBytes = theRunNumber.toLocal8Bit();
    QByteArray exeBytes = QCoreApplication::applicationDirPath().toLocal8Bit();
    QFile Plot17(plotControlFile);
    QFile LevelDat(levelDatFile);

    // remove OWRP before running plot command
    Plot17.remove();
    // remove level.dat before running plot command
    LevelDat.remove();

    if (OptToolsName  == "FF")
        Opt2(HomeBytes.data(), projectBytes.data(), 0, runBytes.data(), 0, exeBytes.data());
    if (spreadCondition){
        Plot17.remove();
        Opt2(HomeBytes.data(), projectBytes.data(), 0, runBytes.data(), 1, exeBytes.data());
    }
    if  (OptToolsName == "CC")
        Opt2(HomeBytes.data(), projectBytes.data(), 1, runBytes.data(), 0, exeBytes.data());

    if (OptToolsName == "Mixed")
        Opt2(HomeBytes.data(), projectBytes.data(), 2, runBytes.data(), 0, exeBytes.data());

//    copyX25Files();
//    copyY25Files();
}

void  HPDOptPlotData::rowSelected(const QModelIndex &theIndex) {
    int theItem = theIndex.row();
    savedCaseId = caseSelectionTable->item(theItem,1)->text();
}

void  HPDOptPlotData::doOne(){
    int theRow;
    QString levelString;
  //  QString caseId;
    int len;
    len = theUnselectedVariables.length();

  //  caseId = savedCaseId;
    theRow = savedCaseId.toInt() - 1;

    HPDOptToolsPagePtr->writeSingleLineFile( theCaseIdFile, savedCaseId, projectName);

    // regenerate data for selected case
    // when the number of unselected variables
    // is > 0
    levelString = "";
    theUnselectedLevels.clear();
    if (len > 0){
        for (int i = 0; i < len; i++){
            levelString = levelString + caseSelectionTable->item(theRow, i+2)->text() + "\n";
            theUnselectedLevels << caseSelectionTable->item(theRow, i+2)->text();
        }
       HPDOptToolsPagePtr->writeSingleLineFile( theCaseIdFile, savedCaseId, projectName);
       HPDOptToolsPagePtr->writeSingleLineFile( theLevelFile, levelString, projectName);
       HPDOptToolsPagePtr->writeSingleLineFile( anotherLevelFile, levelString, projectName);
       executePlotFile();

    }

}
