// copyright 2019 Variability Associates

#include <QtGui>
#include "VariabilityWizard.h"
#include "HPDOpt/HPDOptToolsPage.h"
#include "HPDOpt/HPDOptOldProject.h"
#include "HPDOpt/HPDOptZMeanResults.h"

#include <QRegExp>
#include <QSyntaxHighlighter>
#include <QAbstractItemView>

extern HPDOptToolsPage * HPDOptToolsPagePtr;
extern HPDOptOldProjectPage *HPDOptOldProjectPtr;

HPDOptOldProjectPage::HPDOptOldProjectPage( QWidget *parent )
    : QWizardPage( parent )
{
    projectTypes << "?" << "Analytical" << "Lab Data";
    currentDir = QDir::homePath();
    homeDir = QDir::homePath();
    currentProjectName = "";
    selectedProjectName = nullptr;
    selectedNumberRuns  = nullptr;
    coefFile            = "Coef.file";  // indicates a CC project
    coef1File           = "Coef1.file";
    coef2File           = "Coef2.file";
    theRunFile          = "R000.run";   // has the number of runs
    theRunNumbersFile   = "RunNumbers.run";
    analyticalFile      = "option_a.dat";  // for FF analytical project
    labFile             = "option_l.dat";  // for FF lab project or CC project (analytical or lab)
    TAVANameFile        = "two.file";
    targetDataFile      = "target.dat";
    withTarget          = false;
    createTitleTable();
    createProjectsTable();
    createOperationsTable();

    defineLayout();
}

void HPDOptOldProjectPage::initializePage(){
    HPDOptToolsPagePtr->setStartState(false);
    OptToolsName = HPDOptToolsPagePtr->getOptToolsName();

    fillTitleTable();
    fillProjectsTable();
    // show projects in order of most recent
    projectsTable->sortByColumn(3,Qt::DescendingOrder);
    projectsTable->selectRow(0);
    if ( projectsTable->rowCount() != 0 ){
         currentProjectName = projectsTable->item(0,1)->text();
         currentNumberRuns  = projectsTable->item(0,2)->text();
    }
    // Change Cancel button text
    setButtonText(QWizard::CancelButton, "Exit");

}

void HPDOptOldProjectPage::defineLayout() {
    QVBoxLayout *layout = new QVBoxLayout;
    QScreen *screen = QGuiApplication::primaryScreen();
    QRect theDisplayRect = screen->availableGeometry();
    int theDisplayHeight = theDisplayRect.height();
    int theDisplayWidth  = theDisplayRect.width();

    int aHeight;
    int aWidth;

    aHeight = (80*theDisplayHeight)/100; //int(0.80*theDisplayHeight);
    aWidth  = (85*theDisplayWidth)/100; //int(0.85*theDisplayWidth);

    layout->addWidget(titleTable, 1);
    layout->addWidget(projectsTable,4);
    layout->addWidget(operationsTable,1);

    setLayout(layout);

    setTitle(tr("HPD_Opt Old Project"));

    setMinimumSize(aWidth, aHeight);
    resize(aWidth, aHeight);
}

int HPDOptOldProjectPage::nextId() const {
   if (ViewResultsRadioButton->isChecked() ) {
       if(withTarget){
           return VariabilityWizard::HPD_Opt_ZMeanResults_Page;
       }
       return VariabilityWizard::HPD_Opt_Cases_Page;
    }
    return VariabilityWizard::HPD_Opt_OldProject_Page;
}

bool HPDOptOldProjectPage::validatePage () {
    int theRow;
    bool opensOK;
    QString aLine;
    QStringList aSplit;

    if ( projectsTable->rowCount() != 0 ){
         currentProjectName = projectsTable->item(0,1)->text();
         currentNumberRuns  = projectsTable->item(0,2)->text();
    } else {
         QMessageBox::warning(this, "", "There are no old projects of this tool type!");

        return false;
    }
    theRow = projectsTable->currentRow();
    currentProjectName = projectsTable->item(theRow,1)->text();
    currentNumberRuns  = projectsTable->item(theRow,2)->text();

    QDir dir(homeDir.absoluteFilePath(currentProjectName));
    QFile file(dir.absoluteFilePath(analyticalFile));
    QFile uFile(dir.absoluteFilePath(labFile));
    QFile tFile(dir.absoluteFilePath(TAVANameFile));
    analytical = true;
    if (tFile.exists()){
        opensOK = tFile.open(QIODevice::ReadOnly);
        QTextStream input(&tFile);
        TAVANames = input.readLine();
        tFile.close();
    }
    if (OptToolsName == "FF"){
    if (file.exists()){
        // analytical has 5 numbers
        opensOK = file.open(QIODevice::ReadOnly);

        if (opensOK){
           QTextStream input(&file);
           aLine = input.readLine();
           aSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
           // element 0 is the tool, always "1" for now
           theToolNumber = aSplit[0];
           // element 1 is the analytical, always "1" for now
           typeNumber = aSplit[1];
           // element 2 is always "1"
           // element 3 is "1" for no z target to start
           //              "2" for z target
           zTargetNumber = aSplit[3];
           withTarget = (zTargetNumber == "2") ;
           // element 4 is "1" for more computation, "2" for less
           computationMethod = aSplit[4];
           analytical = true;
         }
         file.close();
    }

    if (uFile.exists()){
        opensOK = uFile.open(QIODevice::ReadOnly);

        if (opensOK){
           QTextStream input(&uFile);
           aLine = input.readLine();
           aSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);

           // element 0 is the tool, always 1 for now
            theToolNumber = aSplit[0];
            // element 1 is the z type number
            typeNumber = aSplit[1];
           //  element 2 is "1" for no z target to start
           //               "2" for z target range
           zTargetNumber = aSplit[2];
           withTarget = (zTargetNumber == "2") ;

           // element 3 is always "1"
           // element 5 is "1" for more computation, "2" for less
           computationMethod = aSplit[5];

           analytical = false;
         }
         uFile.close();
    }
    }
    if (OptToolsName == "CC"){
       if (uFile.exists()){  //lab file, but for cc also for analytical
           opensOK = uFile.open(QIODevice::ReadOnly);

           if (opensOK){
              QTextStream input(&uFile);
              aLine = input.readLine();
              aSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);

              // element 0 is the tool, always 1 for now
               theToolNumber = aSplit[0];
               // element 1 is the z type number
               typeNumber = aSplit[1];

              if (typeNumber == "1") {
                  analytical = true;
              } else {
                 analytical = false;
              }
              //  element 5 is "1" for no z target to start
              //               "2" for with z target range
              zTargetNumber = aSplit[5];
              withTarget = (zTargetNumber == "2") ;

            }
            uFile.close();
       }
     }
    // set target data
    findTargetData();
    if (DeleteAllRadioButton->isChecked()){

        deleteAllFiles();
        theRow = projectsTable->currentRow();
        projectsTable->removeRow(theRow);
        DeleteAllRadioButton->setAutoExclusive(false);
        DeleteAllRadioButton->setChecked(false);
        DeleteAllRadioButton->setAutoExclusive(true);
        ViewResultsRadioButton->setAutoExclusive(false);
        ViewResultsRadioButton->setChecked(true);
        ViewResultsRadioButton->setAutoExclusive(true);
        return false;  // to stay on same page
    }
    return true;
}

void HPDOptOldProjectPage::createTitleTable() {
    titleTable = new QTableWidget(2,2);  // Table with 2 rows and 2 columns
    titleTable->horizontalHeader()->hide();
    titleTable->verticalHeader()->hide();
    titleTable->setShowGrid(false);
}

void HPDOptOldProjectPage::fillTitleTable() {
    QTableWidgetItem *dummyWidgetItem;
    QFont aFont;
    aFont.setItalic(true);

    //set items with no select in column 0
    dummyWidgetItem = new QTableWidgetItem("");
    dummyWidgetItem->setFlags(Qt::NoItemFlags);
    titleTable->setItem(0, 0, dummyWidgetItem);
    dummyWidgetItem = new QTableWidgetItem("");
    dummyWidgetItem->setFlags(Qt::NoItemFlags);
    titleTable->setItem(1, 0, dummyWidgetItem);

    QString existingProjectText = tr("Listed below are old projects of type:  ") + OptToolsName;

    QTableWidgetItem *titleDescriptionItem;
    QTableWidgetItem *projectTypeItem;

    projectTypeItem  = new QTableWidgetItem;
    projectTypeItem->setText(existingProjectText );
    projectTypeItem->setFlags(Qt::NoItemFlags);
    projectTypeItem->setTextColor(Qt::red);
    titleTable->setItem(0,1, projectTypeItem);

    titleDescriptionItem = new QTableWidgetItem;
    titleDescriptionItem->setFlags(nullptr);  // clear all flags
    titleDescriptionItem->setTextColor(Qt::red);
    titleDescriptionItem->setBackgroundColor(Qt::cyan);
    titleDescriptionItem->setFont(aFont);
    titleDescriptionItem->setText(tr("CHOOSE an old project name.  Then SELECT an operation to perform on that project."));

    titleTable->setItem(1,1, titleDescriptionItem );
    titleTable->resizeColumnToContents(1);
}

void HPDOptOldProjectPage::createProjectsTable() {
    projectsTable = new QTableWidget;  // one row per project
    projectsTable->horizontalHeader()->setDefaultSectionSize(90);
    projectsTable->setColumnCount(5);
    projectsTable->horizontalHeader()->setDefaultAlignment(Qt::AlignLeft);
    projectsTable->verticalHeader()->hide();
    projectsTable->setShowGrid(false);
    connect(projectsTable, SIGNAL(pressed (const QModelIndex &)), this, SLOT(rowSelected(const QModelIndex &)));
    connect(projectsTable->horizontalHeader(), SIGNAL(sectionClicked(int)), this, SLOT(on_sectionClicked(int)));
}

void HPDOptOldProjectPage::fillProjectsTable() {
    QStringList dirs;
    QString dirName = "*";

    dirs = homeDir.entryList(QStringList(dirName),
                             QDir::Dirs | QDir::NoDotAndDotDot);
    dirs = findDirs(dirs);  // eliminates directories w/o option_a.dat or option_l.dat
                            // and if CC, must have Coef.file
    showDirs(dirs);
    projectsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
}

QStringList HPDOptOldProjectPage::findDirs(const QStringList &dirs) {
    QStringList foundDirs;

    for (int i = 0; i < dirs.size(); ++i) {

        QDir dir(homeDir.absoluteFilePath(dirs[i]));
        QFile file(dir.absoluteFilePath(analyticalFile));
        QFile uFile(dir.absoluteFilePath(labFile));
        QFile ccFile(dir.absoluteFilePath(coefFile));
        QFile cc1File(dir.absoluteFilePath(coef1File));
        bool  ccExists;

// Does directory have files named option_a.dat or option_l.dat ?  If so, it is an Optimization Project
        if ( uFile.exists() || file.exists()){
            ccExists = ccFile.exists() || cc1File.exists();
            if (OptToolsName == "FF"  && !ccExists){
               foundDirs << dirs[i];
            }
            if (OptToolsName == "CC" && ccExists){
               foundDirs << dirs[i];
            }
        }
    }
    return foundDirs;
}

// Display projects of the chosen project type
void HPDOptOldProjectPage::showDirs(const QStringList &dirs) {
    QString aName;
    QFileInfo fileInfo;
    QStringList labels;
    QTableWidgetItem *DirectionItem;
    int row;

    projectsTable->clear();

    labels << tr(" ") << tr("Name") << tr("# Runs") << tr("Date") << "";
    projectsTable->setHorizontalHeaderLabels(labels);
    DirectionItem = new QTableWidgetItem(tr("CLICK on \'Name\' to show projects in alphabetical order. CLICK on \'Date\' to show most recent projects first."));
    DirectionItem->setTextColor(Qt::red);
    DirectionItem->setBackgroundColor(Qt::cyan);
    projectsTable->setHorizontalHeaderItem(4,DirectionItem);
    for (int i = 0; i < dirs.size(); ++i) {
        QDir dir(homeDir.absoluteFilePath(dirs[i]));

        QTableWidgetItem *dirNameItem = new QTableWidgetItem(dirs[i]);

        QString fileProjectType = findProjectType(dirs,i);

        if (fileProjectType != ""){

          QString projectRuns = findProjectRuns(dirs,i);

          QTableWidgetItem *dirRunsItem = new QTableWidgetItem(projectRuns);

          QTableWidgetItem *dirDatesItem = new QTableWidgetItem();

           aName = dir.dirName();
           row = projectsTable->rowCount();
           projectsTable->insertRow(row);
           projectsTable->setItem(row, 1, dirNameItem);

           projectsTable->setItem(row, 2, dirRunsItem);

        // treat this as the date for the run
           fileInfo = QFileInfo(homeDir.absoluteFilePath(dirs[i]));
           projectDate = fileInfo.lastModified();
           projectDateString = fileInfo.lastModified().toString("MMMM d yyyy");

           dirDatesItem->setData(0, projectDate);
           projectsTable->setItem(row, 3,  dirDatesItem);
        }
    }

    // show projects in order of most recent
    projectsTable->resizeColumnsToContents();
}

QString HPDOptOldProjectPage::findProjectType(const QStringList &dirs, const int i) {
    QDir dir(homeDir.absoluteFilePath(dirs[i]));
    QFile inputFileAnalytical(dir.absoluteFilePath(analyticalFile));
    QFile inputFileLab(dir.absoluteFilePath(labFile));

    projectType = "";
    if (inputFileAnalytical.exists()){
        projectType = "Analytical";
    }
    if (inputFileLab.exists()){
        projectType = "Lab Data";
    }

    return projectType;
}

void HPDOptOldProjectPage::createOperationsTable() {
     QTableWidgetItem *dummyWidgetItem;
     operationsTable = new QTableWidget(2,2);  // operationsTable has 2 rows and 2 columns
     operationsTable->setSelectionBehavior(QAbstractItemView::SelectItems);
     operationsTable->horizontalHeader()->hide();
     operationsTable->verticalHeader()->hide();
     operationsTable->setShowGrid(false);
     //set items with no select in column 0
     dummyWidgetItem = new QTableWidgetItem("");
     dummyWidgetItem->setFlags(Qt::NoItemFlags);
     operationsTable->setItem(0, 0, dummyWidgetItem);
     dummyWidgetItem = new QTableWidgetItem("");
     dummyWidgetItem->setFlags(Qt::NoItemFlags);
     operationsTable->setItem(1, 0, dummyWidgetItem);

     // create the radio buttons for the operations table
     ViewResultsRadioButton = new QRadioButton(tr("View Results  (This will allow Editing or Printing)"));
     ViewResultsRadioButton->setAutoFillBackground(true);
     ViewResultsRadioButton->setStyleSheet("background-color: rgb(255, 255, 255); color: rgb(255,0, 0)");
     ViewResultsRadioButton->setChecked(true);
     DeleteAllRadioButton = new QRadioButton(tr("Delete Project"));
     DeleteAllRadioButton->setAutoFillBackground(true);
     DeleteAllRadioButton->setStyleSheet("background-color: rgb(255, 255, 255); color: rgb(255,0, 0)");

     operationsTable->setCellWidget(0,1,ViewResultsRadioButton);
     operationsTable->setCellWidget(1,1,DeleteAllRadioButton);
     operationsTable->resizeColumnsToContents();
}

void  HPDOptOldProjectPage::rowSelected(const QModelIndex &theIndex) {
    int theItem = theIndex.row();
    QString aValue = projectsTable->item ( theItem, 1 )->text();
    QString runNumbers = projectsTable->item ( theItem, 2 )->text();

    currentNumberRuns = runNumbers;
    currentProjectName = aValue;
}

// Deletes a project -- the directory and all files in the directory
void HPDOptOldProjectPage::deleteAllFiles() {
    if (currentProjectName != nullptr){
    QDir dir(homeDir.absoluteFilePath(currentProjectName));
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
    // otherwise message to user that no project selected?
    // update the project display
}

void HPDOptOldProjectPage::on_sectionClicked(int theCol) {

    if ( theCol == 1){  // sort by name

        // show projects in alphabetic order
        projectsTable->sortByColumn(1,Qt::AscendingOrder);

        projectsTable->selectRow(0);
        currentProjectName = projectsTable->item(0,1)->text();
        currentNumberRuns = projectsTable->item(0,2)->text();
    }
    if ( theCol == 3 ){ // sort by date/time

        // show projects in order of most recent
        projectsTable->sortByColumn(3,Qt::DescendingOrder);
        projectsTable->selectRow(0);

        currentProjectName = projectsTable->item(0,1)->text();
        currentNumberRuns  = projectsTable->item(0,2)->text();
    }
}

QString HPDOptOldProjectPage::getDisplayNames() {
   QString displayNames;
   QString Spaces = QString(QChar::Nbsp) +
           QString(QChar::Nbsp) +
           QString(QChar::Nbsp) +
           QString(QChar::Nbsp);
   QStringList aSplit;
   int  anIndex;
   displayNames  = TAVANames;
   anIndex = displayNames.indexOf(" ");
   if (anIndex > 0){
       // Have two names, need to split
       // and add in spaces
       aSplit = displayNames.split(QRegExp("\\s+"),QString::SkipEmptyParts);
       displayNames = aSplit[0] + Spaces + aSplit[1];
   }
   return displayNames;
}

void HPDOptOldProjectPage::findTargetData() {
    QString lastRun = getLastRun();
    QDir dir(homeDir.absoluteFilePath(currentProjectName));
    QFile file(dir.absoluteFilePath(targetDataFile + ".run" + lastRun));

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
           if (zTargetNumber == "1"){  //no target case
               withTarget = false;
           // element 0 is the target case , "1" through "4"
           if (aSplit[0] == "1"  || aSplit[0] == "2"){
               theTargetType = aSplit[0];
               ZLow = aSplit[1];
               ZHigh = aSplit[2];
           }
           if (aSplit[0] == "3" || aSplit[0] == "4") {
               theTargetType = aSplit[0];
               ZMid = aSplit[1];
               ZDelta = aSplit[2];
               ZLow = QString::number( (ZMid.toDouble() - ZDelta.toDouble()));
               ZHigh = QString::number( (ZMid.toDouble() + ZDelta.toDouble()));
           }
           } else {
               // with target case
               withTarget = true;

               theTargetType = "4";
               ZMid = aSplit[0];
               ZDelta = aSplit[1];
               ZLow = QString::number( (ZMid.toDouble() - ZDelta.toDouble()));
               ZHigh = QString::number( (ZMid.toDouble() + ZDelta.toDouble()));
           }
        }
    }
}

QString HPDOptOldProjectPage::findProjectRuns(const QStringList &dirs, const int i) {
    QDir dir(homeDir.absoluteFilePath(dirs[i]));
    QFile inputFile(dir.absoluteFilePath("R000.run"));
    inputFile.open(QIODevice::ReadOnly);
    QTextStream in(&inputFile);
    QString runs;
    in >> runs;  // the number of project runs
    inputFile.close();
    return runs;
}

QString  HPDOptOldProjectPage::getLastRun() {
    QString aLine;
    QStringList theRunList;
    QString theLastRun;
    QDir dir( homeDir.absoluteFilePath( currentProjectName ) );
    QFile aListFile( dir.absoluteFilePath( "R000.runs" ) );

    // if the run file exists, find the last run
    if ( aListFile.exists() ){
        if ( aListFile.open( QIODevice::ReadOnly ) ) {
           QTextStream input( &aListFile );

           aLine = input.readLine();

           theRunList = aLine.split( " " );
           aListFile.close();
        }
        theLastRun = theRunList.last();
     } else {
        theLastRun = "";
     }
     return theLastRun;
}
