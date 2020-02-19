// copyright 2019 Variability Associates
#include <QtGui>
#include "VariabilityWizard.h"
#include "HPDVA/HPDVAToolsPage.h"
#include "HPDVA/HPDVARandomVariablesPage.h"
#include "HPDVA/HPDVAOldProjectPage.h"
#include "HPDVA/HPDVAOptionsPage.h"

extern HPDVAToolsPage * HPDVAToolsPagePtr;
extern HPDVAOldProjectPage * HPDVAOldProjectPagePtr;
extern HPDVARandomVariablesPage *HPDVARandomVariablesPagePtr;
extern HPDVAOptionsPage *HPDVAOptionsPagePtr;

HPDVAOptionsPage::HPDVAOptionsPage(QWidget *parent)
    : QWizardPage(parent)
{
    homeDir = QDir::homePath();
    theOptionFile    = "UMDFL.opt";  // option for expression, subroutine,
                                     // or data for output variable
}

void  HPDVAOptionsPage::initializePage() {
    createProjectInfoTable();
    theOptionFile    = "UMDFL.opt";  // option for expression, subroutine,
                                     // or data for output variable
    createWindowInfoTable();

    fillProjectInfoTable();
    fillWindowInfoTable();

    defineLayout();
    validated = false;
}

int HPDVAOptionsPage::nextId() const {
     return VariabilityWizard::HPD_VA_RandomVariables_Page;
}

void HPDVAOptionsPage::defineLayout() {
    QVBoxLayout *layout = new QVBoxLayout;
    QScreen *screen = QGuiApplication::primaryScreen();
     QRect theDisplayRect = screen->availableGeometry();
     int theDisplayHeight = theDisplayRect.height();
     int theDisplayWidth = theDisplayRect.width();

    int aHeight;
    int aWidth;

    aHeight = (80*theDisplayHeight)/100; //int(0.80*theDisplayHeight);
    aWidth  = (85*theDisplayWidth)/100; //int(0.85*theDisplayWidth);

    layout->addWidget(projectInfoTable , 1);
    layout->addWidget(windowInfoTable, 4);

    setLayout(layout);
    setTitle(tr("Package Option Page"));

    setMinimumSize(aWidth,aHeight);
    resize(aWidth,aHeight);
}

void HPDVAOptionsPage::createProjectInfoTable()
{
     projectInfoTable = new QTableWidget(1,5);
     projectInfoTable->horizontalHeader()->setDefaultSectionSize(90);
     projectInfoTable->horizontalHeader()->hide();
     projectInfoTable->verticalHeader()->hide();
     projectInfoTable->setShowGrid(false);
}

void HPDVAOptionsPage::fillProjectInfoTable(){
    QTableWidgetItem *dummyWidgetItem;

    projectType = HPDVAToolsPagePtr->getVAtoolsName() ;

    QTableWidgetItem *ToolSelected   = new QTableWidgetItem(tr("Tool You Selected: "));
    QTableWidgetItem *aToolItem      = new QTableWidgetItem(projectType);
    QTableWidgetItem *ProjectName    = new QTableWidgetItem(tr("Project Name: "));
    QTableWidgetItem *aProjectName;

    ToolSelected->setFlags(Qt::NoItemFlags);
    ToolSelected->setTextColor(Qt::black);

    aToolItem->setFlags(Qt::NoItemFlags);
    aToolItem->setTextColor(Qt::black);

    ProjectName->setFlags(Qt::NoItemFlags);
    ProjectName->setTextColor(Qt::black);

    if (HPDVAToolsPagePtr->getProjectState() == HPDVAToolsPagePtr->testNewState() ||
        HPDVAToolsPagePtr->getProjectState() == HPDVAToolsPagePtr->testrerunState()){
        projectName = HPDVAToolsPagePtr->getVAprojectName();
    }
    if (HPDVAToolsPagePtr->getProjectState() == HPDVAToolsPagePtr->testOldState() ){
        projectName = HPDVAOldProjectPagePtr->getVAprojectName();
    }

    // making column 0 not selectable
    dummyWidgetItem = new QTableWidgetItem("");
    dummyWidgetItem->setFlags(Qt::NoItemFlags);
    projectInfoTable->setItem(0, 0, dummyWidgetItem);
    dummyWidgetItem = new QTableWidgetItem("");
    dummyWidgetItem->setFlags(Qt::NoItemFlags);
    projectInfoTable->setItem(1, 0, dummyWidgetItem);

    aProjectName   = new QTableWidgetItem(projectName);
    aProjectName->setFlags(Qt::NoItemFlags);

    aToolItem->setTextColor(Qt::red);
    aProjectName->setTextColor(Qt::red);

    projectInfoTable->setItem(0,1, ToolSelected);
    projectInfoTable->setItem(0,2, aToolItem);
    projectInfoTable->setItem(0,3, ProjectName);
    projectInfoTable->setItem(0,4, aProjectName);
    projectInfoTable->resizeColumnsToContents();
}

void HPDVAOptionsPage::createWindowInfoTable()
{
    QFont aFont;
    aFont.setItalic(true);
    QStringList labels;
    labels << " " << tr("CHOOSE the Package option ") << " ";

    QTableWidgetItem *titleDescriptionItem;
    windowInfoTable = new QTableWidget(4,3);
    windowInfoTable->horizontalHeader()->setDefaultSectionSize(90);
    windowInfoTable->verticalHeader()->hide();
    windowInfoTable->setShowGrid(false);

    titleDescriptionItem = new QTableWidgetItem;
    titleDescriptionItem->setTextColor(Qt::red);
    titleDescriptionItem->setFont(aFont);

    windowInfoTable->setHorizontalHeaderLabels(labels);
    windowInfoTable->horizontalHeaderItem(1)->setTextColor(Qt::red);
    windowInfoTable->horizontalHeaderItem(2)->setTextColor(Qt::red);
    windowInfoTable->setItem(0,1, titleDescriptionItem );

    expressionRadioButton  = new QRadioButton(tr("z given by a functional representation "));
    subprogramRadioButton  = new QRadioButton(tr("z expressed in terms of a Fortran function subprogram OR a mix of functions and subprograms "));
    dataRadioButton        = new QRadioButton(tr("z given by a datafile of z values "));
    formulaRadioButton     = new QRadioButton(tr("z given by a formula in the MF/SurrogateModels directory "));
    expressionRadioButton->setChecked(true);  // default
    windowInfoTable->setCellWidget(0, 1, expressionRadioButton);
    windowInfoTable->setCellWidget(1, 1, subprogramRadioButton);
    windowInfoTable->setCellWidget(2, 1, dataRadioButton);
    windowInfoTable->setCellWidget(3, 1, formulaRadioButton);
    windowInfoTable->resizeColumnToContents(1);
}

void HPDVAOptionsPage::fillWindowInfoTable(){
     QTableWidgetItem *dummyWidgetItem;
    // making column 0 not selectable
     for (int i = 0; i <= 4; i++) {
        dummyWidgetItem = new QTableWidgetItem("");
        dummyWidgetItem->setFlags(Qt::NoItemFlags);
        windowInfoTable->setItem(i, 0, dummyWidgetItem);
     }

    if (projectType  == "FRate" ){
        expressionRadioButton->setText(tr("z(s) given by a functional representation "));
        subprogramRadioButton->setText(tr("z(s) expressed in terms of a Fortran function subprogram OR a mix of functions and subprograms "));
        dataRadioButton->setText(tr("z(s) given by a datafile of z values "));
        formulaRadioButton->setDisabled(true);
     }

    if (projectType == "Linz"){
        expressionRadioButton->setText(tr("z given by a functional representation "));
        subprogramRadioButton->setText(tr("z expressed in terms of a Fortran function subprogram OR a mix of functions and subprograms "));
        dataRadioButton->setDisabled(true);
     }

    if (projectType != "FRate") {
        expressionRadioButton->setText(tr("z given by a functional representation "));
        subprogramRadioButton->setText(tr("z expressed in terms of a Fortran function subprogram OR a mix of functions and subprograms "));
        dataRadioButton->setText(tr("z given by a datafile of z values "));
        formulaRadioButton->setText(tr("z given by a formula in the MF/SurrogateModels directory. "));
    }
}

bool HPDVAOptionsPage::validatePage() {
       if (expressionRadioButton->isChecked() ||
               formulaRadioButton->isChecked())
           typeNumber = "1";

       if (subprogramRadioButton->isChecked())
           typeNumber = "2";

       if (dataRadioButton->isChecked())
           typeNumber = "3";

       if (formulaRadioButton->isChecked()){
           theFormulaState = formula;
       } else {
           theFormulaState = normal;
       }
       writeOptionFile();
       validated = true;
       return true;
}

void  HPDVAOptionsPage::writeOptionFile() {

     if (expressionRadioButton->isChecked()  ||
         formulaRadioButton->isChecked())
         typeNumber = "1";

     if (subprogramRadioButton->isChecked())
         typeNumber = "2";

     if (projectType != "Linz"){

         if (dataRadioButton->isChecked())
             typeNumber = "3";
     }
     writeSingleLineFile(theOptionFile, typeNumber, projectName);
 }

void  HPDVAOptionsPage::writeSingleLineFile(QString fileName, QString theData, QString project) {
    bool opensOK;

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
