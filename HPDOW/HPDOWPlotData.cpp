// copyright 2018 Variability Associates
#include "VariabilityWizard.h"
#include "HPDVA/HPDVAOutputVariablesPage.h"
#include "HPDOW/HPDOWPlotData.h"
#include "HPDOW/HPDOWToolsPage.h"
#include "HPDOW/HPDOWOptionsPage.h"
#include "HPDOW/HPDOWModifyWeights.h"
#include "HPDOW/HPDOWOldProject.h"
#include <QRegExp>
#include <QSyntaxHighlighter>
#include <QAbstractItemView>

extern HPDOWToolsPage * HPDOWToolsPagePtr;
extern HPDVAOutputVariablesPage * HPDVAOutputVariablesPagePtr;
extern HPDOWOptionsPage * HPDOWOptionsPagePtr;
extern HPDOWModifyWeights * HPDOWModifyWeightsPtr;
extern HPDOWPlotData * HPDOWPlotDataPtr;
extern HPDOWOldProjectPage * HPDOWOldProjectPagePtr;

HPDOWPlotData::HPDOWPlotData(QWidget *parent)
    : QWizardPage(parent)
{
    homeDir             = QDir::homePath();
    theNumberPointsFile = "OWRP";
}
// Layout for 3, 4, 5 design variables
// add no graph for >5 design variables
void HPDOWPlotData::defineLayout(){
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
    layout->addWidget(plotDirectionsTable, 2);

    // No case selection for 2 design variables or more than 5 design variables
    // when 2, just go plot the data
    // when more than 5, no plot
    layout->addWidget(caseSelectionTable, 10);
 //   layout->addWidget(sortedCasesTable, 10); // not for display
    setLayout(layout);
    if ( HPDOWToolsPagePtr->getProjectState() ==  HPDOWToolsPagePtr->newProject ){
        theResults  = tr("<font color=red>SELECT</font><font color=black> Plot Case      </font>");
    } else {
        theResults  = tr("<font color=red>SELECT</font><font color=black> Plot Another Case   </font>");
    }
    setTitle( theResults );
    setMinimumSize(aWidth,aHeight);
    resize(aWidth,aHeight);
}

void HPDOWPlotData::initFromOWRP(){
    // read in OWRP file
    theFileData = getOWRP();
    NumberProjects = theFileData[0].toInt();
    NumberVariables = theFileData[2*NumberProjects+1].toInt();
    optProjectNames.clear();
    theVariableNames.clear();
    for (int i = 0; i < NumberProjects; i++){
        optProjectNames << theFileData[i+1];
    }
 //   theVariableNames = getVariables(optProjectNames[0]);
    theVariableNames = getVariables(theFileData[NumberProjects+1]);
    getUnselectedVariables();
    // read from runs.txt
    optProjectRuns = getOWOptProjectRuns();
}

void HPDOWPlotData::initializePage(){
    if ( HPDOWToolsPagePtr->getProjectState() ==  HPDOWToolsPagePtr->newProject ){
       projectName = HPDOWToolsPagePtr->getOWProjectName();
    } else {
       projectName = HPDOWOldProjectPagePtr->getOWProjectName();
    }
    initFromOWRP();
    setV2List(theFileData[NumberProjects+1]);
    NumberFixedVariables = theUnselectedVariables.size();

    createDirectionsTable();
    createCasesTable();
    createSortedCasesTable();
    setButtonText(QWizard::CancelButton, "Cancel");
    defineLayout();

    fillDirectionsTable();
    fillCasesTable();
}

int HPDOWPlotData::nextId() const
{
    HPDOWPlotDataPtr->refillTables();
    return VariabilityWizard::HPD_OW_Plot_Display_Page;
}

void HPDOWPlotData::createDirectionsTable()
{
    plotDirectionsTable = new QTableWidget(2,2);
    plotDirectionsTable->horizontalHeader()->hide();
    plotDirectionsTable->verticalHeader()->hide();
    plotDirectionsTable->setShowGrid(false);
    plotDirectionsTable->setMaximumHeight(120);
}

void HPDOWPlotData::createCasesTable()
{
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

    for (int i = 0; i < theUnselectedVariables.size(); i++){
        // label columns
        col = new QTableWidgetItem(tr("Level of\n Fixed Design Variable\n") + theUnselectedVariables[i]);
        col->setForeground(Qt::red);
        caseSelectionTable->setHorizontalHeaderItem(i+2,col);
    }
    varNum = theUnselectedVariables.size() + 2;
    col = new QTableWidgetItem(tr("# of Common Points"));
    col->setForeground(Qt::red);
    caseSelectionTable->setHorizontalHeaderItem(varNum, col);
    caseSelectionTable->resizeColumnsToContents();
    caseSelectionTable->setSelectionBehavior(QAbstractItemView::SelectRows);
}
void HPDOWPlotData::createSortedCasesTable()
{
    QStringList labels;
    int varNum;

    QTableWidgetItem *col = new QTableWidgetItem(tr("Case ID     "));
    col->setForeground(Qt::red);
    labels << " " << " " << " " << " " << " " << " ";
    sortedCasesTable = new QTableWidget(1, 6);
    sortedCasesTable->horizontalHeader()->setDefaultSectionSize(90);
    sortedCasesTable->setHorizontalHeaderLabels(labels);
    sortedCasesTable->setHorizontalHeaderItem(1,col);
    sortedCasesTable->horizontalHeader()->setDefaultAlignment(Qt::AlignCenter);
    sortedCasesTable->verticalHeader()->hide();
    sortedCasesTable->setShowGrid(false);

    for (int i = 0; i < theUnselectedVariables.size(); i++){
        // label columns
        col = new QTableWidgetItem(tr("Level of\n Fixed Design Variable\n") + theUnselectedVariables[i]);
        col->setForeground(Qt::red);
        sortedCasesTable->setHorizontalHeaderItem(i+2,col);
    }
    varNum = theUnselectedVariables.size() + 2;
    col = new QTableWidgetItem(tr("# of Common Points"));
    col->setForeground(Qt::red);
    sortedCasesTable->setHorizontalHeaderItem(varNum, col);
    sortedCasesTable->resizeColumnsToContents();
    sortedCasesTable->setSelectionBehavior(QAbstractItemView::SelectRows);
}

void HPDOWPlotData::fillDirectionsTable()
{
    QTableWidgetItem *dummyWidgetItem;
    QFont aFont;
    aFont.setItalic(true);

    for (int i = 0; i <= 1; i++){
          dummyWidgetItem = new QTableWidgetItem("");
          dummyWidgetItem->setFlags(Qt::NoItemFlags);
          plotDirectionsTable->setItem(i, 0, dummyWidgetItem);
    }
    QTableWidgetItem *projectDirectionItem1;

    projectDirectionItem1 = new QTableWidgetItem;
    projectDirectionItem1->setFlags(0);  // clear all flags
    projectDirectionItem1->setTextColor(Qt::red);
    projectDirectionItem1->setFont(aFont);
    projectDirectionItem1->setText(tr("Below you will CHOOSE a case for viewing.  The PLOTS will appear when you CLICK Next. "));

    plotDirectionsTable->setItem(0, 1, projectDirectionItem1);

    dummyWidgetItem = new QTableWidgetItem("");
    dummyWidgetItem->setFlags(Qt::NoItemFlags);
    plotDirectionsTable->setItem(1, 1, dummyWidgetItem);
    plotDirectionsTable->resizeColumnsToContents();
}

void HPDOWPlotData::refillTables()
{
    int CaseId, MaxNoCases;
    int numberLevels;

    int varNum;  // integer of number unselected Variables
    QString  levelString;
    QStringList  theNumberList;
    QStringList  theNumbers;

    QString numberPoints;
    QString numberCommonPoints;
    // read in OWRP file
    theFileData = getOWRP();
    CaseId = 1;
    MaxNoCases = 5;
    numberLevels = 5;
    int row = 0;
  /*  QTableWidgetItem* theCaseId;
    QTableWidgetItem* theSortedCaseId;
    QTableWidgetItem* theLevelId;
    QTableWidgetItem* theSortedLevelId;
    QTableWidgetItem* theNumberId;
    QTableWidgetItem* theSortedNumberId;
*/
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
    theNumberList = getNumberPoints();
    row = 0;
    for (int k = 0; k < 3; k++) {
        for (int j = 0; j < 3; j++) {
            for (int i = 0; i < numberLevels; i ++) {
            //    caseSelectionTable->insertRow(row);
            //    sortedCasesTable->insertRow(row);
                // Display Case Id
             //   theCaseId = new QTableWidgetItem(QString::number(CaseId));
              //  theSortedCaseId = new QTableWidgetItem(QString::number(CaseId));
              //  theCaseId->setTextAlignment( Qt::AlignCenter );

                caseSelectionTable->item(row,1)->setText(QString::number(CaseId));
                sortedCasesTable->item(row,1)->setText(QString::number(CaseId));
                // Display Levels for 3,4,5 design variables
                switch (len-2){
                case 0: // no fixed variable
                    levelString = "";
                    if (theNumberList.size() > 0){
                    numberCommonPoints = theNumberList[0];
                    } else {
                        numberCommonPoints = "0";
                    }
                    varNum = 2;
                    break;
                // for one fixed variable level
                case 1:
                    levelString = QString::number(row+1);
                //    theLevelId = new QTableWidgetItem(QString::number(i+1));
                //    theSortedLevelId = new QTableWidgetItem(QString::number(i+1));
                //    theLevelId->setTextAlignment( Qt::AlignCenter );
                    caseSelectionTable->item(row,2)->setText(QString::number(i+1));
                    sortedCasesTable->item(row,2)->setText(QString::number(i+1));
                    if (theNumberList.size() > 0){
                    numberCommonPoints = theNumberList[CaseId - 1];
                    } else {
                       numberCommonPoints = "0";
                    }
                    varNum = theUnselectedVariables.size() + 2;

                    break;
                // for two fixed variable levels
                case 2:
                    levelString = QString::number(i+i+1) + "\n" + QString::number(j+j+1);

                 //   theLevelId = new QTableWidgetItem(QString::number(i+i+1));
                 //   theSortedLevelId = new QTableWidgetItem(QString::number(i+i+1));
                 //   theLevelId->setTextAlignment( Qt::AlignCenter );
                    caseSelectionTable->item(row,2)->setText(QString::number(i+i+1));
                    sortedCasesTable->item(row,2)->setText(QString::number(i+i+1));

                //    theLevelId = new QTableWidgetItem(QString::number(j+j+1));
                //    theSortedLevelId = new QTableWidgetItem(QString::number(j+j+1));

                 //   theLevelId->setTextAlignment( Qt::AlignCenter );
                    caseSelectionTable->item(row,3)->setText(QString::number(j+j+1));
                    sortedCasesTable->item(row,3)->setText(QString::number(j+j+1));
                  if (theNumberList.size() > 0){
                     numberPoints = theNumberList[CaseId - 1];
                  }else{
                      numberPoints = "0";
                  }
                    theNumbers = numberPoints.split(QRegExp("\\s+"),QString::SkipEmptyParts);

                    numberCommonPoints = numberPoints;
                    break;
                // for three fixed variable levels
                case 3:
                    levelString = QString::number(i+i+1) + "\n" + QString::number(j+j+1) + "\n" + QString::number(k+1);

                  //  theLevelId = new QTableWidgetItem(QString::number(i+i+1));
                  //  theSortedLevelId = new QTableWidgetItem(QString::number(i+i+1));

                  //  theLevelId->setTextAlignment( Qt::AlignCenter );
                    caseSelectionTable->item(row,1)->setText(QString::number(i+i+1));
                    sortedCasesTable->item(row,1)->setText(QString::number(i+i+1));

                  //  theLevelId = new QTableWidgetItem(QString::number(j+j+1));
                 //   theSortedLevelId = new QTableWidgetItem(QString::number(j+j+1));
                 //   theLevelId->setTextAlignment( Qt::AlignCenter );
                    caseSelectionTable->item(row,2)->setText(QString::number(j+j+1));
                    sortedCasesTable->item(row,2)->setText(QString::number(j+j+1));

                  //  theLevelId = new QTableWidgetItem(QString::number(k+k+1));
                  //  theLevelId->setTextAlignment( Qt::AlignCenter );
                    caseSelectionTable->item(row,3)->setText(QString::number(k+k+1));
                    sortedCasesTable->item(row,3)->setText(QString::number(k+k+1));
                    if (theNumberList.size() > 0){

                    numberPoints = theNumberList[CaseId - 1];
                    } else {
                        numberPoints = "0";
                    }
                    theNumbers = numberPoints.split(QRegExp("\\s+"),QString::SkipEmptyParts);
                    numberCommonPoints = numberPoints;
                    break;

                default: break;  // add error handling
                }
                // display number points
           //     theNumberId = new QTableWidgetItem(numberCommonPoints);
          //      theSortedNumberId = new QTableWidgetItem(numberCommonPoints);

          //      theNumberId->setTextAlignment( Qt::AlignCenter );
                varNum = theUnselectedVariables.size() + 2;
                caseSelectionTable->item(row, varNum)->setText(numberCommonPoints);
                switch(numberCommonPoints.size()){
                case 1:
                    sortedCasesTable->item(row, varNum)->setText("00" + numberCommonPoints);
                   // theSortedNumberId = new QTableWidgetItem("00" + numberCommonPoints);
                        break;
                case 2:
                    sortedCasesTable->item(row, varNum)->setText("0" + numberCommonPoints);

                   //  theSortedNumberId = new QTableWidgetItem("0" + numberCommonPoints);
                        break;
                default:
                    sortedCasesTable->item(row, varNum)->setText( numberCommonPoints);

                 //   theSortedNumberId = new QTableWidgetItem( numberCommonPoints );

                    break;
                }


                if (CaseId < MaxNoCases){
                    CaseId ++;
                    row ++;
                } else {
                    caseSelectionTable->setSelectionBehavior(QAbstractItemView::SelectRows);

                    caseSelectionTable->resizeColumnsToContents ();
                    caseSelectionTable->resizeRowsToContents();
                    caseSelectionTable->setSelectionBehavior(QAbstractItemView::SelectRows);
                    sortedCasesTable->sortByColumn(varNum, Qt::DescendingOrder);
                    return;

                }
              //  row++;
            }
        }
    }
}


void HPDOWPlotData::fillCasesTable()
{
    int CaseId, MaxNoCases;
    int numberLevels;

    int varNum;  // integer of number unselected Variables
    QString  levelString;
    QStringList  theNumberList;
    QStringList  theNumbers;

    QString numberPoints;
    QString numberCommonPoints;
    CaseId = 1;
    MaxNoCases = 5;
    numberLevels = 5;
    int row = 0;
    QTableWidgetItem* theCaseId;
    QTableWidgetItem* theSortedCaseId;
    QTableWidgetItem* theLevelId;
    QTableWidgetItem* theSortedLevelId;
    QTableWidgetItem* theNumberId;
    QTableWidgetItem* theSortedNumberId;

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
    theNumberList = getNumberPoints();

    for (int k = 0; k < 3; k++) {
        for (int j = 0; j < 3; j++) {
            for (int i = 0; i < numberLevels; i ++) {
                caseSelectionTable->insertRow(row);
                sortedCasesTable->insertRow(row);
                // Display Case Id
                theCaseId = new QTableWidgetItem(QString::number(CaseId));
                theSortedCaseId = new QTableWidgetItem(QString::number(CaseId));
                theCaseId->setTextAlignment( Qt::AlignCenter );

                caseSelectionTable->setItem(row,1, theCaseId);
                sortedCasesTable->setItem(row,1, theSortedCaseId);
                // Display Levels for 3,4,5 design variables
                switch (len-2){
                case 0: // no fixed variable
                    levelString = "";
                    if (theNumberList.size() > 0){
                       numberCommonPoints = theNumberList[0];
                    } else {
                        numberCommonPoints = "0";
                    }
                    varNum = 2;
                    break;
                // for one fixed variable level
                case 1:
                    levelString = QString::number(i+1);
                    theLevelId = new QTableWidgetItem(QString::number(i+1));
                    theSortedLevelId = new QTableWidgetItem(QString::number(i+1));
                    theLevelId->setTextAlignment( Qt::AlignCenter );
                    caseSelectionTable->setItem(row,2, theLevelId);
                    sortedCasesTable->setItem(row,2, theSortedLevelId);
                    if (theNumberList.size() > 0){
                       numberCommonPoints = theNumberList[CaseId - 1];
                    } else {
                       numberCommonPoints = "0";
                    }
                    varNum = theUnselectedVariables.size() + 2;

                    break;
                // for two fixed variable levels
                case 2:
                    levelString = QString::number(i+i+1) + "\n" + QString::number(j+j+1);

                    theLevelId = new QTableWidgetItem(QString::number(i+i+1));
                    theSortedLevelId = new QTableWidgetItem(QString::number(i+i+1));
                    theLevelId->setTextAlignment( Qt::AlignCenter );
                    caseSelectionTable->setItem(row,2, theLevelId);
                    sortedCasesTable->setItem(row,2, theSortedLevelId);

                    theLevelId = new QTableWidgetItem(QString::number(j+j+1));
                    theSortedLevelId = new QTableWidgetItem(QString::number(j+j+1));

                    theLevelId->setTextAlignment( Qt::AlignCenter );
                    caseSelectionTable->setItem(row,3, theLevelId);
                    sortedCasesTable->setItem(row,3, theSortedLevelId);
                  if (theNumberList.size() > 0){
                     numberPoints = theNumberList[CaseId - 1];
                  }else{
                      numberPoints = "0";
                  }
                    theNumbers = numberPoints.split(QRegExp("\\s+"),QString::SkipEmptyParts);

                    numberCommonPoints = numberPoints;
                    break;
                // for three fixed variable levels
                case 3:
                    levelString = QString::number(i+i+1) + "\n" + QString::number(j+j+1) + "\n" + QString::number(k+1);

                    theLevelId = new QTableWidgetItem(QString::number(i+i+1));
                    theSortedLevelId = new QTableWidgetItem(QString::number(i+i+1));

                    theLevelId->setTextAlignment( Qt::AlignCenter );
                    caseSelectionTable->setItem(row,1, theLevelId);
                    sortedCasesTable->setItem(row,1, theSortedLevelId);

                    theLevelId = new QTableWidgetItem(QString::number(j+j+1));
                    theSortedLevelId = new QTableWidgetItem(QString::number(j+j+1));
                    theLevelId->setTextAlignment( Qt::AlignCenter );
                    caseSelectionTable->setItem(row,2, theLevelId);
                    sortedCasesTable->setItem(row,2, theLevelId);

                    theLevelId = new QTableWidgetItem(QString::number(k+k+1));
                    theLevelId->setTextAlignment( Qt::AlignCenter );
                    caseSelectionTable->setItem(row,3, theLevelId);
                    sortedCasesTable->setItem(row,3, theSortedLevelId);
                    if (theNumberList.size() > 0){

                    numberPoints = theNumberList[CaseId - 1];
                    } else {
                        numberPoints = "0";
                    }
                    theNumbers = numberPoints.split(QRegExp("\\s+"),QString::SkipEmptyParts);
                    numberCommonPoints = numberPoints;
                    break;

                default: break;  // add error handling
                }
                // display number points
                theNumberId = new QTableWidgetItem(numberCommonPoints);
          //      theSortedNumberId = new QTableWidgetItem(numberCommonPoints);

                theNumberId->setTextAlignment( Qt::AlignCenter );
                varNum = theUnselectedVariables.size() + 2;
                caseSelectionTable->setItem(row, varNum, theNumberId);
                switch(numberCommonPoints.size()){
                case 1:
                    theSortedNumberId = new QTableWidgetItem("00" + numberCommonPoints);
                        break;
                case 2:
                     theSortedNumberId = new QTableWidgetItem("0" + numberCommonPoints);
                        break;
                default:
                    theSortedNumberId = new QTableWidgetItem( numberCommonPoints );

                    break;
                }

                sortedCasesTable->setItem(row, varNum, theSortedNumberId);

                if (CaseId < MaxNoCases){
                    CaseId ++;
                    row ++;
                } else {
                    caseSelectionTable->setSelectionBehavior(QAbstractItemView::SelectRows);

                    caseSelectionTable->resizeColumnsToContents ();
                    caseSelectionTable->resizeRowsToContents();
                    caseSelectionTable->setSelectionBehavior(QAbstractItemView::SelectRows);
                    sortedCasesTable->sortByColumn(varNum, Qt::DescendingOrder);
                    return;
                }
            }
        }
    }
}

bool HPDOWPlotData::plotFileExists(){
        projectDirName = homeDir.absoluteFilePath(projectName);
        QString homePath = QDir::homePath();
        QDir home     = QDir::home();
        homeDir.cd(projectDirName);
        homePath = QDir::homePath();
        home     = QDir::home();

        return QFile::exists("plotOW.g");
 }

bool HPDOWPlotData::validatePage(){
    int theRow;
    QString caseId;
    int len;
    len = theUnselectedVariables.length();
    theRow = caseSelectionTable->currentRow();
    theUnselectedLevels.clear();
    if (theRow < 0){
        QMessageBox::warning(this, "", "Please make a case selection !");
        return false;
    }
    // added check on view of case in opt program
    // only display popup when new view
    if (!plotFileExists()){

    int ret =   QMessageBox::question(this,
                             "HPD_OW Check",
                         //    "Did you VIEW this case # ALREADY in your HPD_Opt runs? \n If NOT, go back to your HPD_Opt projects and VIEW this case # (else those sets of data won't be available for this HPD_OW run).");
              //  "<html><head/><body><p>Did you VIEW this case # ALREADY in your HPD_Opt runs?</p><p> <b> If NOT</b>, go back to your HPD_Opt projects and VIEW this case # (else those sets of data won't be available for this HPD_OW run).</p></body></html>");
                  "<html><head/><body><p>Did you VIEW (just) one Plot case ALREADY in <b>each</b> of your corresponding HPD_Opt runs?</p><p> <b> If NOT</b>, go back to any HPD_Opt project for which you hadn't VIEWED a case (else the data won't be available for HPD_OW).</p></body></html>");


    if (ret != QMessageBox::Yes){
        return false;
    }
    }
    caseId = caseSelectionTable->item(theRow,1)->text();
    for (int i = 0; i < theUnselectedVariables.size(); i++){
        theUnselectedLevels << caseSelectionTable->item(theRow, i + 2)->text();
    }
    generatePlot(caseId);
    // sort the cases
    // on the number of common points
    printData = preparePrintOW();

    len++; // incremented to avoid compiler warning, need to add error check
    return true;
}

QString HPDOWPlotData::preparePrintOW(){
    QString results = "";
    int rows;
    QString aCase;
    QString aCaseId;
    QString theLevelString;
    int varNum;
 //   QString aTitle;
 //   QString blanks;
    // result will have sorted non zero cases with a title
    QString theNumberPoints;
    aCase = "";
//    blanks = "          ";
    varNum = theUnselectedVariables.size() + 2;
//    aTitle = "        Case ID  ";
 //   aTitle.resize(10 + 3*varNum,' ');
 //   aTitle = aTitle + "  Levels  " + "       Number Common Points  ";
 //   results = aTitle + "\n";
    results = "\n";
    rows = sortedCasesTable->rowCount();
    for (int i = 0; i < rows-1; i++){
         aCaseId       = sortedCasesTable->item(i,1)->text();
         theLevelString = "";
         for (int j = 2; j < varNum; j++){
              theLevelString  = theLevelString + sortedCasesTable->item(i,j)->text();
           }
         theNumberPoints = sortedCasesTable->item(i,varNum)->text();
         if (sortedCasesTable->item(i,varNum)->text().toInt() != 0){
             // replace front zeros with blank
             if (theNumberPoints[0] == '0') {
                 theNumberPoints[0] = ' ';
                 // and
                 if (theNumberPoints[1] == '0') {
                     theNumberPoints[1] = ' ';
                 }
             }

             aCase = "              " + aCaseId + "             " + theLevelString + "                   " + theNumberPoints + "\n";
             results = results + aCase;
         }
    }

    return results;
}

/*
QStringList HPDOWPlotData::getNumberPoints(){
    // read the common points from the file in the project
    QString homePath = QDir::homePath();
    QString aPath = homePath +"/"+ projectName + "/OWRP";
    theFileData.clear();
//    QDir dir(homeDir.absoluteFilePath(projectName));
  //  QFile file(dir.absoluteFilePath("OWRP"));
    QFile file(aPath);
    QFile varFile(dir.absoluteFilePath(theNumberPointsFile));
    QString aLine;
    QStringList aList;
    bool done;

    aList.clear();
    done = false;
    if (varFile.open(QIODevice::ReadOnly))
    {
      QTextStream input(&varFile);

      while (!input.atEnd() && !done){
        aLine = input.readLine();
         // look for "x0"
        while (aLine.startsWith("x0")){
            aLine = input.readLine();
            done = true;
        }
      }
        if (done && !aLine.startsWith("x0") ){
            aList << aLine;
            while (!input.atEnd()){
               aLine = input.readLine();
               aList << aLine;
             }
        }

      varFile.close();
    }
    return(aList);
}
*/
QStringList HPDOWPlotData::getNumberPoints(){
  QString lastValue;
  QStringList theNumberPointsList;
  int lastIndex = theFileData.size() - 1;
  lastValue = theFileData[theFileData.size() - 1];
  bool done = false;
  while (!done && lastIndex >0){
      if (theFileData[lastIndex].contains("x")){
          done = true;
          lastIndex++;
      } else {
          lastIndex--;
      }
  }
  for (int i = lastIndex; i < theFileData.size(); i++ ){

      theNumberPointsList << theFileData[i];
  }
  return  theNumberPointsList;
}

void HPDOWPlotData::generatePlot(QString caseId) {
    int numbrv, numb;
    int chk1;
    float ylo;
    QString chkString;
    QString plotParms;
    QString l2Digits;
    QString l1Digit;
    FILE *fp;

    QDateTime theDateInfo = QDateTime::currentDateTime();

    QString  theDateString;

    QStringList varNames;
 //   QString projectDirName;
    QString theXName, theYName;
    QStringList  plotFiles;
    QString plotName;
    QString aLegend;

    projectDirName = homeDir.absoluteFilePath(projectName);
    homeDir.cd(projectName);
    QDir::setCurrent(projectDirName);
    // standard plot parameters for Grace
    plotParms = QCoreApplication::applicationDirPath() + "/PlotParms/PlotOW.g";

    HPDOWOptionsPagePtr->copyFile(plotParms, "plotOW.g");

    fp=fopen("plotOW.g","a");
    theDateString =   theDateInfo.toString("ddd MMMM d yyyy hh:mm:ss");

    fprintf(fp,"\n@    string def \"Date: %s\" ", theDateString.toLatin1().constData());

    numbrv   = NumberVariables;
    varNames = theVariableNames;
    numb     = optProjectNames.size();
    theXName = theFileData[2*NumberProjects + 2];
    theYName = theFileData[2*NumberProjects + 3];
    chk1 = caseId.toInt();
    switch (numbrv){
    case 2:
            fprintf(fp,"\n@    title \"Operating Window\" ");
            fprintf(fp,"\n@    subtitle \"%s\" ", projectName.toLatin1().constData());
            fprintf(fp,"\n@    xaxis  label \"%s (level)\" ",theXName.toLatin1().constData());
            fprintf(fp,"\n@    yaxis  label \"%s (level)\" ",theYName.toLatin1().constData());
            for (int i=0; i< numb; i++){
                aLegend = optProjectNames[i]; // + "\n   Run  " +  optProjectRuns[i];
                fprintf(fp,"\n@    legend string %d \"  %s ",i+5, aLegend.toLatin1().constData() );
                fprintf(fp, " \\n   Run  %s \" ", optProjectRuns[i].toLatin1().constData() );
            }
            fclose(fp);

            plotFiles.clear();

            for (int i=0; i < numb; i++){
                 plotFiles << optProjectNames[i] + ".dat/x25.plt ";
            }
            plotName = "x25.plt";
            /*  fix files for xmgrace */
            chkString = "";
            fixForGrace(chkString, plotName, numb);
            break;
        case 3:

      fprintf(fp,"\n@with string");
      fprintf(fp,"\n@   string on");
      fprintf(fp,"\n@   string loctype view");
        fprintf(fp,"\n@   string 0.900000, 0.375");
//      fprintf(fp,"\n@   string 0.900000, 0.475");
      fprintf(fp,"\n@   string linewidth 1");
      fprintf(fp,"\n@   string color 1");
      fprintf(fp,"\n@   string rot 0");
      fprintf(fp,"\n@   string font 4");
      fprintf(fp,"\n@   string just 0");
      fprintf(fp,"\n@   string char size 0.6");
      fprintf(fp,"\n@   string def \"Fixed RV :\"");

      fprintf(fp,"\n@with string");
      fprintf(fp,"\n@   string on");
      fprintf(fp,"\n@   string loctype view");
      fprintf(fp,"\n@   string 0.950000, 0.35");
//      fprintf(fp,"\n@   string 0.950000, 0.45");
      fprintf(fp,"\n@   string linewidth 1");
      fprintf(fp,"\n@   string color 1");
      fprintf(fp,"\n@   string rot 0");
      fprintf(fp,"\n@   string font 4");
      fprintf(fp,"\n@   string just 0");
      fprintf(fp,"\n@   string char size 0.6");
      fprintf(fp,"\n@   string def \" %s = level %d \"", theUnselectedVariables[0].toLatin1().constData(), chk1);

      fprintf(fp,"\n@   title \"Operating Window\"");

      fprintf(fp,"\n@   subtitle \"%s\" ", projectName.toLatin1().constData());
      fprintf(fp,"\n@   xaxis  label \"%s (level)\" ", theXName.toLatin1().constData());
      fprintf(fp,"\n@   yaxis  label \"%s (level)\" ", theYName.toLatin1().constData());
      for (int i=0; i < numb; i++){
          aLegend = optProjectNames[i]; // + "\n   Run  " +  optProjectRuns[i];
          fprintf(fp,"\n@    legend string %d \"  %s ",i+5, aLegend.toLatin1().constData() );
          fprintf(fp, " \\n   Run  %s \" ", optProjectRuns[i].toLatin1().constData() );
      }
      fprintf(fp,"\n");
      fclose(fp);

      plotFiles.clear();

      for (int i=0; i < numb; i++)
      {
           plotFiles << optProjectNames[i] + ".dat/x25_" + caseId + ".plt ";
      }

      /*  fix files for xmgrace */
      plotName = "x25_" + caseId + ".plt";
      fixForGrace(caseId, plotName, numb);
       break;
    default:

      fprintf(fp,"\n@with string");
      fprintf(fp,"\n@   string on\n");
      fprintf(fp,"\n@   string loctype view");
      fprintf(fp,"\n@   string 0.900000, 0.375");
//      fprintf(fp,"\n@   string 0.900000, 0.475");
      fprintf(fp,"\n@   string linewidth 1");
      fprintf(fp,"\n@   string color 1");
      fprintf(fp,"\n@   string rot 0");
      fprintf(fp,"\n@   string font 4");
      fprintf(fp,"\n@   string just 0");
      fprintf(fp,"\n@   string char size 0.6");
      fprintf(fp,"\n@   string def \"Fixed RV :\"");
 //       ylo = 0.45;
      ylo = 0.35;
      for ( int i = 0; i < numbrv-2; i++) {
      fprintf(fp,"\n@with string");
      fprintf(fp,"\n@   string on");
      fprintf(fp,"\n@   string loctype view");
      fprintf(fp,"\n@   string 0.950000, %.3f",ylo);
      fprintf(fp,"\n@   string linewidth 1");
      fprintf(fp,"\n@   string color 1");
      fprintf(fp,"\n@   string rot 0");
      fprintf(fp,"\n@   string font 4");
      fprintf(fp,"\n@   string just 0");
      fprintf(fp,"\n@   string char size 0.6");
      fprintf(fp,"\n@   string def \" %s = level %s \"",theUnselectedVariables[i].toLatin1().constData(),
                                                        theUnselectedLevels[i].toLatin1().constData());
      ylo = ylo - 0.025;

      }

      fprintf(fp,"\n@    title \"Operating Window\"");
      fprintf(fp,"\n@    subtitle \"%s\" ",projectName.toLatin1().constData());
      fprintf(fp,"\n@    xaxis  label \"%s (level)\" ",theXName.toLatin1().constData());
      fprintf(fp,"\n@    yaxis  label \"%s (level)\" ",theYName.toLatin1().constData());
      for (int i=0; i<numb; i++){
          aLegend = optProjectNames[i]; // + "\n   Run  " +  optProjectRuns[i];
          fprintf(fp,"\n@    legend string %d \"  %s ",i+5, aLegend.toLatin1().constData() );
          fprintf(fp, " \\n   Run  %s \" ", optProjectRuns[i].toLatin1().constData() );

      }
      fprintf(fp,"\n");
      fclose(fp);

      l1Digit = getL1Digit(chk1);
      plotFiles.clear();

            for (int i=0; i<numb; i++){
               //strcat(strcat(strcat(some,opt[i]),command)," ");
                plotFiles << optProjectNames[i] + ".dat/y25_" + l1Digit + ".plt ";

            chkString = l1Digit;
            plotName = "y25_" + l1Digit + ".plt";
            fixForGrace(chkString, plotName, numb);
}
            break;
       }
       generateDisplayPlot();
}

  // add the string to the plot file
 void  HPDOWPlotData::addString(QString aFile, QString aString) {
        FILE *fp3;
        fp3 = fopen(aFile.toLatin1().constData(), "a");
        fprintf(fp3, "%s", aString.toLatin1().constData());
        fclose(fp3);
  }

 // Add the contents of aFileName to the resultFileName
 void  HPDOWPlotData::addFile(QString aFileName, QString resultFileName){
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

void   HPDOWPlotData::fixForGrace(QString chkString, QString plotName, int numb ){
    FILE* fp3;
    QString fileName;
    fp3=fopen("myoptplot", "w");
    fclose(fp3);
    if (NumberVariables == 2){
       addString("myoptplot", "@target G0.S0 \n@type xy \n");
       addFile("com" , "myoptplot");
    } else {
        addString("myoptplot", "@target G0.S0 \n@type xy \n");
 //       addFile("commonFile" + chkString, "myoptplot")
        addFile("com" + chkString, "myoptplot");

    }

    addString("myoptplot", "@target G0.S1 \n@type xy \n");
    addFile("min" + chkString, "myoptplot");

    addString("myoptplot", "@target G0.S2 \n@type xy \n");
    addFile("max" + chkString, "myoptplot");

    addString("myoptplot", "@target G0.S3 \n@type xy \n");
    addFile("mins" + chkString, "myoptplot");

    addString("myoptplot", "@target G0.S4 \n@type xy \n");
    addFile("maxs" + chkString, "myoptplot");

    for (int i = 0; i < numb; i++){

        addString("myoptplot", "@target G0.S" + QString::number(i+5) +  "\n@type xy \n");

        fileName = QDir::homePath() + "/" + projectName + "/" +
                   optProjectNames[i] + ".dat/" + plotName;
        addFile( fileName, "myoptplot");
    }
 }

void HPDOWPlotData::generateDisplayPlot(){
    // copy parameter file to myoptplot.dat
  ////  QString  projectDirName;
    int len;  // for result of execution
    projectDirName = homeDir.absoluteFilePath(projectName);
    homeDir.cd(projectDirName);
    QDir::setCurrent(projectDirName);

    if (QFile::exists("myoptplot.dat")) {
        QFile::remove("myoptplot.dat");
    }

    HPDOWOptionsPagePtr->copyFile ("plotOW.g", "myoptplot.dat");
    addFile  ("myoptplot", "myoptplot.dat");

    // use xmgrace to generate print and image
    QString plotCmd = "xmgrace -hardcopy -hdevice JPEG -autoscale xy -printfile myoptplot.jpeg myoptplot.dat";
    len = HPDVAOutputVariablesPagePtr->executeCommand(plotCmd, projectName);
    plotCmd = "xmgrace -hardcopy -hdevice PostScript -autoscale xy -printfile myoptplot.ps myoptplot.dat";
    len = HPDVAOutputVariablesPagePtr->executeCommand(plotCmd, projectName);

    len++;  // to avoid compiler warning, but need to add error check
}

QString HPDOWPlotData::getL1Digit(int chk1){
    // obtain from file lv1
    QString fileName = QDir::homePath() + "/" + projectName + "/lv1" ;

 //   QDir dir(homeDir.absoluteFilePath(projectName));
    QFile digitFile(fileName);
    QString aLine;
    QStringList aList;
    QString reversed;
    QString theOutput;
    QStringList reversedList;
    aList.clear();

    if (digitFile.open(QIODevice::ReadOnly))
    {
      QTextStream input(&digitFile);

      while (!input.atEnd()){
        aLine = input.readLine();

               aList << aLine;
        }


      digitFile.close();
     }
    reversed = aList[chk1 - 1];

    for (int i = reversed.size()-1; i >=0 ; i--){
       if (i == reversed.size()-1){
        theOutput = reversed[i];
       } else {
        theOutput = theOutput + reversed[i];
       }

    }
    return(aList[chk1 - 1]);
//return theOutput;
}

QStringList HPDOWPlotData::getOWOptProjectRuns(){
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile file(dir.absoluteFilePath("runs.txt"));
    QStringList projectRuns;
    QString aRun;

    bool opensOK;

    projectRuns.clear();
    if (file.exists()){

        opensOK = file.open(QIODevice::ReadOnly);
        if (opensOK){
           QTextStream input(&file);

           while (!input.atEnd()){
               aRun = input.readLine();
                projectRuns << aRun;
          }
           file.close();
       }

    }
     return projectRuns;
}

void HPDOWPlotData::setV2List(QString aProjectName){
    bool opensOK;
    QString aLine;
    QStringList a;
    QString fileName =  "v2.dat";
//    QString fileName2 = "vs.dat";
//    QString fileName3 = "pt2.dat";

    QDir dir(aProjectName);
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

}


QStringList HPDOWPlotData::getOWRP(){
    QString aLine;
    bool opensOK;
    QStringList theFileData;
    QString homePath = QDir::homePath();
    QString aPath = homePath +"/"+ projectName + "/OWRP";
    theFileData.clear();
//    QDir dir(homeDir.absoluteFilePath(projectName));
  //  QFile file(dir.absoluteFilePath("OWRP"));
    QFile file(aPath);
    if (file.exists()){

        opensOK = file.open(QIODevice::ReadOnly);

        if (opensOK){
           QTextStream input(&file);

           while (!input.atEnd()){
             aLine = input.readLine();
             theFileData << aLine;
           }
         }
    }
    file.close();
    return theFileData;
}

QStringList HPDOWPlotData::getVariables(QString aProjectName){
    bool opensOK;
    QString aLine;

//    QString homePath = QDir::homePath();
    QString aPath =
            aProjectName + "/rv.dat";

//    QDir dir(homeDir.absoluteFilePath(projectName));
  //  QFile file(dir.absoluteFilePath("OWRP"));
    QFile file(aPath);

  //  QDir dir(homeDir.absoluteFilePath(aProjectName));
 //   QDir dir(aProjectName);
 //   QFile file(dir.absoluteFilePath("rv.dat"));
    QStringList fileData;

    fileData.clear();
    if (file.exists()){

        opensOK = file.open(QIODevice::ReadOnly);

        if (opensOK){
           QTextStream input(&file);
           fileData.clear();
           while (!input.atEnd()){
             aLine = input.readLine();
             aLine.remove(" ");
             fileData << aLine;
           }

        }
        file.close();
    }

    return fileData;
}

void HPDOWPlotData::getUnselectedVariables(){
    QString xVar;
    QString yVar;
    theUnselectedVariables  = theVariableNames;
    xVar = theFileData[2*NumberProjects + 2];
    yVar = theFileData[2*NumberProjects + 3];
    int xindex = theUnselectedVariables.indexOf(xVar);
    theUnselectedVariables.removeAt(xindex);
    int yindex = theUnselectedVariables.indexOf(yVar);
    theUnselectedVariables.removeAt(yindex);
}
