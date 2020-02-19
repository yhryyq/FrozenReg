// copyright 2018 Variability Associates
#include <QtGui>
#include "VariabilityWizard.h"

#include "HPD_OW_NoWt/HPDOWNoWtOldProject.h"
#include "HPD_OW_NoWt/HPDOWNoWtResultsPage.h"

#include <QRegExp>
#include <QSyntaxHighlighter>
#include <QAbstractItemView>

extern HPDOWNoWtOldProjectPage *HPDOWNoWtOldProjectPagePtr;

HPDOWNoWtOldProjectPage::HPDOWNoWtOldProjectPage(QWidget *parent)
    : QWizardPage(parent)
{
    currentDir          = QDir::homePath();
    homeDir             = QDir::homePath();
    currentProjectName  = "";
    selectedProjectName = NULL;
    otherPage           = false;
    weightsFile         = "weights.txt";
    reportFile          = "Rpt2";  // points when OW

    createTitleTable();
    createProjectsTable();
    createOperationsTable();
    defineLayout();
}

void HPDOWNoWtOldProjectPage::initializePage(){

    fillTitleTable();
    fillProjectsTable();
    // show projects in order of most recent
    projectsTable->sortByColumn(3,Qt::DescendingOrder);
    projectsTable->selectRow(0);
    if ( projectsTable->rowCount() != 0 ){
       currentProjectName = projectsTable->item(0,1)->text();
     }
     // Change Cancel button text
     setButtonText(QWizard::CancelButton, "Exit");
}

void HPDOWNoWtOldProjectPage::defineLayout(){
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
    setTitle(tr("HPD_OW_Simpler Old Project"));
    setMinimumSize(aWidth,aHeight);
    resize(aWidth,aHeight);
}

int HPDOWNoWtOldProjectPage::nextId() const
{
   if ( ViewResultsRadioButton->isChecked() ) {
       if ( HPDOWNoWtOldProjectPagePtr->otherPage ){
           return VariabilityWizard::HPD_OW_NoWt_Plot_Display_Page;
       }
           return VariabilityWizard::HPD_OW_NoWt_Plot_Data_Page;
       }  else {
       return VariabilityWizard::HPD_OW_NoWt_OldProject_Page;
   }
   return VariabilityWizard::HPD_OW_NoWt_OldProject_Page;
}

bool HPDOWNoWtOldProjectPage::validatePage ()
{
    int theRow;
    QString projectDirName;
    QStringList projectVariables;

    if ( projectsTable->rowCount() != 0 ){
       currentProjectName = projectsTable->item(0,1)->text();
    } else {
        QMessageBox::warning(this, "", "There are no old projects of this tool type!");
        return false;
    }
    theRow = projectsTable->currentRow();
    currentProjectName = projectsTable->item(theRow,1)->text();
    QDir dir(homeDir.absoluteFilePath(currentProjectName));
    projectDirName = homeDir.absoluteFilePath(currentProjectName);
    getOptProjectNames();
    projectVariables = getVarNames( currentProjectName, optProjectNames[0]);
    if (projectVariables.size() == 2){
        otherPage = true;
    } else {
        otherPage = false;
    }
    if (DeleteAllRadioButton->isChecked()){
        deleteProject();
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
    dir.cd(projectDirName);
    QDir::setCurrent(projectDirName);
    return true;
}

void HPDOWNoWtOldProjectPage::createTitleTable()
{
    titleTable = new QTableWidget(2,2);  // Table with 2 rows and 2 columns
    titleTable->horizontalHeader()->hide();
    titleTable->verticalHeader()->hide();
    titleTable->setShowGrid(false);
}

void HPDOWNoWtOldProjectPage::fillTitleTable()
{
    QTableWidgetItem *dummyWidgetItem;
    QFont aFont;
    aFont.setItalic(true);

    QString existingProjectText = tr("Listed below are old projects  ");

    QTableWidgetItem *titleDescriptionItem;
    QTableWidgetItem *projectTypeItem;

    dummyWidgetItem = new QTableWidgetItem("");
    dummyWidgetItem->setFlags(Qt::NoItemFlags);
    titleTable->setItem(0, 0, dummyWidgetItem);
    dummyWidgetItem = new QTableWidgetItem("");
    dummyWidgetItem->setFlags(Qt::NoItemFlags);
    titleTable->setItem(1, 0, dummyWidgetItem);

    projectTypeItem  = new QTableWidgetItem;

    projectTypeItem->setText(existingProjectText );
    projectTypeItem->setTextColor(Qt::red);
    titleTable->setItem(0,1, projectTypeItem);

    titleDescriptionItem = new QTableWidgetItem;
    titleDescriptionItem->setFlags(0);  // clear all flags
    titleDescriptionItem->setTextColor(Qt::red);
    titleDescriptionItem->setBackgroundColor(Qt::cyan);
    titleDescriptionItem->setFont(aFont);

    titleDescriptionItem->setText(tr("CHOOSE an old project name.  Then SELECT an operation to perform on that project."));

    titleTable->setItem(1,1, titleDescriptionItem );
    titleTable->resizeColumnToContents(1);
}

void HPDOWNoWtOldProjectPage::createProjectsTable()
{
    projectsTable = new QTableWidget;  // one row per project
    projectsTable->horizontalHeader()->setDefaultSectionSize(90);
    projectsTable->setColumnCount(5);
    projectsTable->horizontalHeader()->setDefaultAlignment(Qt::AlignLeft);
    projectsTable->verticalHeader()->hide();
    projectsTable->setShowGrid(false);
    connect(projectsTable, SIGNAL(pressed (const QModelIndex &)), this, SLOT(rowSelected(const QModelIndex &)));
    connect(projectsTable->horizontalHeader(), SIGNAL(sectionClicked(int)), this, SLOT(on_sectionClicked(int)));
}

void HPDOWNoWtOldProjectPage::fillProjectsTable()
{
    QStringList dirs;
    QString dirName = "*";
    dirs = homeDir.entryList(QStringList(dirName),
                             QDir::Dirs | QDir::NoDotAndDotDot);
    dirs = findDirs(dirs);  // eliminates directories w/o weights.txt
                            // and with Rpt2.txt
    showDirs(dirs);
    projectsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
}

QStringList HPDOWNoWtOldProjectPage::findDirs(const QStringList &dirs)
{
    QStringList foundDirs;
    for (int i = 0; i < dirs.size(); ++i) {

        QDir dir(homeDir.absoluteFilePath(dirs[i]));
        QFile fileA(dir.absoluteFilePath(weightsFile));
        QFile fileB(dir.absoluteFilePath(reportFile));
        // Does directory have files named weights.txt ?
        // and does not have a file names Rpt2.txt?
        // If so, it is an OW No Weight Project
        if ( fileA.exists() && !fileB.exists() ){
            foundDirs << dirs[i];
        }
    }
    return foundDirs;
}

// Display projects of the chosen project type
void HPDOWNoWtOldProjectPage::showDirs(const QStringList &dirs)
{
    QString aName;
    QFileInfo fileInfo;
    QStringList labels;
    QTableWidgetItem *DirectionItem;
    int row;

    projectsTable->clear();
    labels << tr(" ") << tr("Name") << tr(" ") << tr("Date") << "";
    projectsTable->setHorizontalHeaderLabels(labels);
    DirectionItem = new QTableWidgetItem(tr("CLICK on \'Name\' to show projects in alphabetical order. CLICK on \'Date\' to show most recent projects first."));
    DirectionItem->setTextColor(Qt::red);
    DirectionItem->setBackgroundColor(Qt::cyan);
    projectsTable->setHorizontalHeaderItem(4,DirectionItem);
    for (int i = 0; i < dirs.size(); ++i) {
        QDir dir(homeDir.absoluteFilePath(dirs[i]));

        QTableWidgetItem *dirNameItem = new QTableWidgetItem(dirs[i]);

        QTableWidgetItem *dirDatesItem = new QTableWidgetItem();

        aName = dir.dirName();
        row = projectsTable->rowCount();
        projectsTable->insertRow(row);
        projectsTable->setItem(row, 1, dirNameItem);
        dirNameItem->setFlags(dirNameItem->flags() & ~Qt::ItemIsEditable);

        // treat this as the date for the run
           fileInfo = QFileInfo(homeDir.absoluteFilePath(dirs[i]));
           projectDate = fileInfo.lastModified();
           projectDateString = fileInfo.lastModified().toString("MMMM d yyyy");

           dirDatesItem->setData(0, projectDate);
           projectsTable->setItem(row, 3,  dirDatesItem);
           dirDatesItem->setFlags(dirDatesItem->flags() & ~Qt::ItemIsEditable);
     }
    // show projects in order of most recent
    projectsTable->resizeColumnsToContents();
}

void HPDOWNoWtOldProjectPage::createOperationsTable(){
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

void  HPDOWNoWtOldProjectPage::rowSelected(const QModelIndex &theIndex){
    int theItem = theIndex.row();
    QString aValue = projectsTable->item ( theItem, 1 )->text();
    currentProjectName = aValue;
}

// Deletes a project -- the directory and all files in the directory
// OW has subdirectories too
void HPDOWNoWtOldProjectPage::deleteProject(){
    if (currentProjectName != NULL){
        QDir dir(homeDir.absoluteFilePath(currentProjectName));

        QFileInfoList list = dir.entryInfoList();
        QFileInfo fileInfo;
        QString fileName;
        for (int i = 0; i < list.size(); ++i) {
          fileInfo = list.at(i);
          fileName = fileInfo.fileName();
          if (fileInfo.isDir()){
            QDir dir2(homeDir.absoluteFilePath(currentProjectName+"/" + fileName));
            QFileInfoList list2 = dir2.entryInfoList();
            QFileInfo fileInfo2;
            QString fileName2;
            for (int i = 0; i < list2.size(); ++i) {
                 fileInfo2 = list2.at(i);
                 fileName2 = fileInfo2.fileName();

                   QFile::remove(fileInfo2.filePath());
            }
            dir.rmdir(dir2.absolutePath());
          }
                QFile::remove(fileInfo.filePath());
       }
           dir.rmdir(dir.absolutePath());
    }
}

void HPDOWNoWtOldProjectPage::on_sectionClicked(int theCol){

    if ( theCol == 1){  // sort by name
        // show projects in alphabetic order
        projectsTable->sortByColumn(1,Qt::AscendingOrder);
        projectsTable->selectRow(0);
        currentProjectName = projectsTable->item(0,1)->text();
    }
    if ( theCol == 3 ){ // sort by date/time
        // show projects in order of most recent
        projectsTable->sortByColumn(3,Qt::DescendingOrder);
        projectsTable->selectRow(0);
        currentProjectName = projectsTable->item(0,1)->text();
    }
}

void HPDOWNoWtOldProjectPage::getOptProjectNames(){
    QDir dir(homeDir.absoluteFilePath(currentProjectName));
    QFile file(dir.absoluteFilePath("OWRP"));

    QString aLine;
    QStringList aSplit;
    bool opensOK;
    int  numberOptProjects;
    optProjectNames.clear();
    if (file.exists()){
        // target.dat has 3 numbers for the no target case
        // two numbers for the with target case
        opensOK = file.open(QIODevice::ReadOnly);
        if (opensOK){
           QTextStream input(&file);
           aLine = input.readLine();
           aSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
           numberOptProjects = aSplit[0].toInt();
           for (int i = 0; i< numberOptProjects; i++){
               aLine = input.readLine();
               aSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
               optProjectNames << aSplit[0];
           }
           file.close();
        }
    }
}

QStringList HPDOWNoWtOldProjectPage::getVarNames(QString OWProject, QString aProject)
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
