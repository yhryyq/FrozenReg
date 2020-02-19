// copyright 2019 Variability Associates
#include <QtGui>
#include "VariabilityWizard.h"

#include "HPD_OW_NoWt/HPDOWNoWtToolsPage.h"
#include "HPD_OW_NoWt/HPDOWNoWtOptionsPage.h"

#include <math.h>

#include <QRegExp>
#include <QSyntaxHighlighter>
#include <QAbstractItemView>

extern HPDOWNoWtToolsPage * HPDOWNoWtToolsPagePtr;

HPDOWNoWtOptionsPage::HPDOWNoWtOptionsPage(QWidget *parent)
    : QWizardPage(parent)
{
    projectTypes << "?" << "Analytical" << "Lab Data";
    varFileA = "xv.dat";
    varFileB = "rv.dat";
    varFileC = "R000.var";

    // copy files w/o run nos
    FilesToCopy << "type.run" << "option_a.dat" << "option_l.dat" << "lv1" << "lv2";
    currentDir = QDir::homePath();
    homeDir    = QDir::homePath();
    currentProjectName = "";
    selectedProjectName = nullptr;

    homeDir = QDir::homePath();

    analyticalFile     = "option_a.dat";
    labFile            = "option_l.dat";

    createTitleTable();
    createProjectsTable();
    defineLayout();
}

void HPDOWNoWtOptionsPage::initializePage(){
    OWProjectName = HPDOWNoWtToolsPagePtr->getOWProjectName();
    fillTitleTable();
    projectNames.clear();
    fillProjectsTable();
    // show projects in order of most recent
    projectsTable->sortByColumn(3,Qt::DescendingOrder);
    projectsTable->selectRow(0);
    if ( projectsTable->rowCount() != 0 ){
       currentProjectName = projectsTable->item(0,1)->text();
       currentNumberRuns  = projectsTable->item(0,2)->text();
    }
}

void HPDOWNoWtOptionsPage::defineLayout(){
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
    setLayout(layout);
    setTitle(tr("<font color=red>HPD_Opt Projects</font>"));
    setMinimumSize(aWidth,aHeight);
    resize(aWidth,aHeight);
}

int HPDOWNoWtOptionsPage::nextId() const
{
    return VariabilityWizard::HPD_OW_NoWt_Modify_Weights_Page;
}

bool HPDOWNoWtOptionsPage::validatePage ()
{
    int rowCount;

    QString aSelectedProject;
    QString newProjectDirName;
    QString origOptProject;
    QString owProject;
    QDir dir(homeDir.absoluteFilePath(OWProjectName));

    selectedNames.clear();
    xList.clear();
    yList.clear();
    pointsOrdered.clear();

    rowCount = projectsTable->rowCount();
    for (int i = 0; i < rowCount ; i++ ){
        // check if this is a selected row
        if (projectsTable->isItemSelected ( projectsTable->item(i,1) )){
           // row is selected, add to selected list
           // and make subdirectory for the project name
           aSelectedProject = projectsTable->item(i,1)->text();
           selectedNames << aSelectedProject;
           // make a subdirectory in the new project for each selected project
           origOptProject = homeDir.absoluteFilePath(aSelectedProject);
           newProjectDirName = dir.absoluteFilePath(aSelectedProject) + ".dat";

           owProject = homeDir.absoluteFilePath(OWProjectName);
           dir.mkdir(newProjectDirName);

           QString aCommand = "/bin/chmod 777 " + newProjectDirName;

           char command[256];
           int len;
           QByteArray ba;
           const char * str;
           ba = aCommand.toLatin1();
           str = ba.data();

           sprintf(command, "%s", str);
           len = system(command);
           len++;  // need to add error checking, increment only to avoid compiler warning

           // first copy to rv.dat
           QString inputFileName = origOptProject + "/" + varFileA;
           QString outputFileName = newProjectDirName + "/" + varFileB;
           QFile inputFile(inputFileName);
           if (inputFile.exists()){
              copyFile(inputFileName, outputFileName);
           } else {
              // case where no xv.dat, but have R000.var
              inputFileName = origOptProject + "/" + varFileC;
              QFile inputFile(inputFileName);
              if (inputFile.exists()){
                 copyFile(inputFileName, outputFileName);
               // add error check?
              }
           }
           // then copy other files
           for (int j = 0; j < FilesToCopy.size(); j++){
               QString inputFileName = origOptProject + "/" + FilesToCopy[j];
               QString outputFileName = newProjectDirName + "/" + FilesToCopy[j];
               if (inputFile.exists()){
                  copyFile(inputFileName, outputFileName);
               // add error check?
               }
           }
           outputFileName = owProject + "/lv1";
           inputFileName  = origOptProject + "/lv1";
           copyFile(inputFileName, outputFileName);
         }
    }
    // check that there are  at least two selected projects
    if (selectedNames.size() < 2) {
        // warning
        QMessageBox::warning(this, "", "Please select at least 2 projects !");
        return false;
    }
    return true;
}

void HPDOWNoWtOptionsPage::createTitleTable()
{
    titleTable = new QTableWidget(3,2);  // Table with 3 rows and 2 columns
    titleTable->horizontalHeader()->hide();
    titleTable->verticalHeader()->hide();
    titleTable->setShowGrid(false);
}

void HPDOWNoWtOptionsPage::fillTitleTable()
{
    QFont aFont;
    aFont.setItalic(true);

    QString existingProjectText = tr("Listed below are optimization projects which used the \"no\" zTarget path.  ");
    QTableWidgetItem *dummyWidgetItem;
    QTableWidgetItem *titleDescriptionItem;
    QTableWidgetItem *projectTypeItem;
    QTableWidgetItem *DirectionItem;

    for (int i = 0; i <= 2; i++){
        for (int j= 0; j <= 1; j++){
          dummyWidgetItem = new QTableWidgetItem("");
          dummyWidgetItem->setFlags(Qt::NoItemFlags);
          titleTable->setItem(j, i, dummyWidgetItem);
        }
    }

    projectTypeItem  = new QTableWidgetItem;
    projectTypeItem->setText(existingProjectText );
    projectTypeItem->setTextColor(Qt::red);
    projectTypeItem->setFlags(nullptr);
    titleTable->setItem(0,1, projectTypeItem);
    titleDescriptionItem = new QTableWidgetItem;
    titleDescriptionItem->setFlags(nullptr);  // clear all flags
    titleDescriptionItem->setTextColor(Qt::red);
    titleDescriptionItem->setBackgroundColor(Qt::cyan);
    titleDescriptionItem->setFont(aFont);
    titleDescriptionItem->setText(tr("CHOOSE at least two project names. "));

    DirectionItem = new QTableWidgetItem(tr("\t(CLICK on \'Name\' to show projects in alphabetical order. CLICK on \'Date\' to show most recent projects first.)"));
    DirectionItem->setFlags(nullptr);  // clear all flags
    DirectionItem->setTextColor(Qt::red);
    DirectionItem->setBackgroundColor(Qt::cyan);
    DirectionItem->setFont(aFont);

    titleTable->setItem(1,1, titleDescriptionItem );
    titleTable->setItem(2,1, DirectionItem );
    titleTable->resizeColumnToContents(1);
}

void HPDOWNoWtOptionsPage::createProjectsTable()
{
    projectsTable = new QTableWidget;  // one row per project
    projectsTable->horizontalHeader()->setDefaultSectionSize(45);
    projectsTable->setColumnCount(6);
    projectsTable->horizontalHeader()->setDefaultAlignment(Qt::AlignLeft);
    projectsTable->verticalHeader()->hide();
    projectsTable->setShowGrid(false);
    connect(projectsTable->horizontalHeader(), SIGNAL(sectionClicked(int)), this, SLOT(on_sectionClicked(int)));
}

void HPDOWNoWtOptionsPage::fillProjectsTable()
{
    QStringList dirs;
    QString dirName = "*";

    dirs = homeDir.entryList(QStringList(dirName),
                             QDir::Dirs | QDir::NoDotAndDotDot);
    dirs = findDirs(dirs);  // eliminates directories w/o option_a.dat or option_l.dat
                            // and with the with target option, ie zTargetNumber == "2"
    showDirs(dirs);

    projectsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
}

QStringList HPDOWNoWtOptionsPage::findDirs(const QStringList &dirs)
{
    QStringList foundDirs;

    for (int i = 0; i < dirs.size(); ++i) {

        QDir dir(homeDir.absoluteFilePath(dirs[i]));
        QFile file(dir.absoluteFilePath(analyticalFile));
        QFile uFile(dir.absoluteFilePath(labFile));

        // Does directory have files named option_a.dat or option_l.dat ?  If so, it is an Optimization Project
        // then check if the file is a no target case
        if ( uFile.exists() || file.exists()){
            findzTargetNumber(dirs,i);
            if (zTargetNumber == "1"){  // test for no target
                foundDirs << dirs[i];
            }
        }
    }
    return foundDirs;
}

// Display projects of the chosen project type
void HPDOWNoWtOptionsPage::showDirs(const QStringList &dirs)
{
    QString aName;
    QFileInfo fileInfo;
    QStringList labels;

    int row;

    projectsTable->clear();

    labels << tr(" ") << tr("Name")  << tr("Runs") << tr("Date") << " " << " ";
          //    tr("CLICK on \'Name\' to show projects in alphabetical order. CLICK on \'Date\' to show most recent projects first.");
    projectsTable->setHorizontalHeaderLabels(labels);

    for (int i = 0; i < dirs.size(); ++i) {
        QDir dir(homeDir.absoluteFilePath(dirs[i]));

        QTableWidgetItem *dirNameItem = new QTableWidgetItem(dirs[i]);
        QString fileProjectType = findProjectType(dirs,i);

        if (fileProjectType != ""){
           QTableWidgetItem *dirDatesItem = new QTableWidgetItem();
           QString projectRuns = findProjectRuns(dirs,i);

           QTableWidgetItem *dirRunsItem = new QTableWidgetItem(projectRuns);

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

QString HPDOWNoWtOptionsPage::findProjectType(const QStringList &dirs, const int i)
{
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

void HPDOWNoWtOptionsPage::on_sectionClicked(int theCol){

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

void HPDOWNoWtOptionsPage::findzTargetNumber( const QStringList &dirs, const int i){
    bool opensOK;
    QString aLine;
    QStringList a;

    QDir dir(homeDir.absoluteFilePath(dirs[i]));
    QFile file(dir.absoluteFilePath(analyticalFile));
    QFile uFile(dir.absoluteFilePath(labFile));

    analytical = true;
    zTargetNumber = "";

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
           zTargetNumber = a[3];
           // element 4 is "1" for more computation, "2" for less

           analytical = true;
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

           // element 1 is the z type number

           //  element 2 is "1" for no z target to start
           //               "2" for z target range
           zTargetNumber = a[2];
           // element 3 is always "1"
           // element 5 is "1" for more computation, "2" for less
           analytical = false;
         }
         uFile.close();
   }
}

void HPDOWNoWtOptionsPage::copyFile(QString inputName, QString outputName){
   QFile inputFile(inputName);
   QFile outputFile(outputName);
   QString outputFileName = outputName;

   if (inputFile.exists()){
       if (outputFile.exists()){
           outputFile.remove();
       }
       inputFile.copy(outputFileName);
   }
}

QStringList HPDOWNoWtOptionsPage::getProjectNames(){
   return selectedNames ;
}

QString HPDOWNoWtOptionsPage::findProjectRuns(const QStringList &dirs, const int i)
{
    QDir dir(homeDir.absoluteFilePath(dirs[i]));
    QFile inputFile(dir.absoluteFilePath("R000.run"));
    inputFile.open(QIODevice::ReadOnly);
    QTextStream in(&inputFile);
    QString runs;
    in >> runs;  // the number of project runs
    inputFile.close();
    return runs;
}
