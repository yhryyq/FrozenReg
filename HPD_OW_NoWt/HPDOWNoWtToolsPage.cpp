// copyright 2019 Variability Associates
#include "VariabilityWizard.h"
#include <QCoreApplication>
#include "IntroPage.h"
#include "HPD_OW_NoWt/HPDOWNoWtToolsPage.h"

#include <QRegExp>
#include <QSyntaxHighlighter>
#include <QAbstractItemView>

extern IntroPage *IntroPagePtr;
extern HPDOWNoWtToolsPage * HPDOWNoWtToolsPagePtr;

HPDOWNoWtToolsPage::HPDOWNoWtToolsPage(QWidget *parent)
    : QWizardPage(parent)
{
    OWToolName    = "HPD_OW_Simpler";
    titleTable    = NULL;
    projectsTable = NULL;
    layout        = NULL;
}

void HPDOWNoWtToolsPage::initializePage(){
    HPDOWNoWtToolsPagePtr = this;
    // set default state to new project state
    theProjectState = newProject;
    OWToolsName = "HPD_OW_Simpler";
    OWProjectName = " ";

    if (titleTable != NULL){
        titleTable->clearSelection();
    }else{
        createTitleTable();
    }

    createProjectsTable();
    fillTitleTable();
    fillProjectNameTable();
    if (IntroPagePtr->getToolCategory()==IntroPage::VATools)
            setTitle(tr("<font color=red>HPD_VA Paths</font>"));
    if (IntroPagePtr->getToolCategory()==IntroPage::OptTools)
            setTitle(tr("<font color=red>HPD_Opt Paths</font>"));
    if (IntroPagePtr->getToolCategory()==IntroPage::OWTools)
            setTitle(tr("<font color=red>HPD_OW</font>"));
    if (IntroPagePtr->getToolCategory()==IntroPage::OWNoWtTools)
            setTitle(tr("<font color=red>HPD_OW_Simpler</font>"));
    if (IntroPagePtr->getToolCategory()==IntroPage::MTools)
            setTitle(tr("<font color=red>HPD_M Tools</font>"));
    defineLayout();
}

void HPDOWNoWtToolsPage::defineLayout(){
    QScreen *screen = QGuiApplication::primaryScreen();
    QRect theDisplayRect = screen->availableGeometry();
    int theDisplayHeight = theDisplayRect.height();
    int theDisplayWidth = theDisplayRect.width();

    int aHeight;
    int aWidth;

    aHeight = (80*theDisplayHeight)/100; //int(0.80*theDisplayHeight);
    aWidth  = (85*theDisplayWidth)/100; //int(0.85*theDisplayWidth);

    if (layout == NULL){
        layout = new QVBoxLayout;
        layout->addWidget(titleTable, 10);
        layout->addWidget(projectsTable,50);
        setLayout(layout);
        setMinimumSize(aWidth,aHeight);
        resize(aWidth,aHeight);
    }
}

int HPDOWNoWtToolsPage::nextId() const
{
    if (NewProjectRadioButton->isChecked()){
        return VariabilityWizard::HPD_OW_NoWt_Options_Page  ;
    }
    else if (OldProjectRadioButton->isChecked()){
        return VariabilityWizard::HPD_OW_NoWt_OldProject_Page;
    }
    // otherwise stay on the same page
    return VariabilityWizard::HPD_OW_NoWt_Tools_Page;
}

bool HPDOWNoWtToolsPage::validatePage ()
{
    if (OldProjectRadioButton->isChecked()){
        theProjectState = oldProject;
        return true;  // no validation
    }
    if (NewProjectRadioButton->isChecked())  theProjectState = newProject;

    OWProjectName = projectsTable->item(2,4)->text();

    if (!createProjectDirectory()) return false;

    return true;  // go to next page
}

void HPDOWNoWtToolsPage::createTitleTable()
{
    titleTable = new QTableWidget(1,2);  // Table with 1 row and 2 columns
    titleTable->horizontalHeader()->hide();
    titleTable->verticalHeader()->hide();
    titleTable->setShowGrid(false);
}

void HPDOWNoWtToolsPage::fillTitleTable()
{
    QFont aFont;
    aFont.setItalic(true);

    QTableWidgetItem *titleDescriptionItem;
    QTableWidgetItem *titleSpaceItem;
    titleDescriptionItem = new QTableWidgetItem;
    titleSpaceItem = new QTableWidgetItem;
    titleDescriptionItem->setFlags(0);  // clear all flags
    titleSpaceItem->setFlags(0);
    titleDescriptionItem->setTextColor(Qt::red);
    titleDescriptionItem->setFont(aFont);
    titleDescriptionItem->setText(
          tr(" CHOOSE Old or New Project.     If a New Project, also ENTER Project Name."));
    titleSpaceItem->setText(" ");
    titleTable->setItem(0,0, titleSpaceItem);
    titleTable->setItem(0,1, titleDescriptionItem );

    titleTable->resizeColumnsToContents();
    titleTable->setColumnWidth(0, 80);
    titleTable->setMaximumHeight(40);
}

void HPDOWNoWtToolsPage::fillProjectsTable()
{
    projectsTable->setCellWidget(0,1,firstGroup );
    projectsTable->resizeColumnToContents(1);
    projectsTable->resizeRowToContents(0);
}

void HPDOWNoWtToolsPage::createProjectsTable(){
     projectsTable = new QTableWidget(9,5);  // projectsTable has 7 rows and 5 columns
     projectsTable->setSelectionBehavior(QAbstractItemView::SelectItems);

     projectsTable->horizontalHeader()->hide();
     projectsTable->verticalHeader()->hide();
     projectsTable->setShowGrid(false);
     // create the radio buttons for the projects table
     OldProjectRadioButton  = new QRadioButton(tr("Old Project "));
     OldProjectRadioButton->setAutoFillBackground(true);
     OldProjectRadioButton->setStyleSheet("background-color: rgb(255, 255, 255); color: rgb(255,0, 0)");

     NewProjectRadioButton  = new QRadioButton(tr("New Project "));
     NewProjectRadioButton->setAutoFillBackground(true);
     NewProjectRadioButton->setStyleSheet("background-color: rgb(255, 255, 255); color: rgb(255,0, 0)");

     createFirstGroup();

     connect(OldProjectRadioButton, SIGNAL(clicked(bool)), this, SLOT(oldProjectSelected(bool)));
     connect(NewProjectRadioButton, SIGNAL(clicked(bool)), this, SLOT(newProjectSelected(bool)));
}

void HPDOWNoWtToolsPage::fillProjectNameTable(){

     QTableWidgetItem *aLabel;
     QTableWidgetItem *theName;

     QColor color( Qt::cyan );
     QTableWidgetItem *dummyWidgetItem;
     for (int i = 0; i <= 4; i++){
         for (int j= 0; j <= 8; j++){
           dummyWidgetItem = new QTableWidgetItem("");
           dummyWidgetItem->setFlags(Qt::NoItemFlags);
           projectsTable->setItem(j, i, dummyWidgetItem);
         }
     }

     aLabel = new QTableWidgetItem(QString(tr("Project Name:  ")));
     aLabel->setFlags(Qt::NoItemFlags);
     aLabel->setTextColor(Qt::black);
     theName = new QTableWidgetItem(QString (tr("< ENTER the New Project Name here >")));
     theName->setBackgroundColor( color );

     projectsTable->setItem(2, 3, aLabel);
     projectsTable->setItem(2, 4, theName);
     projectsTable->resizeColumnsToContents();
}

void HPDOWNoWtToolsPage::createFirstGroup()
{
    QPalette* palette = new QPalette();
    palette->setColor(QPalette::Foreground,Qt::blue);
    NewProjectRadioButton->setPalette(*palette);
    OldProjectRadioButton->setPalette(*palette);
    NewProjectRadioButton->setChecked(true);
    projectsTable->setCellWidget(1,1, OldProjectRadioButton);
    projectsTable->setCellWidget(2,1, NewProjectRadioButton);
}

// Respond to the button click that selects an "old project"
void HPDOWNoWtToolsPage::oldProjectSelected(bool b){
    // delete the request for a new project name
    if (b){
       QTableWidgetItem *ablank = new QTableWidgetItem(" ");
       QTableWidgetItem *bblank = new QTableWidgetItem(" ");
       theProjectState = oldProject;
       ablank->setFlags(Qt::NoItemFlags);
       projectsTable->setItem(2,3,ablank);
       bblank->setFlags(Qt::NoItemFlags);
       projectsTable->setItem(2,4,bblank);
    }
}

// Respond to the button  click that selects a "new project"
void HPDOWNoWtToolsPage::newProjectSelected(bool b){
    // request a new project name
    if (b){
        theProjectState = newProject;
        fillProjectNameTable();
    }
}

// Use the input project name to create a project directory
bool HPDOWNoWtToolsPage::createProjectDirectory(){
    QDir  homeDir = QDir::homePath();
    QString projectDirName;
    if (OWProjectName == tr("< ENTER the New Project Name here >")){
        // need to enter a project name
        QMessageBox::warning(this, "", "Please ENTER a project name !");
        return false;
    }
    QDir dir(homeDir.absoluteFilePath(OWProjectName));

    if (dir.exists()){
        // project name already exists, choose another name
        QMessageBox::warning(this, "", "The project name already exists, choose another name !");
        return false;
    }

    //otherwise, create a new directory with the project name -- Unix code to allow execution
    // and read/write access
    projectDirName = homeDir.absoluteFilePath(OWProjectName);
    dir.mkdir(projectDirName);

    QString aCommand = "/bin/chmod 777 " + projectDirName;

    char command[256];
    int len;
    QByteArray ba;
    const char * str;
    ba = aCommand.toLatin1();
    str = ba.data();

    sprintf(command, "%s", str);
    len = system(command);
    len++;  // need to add error checking, increment only to avoid compiler warning

    dir.cd(projectDirName);
    QDir::setCurrent(projectDirName);

    return true;
}
/*
void  HPDOWNoWtToolsPage::writeSingleLineFile(QString fileName, QString theData, QString project){
    bool opensOK;
    QDir  homeDir = QDir::homePath();
    // write to the file in the project
    QDir dir(homeDir.absoluteFilePath(project));
    QFile aFile(dir.absoluteFilePath(fileName));

    opensOK = aFile.open(QIODevice::WriteOnly);

    if (opensOK){
       QTextStream output(&aFile);
       output << theData;
     }
     aFile.close();
}
*/
