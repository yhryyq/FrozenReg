// copyright 2019 Variability Associates
#include "VariabilityWizard.h"
#include "HPDOpt/HPDOptOptionsPage.h"
#include "HPDOpt/HPDOptToolsPage.h"
#include "HPDOpt/HPDOptVariableDefine.h"
#include "HPDOpt/HPDOptVariableSelect.h"

#include "HPDOpt/HPDOptCases.h"
#include "HPDOpt/HPDOptZMeanResults.h"
#include "HPDOpt/HPDOptOldProject.h"
#include "HPDOpt/MyTableWidgetItem.h"

#include <QRegExp>
#include <QSyntaxHighlighter>
#include <QAbstractItemView>

extern HPDOptOptionsPage    *HPDOptOptionsPagePtr;
extern HPDOptToolsPage      *HPDOptToolsPagePtr;
extern HPDOptVariableDefine *HPDOptVariableDefinePtr;
extern HPDOptVariableSelect *HPDOptVariableSelectPtr;
extern HPDOptCases          *HPDOptCasesPtr;
extern HPDOptZMeanResults   *HPDOptZMeanResultsPtr;
extern HPDOptOldProjectPage *HPDOptOldProjectPtr;

HPDOptCases::HPDOptCases(QWidget *parent)
    : QWizardPage(parent)
{
    homeDir = QDir::homePath();
    theZMeanCaseSummaryFile = "tsub2.ans";
    theFFCaseSummaryFile    = "tsub5.ans";
    theCCCaseSummaryFile    = "tsub6.ans";
    theCaseDetailsFile      = "in_target.ans";
    theDataFile             = "target.dat";
    anotherAnsFile          = "lv3.ans";
    varFile                 = "xlv3.dat";
    theRunFile              = "R000.run";   // has the number of runs
    theRunListFile          = "R000.runs";  // has the list of runs
}

void HPDOptCases::defineLayout() {
    QVBoxLayout *layout = new QVBoxLayout;
    QString theResults;
    QScreen *screen = QGuiApplication::primaryScreen();
    QRect theDisplayRect = screen->availableGeometry();
    int theDisplayHeight = theDisplayRect.height();
    int theDisplayWidth = theDisplayRect.width();

    int aHeight;
    int aWidth;

    aHeight = (80*theDisplayHeight)/100; //int(0.80*theDisplayHeight);
    aWidth  = (85*theDisplayWidth)/100; //int(0.85*theDisplayWidth);

    layout->addWidget(projectInfoTable, 1);
    if (zNumber == "2"){
        theResults  = tr("<font color=red>Intermediate RESULTS:  Cases that meet zTarget range BEFORE INoise      </font>");
        layout->addWidget(caseTotalNumberTable,1);
        layout->addWidget(caseSummaryResults, 10);
    } else {
        theResults  = tr("<font color=red>RESULTS      </font>");
        layout->addWidget(caseSummaryResults, 6);
        layout->addWidget(caseDetailsResults, 10);
    }

    layout->addWidget( buttonOptionsTable, 3 );
    setLayout( layout );
    setTitle( theResults );

    setMinimumSize(aWidth,aHeight);
    resize(aWidth,aHeight);
}

void HPDOptCases::initializePage() {

    OptToolsName = HPDOptToolsPagePtr->getOptToolsName();
    if (OptToolsName == "FF"){
        theCaseSummaryFile = theFFCaseSummaryFile;
    }
    if (OptToolsName == "CC"){
        theCaseSummaryFile = theCCCaseSummaryFile;
    }
    if ( HPDOptToolsPagePtr->getProjectState() ==  HPDOptToolsPagePtr->newProject ) {
        projectName = HPDOptToolsPagePtr->getOptProjectName();
        TAVAProjectName = HPDOptOptionsPagePtr->getTAVAProjectName();
        zNumber = HPDOptToolsPagePtr->getZTargetNumber() ;
        typeNumber = HPDOptToolsPagePtr->getTypeNumber();
    } else {
        // an old project
        projectName = HPDOptOldProjectPtr->getOptProjectName();
        TAVAProjectName = HPDOptOldProjectPtr->getTAVAProjectName();
        zNumber = HPDOptOldProjectPtr->getZTargetNumber() ;
        typeNumber = HPDOptOldProjectPtr->getTypeNumber();
    }

    withLab = typeNumber == "2"  || typeNumber == "3" ;

    createProjectInfoTable();
    createCaseSummaryTable();
    createCaseDetailsTable();
    createCaseSortTable();
    createCaseTotalNumberTable();
    createButtonOptions();

    if (zNumber == "2"){ // with target
          setButtonText(QWizard::CancelButton, "Cancel");
     } else {
          setButtonText(QWizard::CancelButton, "Exit");
     }
  //  defineLayout();
    askReload          = true;  // to load the last run's results
                                // done at start and when a new run

    readRunList();
    theCurrentRun    = theRunList.last();
    thePreviousRun   = theCurrentRun;

    if ( HPDOptToolsPagePtr->getProjectState() !=  HPDOptToolsPagePtr->newProject ) {
        reinitOldTables();
    }

    fillProjectInfoTable();
    fillButtonOptions();
    defineLayout();
    connect(runComboBox, SIGNAL(currentIndexChanged( int )), this, SLOT(comboChange(int)));
}

int HPDOptCases::nextId() const {
    HPDOptCasesPtr->reloadRunNumber();
    HPDOptCasesPtr->reinitTables();
    if (zNumber == "2"){
        return VariabilityWizard::HPD_Opt_VariableDistribution_Page ;
    }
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
    if (ViewPlotsButton->isChecked()){
        ViewPlotsButton->setAutoExclusive(false);
        ViewPlotsButton->setChecked(false);
        ViewPlotsButton->setAutoExclusive(true);

       return VariabilityWizard::HPD_Opt_Plot_Setup_Page;
    }
    return VariabilityWizard::HPD_Opt_Cases_Page;
}

void HPDOptCases::createProjectInfoTable() {
    projectInfoTable = new QTableWidget(2,6);
    projectInfoTable->horizontalHeader()->setDefaultSectionSize(90);
    projectInfoTable->horizontalHeader()->hide();
    projectInfoTable->verticalHeader()->hide();
    projectInfoTable->setShowGrid(false);

    // create the combo box for the run number
    runComboBox = new QComboBox();
}

void HPDOptCases::createCaseTotalNumberTable() {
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

void HPDOptCases::fillCaseTotalNumberTable() {
    // using the sorted table
    // change the label to list the number of cases
    numberOfCasesText = QString::number(numberCases) + tr(" Cases meet zTarget Constraint (BEFORE addressing INoise)       ");
    caseTotalNumberTable->horizontalHeaderItem(1)->setText(numberOfCasesText);
    caseTotalNumberTable->resizeColumnToContents(1);
}

void HPDOptCases::createCaseSummaryTable() {
    QStringList labels;
    QTableWidgetItem *col1;
    QTableWidgetItem *col2;
    if (zNumber == "2"){
        col1 = new QTableWidgetItem(tr(" Cases with Smallest zMean      "));
        col2 = new QTableWidgetItem(tr(" Cases with Largest zMean      "));
        caseSummaryResults = new QTableWidget(8,4);  //  5 results and 1 title
    } else {
        col1 = new QTableWidgetItem(tr("Summary of Results                       "));
        col2 = new QTableWidgetItem(tr(" "));
        caseSummaryResults = new QTableWidget(4,4);  // 4 results
    }
    col1->setForeground(Qt::red);
    col2->setForeground(Qt::red);

    labels << " " << " " << " " << " ";
    caseSummaryResults->horizontalHeader()->setDefaultSectionSize(90);
    caseSummaryResults->setHorizontalHeaderLabels(labels);
    caseSummaryResults->setHorizontalHeaderItem(1,col1);
    caseSummaryResults->setHorizontalHeaderItem(3,col2);

    caseSummaryResults->verticalHeader()->hide();
    caseSummaryResults->setShowGrid(false);
    caseSummaryResults->setFont(HPDOptZMeanResultsPtr->getMonospaceFont());
}

void HPDOptCases::createCaseDetailsTable() {
    QStringList labels;

    QTableWidgetItem *col1 = new QTableWidgetItem(tr("Best Cases that meet zTarget Constraint                   "));
    col1->setForeground(Qt::red);

    caseDetailsResults = new QTableWidget(1,2);
    labels << " " << " ";
    caseDetailsResults->horizontalHeader()->setDefaultSectionSize(90);
    caseDetailsResults->setHorizontalHeaderLabels(labels);
    caseDetailsResults->setHorizontalHeaderItem(1,col1);
    caseDetailsResults->verticalHeader()->hide();
    caseDetailsResults->setShowGrid(false);
    caseDetailsResults->setFont(HPDOptZMeanResultsPtr->getMonospaceFont());
}

void HPDOptCases::createCaseSortTable() {
    caseSortTable = new QTableWidget(1,2);  // just create because only used to sort
}

void HPDOptCases::fillCaseSortTable() {
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile zMeanCaseSummaryFile( dir.absoluteFilePath(theZMeanCaseSummaryFile +  ".run" + theCurrentRun));
    QString aLine;

    QStringList aSplit;
    QString zMean;
    double zMeanValue;
    QTableWidgetItem *someData;
    QTableWidgetItem *zData;

    // clear out what exists
    int row = 0;
    caseSortTable->clearContents();
    int currentRowCt = caseSortTable->rowCount();
    for (int i = currentRowCt - 1; i >= 0; i--){
        caseSortTable->removeRow(i);
    }
    if (zNumber == "2"){
       if (zMeanCaseSummaryFile.exists()){  // The file with the zmean target case summary results
         if (zMeanCaseSummaryFile.open(QIODevice::ReadOnly))
         {
            QTextStream input(&zMeanCaseSummaryFile);

            while ( !input.atEnd() ){
                aLine = input.readLine();

                if (!(aLine.contains ("****") || aLine.contains("case") || aLine.contains("file") ||
                      aLine == " " || aLine == "  ")){ // discard asterisk lines
                     aSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);

                     caseSortTable->insertRow(row);
                     someData = new QTableWidgetItem(aLine);
                     caseSortTable->setItem(row,0, someData);  // all the info
                     // just the mean for sorting
                     zMean = aSplit[aSplit.size()-1];
                     zMeanValue = zMean.toDouble();

                     zData  = new QTableWidgetItem;
                     zData->setData(Qt::EditRole,zMeanValue);
                     caseSortTable->setItem(row,1,zData);
                     row++;
                }
            }
            numberCases = row;
            zMeanCaseSummaryFile.close();
            // now sort the table
            row = caseSortTable->rowCount();
            if (row > 0) {
            caseSortTable->sortByColumn(1,Qt::AscendingOrder);
            }
          }
       }
    }  // only for with target
}

void HPDOptCases::fillCaseSummaryTable() {
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile caseSummaryFile( dir.absoluteFilePath(theCaseSummaryFile + ".run" + theCurrentRun));
    int row  = 0;
    int rowc = 0;
    int colc = 0;
    QString aLine;
    QString bLine;
    QString inLine;
    QString aNumber;
    QString aSubTitle;
    QTableWidgetItem *dummyWidgetItem;
    QTableWidgetItem *someData;
    QTableWidgetItem *sameData;
    QTableWidgetItem *moreData;
    // clear out what exists
    caseSummaryResults->clearContents();

    if (zNumber == "2"){

       // use the sorted table
       // change the label to list the number of cases
         fillCaseTotalNumberTable();
         aSubTitle = formSubTitle();

         // insert up to  5 smallest cases
         row =  caseSortTable->rowCount();
         rowc = caseSummaryResults->rowCount();
         colc = caseSummaryResults->columnCount();
         // first set all data not selectable
         for (int i = 0; i <= (colc - 1); i++){
             for (int j= 0; j <= (rowc - 1); j++){
               dummyWidgetItem = new QTableWidgetItem("");
               dummyWidgetItem->setFlags(Qt::NoItemFlags);
               caseSummaryResults->setItem(j, i, dummyWidgetItem);
             }
         }
         if ( row > 5){
             imax = 5;
         } else {
             imax = row;
         }
         for (int i = 1; i < imax+1; i++){
             aLine = caseSortTable->item(i-1,0)->text();
             for (int j = 0; j < 6; j ++){
                 aLine[j] = ' ';
             }
             aNumber = QString::number(i);
             aLine[5] = aNumber[0];
             // remove blanks in 6,7,8 to line up under levels
             for (int k = 8; k > 5; k-- ){
                 if (aLine[k] == ' '){
                     aLine = aLine.remove(k,1);
                 }
             }
             // and remove blanks in 20,21,22 to line up under zMean
             for (int k = 22; k > 19; k-- ){
                 if (aLine[k] == ' '){
                     aLine = aLine.remove(k,1);
                 }
             }

             someData = new QTableWidgetItem(aLine);
             someData->setFlags(Qt::NoItemFlags);
             someData->setTextColor(Qt::black);
             caseSummaryResults->setItem(i,1, someData);

         }
         // set up to 5 largest cases
         for (int i = 1; i < imax+1; i++){
             aLine = caseSortTable->item((numberCases-(i)),0)->text();
             for (int j = 0; j < 6; j ++){
                 aLine[j] = ' ';
             }
             aNumber = QString::number(i);
             aLine[5] = aNumber[0];
             // remove blanks in 6,7,8 to line up under levels
             for (int k = 8; k > 5; k-- ){
                 if (aLine[k] == ' '){
                     aLine = aLine.remove(k,1);
                 }
             }
             // and remove blanks in 20,21,22 to line up under zMean
             for (int k = 22; k > 19; k-- ){
                 if (aLine[k] == ' '){
                     aLine = aLine.remove(k,1);
                 }
             }

             someData = new QTableWidgetItem(aLine);
             someData->setFlags(Qt::NoItemFlags);
             someData->setTextColor(Qt::black);

             caseSummaryResults->setItem(i,3, someData);
         }

         someData = new QTableWidgetItem(aSubTitle);
         someData->setFlags(Qt::NoItemFlags);
         someData->setTextColor(Qt::black);

         sameData = new  QTableWidgetItem(aSubTitle);
         sameData->setFlags(Qt::NoItemFlags);
         sameData->setTextColor(Qt::black);

         moreData = new  QTableWidgetItem("               ");
         moreData->setFlags(Qt::NoItemFlags);
         moreData->setTextColor(Qt::black);

         caseSummaryResults->setItem(0,1, someData);
         caseSummaryResults->setItem(0,2, moreData);
         caseSummaryResults->setItem(0,3, sameData);
         caseSummaryResults->resizeColumnsToContents();
    }else{
        rowc = caseSummaryResults->rowCount();
        colc = caseSummaryResults->columnCount();
        // first set all data not selectable
        for (int i = 0; i <= (colc - 1); i++){
            for (int j= 0; j <= (rowc - 1); j++){
              dummyWidgetItem = new QTableWidgetItem("");
              dummyWidgetItem->setFlags(Qt::NoItemFlags);
              caseSummaryResults->setItem(j, i, dummyWidgetItem);
            }
        }
    if (caseSummaryFile.exists()){  // The file with the case summary results

          if (caseSummaryFile.open(QIODevice::ReadOnly))
          {
              QTextStream input(&caseSummaryFile);
              QStringList theValues;
              inLine = input.readLine(); // discard first 2 lines
              inLine = input.readLine();

              inLine = input.readLine();  // third line has number of cases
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
               // list number of successful cases in first row
               aLine = theValues[1] + " out of " + theValues[4] + " cases meet zTarget constraint." ;
               someData = new QTableWidgetItem(aLine);
               someData->setFlags(Qt::NoItemFlags);
               someData->setTextColor(Qt::black);

               caseSummaryResults->setItem(1,1, someData);

               // give name of where all the cases are stored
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
    caseSummaryResults->resizeRowsToContents();
}

void HPDOptCases::fillCaseDetailsTable() {
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile caseDetailsFile( dir.absoluteFilePath(theCaseSummaryFile +
                                                ".run" + theCurrentRun));
    QTableWidgetItem *dummyWidgetItem;
    int row = 0;
    QString aLine;
    QTableWidgetItem *someData;
    // clear out what exists
    caseDetailsResults->clearContents();
    int currentRowCt = caseDetailsResults->rowCount();
    for (int i = currentRowCt - 1; i >= 0; i--){
        caseDetailsResults->removeRow(i);
    }
    if (caseDetailsFile.exists()){  // The file with the  level 5 results
          if (caseDetailsFile.open(QIODevice::ReadOnly))
          {
              QTextStream input(&caseDetailsFile);

              aLine = input.readLine(); // discard first line
              aLine = input.readLine(); // discard second line
              aLine = input.readLine(); // discard third line

              while ( !input.atEnd() ){
                  aLine = input.readLine();
                  if (!(aLine.contains ("****") || aLine.contains("All") || aLine.contains("file") ||
                        aLine == " " || aLine == "  ")){ // discard asterisk lines

                     caseDetailsResults->insertRow(row);

                     if (aLine.contains("*")){
                         aLine = aLine + input.readLine();  // read second line and
                                                            // add to the line
                     }
                     aLine.remove("*");
                     aLine = aLine.simplified();
                     someData = new QTableWidgetItem(aLine);
                     someData->setFlags(Qt::NoItemFlags);
                     someData->setTextColor(Qt::black);
                     dummyWidgetItem = new QTableWidgetItem("");

                     caseDetailsResults->setItem(0, 0, dummyWidgetItem);

                     caseDetailsResults->setItem(row ,1, someData);

                     row++;
                  }
               }  //end while
            }
            caseDetailsFile.close();
    }
    //  set col 0 not selectable
    for (int i = 0; i < caseDetailsResults->rowCount(); i++){
         dummyWidgetItem = new QTableWidgetItem("");
         dummyWidgetItem->setFlags(Qt::NoItemFlags);
         caseDetailsResults->setItem(i, 0, dummyWidgetItem);
    }
    caseDetailsResults->resizeColumnToContents(1);
    caseDetailsResults->resizeRowsToContents();
}

bool HPDOptCases::validatePage() {
    QString aText;
    QDir dir(homeDir.absoluteFilePath(projectName));
    HPDOptToolsPagePtr->setStartState(false);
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
    aText = getCasesText();
    HPDOptToolsPagePtr->writeSingleLineFile("Cases.txt", aText, projectName);
    copyFile("Cases.txt","Cases.txt.run"+theCurrentRun);

    if (PrintRadioButton->isChecked()) {
        printReport();
    }
    if (DeleteAllRadioButton->isChecked()){

         deleteAllFiles();
          exit(1000);
         //       return true;  // start new project
    }
/*    if (DeleteRadioButton->isChecked()){
        DeleteRadioButton->setChecked(false);
        deleteOneRun();
        if (dir.exists()){
            return true;  //stay on page
        } else {
          exit(1000);
      //       return true;  // start new project
        }
     }
     */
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

void HPDOptCases::fillProjectInfoTable() {
    QLabel *toolInfo;
    QLabel *nameInfo;
    QLabel *projectInfo;
    QLabel *TAVAProjectInfo;

    QTableWidgetItem *blankInfo2;
    QString toolInfoDescription;
    QString projectInfoDescription;
    QString toolNameDescription;
    QString TAVAProjectInfoDescription;
    QString blanks;
    QTableWidgetItem *dummyWidgetItem;

    for (int i = 0; i <= 5; i++){
        for (int j= 0; j <= 1; j++){
          dummyWidgetItem = new QTableWidgetItem("");
          dummyWidgetItem->setFlags(Qt::NoItemFlags);
          projectInfoTable->setItem(j, i, dummyWidgetItem);
        }
    }

    QTableWidgetItem *projectRunItem = new QTableWidgetItem( tr("Run Number:"));       // row 1, col 1
    projectRunItem->setFlags(Qt::NoItemFlags);
    projectRunItem->setTextColor(Qt::black);

    QString Spaces = QString(QChar::Nbsp) +
            QString(QChar::Nbsp) +
            QString(QChar::Nbsp) +
            QString(QChar::Nbsp);
    if (HPDOptToolsPagePtr->getProjectState() ==  HPDOptToolsPagePtr->newProject ){
        twoNames = HPDOptOptionsPagePtr->getDisplayNames();
    } else {
        // an old project
        twoNames = HPDOptOldProjectPtr->getDisplayNames();
    }
    toolInfoDescription = QString(tr("Path Selected:   "));
    toolNameDescription =  "<font color=red>" +
            OptToolsName + "</font>";
    projectInfoDescription = Spaces + QString(tr("Project Name:")) + Spaces +
                             " <font color=red>" + projectName + "</font>";

    if (OptToolsName == "CC" && typeNumber == "2") {
        TAVAProjectInfoDescription = Spaces + QString(tr("Datafile Names:  <font color=red>")) + Spaces + twoNames + "</font>";
    }

    if (OptToolsName == "CC" && typeNumber == "3") {
        TAVAProjectInfoDescription = Spaces + QString(tr("Datafile Name:  <font color=red>")) + Spaces + twoNames + "</font>";
    }

    if (OptToolsName == "FF" || typeNumber == "1") {
         TAVAProjectInfoDescription = Spaces + QString(tr("TAVA Project Name:  <font color=red>")) + Spaces + twoNames + "</font>";
    }
    blanks = QString("    ");
    toolInfo= new QLabel(toolInfoDescription);
    toolInfo->setTextInteractionFlags(Qt::NoTextInteraction);
    nameInfo = new QLabel(toolNameDescription);
    nameInfo->setTextInteractionFlags(Qt::NoTextInteraction);

    projectInfo = new QLabel(projectInfoDescription);
    projectInfo->setTextInteractionFlags(Qt::NoTextInteraction);

    TAVAProjectInfo = new QLabel(TAVAProjectInfoDescription);
    TAVAProjectInfo->setTextInteractionFlags(Qt::NoTextInteraction);

    blankInfo2 = new QTableWidgetItem(blanks);
    blankInfo2->setFlags(Qt::NoItemFlags);

    projectInfoTable->setCellWidget(0,1,toolInfo);
    projectInfoTable->setCellWidget(0,2,nameInfo);
    projectInfoTable->setCellWidget(0, 3, projectInfo);
    projectInfoTable->setItem(0, 4, blankInfo2);

    // Fill in directions to user
    QTableWidgetItem *DirectionItem = new QTableWidgetItem(Spaces + tr("   Be Sure to SELECT the Run Number to View its Results Before CHOOSING Action"));
    DirectionItem->setFlags(Qt::NoItemFlags);
    DirectionItem->setTextColor(Qt::red);
    DirectionItem->setBackgroundColor(Qt::cyan);
    projectInfoTable->setItem(1, 4, DirectionItem);

    projectInfoTable->setItem(1, 1, projectRunItem);
//    runComboBox->clear();
        runComboBox->blockSignals(true);
    projectInfoTable->setCellWidget(1,2, runComboBox);
    runComboBox->clear();
    runComboBox->addItems(theRunList);
    for (int i = 0; i < runComboBox->count(); i++)
    {
        runComboBox->setItemData(i, QColor(Qt::red), Qt::ForegroundRole);
    }
    int anIndex = runComboBox->count() - 1;
    theCurrentRun = runComboBox->itemText(anIndex);

    // set to be the last
    runComboBox->setCurrentIndex(anIndex);
    runComboBox->blockSignals(false);

    projectInfoTable->setCellWidget(1, 3, TAVAProjectInfo);
    // to enable
    projectInfoTable->cellWidget(1,2)->setEnabled(true);
    projectInfoTable->resizeColumnsToContents();
}

void HPDOptCases::reinitTables() {
    resetRuns();
    if (zNumber == "2"){
    askReload          = true;  // to load the last run's results
                                // done at start and when a new run
    readRunList();
    theCurrentRun    = theRunList.last();
    thePreviousRun   = theCurrentRun;
    fillProjectInfoTable();
    }
    reload();
    fillCaseSortTable();
    fillCaseSummaryTable();
    fillCaseDetailsTable();
}

void HPDOptCases::reinitOldTables() {
  //  resetRuns();
//    if (zNumber == "2"){
    askReload          = true;  // to load the last run's results
                                // done at start and when a new run
 //   readRunList();
//    theCurrentRun    = theRunList.last();
//    thePreviousRun   = theCurrentRun;
    reload();

    fillProjectInfoTable();
    fillCaseSortTable();
    fillCaseSummaryTable();
    fillCaseDetailsTable();
}

void HPDOptCases::createButtonOptions() {
    QString toolInfo;
    QString Spaces = QString(QChar::Nbsp) +
            QString(QChar::Nbsp) +
            QString(QChar::Nbsp) +
            QString(QChar::Nbsp);

 //   toolInfo = QString(tr("Modify")) + Spaces +
 //           QString(tr("Distribution Info,")) + Spaces +
 //           QString(tr("zTarget Range")) + Spaces +
 //           QString(tr("or")) + Spaces +
//            QString(tr("Design Regions"));
    toolInfo = QString(tr("Modify")) + Spaces +
            QString(tr("Distribution Info,")) + Spaces +
            QString(tr("zTarget Range,")) + Spaces +
            QString("• • •");
  //          QString(tr("or")) + Spaces +
 //           QString(tr("Design Regions"));
    buttonOptionsTable = new QTableWidget(3,6);
    buttonOptionsTable->horizontalHeader()->setDefaultSectionSize(90);
    buttonOptionsTable->horizontalHeader()->hide();
    buttonOptionsTable->verticalHeader()->hide();
    buttonOptionsTable->setShowGrid(false);

    buttonOptionsTable->setMaximumHeight(100);

    // create the buttons

    EditRadioButton = new QRadioButton(toolInfo);
    EditRadioButton->setAutoFillBackground(true);
    EditRadioButton->setStyleSheet("background-color: rgb(255, 255, 255); color: rgb(255,0, 0)");

    EditTargetRadioButton = new QRadioButton(tr("Modify Target Range    "));
    EditTargetRadioButton->setAutoFillBackground(true);
    EditTargetRadioButton->setStyleSheet("background-color: rgb(255, 255, 255); color: rgb(255,0, 0)");

    EditDistributionsRadioButton = new QRadioButton(tr("Edit Design Variable Distributions    "));
    EditDistributionsRadioButton->setAutoFillBackground(true);
    EditDistributionsRadioButton->setStyleSheet("background-color: rgb(255, 255, 255); color: rgb(255,0, 0)");

    EditBoundsRadioButton = new QRadioButton(tr("Edit Design Variable Regions    "));
    EditBoundsRadioButton->setAutoFillBackground(true);
    EditBoundsRadioButton->setStyleSheet("background-color: rgb(255, 255, 255); color: rgb(255,0, 0)");

    DeleteRadioButton      = new QRadioButton(tr("Delete Run    "));
    DeleteRadioButton->setAutoFillBackground(true);
    DeleteRadioButton->setStyleSheet("background-color: rgb(255, 255, 255); color: rgb(255,0, 0)");

    DeleteAllRadioButton      = new QRadioButton(tr("Delete All Runs "));
    DeleteAllRadioButton->setAutoFillBackground(true);
    DeleteAllRadioButton->setStyleSheet("background-color: rgb(255, 255, 255); color: rgb(255,0, 0)");

    PrintRadioButton  = new QRadioButton(tr("Print Report   " ));
    PrintRadioButton->setAutoFillBackground(true);
    PrintRadioButton->setStyleSheet("background-color: rgb(255, 255, 255); color: rgb(255,0, 0)");

    ViewPlotsButton  = new QRadioButton(tr("View Plots   " ));
    ViewPlotsButton->setAutoFillBackground(true);
    ViewPlotsButton->setStyleSheet("background-color: rgb(255, 255, 255); color: rgb(255,0, 0)");
}

void HPDOptCases::fillButtonOptions() {
    QLabel *toolInfo;
    QLabel *moreToolInfo;

    QString Spaces = QString(QChar::Nbsp) +
            QString(QChar::Nbsp) +
            QString(QChar::Nbsp) +
            QString(QChar::Nbsp);

    QString toolInfoDescription;
    QString moreToolInfoDescription;
    QString buttonInfoDescription;

    QTableWidgetItem *dummyWidgetItem;

    for (int i = 0; i <= 5; i++){
        for (int j= 0; j <= 2; j++){
          dummyWidgetItem = new QTableWidgetItem("");
          dummyWidgetItem->setFlags(Qt::NoItemFlags);
          buttonOptionsTable->setItem(j, i, dummyWidgetItem);
        }
    }
    toolInfoDescription = QString(tr("Next you will enter the DISTRIBUTION INFO for the Design Variables AT THE 3 LEVELS"));
    moreToolInfoDescription = QString(tr("          (OR you may modify the zTarget Range by using the Back Button)"));

    buttonInfoDescription = QString(tr("Use  Back Button to Modify")) + Spaces +
            QString(tr("Distribution Info,")) + Spaces +
            QString(tr("zTarget Range")) + Spaces +
            QString(tr("or")) + Spaces +
            QString(tr("Design Regions")) + Spaces + Spaces +
            QString(tr("OR")) + Spaces + Spaces + ">";
    buttonInfoDescription = QString("<font color=red>") + buttonInfoDescription + QString("</font>");

    toolInfo = new QLabel(toolInfoDescription);
    toolInfo->setTextInteractionFlags(Qt::NoTextInteraction);
    moreToolInfo = new QLabel(moreToolInfoDescription);
    moreToolInfo->setTextInteractionFlags(Qt::NoTextInteraction);
   if (!(zNumber == "2")){
       buttonOptionsTable->setCellWidget(0,1, EditRadioButton);      // row 0, col 1
       buttonOptionsTable->setCellWidget(0,3, DeleteRadioButton);    // row 0, col 3
       buttonOptionsTable->setCellWidget(1,3, DeleteAllRadioButton); // row 1, col 3
       buttonOptionsTable->setCellWidget(0,5, ViewPlotsButton);

   }else {
       //z mean selected
       buttonOptionsTable->setCellWidget(0,1, toolInfo);     // row 0, col 1
       buttonOptionsTable->setCellWidget(1,1, moreToolInfo); // row 1, col 1
   }
   buttonOptionsTable->resizeColumnsToContents();
}

void HPDOptCases::printReport() {
    QPrinter thePrinter;
    QPrintDialog *dialog = new QPrintDialog(&thePrinter,
                                            HPDOptCasesPtr);
    AnalysisResults = new QTextEdit;
    dialog->setWindowTitle(tr("Print Optimization Results"));

    PrintRadioButton->setAutoExclusive(false);
    PrintRadioButton->setChecked(false);
    PrintRadioButton->setAutoExclusive(true);
    if (dialog->exec() != QDialog::Accepted)
         return ;  // stay on page
    thePrinter.setOrientation(QPrinter::Landscape);
    printResults(AnalysisResults);
    AnalysisResults->print(&thePrinter);
}

void HPDOptCases::printResults(QTextEdit* MyAnalysisResults) {
    QString theHeader = tr("                                   HPD_Opt PROJECT REPORT  ");

    QString aSubheader = tr("\n             Path used: ") + OptToolsName;
    QString labSuffix;
    QString lab1Suffix = tr("_Lab1");
    QString lab2Suffix = tr("_Lab2");
    QString bSubheader;
    QString cSubheader = tr("with NO zTarget range FIRST  ");
    QString dSubheader = tr("\n                        ( Option to input zTarget range USED )");
    QString eSubheader = "\n***************************************************************************";
    QString VaribilityInfo = tr("\nInput Variability Information (e.g., if Normal or Exp., sigma at each level; for Uniform, min & max at each level) :\n\n");
    QString CCVariabilityInfo = tr("\nInput Variability Information (sigma at each level) :\n\n");
    QString fileSeparator = "***************************************************";
    QString a1Title = tr("\n case#      mean          sigmaz     |mean|/sigmaz\n");
    QString a2Title = tr("\n case#      mean         xsigmaz      ysigmaz     sigmaz     |mean|/sigmaz\n");
    QString aTitle;
    QString bTitle = tr("                        1            2           3           4           5 \n");
    QString cTitle =  tr("                       Low                      Mid                     High \n");
    QStringList aSplit;
    QString projectHeader = tr("HPD_Opt Project Name:        ") + projectName;
    QString threeLevels = tr("3 levels analysis : ");
    // results are in answer files, a sigma file
    QStringList multiNames;
    QString results = "";
    QString aLine = "";
    QDir dir(homeDir.absoluteFilePath(projectName));

    QFile aFile(dir.absoluteFilePath(anotherAnsFile)); //FF and CC
    QFile bFile(dir.absoluteFilePath("sigma5.dat"));   // FF and CC
    QFile dFile(dir.absoluteFilePath("tsub5.ans"));
    QFile eFile(dir.absoluteFilePath("tsub7_5s.ans")); // CC lab2

    QFile filteredFile( dir.absoluteFilePath("tsub8s.filtered")); //FF and CC

    QDateTime theDateInfo = QDateTime::currentDateTime();

    QString  theDateString;
    QString  tavaLines;
    QString  sigmaLines;
    QString  noiseLines;
    QString  runLines;

    multiNames = twoNames.split(QRegExp("\\s+"),QString::SkipEmptyParts);
    runLines = tr("          Run: ") + theCurrentRun + "\n\n";

    if ( typeNumber == "1"){
        labSuffix = "";
        bSubheader = tr(" Analytical Version, ");
        noiseLines = tr("Noise Parameter(s) :\n");
        tavaLines  = tr("TAVA Project Name:           ") + TAVAProjectName + "\n\n";
        sigmaLines = "";
        aTitle = a1Title;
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
            tavaLines  = tr("Datafile for Mean:  ") + multiNames[0]  + "\n\n";
         } else {
            tavaLines  = tr("TAVA Project Name for Mean:  ") + multiNames[0] + "\n\n";
        }
        sigmaLines = "";
    }

    results = theHeader + "\n";
    results = results + aSubheader  + labSuffix +  bSubheader + cSubheader
              + "\n                   "  + dSubheader + eSubheader + "\n\n\n";

    theDateString =   tr("                             Date :  ") + theDateInfo.toString("ddd MMMM d yyyy hh:mm:ss") + "\n\n";

    results = results + theDateString;

    results = results + projectHeader + runLines;

    results = results + tavaLines + sigmaLines ;

    if ( typeNumber == "1"){
         results = results + getNoiseParameters() + "\n";
    }

    results = results + getDesignRegionParameters() + "\n";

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
               if (aSplit.size() == 7)  // normal and exponential
                   results = results + "  " +
                       aSplit[0] + "\t" +
                       aSplit[1] + "     " +
                       aSplit[2] + "   " +
                       aSplit[3] + "   " +
                       aSplit[4] + "   " +
                       aSplit[5] + "   " +
                       aSplit[6]
                       + "\n";
               if (aSplit.size() == 5) // uniform
                   results = results + "  \t           " +
                       aSplit[0] + "     " +
                       aSplit[1] + "   " +
                       aSplit[2] + "   " +
                       aSplit[3] + "   " +
                       aSplit[4]
                       + "\n";

             } // end while
             bFile.close();
         }
    }

    results = results + "\n";

    if (aFile.exists()){  // The file with the 3 levels analysis in the target
        results = results + threeLevels + "\n\n";
        results = results + fileSeparator + "\n";

         if (aFile.open(QIODevice::ReadOnly)){
             QTextStream input(&aFile);

             while ( !input.atEnd() ){
                 aLine = input.readLine();
                 if (!(aLine.contains("***")  || aLine.contains("3 levels")))
                  { results = results + aLine + "\n";}

             } // end while
             results = results + fileSeparator + "\n";
             aFile.close();
         }
    }  // end aFile exists

    if (filteredFile.open(QIODevice::ReadOnly)){
        QTextStream input(&filteredFile);

       while ( !input.atEnd() ){
              aLine = input.readLine();
              results = results + aLine +  "\n";
       } // end while
             filteredFile.close();
    }

    if ( eFile.exists() && typeNumber != "1"){  // The file with results duplicate
                           // when CC analytical

         if (eFile.open(QIODevice::ReadOnly)){
             QTextStream input(&eFile);

             while ( !input.atEnd() ){
               aLine = input.readLine();
               results = results + aLine +  "\n";

             } // end while
             eFile.close();
         }
    }
    results = removeLastNewLine(results);
    results = results + getzTargetRange() + "\n";

    if ( dFile.exists()){  // The file with results

         if (dFile.open(QIODevice::ReadOnly)){
             QTextStream input(&dFile);

             while ( !input.atEnd() ){
               aLine = input.readLine();

               results = results + aLine +  "\n";

             } // end while
             dFile.close();
             results = removeLastNewLine(results);
         }
    }

    MyAnalysisResults->setReadOnly(false);
    MyAnalysisResults->setFont(HPDOptZMeanResultsPtr->getMonospaceFont());
    MyAnalysisResults->setFontPointSize(9);

    MyAnalysisResults->setText(results);
    MyAnalysisResults->setReadOnly(true);
 }

bool HPDOptCases::getEditTargetState() {
     return EditTargetRadioButton->isChecked();
}

QString  HPDOptCases::getzTargetRange() {
    // read the design variables from the file in the project
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile varFile(dir.absoluteFilePath(theDataFile));
    int zVal;
    QString zTargetString;
    double mid, delta;
    double low, high;
    QString lowText, highText;
    QString p1 = tr("  zTarget Range:  ");
    QString p3;
    if (varFile.open(QIODevice::ReadOnly)) {
      QTextStream input(&varFile);
      QString aLine;
      QStringList firstSplit;

      aLine = input.readLine();
      firstSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);

      zVal = firstSplit[0].toInt();

      switch (zVal){
      case 1:
          low = firstSplit[1].toDouble();

          lowText = QString::number(low, 'g', 4);

          zTargetString =  " z > " + lowText;
          break;
      case 2:
          high = firstSplit[1].toDouble();
          highText = QString::number(high, 'g', 4);

          zTargetString =   " z < " + highText;
          break;
      case 3:
          mid = firstSplit[1].toDouble();
          delta = firstSplit[2].toDouble();
          low = mid - delta;
          high = mid + delta;
          lowText = QString::number(low, 'g', 4);
          highText = QString::number(high, 'g', 4);
          zTargetString = lowText + " < z < " + highText;
          break;
      case 4:
          mid = firstSplit[1].toDouble();
          delta = firstSplit[2].toDouble();
          low = mid - delta;
          high = mid + delta;
          lowText = QString::number(low, 'g', 4);
          highText = QString::number(high, 'g', 4);
          zTargetString = lowText + " < zmean < " + highText;

          break;
      default: break;
      }  //end switch
      varFile.close();
      }

     p3 = p1 + zTargetString ;
     return p3;
}

QString HPDOptCases::getDesignRegionParameters() {
QString p1 = tr("Design Region Levels : ");
QString p2;
QString p3 = "";
double aLevel2;
double aLevel4;
QStringList theNames = getNames();
QStringList theLows  = getLows();
QStringList theMids  = getMids();
QStringList theHighs = getHighs();

if (theNames.count() > 0) {

    p3 = p1 + "\n\n" ;
    p2 = tr("                  Low                         Mid                        High \n");
    p3 = p3 + p2;
    p2 = "                   1             2             3             4             5 \n";
    p3 = p3 + p2;
for (int i = 0; i < theNames.count(); i++){
    aLevel2 = 0.5*(theLows[i].toDouble() + theMids[i].toDouble());
    aLevel4 = 0.5*(theMids[i].toDouble() + theHighs[i].toDouble());


    p3 = p3 + " "   + theNames[i] + "\t     "
                     + convertToE4(theLows[i]) + "     "
                     + QString("%1").arg(aLevel2,0,'e',4) + "     "
                     + convertToE4(theMids[i]) + "     "
                     + QString("%1").arg(aLevel4,0,'e',4) + "     "
                     + convertToE4(theHighs[i]) ;
    p3 = p3 + "\n";
}
p3 = p3 + "\n";
} else {
    p3 = "";
}
return p3;
}

QStringList  HPDOptCases::getNames() {
    QString aLine;
    QStringList aSplit;
    QStringList result;
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile designVars ( dir.absoluteFilePath(varFile));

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

QStringList  HPDOptCases::getLows() {
    QString aLine;
    QStringList aSplit;
    QStringList result;
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile designVars ( dir.absoluteFilePath(varFile));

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

QStringList  HPDOptCases::getMids() {
    QString aLine;
    QStringList aSplit;
    QStringList result;
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile designVars ( dir.absoluteFilePath(varFile));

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

QStringList  HPDOptCases::getHighs() {
    QString aLine;
    QStringList aSplit;
    QStringList result;
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile designVars ( dir.absoluteFilePath(varFile));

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

QString HPDOptCases::getNoiseParameters() {
   QString p1 = tr("Noise Parameter(s) : \n\n");
   QString p2;
   QString p3 = "";

   QStringList theNames = getNoiseInfo("noiseNames.txt");
   QStringList theTypes = getNoiseInfo("noiseTypes.txt");
   QStringList theMeans = getNoiseInfo("noiseMeans.txt");
   QStringList theSigmas = getNoiseInfo("noiseSigmas.txt");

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

QString HPDOptCases::convertToE(QString str) {
    double value;
    QString myString;
    value = str.toDouble();
    myString = QString("%1").arg(value,0,'E',3);
    return myString;
}

QString HPDOptCases::convertToE4(QString str) {
    double value;
    QString myString;
    value = str.toDouble();
    myString = QString("%1").arg(value,0,'E',4);
    return myString;
}

void  HPDOptCases::readRunList() {
    QString aLine;

    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile aListFile(dir.absoluteFilePath(theRunListFile));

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

void  HPDOptCases::comboChange(int i) {
    thePreviousRun = theCurrentRun;
    theCurrentRun = runComboBox->itemText(i);
    fillCaseSortTable();
    fillCaseSummaryTable();
    fillCaseDetailsTable();
    reload();
}

void  HPDOptCases::resetRuns(){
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

}

bool HPDOptCases::deleteOneRun() {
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

         //   return true;

        }  // end else
      return true;
}

// Deletes a project -- the directory and all files in the directory
void HPDOptCases::deleteAllFiles() {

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
}

QString HPDOptCases::readRunNumber() {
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
void HPDOptCases::reload() {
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

void HPDOptCases::copyFile(QString sourceFileName, QString destFilename) {
    // copy file in sourceFilename to destFilename

    QDir  homeDir = QDir::homePath();
    QString t;
    QDir dir(homeDir.absoluteFilePath(projectName));

    QFile aFile(dir.absoluteFilePath(sourceFileName));
    int len;

    QFile bFile(dir.absoluteFilePath(destFilename));
    t = bFile.fileName();
    if (aFile.exists()){
        if (bFile.exists()) bFile.remove();
        len = aFile.copy(bFile.fileName());
        len++; // for compile time warning -- should do error check
    }
}

QStringList  HPDOptCases::getNoiseInfo(QString noiseInfoFile) {
    QStringList result;
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile aNoiseFile( dir.absoluteFilePath(noiseInfoFile));
    QString aLine;
    if (aNoiseFile.exists()){
        aNoiseFile.open(QIODevice::ReadOnly);
        QTextStream input(&aNoiseFile);

        while (! input.atEnd() ){
             aLine = input.readLine();
             result << aLine;
         }
         aNoiseFile.close();
     }
    return result;
}

QString  HPDOptCases::formSubTitle() {
    int numberLevels;
    QStringList designNames;
    QString subTitle;
    QString firstBlanks;
    QString secondBlanks;

    designNames = HPDOptVariableDefinePtr->getDesignVariables();
    numberLevels = designNames.size();
    // set number levels to 0 for display and print
    numberLevels = 0;
    firstBlanks.fill(' ',numberLevels+1);
    secondBlanks.fill(' ',numberLevels);
    subTitle = tr("   Case #");
    subTitle.append(firstBlanks);
    subTitle.append(tr("levels"));
    subTitle.append(secondBlanks);
    subTitle.append(tr("      zMean"));

    return subTitle;
}
QString HPDOptCases::nullableGetCasesText(int i, int j){
    QTableWidgetItem* item = caseSummaryResults->item(i,j);
    if(item) return item->text();
    return "";
}
QString HPDOptCases::getCasesText() {
    QString result;
    result = "      " + caseSummaryResults->horizontalHeaderItem(1)->text() +
             "                 " +
             caseSummaryResults->horizontalHeaderItem(3)->text()  + "\n";
    // subheader
    result = result + caseSummaryResults->item(0,1)->text()+
         "                      " + caseSummaryResults->item(0,3)->text() + "\n";
    for (int i = 1; caseSummaryResults->item(i,1); i++){
        result = result + nullableGetCasesText(i,1)+
             "                    " + nullableGetCasesText(i,3) + "\n";
    }
    return result;
}

QString HPDOptCases::removeLastNewLine(QString results) {
    QChar char1, char2, char3, char4, char5;
    int asize = results.size();
    int ii = asize -1;
    int noToChop = 1;
    bool done = false;
    char1 = results[asize - 1];
    char2 = results[asize - 2];
    char3 = results[asize - 3];
    char4 = results[asize - 4];
    char5 = results[asize - 5];

    while (ii > asize - 20 && !done){
        if (results[ii] == '\n'){
            results.chop(noToChop);
            done = true;
        } else {
            noToChop++;
        }
        ii--;
    }
    asize = results.size();
    char1 = results[asize - 1];
    char2 = results[asize - 2];
    char3 = results[asize - 3];
    char4 = results[asize - 4];
    char5 = results[asize - 5];
    return results;
}

void  HPDOptCases::setRunNumber() {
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

void HPDOptCases::reloadRunNumber() {
    QString aLine;
    QStringList theRunList;
    QString theRunNumber;
    QDir dir( homeDir.absoluteFilePath( projectName ) );
    QFile aFile( dir.absoluteFilePath( theRunFile ) );
    QFile aListFile( dir.absoluteFilePath( theRunListFile ) );

    if ( aListFile.exists() ) {
       if ( aListFile.open( QIODevice::ReadOnly ) ) {
            QTextStream input( &aListFile );

            aLine = input.readLine();

            theRunList = aLine.split( " " );

            aFile.close();

            int aNum = theRunList.last().toInt();

            theRunNumber = QString::number( aNum );
        }
    } else {
            theRunNumber = "1";
    }
    theCurrentRun  = theRunNumber;
    thePreviousRun = theRunNumber;
}
