// copyright 2019 Variability Associates
#include <QtGui>
#include "VariabilityWizard.h"

#include "HPDM/HPDMOldProject.h"
#include "HPDM/HPDMToolsPage.h"
#include "HPDM/HPDMResultsDialog.h"

#include <QRegExp>
#include <QSyntaxHighlighter>
#include <QAbstractItemView>

extern HPDMToolsPage *HPDMToolsPagePtr;
extern HPDMOldProject *HPDMOldProjectPtr;

HPDMOldProject::HPDMOldProject(QWidget *parent)
    : QWizardPage(parent)
{
    currentDir = QDir::homePath();
    homeDir    = QDir::homePath();
    currentProjectName  = "";
    selectedProjectName = nullptr;

    theOptDataFile   = "opt.dat";
    theChoiceFile    = "choice.dat";
    toolNumberFile   = "toolNumber.dat";
    createTitleTable();
    createProjectsTable();
    createOperationsTable();

    defineLayout();
}

void HPDMOldProject::initializePage(){
    theToolNumber= HPDMToolsPagePtr->getToolNumber();
    if ( HPDMToolsPagePtr->getProjectState() == HPDMToolsPagePtr->testNewState()){
        // new project -- used to display sensit projects for formula generation
        windowTitle = tr("HPD_M Old Sensit Projects");
        projectName = HPDMToolsPagePtr->getProjectName();
        operationsTable->clearContents();

        fillSensitTitle();
        fillSensitProjects();
    } else {
       // old projects
       windowTitle = tr("HPD_M Old Project");
       fillTitleTable();
       fillProjectsTable();
    }
    // show projects in order of most recent
    projectsTable->sortByColumn(3,Qt::DescendingOrder);
    projectsTable->selectRow(0);
    if ( projectsTable->rowCount() != 0 ){
       currentProjectName = projectsTable->item(0,1)->text();
    }
    // Change Cancel button text
    // no back button, and use  Cancel
    QList<QWizard::WizardButton> buttonlayout;
    buttonlayout << QWizard::Stretch  << QWizard::NextButton
                 << QWizard::CancelButton ;
    wizard()->setButtonLayout(buttonlayout);
    setButtonText(QWizard::CancelButton, "Exit");

}

void HPDMOldProject::defineLayout(){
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
    setTitle(windowTitle);
 //   setMinimumSize(1200, 600);
    setMinimumSize(aWidth,aHeight);
    resize(aWidth,aHeight);
}

int HPDMOldProject::nextId() const
{
    if ( HPDMToolsPagePtr->getProjectState()!= HPDMToolsPagePtr->testNewState()){

      if (ViewResultsRadioButton->isChecked() && theToolNumber == "2")
       return VariabilityWizard::HPD_M_Plots_Page ;

      if (ViewResultsRadioButton->isChecked() && theToolNumber == "3")
       return VariabilityWizard::HPD_M_zData_Sub_Page ;

    }

   return VariabilityWizard::HPD_M_OldProject_Page;
}

bool HPDMOldProject::validatePage ()
{
    int theRow;
    int ret;

    QString projectDirName;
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
    if ( HPDMToolsPagePtr->getProjectState() == HPDMToolsPagePtr->testNewState()){
        // write the name of the sensit project name in fdir.txt
        HPDMToolsPagePtr->writeSingleLineFile("fdir.txt", currentProjectName, projectName);
//      compile the Sensit R000.f with zsimu2 to produce zdata.exe
        compileAndLink();
        // run the generated program to generate coefficients in Y000.file
        executeFit();
        // then run zsumu which generates the formula in Z000.file
        // copy the file with the subprogram file name and the z formula
        // from the Sensit project to this project
        copyFiles();
        // and copy result to MF
        // display result in dialog
        HPDMResultsDialog resultsDialog(this);
        ret = resultsDialog.exec();
        ret++;  // just for compiler
        return true;
    }
    if (DeleteAllRadioButton->isChecked()){
        deleteProject();
        theRow = projectsTable->currentRow();
        projectsTable->removeRow(theRow);
        DeleteAllRadioButton->setChecked(false);
        ViewResultsRadioButton->setChecked(true);
        if ( projectsTable->rowCount() != 0 ){
           currentProjectName = projectsTable->item(0,1)->text();
        } else {
            QMessageBox::warning(this, "", "There are no old projects of this tool type!");
            return false;
        }

        theRow = 0;
        projectsTable->selectRow(0);
    //    projectsTable->setCurrentItem( currentRow();
        currentProjectName = projectsTable->item(theRow,1)->text();
        return false;  // to stay on same page
    }
    dir.cd(projectDirName);
    QDir::setCurrent(projectDirName);

    return true;
}

void HPDMOldProject::createTitleTable()
{
    titleTable = new QTableWidget(2,2);  // Table with 2 rows and 2 columns
    titleTable->horizontalHeader()->hide();
    titleTable->verticalHeader()->hide();
    titleTable->setShowGrid(false);
}

void HPDMOldProject::fillTitleTable()
{
    QFont aFont;
    aFont.setItalic(true);
    QTableWidgetItem *dummyWidgetItem;
    QString existingProjectText = tr("Listed below are old projects  ");
    QTableWidgetItem *titleDescriptionItem;
    QTableWidgetItem *projectTypeItem;

    for (int i = 0; i <= 1; i++){
        for (int j= 0; j <= 1; j++){
          dummyWidgetItem = new QTableWidgetItem("");
          dummyWidgetItem->setFlags(Qt::NoItemFlags);
          titleTable->setItem(j, i, dummyWidgetItem);
        }
    }

    projectTypeItem  = new QTableWidgetItem;
    projectTypeItem->setFlags(Qt::NoItemFlags);
    projectTypeItem->setText(existingProjectText );
    projectTypeItem->setTextColor(Qt::red);
    titleTable->setItem(0,1, projectTypeItem);

    titleDescriptionItem = new QTableWidgetItem;
    titleDescriptionItem->setFlags(Qt::NoItemFlags);
    titleDescriptionItem->setTextColor(Qt::red);
    titleDescriptionItem->setBackgroundColor(Qt::cyan);
    titleDescriptionItem->setFont(aFont);
    titleDescriptionItem->setText(tr("CHOOSE an old project name.  Then SELECT an operation to perform on that project."));

    titleTable->setItem(1,1, titleDescriptionItem );

    titleTable->resizeColumnToContents(1);
}

void HPDMOldProject::fillSensitTitle()
{
    QFont aFont;
    aFont.setItalic(true);

    QString existingProjectText = tr("Listed below are old Sensit projects that use a subprogram  ");
    QTableWidgetItem *dummyWidgetItem;
    QTableWidgetItem *titleDescriptionItem;
    QTableWidgetItem *projectTypeItem;

    for (int i = 0; i <= 1; i++){
        for (int j= 0; j <= 1; j++){
          dummyWidgetItem = new QTableWidgetItem("");
          dummyWidgetItem->setFlags(Qt::NoItemFlags);
          titleTable->setItem(j, i, dummyWidgetItem);
        }
    }
    projectTypeItem  = new QTableWidgetItem;
    projectTypeItem->setFlags(Qt::NoItemFlags);
    projectTypeItem->setText(existingProjectText );
    projectTypeItem->setTextColor(Qt::red);
    titleTable->setItem(0,1, projectTypeItem);

    titleDescriptionItem = new QTableWidgetItem;
    titleDescriptionItem->setFlags(Qt::NoItemFlags);
    titleDescriptionItem->setTextColor(Qt::red);
    titleDescriptionItem->setBackgroundColor(Qt::cyan);
    titleDescriptionItem->setFont(aFont);

    titleDescriptionItem->setText(tr("CHOOSE an old Sensit project name.  "));

    titleTable->setItem(1,1, titleDescriptionItem );

    titleTable->resizeColumnToContents(1);
}

void HPDMOldProject::createProjectsTable()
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

void HPDMOldProject::fillProjectsTable()
{
    QStringList dirs;
    QString dirName = "*";
    dirs = homeDir.entryList(QStringList(dirName),
                             QDir::Dirs | QDir::NoDotAndDotDot);
    dirs = findDirs(dirs);  // eliminates directories w/o opt.dat
    showDirs(dirs);
    projectsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
}

void HPDMOldProject::fillSensitProjects()
{
    QStringList dirs;
    QString dirName = "*";
    dirs = homeDir.entryList(QStringList(dirName),
                             QDir::Dirs | QDir::NoDotAndDotDot);
    dirs = findSensitDirs(dirs);  // eliminates directories w/o sub.sense
    showDirs(dirs);
    projectsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
}

QStringList HPDMOldProject::findSensitDirs(const QStringList &dirs)
{
    QStringList foundDirs;
    for (int i = 0; i < dirs.size(); ++i) {
        QDir dir(homeDir.absoluteFilePath(dirs[i]));
        QFile file(dir.absoluteFilePath("R000.pe1"));
        QFile uFile(dir.absoluteFilePath("UMDFL.opt"));
        QFile wFile(dir.absoluteFilePath("sense.sub"));

// Does directory have files named UMDFL.opt and R000.pe1 and sense.sub?  If so, it is a Variablilty Analysis Project
        if ( uFile.exists() && file.exists() && wFile.exists() ){
            foundDirs << dirs[i];
        }
    }
    return foundDirs;
}

QStringList HPDMOldProject::findDirs(const QStringList &dirs)
{
    QStringList foundDirs;
    QString aLine;
    QStringList aSplit;
    QString choiceNumber;

    for (int i = 0; i < dirs.size(); ++i) {
        QDir dir(homeDir.absoluteFilePath(dirs[i]));
        QFile aFile(dir.absoluteFilePath(toolNumberFile));

        // Does directory have files named toolNumber.dat  If so, it is an M Project
        if ( aFile.exists()){
            // and reading the file, does the toolNumber match
            // the chosen tool
            aFile.open(QIODevice::ReadOnly);
            QTextStream input(&aFile);
            aLine = input.readLine();
            aSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
            choiceNumber = aSplit[0];
            if (choiceNumber == theToolNumber)
                foundDirs << dirs[i];
            aFile.close();
        }
    }
    return foundDirs;
}

// Display projects of the chosen project type
void HPDMOldProject::showDirs(const QStringList &dirs)
{
    QString aName;
    QFileInfo fileInfo;
    QStringList labels;
    QTableWidgetItem *DirectionItem;
    int row;

    projectsTable->clear();

    labels << tr(" ") << tr("Name")  << tr(" ") << tr("Date") << "";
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

void HPDMOldProject::createOperationsTable(){

     operationsTable = new QTableWidget(2,4);  // operationsTable has 2 rows and 2 columns
     operationsTable->setSelectionBehavior(QAbstractItemView::SelectItems);
     operationsTable->horizontalHeader()->hide();
     operationsTable->verticalHeader()->hide();
     operationsTable->setShowGrid(false);
     // create the radio buttons for the operations table
     ViewResultsRadioButton = new QRadioButton(tr("View Results"));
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

void  HPDMOldProject::rowSelected(const QModelIndex &theIndex){
    int theItem = theIndex.row();
    QString aValue = projectsTable->item ( theItem, 1 )->text();
    currentProjectName = aValue;
}

// Deletes a project -- the directory and all files in the directory
void HPDMOldProject::deleteProject(){
    if (currentProjectName != NULL){
    QDir dir(homeDir.absoluteFilePath(currentProjectName));
    QFileInfoList list = dir.entryInfoList();
    QFileInfo fileInfo;
    QString fileName;

    // for top of project
   for (int i = 0; i < list.size(); ++i) {
        fileInfo = list.at(i);
        fileName = fileInfo.fileName();
        QFile::remove(fileInfo.filePath());
   }
  dir.rmdir(dir.absolutePath());
  }
}

void HPDMOldProject::on_sectionClicked(int theCol){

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

void HPDMOldProject::compileAndLink(){
  // QString someFortranSource = QCoreApplication::applicationDirPath() + "/HPDM/Fortran/CompiledTools/Sources/";
   QString theCompiledTools  = QCoreApplication::applicationDirPath() + "/HPDM/Fortran/CompiledTools/Objects/";
   QString iFort = "ifort -mcmodel=medium -diag-file=errorfile.txt  -O -o ";
   QString prog;
   int len;
   QString theExeName = "~/" + projectName + "/zdata.exe";
   QString theFortranName = "~/" + currentProjectName + "/R000.f";
   QString theFortranMain = theCompiledTools + "zsimu2.o";

   prog = iFort + theExeName + " " + theFortranMain + " " + theFortranName ;

   // compile and link
   len = executeCommand(prog, projectName);
   if (len != 0){
    // display error, and return to page
   }
}

void HPDMOldProject::executeFit(){
  // QString someFortranSource = QCoreApplication::applicationDirPath() + "/HPDM/Fortran/CompiledTools/Sources/";
   QString theCompiledTools  = QCoreApplication::applicationDirPath() + "/HPDM/Fortran/CompiledTools/Objects/";
   QString prog;
   int len;
   QString theExeName = "~/" + projectName + "/zdata.exe";
   QString theTmpName = "~/" + currentProjectName + "/tmp.dat";
   QString theFortranData =  "~/" + currentProjectName  + "/R000.var";

   QString anotherExe = theCompiledTools + "/zsimu";
   prog = theExeName + " " + theTmpName + " " + theFortranData ;

   // execute fit
   len = executeCommand(prog, projectName);
   if (len != 0){
    // display error, and return to page
   }
   // then generate formula
   len = executeCommand(anotherExe, projectName);
   if (len != 0){
    // display error, and return to page

   }
}

int HPDMOldProject::executeCommand (QString aCommand, QString project) {

    QString theScriptName = "tempscript.sh";

    char command[256];
    int len;
    QByteArray ba;
    const char * str;

   QString aName = homeDir.absoluteFilePath(project);
   QDir::setCurrent(aName);
   QFile scriptFile(theScriptName);
   QString aLine;
   QString theCommand;

   // create a script file to execute the command
   if (scriptFile.open(QIODevice::WriteOnly))
   {
       QTextStream output(&scriptFile);

       theCommand =  "#! /bin/bash ";
       aLine = theCommand + "\n";
       output<< aLine;

       // for intel compiler add to set ifort
       aLine = "source /opt/intel/bin/compilervars.sh intel64 \n";
       output << aLine;

       aLine = aCommand + "\n";
       output << aLine;
       scriptFile.close();
   }

   // make the file executeable
   theCommand = "/bin/chmod 777 " + theScriptName;

   ba = theCommand.toLatin1();
   str = ba.data();

   sprintf(command, "%s", str);

   len = system(command);

   theCommand = aName +"/tempscript.sh";

   ba = theCommand.toLatin1();
   str = ba.data();
   len = strlen(str);

   sprintf(command, "%s", str);
   len = system(command);

   // does the compilation contain syntax errors?
  // check that errorfile.txt is empty, if not, there was a syntax error

  QFile theErrors("errorfile.txt");
  len = len + theErrors.size();

  return len;
}

void HPDMOldProject::copyData(QString fromFile, QString toFile){

    QDir dir(homeDir.absoluteFilePath(projectName));
    QDir dir2(homeDir.absoluteFilePath("MF"));
    QFile fromDataFile(dir.absoluteFilePath(fromFile));
    QFile toDataFile(dir2.absoluteFilePath(toFile));

    if (toDataFile.exists()){
        toDataFile.remove();
    }
    fromDataFile.copy(toFile);
 }

void HPDMOldProject::copyFiles(){
    // copy two files:  R000.tmp and sense.sub
    // from the sensit project to use in the dialog
    QString sensitProject = homeDir.absoluteFilePath(currentProjectName);
    QString project = homeDir.absoluteFilePath(projectName);

    QString aFileName = "/sense.sub";
    QString bFileName = "/R000.tmp";

    QFile::copy (sensitProject + aFileName, project + aFileName );
    QFile::copy (sensitProject + bFileName, project + bFileName );
}
