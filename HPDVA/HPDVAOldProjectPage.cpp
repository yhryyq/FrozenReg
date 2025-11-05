// copyright 2019 Variability Associates

#include <QtGui>
#include "VariabilityWizard.h"
#include "HPDVA/HPDVAToolsPage.h"
#include "HPDVA/HPDVAOldProjectPage.h"

#include <QRegExp>
#include <QSyntaxHighlighter>
#include <QAbstractItemView>

extern HPDVAToolsPage * HPDVAToolsPagePtr;
extern HPDVAOldProjectPage *HPDVAOldProjectPagePtr;
HPDVAOldProjectPage::HPDVAOldProjectPage(QWidget *parent)
    : QWizardPage(parent)
{
    projectTypes << "?" << "FRate" << "Sensit" << "MMT" << "Linz" << "dRSS" << "TAVA" << "Linear"
                 << "FRate-2";
    currentDir           = QDir::homePath();
    homeDir              = QDir::homePath();
    currentProjectName   = "";
    selectedProjectName  = nullptr;
    selectedNumberRuns   = nullptr;
    homeDir              = QDir::homePath();
    theOutFile           = "R000.out";
    theAnsFile           = "R000.ans";
    theStatementFile     = "R000.tmp";
    theConstraintsFile   = "R000.tp3";
    theRunFile           = "R000.run";   // has the number of runs
    theVariablesFile     = "R000.var";   // names of random variables
    theSelectedContribFile = "R000.CNTRB";
    theZOptionFile       = "UMDFL.opt";
    MMTNumfile           = "simul.num";
    theRunNumbersFile    = "RunNumbers.run";
     theSenseFile        = "R000.sense";
    createTitleTable();
    createProjectsTable();
    createOperationsTable();
    setButtonText(QWizard::CancelButton, "Exit");

    defineLayout();
}

void HPDVAOldProjectPage::initializePage() {
    if (HPDVAToolsPagePtr->getSensitBeforeState()){
        projectType = "Sensit";
    } else {
        projectType = HPDVAToolsPagePtr->getVAtoolsName();
    }
    fillTitleTable();
    fillProjectsTable();
    // show projects in order of most recent
    projectsTable->sortByColumn(3,Qt::DescendingOrder);
    projectsTable->selectRow(0);
    if ( projectsTable->rowCount() != 0 ){
       currentProjectName = projectsTable->item(0,1)->text();
       currentNumberRuns  = projectsTable->item(0,2)->text();
    }
}

void HPDVAOldProjectPage::defineLayout() {
    QVBoxLayout *layout = new QVBoxLayout;
    QScreen *screen = QGuiApplication::primaryScreen();
    QRect theDisplayRect = screen->availableGeometry();
    int theDisplayHeight = theDisplayRect.height();
    int theDisplayWidth = theDisplayRect.width();

    int aHeight;
    int aWidth;

    aHeight = (80*theDisplayHeight)/100; //int(0.80*theDisplayHeight);
    aWidth  = (85*theDisplayWidth)/100; //int(0.85*theDisplayWidth);
    layout->addWidget(titleTable, 1);
    layout->addWidget(projectsTable,4);
    layout->addWidget(operationsTable,1);

    setLayout(layout);
    setTitle(tr("HPD_VA Old Project"));
    setMinimumSize(aWidth,aHeight);
    resize(aWidth,aHeight);
}

void HPDVAOldProjectPage::reinit() {
    if (HPDVAToolsPagePtr->getSensitBeforeState()){
        projectType = "Sensit";
    } else {
        projectType = HPDVAToolsPagePtr->getVAtoolsName();
    }
    fillTitleTable();
    fillProjectsTable();
    // show projects in order of most recent
    projectsTable->sortByColumn(3,Qt::DescendingOrder);
    projectsTable->selectRow(0);
    if ( projectsTable->rowCount() != 0 ){
       currentProjectName = projectsTable->item(0,1)->text();
       currentNumberRuns  = projectsTable->item(0,2)->text();
    }
    projectsTable->resizeColumnsToContents();

    ViewResultsRadioButton->setChecked(true);
}

int HPDVAOldProjectPage::nextId() const {
    HPDVAOldProjectPagePtr->getToolSense();

    if (ViewResultsRadioButton->isChecked()){
       if (toolSense == "2"){
           // for High Contributor project
           return VariabilityWizard::HPD_VA_TAVAResults_Page;
       }else {
       return VariabilityWizard::HPD_VA_Results_Page;
       }
    }
    return VariabilityWizard::HPD_VA_OldProject_Page;
}

bool HPDVAOldProjectPage::validatePage () {
    int theRow;
    if ( projectsTable->rowCount() != 0 ){
       currentProjectName = projectsTable->item(0,1)->text();
       currentNumberRuns = projectsTable->item(0,2)->text();
    } else {
        QMessageBox::warning(this, "", "There are no old projects of this tool type!");
        return false;
    }

    theRow = projectsTable->currentRow();
    currentProjectName = projectsTable->item(theRow,1)->text();
    currentNumberRuns  = projectsTable->item(theRow,2)->text();

    if (DeleteAllRadioButton->isChecked()){
        deleteAllFiles();
        theRow = projectsTable->currentRow();
        projectsTable->removeRow(theRow);
        DeleteAllRadioButton->setChecked(false);
        reinit();
        return false;  // to stay on page
    }
     return true;
}

void HPDVAOldProjectPage::createTitleTable() {
    titleTable = new QTableWidget(2,2);  // Table with 2 rows and 2 columns
    titleTable->horizontalHeader()->hide();
    titleTable->verticalHeader()->hide();
    titleTable->setShowGrid(false);
}

void HPDVAOldProjectPage::fillTitleTable() {
    QFont aFont;
    aFont.setBold(true);
    aFont.setItalic(true);
    QTableWidgetItem *dummyWidgetItem; // for no select
    dummyWidgetItem = new QTableWidgetItem("");
    dummyWidgetItem->setFlags(Qt::NoItemFlags);
    titleTable->setItem(0,0, dummyWidgetItem);
    dummyWidgetItem = new QTableWidgetItem("");
    dummyWidgetItem->setFlags(Qt::NoItemFlags);
    titleTable->setItem(1,0, dummyWidgetItem);
    QString existingProjectText = tr("Listed below are old projects of type:  ");

    QTableWidgetItem *titleDescriptionItem;
    QTableWidgetItem *projectTypeItem;

    projectTypeItem  = new QTableWidgetItem;
    projectTypeItem->setText (existingProjectText  + projectType );
    projectTypeItem->setFlags(Qt::NoItemFlags);
    projectTypeItem->setTextColor(Qt::red);
    projectTypeItem->setFont( aFont );
    titleTable->setItem(0,1, projectTypeItem);

    titleDescriptionItem = new QTableWidgetItem;
    titleDescriptionItem->setFlags(Qt::NoItemFlags);  // clear all flags
    titleDescriptionItem->setTextColor(Qt::red);
    titleDescriptionItem->setBackgroundColor(Qt::cyan);
    titleDescriptionItem->setText(tr("CHOOSE an old project name.  Then SELECT an operation to perform on that project."));

    titleTable->setItem(1,1, titleDescriptionItem );
    titleTable->resizeColumnToContents(1);
}

void HPDVAOldProjectPage::createProjectsTable() {
    projectsTable = new QTableWidget;  // one row per project
    projectsTable->horizontalHeader()->setDefaultSectionSize(90);
    projectsTable->setColumnCount(5);
    projectsTable->horizontalHeader()->setDefaultAlignment(Qt::AlignLeft);
    projectsTable->verticalHeader()->hide();
    projectsTable->setShowGrid(false);
    connect(projectsTable, SIGNAL(pressed (const QModelIndex &)), this, SLOT(rowSelected(const QModelIndex &)));
    connect(projectsTable->horizontalHeader(), SIGNAL(sectionClicked(int)), this, SLOT(on_sectionClicked(int)));
}

void HPDVAOldProjectPage::fillProjectsTable() {
    QStringList dirs;
    QString dirName = "*";

    dirs = homeDir.entryList(QStringList(dirName),
                             QDir::Dirs | QDir::NoDotAndDotDot);
    dirs = findDirs(dirs);  // eliminates directories w/o R000.pe1
    showDirs(dirs, projectType);
    projectsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
}

QStringList HPDVAOldProjectPage::findDirs(const QStringList &dirs) {
    QStringList foundDirs;
    for (int i = 0; i < dirs.size(); ++i) {
        QDir dir(homeDir.absoluteFilePath(dirs[i]));
        QFile file(dir.absoluteFilePath("R000.pe1"));
        QFile uFile(dir.absoluteFilePath("UMDFL.opt"));

// Does directory have files named UMDFL.opt and R000.pe1?  If so, it is a Variablilty Analysis Project
        if ( uFile.exists() && file.exists()){
            foundDirs << dirs[i];
        }
    }
    return foundDirs;
}

// Display projects of the chosen project type
void HPDVAOldProjectPage::showDirs(const QStringList &dirs, const QString projectType) {
    QString aName;
    QFileInfo fileInfo;
    QStringList labels;
    QTableWidgetItem *DirectionItem;
    int row;

    projectsTable->clear();

    labels << tr(" ") << tr("Name") << tr("# Runs") << tr("Date") << "";
    projectsTable->setHorizontalHeaderLabels(labels);
    DirectionItem = new QTableWidgetItem(tr("CLICK on \'Name\' to show projects in alphabetical order. CLICK on \'Date\' to show most recent projects first."));
    DirectionItem->setFlags(Qt::NoItemFlags);
    DirectionItem->setTextColor(Qt::red);
    DirectionItem->setBackgroundColor(Qt::cyan);
    projectsTable->setHorizontalHeaderItem(4,DirectionItem);
    for (int i = 0; i < dirs.size(); ++i) {
        QDir dir(homeDir.absoluteFilePath(dirs[i]));
        QTableWidgetItem *dirNameItem = new QTableWidgetItem(dirs[i]);
        QString fileProjectType = findProjectType(dirs,i);

        if (fileProjectType == projectType){

           QString projectRuns = findProjectRuns(dirs,i);

           QTableWidgetItem *dirRunsItem = new QTableWidgetItem(projectRuns);
           QTableWidgetItem *dirDatesItem = new QTableWidgetItem();

           aName = dir.dirName();
           row = projectsTable->rowCount();
           projectsTable->insertRow(row);
           projectsTable->setItem(row, 1, dirNameItem);

           dirNameItem->setFlags(dirNameItem->flags() & ~Qt::ItemIsEditable);

           projectsTable->setItem(row, 2, dirRunsItem);
           dirRunsItem->setFlags(dirRunsItem->flags() & ~Qt::ItemIsEditable);

        // treat this as the date for the run
           fileInfo = QFileInfo(homeDir.absoluteFilePath(dirs[i]));
           projectDate = fileInfo.lastModified();
           projectDateString = fileInfo.lastModified().toString("MMMM d yyyy");

           dirDatesItem->setData(0, projectDate);
           projectsTable->setItem(row, 3,  dirDatesItem);
           dirDatesItem->setFlags(dirDatesItem->flags() & ~Qt::ItemIsEditable);
        }
    }

    // show projects in order of most recent

    projectsTable->resizeColumnsToContents();
}

QString HPDVAOldProjectPage::findProjectType(const QStringList &dirs, const int i) {
    QDir dir(homeDir.absoluteFilePath(dirs[i]));
    QFile inputFile(dir.absoluteFilePath("R000.pe1"));
    QFile inputFile2(dir.absoluteFilePath("R000.sense"));
    inputFile.open(QIODevice::ReadOnly);
    QTextStream in(&inputFile);
    int first, second, third, fourth, fifth;
    in >> first;
    in >> second;
    in >> third;  // seems to be the project type
    in >> fourth;
    in >> fifth;

    inputFile.close();
    // but Sensit has a TAVA number in pe1
    if (third == 6){
        // check if this is a Sensit project

        if (inputFile2.exists()){
            // sensit or sensit+tava
            inputFile2.open(QIODevice::ReadOnly);
            int senseNumber;
            QTextStream in2(&inputFile2);
            in2 >> senseNumber;
            switch (senseNumber){
            case 1: //only sensit
                   third = 2;
                   break;
            case 2:  // sensit +  //treat as tava
                   third = 6;
                   break;
            default: // sensit
                   third = 2;
                   break;
            }// switch
            inputFile2.close();

        } // Sensit
    }
    return projectTypes[third];
}

QString HPDVAOldProjectPage::findProjectRuns(const QStringList &dirs, const int i) {
    QDir dir(homeDir.absoluteFilePath(dirs[i]));
    QFile inputFile(dir.absoluteFilePath("R000.run"));
    inputFile.open(QIODevice::ReadOnly);
    QTextStream in(&inputFile);
    QString runs;
    in >> runs;  // the number of project runs
    inputFile.close();
    return runs;
}

void HPDVAOldProjectPage::createOperationsTable() {
    QTableWidgetItem *dummyWidgetItem; // for no select
    dummyWidgetItem = new QTableWidgetItem("");
    dummyWidgetItem->setFlags(Qt::NoItemFlags);
    titleTable->setItem(0,0, dummyWidgetItem);
    operationsTable = new QTableWidget(2,2);  // operationsTable has 2 rows and 2 columns
    operationsTable->setSelectionBehavior(QAbstractItemView::SelectItems);
    operationsTable->horizontalHeader()->hide();
    operationsTable->verticalHeader()->hide();
    operationsTable->setShowGrid(false);
    // create the radio buttons for the operations table
    ViewResultsRadioButton = new QRadioButton(tr("View Results  (This will allow Editing, Printing, Deleting a Run)"));
    ViewResultsRadioButton->setAutoFillBackground(true);
    ViewResultsRadioButton->setStyleSheet("background-color: rgb(255, 255, 255); color: rgb(255,0, 0)");
    ViewResultsRadioButton->setChecked(true);
    DeleteAllRadioButton = new QRadioButton(tr("Delete All Runs"));
    DeleteAllRadioButton->setAutoFillBackground(true);
    DeleteAllRadioButton->setStyleSheet("background-color: rgb(255, 255, 255); color: rgb(255,0, 0)");
    dummyWidgetItem = new QTableWidgetItem("");
    dummyWidgetItem->setFlags(Qt::NoItemFlags);
    operationsTable->setItem(0,0, dummyWidgetItem);
    dummyWidgetItem = new QTableWidgetItem("");
    dummyWidgetItem->setFlags(Qt::NoItemFlags);
    operationsTable->setItem(1,0, dummyWidgetItem);
    operationsTable->setCellWidget(0,1,ViewResultsRadioButton);
    operationsTable->setCellWidget(1,1,DeleteAllRadioButton);
    operationsTable->resizeColumnsToContents();
}

void  HPDVAOldProjectPage::rowSelected(const QModelIndex &theIndex) {
    int theItem = theIndex.row();
    QString aValue = projectsTable->item ( theItem, 1 )->text();
    QString runNumbers = projectsTable->item ( theItem, 2 )->text();
    currentProjectName = aValue;
    aValue = projectsTable->item ( theItem, 2)->text();
    currentNumberRuns = runNumbers;
}

// Deletes a project -- the directory and all files in the directory
void HPDVAOldProjectPage::deleteAllFiles() {
    if (currentProjectName != nullptr){
        QDir dir(homeDir.absoluteFilePath(currentProjectName));
        QDir DENdir(homeDir.absoluteFilePath("DEN"));
        QDir FCNdir(homeDir.absoluteFilePath("FCN"));

        // files in DEN directory with the currentProjectName.run or currentProjectNameHist.run
        // ending in .den or .DENA
        deleteCategory(DENdir, currentProjectName +  ".run", ".den");
        deleteCategory(DENdir, currentProjectName +  ".run", ".DENA");
        deleteCategory(DENdir, currentProjectName +  "Hist.run", ".den");
       // files in FCN directory with the currentProjectName.run  at the start and
       // ending in .txt
       deleteCategory(FCNdir, currentProjectName + ".run",".txt" );

        // Delete files in project, then project directory

        deleteCategory(dir,"","");

        dir.rmdir(dir.absolutePath());
    }
    // otherwise message to user that no project selected?
    // update the project display
}

// Deletes project files in specified directory with names beginning with
// the string in aStart and ending with the string in anEnd
void HPDVAOldProjectPage::deleteCategory(QDir aDir, QString aStart, QString anEnd) {

        QFileInfoList list = aDir.entryInfoList();
        QFileInfo fileInfo;
        QString fileName;
        for (int i = 0; i < list.size(); ++i) {
             fileInfo = list.at(i);
             fileName = fileInfo.fileName();
             if (aStart == ""  && anEnd == ""){
                 QFile::remove(fileInfo.filePath());
             } else if (fileName.startsWith(aStart) && fileName.endsWith(anEnd)){
                 QFile::remove(fileInfo.filePath());
             }

        }
}

void HPDVAOldProjectPage::on_sectionClicked(int theCol) {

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
        currentNumberRuns = projectsTable->item(0,2)->text();
    }
}

void  HPDVAOldProjectPage::getToolSense() {

    QDir dir(homeDir.absoluteFilePath(currentProjectName));
    QFile senseFile(dir.absoluteFilePath(theSenseFile));
    toolSense = "1";
    if (senseFile.exists()){
    if (senseFile.open(QIODevice::ReadOnly))
    {
      QTextStream input(&senseFile);
      QString aLine;

      aLine = input.readLine();
      senseFile.close();

      toolSense = aLine;
    }
    }
}
