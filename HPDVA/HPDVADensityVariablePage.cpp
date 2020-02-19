// copyright 2019 Variability Associates
#include <stdlib.h>
#include <QtGui>
#include "VariabilityWizard.h"
#include "HPDVA/HPDVAToolsPage.h"
#include "HPDVA/HPDVAOldProjectPage.h"
#include "HPDVA/HPDVARandomVariablesPage.h"
#include "HPDVA/HPDVADensityVariablePage.h"

extern HPDVAToolsPage * HPDVAToolsPagePtr;
extern HPDVARandomVariablesPage *HPDVARandomVariablesPagePtr;
extern HPDVADensityVariablePage *HPDVADensityVariablePagePtr;
extern HPDVAOldProjectPage *HPDVAOldProjectPagePtr;

HPDVADensityVariablePage::HPDVADensityVariablePage(QWidget *parent)
    : QWizardPage(parent)
{
    createWindowTitleTable();
    fillWindowTitleTable();

    createExampleTable();
    fillExampleTable();

    createFortanCode();
    createProjectInfoTable();
}

void HPDVADensityVariablePage::initializePage() {
     homeDir = QDir::homePath();

     defineLayout();
     projectType = HPDVAToolsPagePtr->getVAtoolsName() ;
     if (HPDVAToolsPagePtr->getProjectState() == HPDVAToolsPagePtr->testNewState() ||
         HPDVAToolsPagePtr->getProjectState() == HPDVAToolsPagePtr->testrerunState()){
         projectName = HPDVAToolsPagePtr->getVAprojectName();
     }
     if (HPDVAToolsPagePtr->getProjectState() == HPDVAToolsPagePtr->testOldState() ){
         projectName = HPDVAOldProjectPagePtr->getVAprojectName();
     }
     fdenVariables = HPDVARandomVariablesPagePtr->getFdenVariableNames();
     fdenMaxs = HPDVARandomVariablesPagePtr->getFdenMaxs();
     fdenMins = HPDVARandomVariablesPagePtr->getFdenMins();
     theVariableName = fdenVariables[0];
     currentVariableIndex = 0;

     HPDVADensityVariablePagePtr->fillProjectInfoTable();
     HPDVADensityVariablePagePtr->fillCodeField();
}

void HPDVADensityVariablePage::defineLayout() {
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
    layout->addWidget(windowTitleTable, 1);
    layout->addWidget(exampleTable, 5);
    layout->addWidget(FortranCodeInfo, 10);

    setLayout(layout);

    setTitle(tr("Define Density Function Page"));
   // setMinimumSize(100, 200);
   // resize(1000, 800);
    setMinimumSize(aWidth,aHeight);
    resize(aWidth,aHeight);
}

int HPDVADensityVariablePage::nextId() const {
    if ( projectType == "FRate" || projectType == "FRate-2" ){
        return VariabilityWizard::HPD_VA_ConstraintVariables_Page;
    }
    return VariabilityWizard::HPD_VA_OutputVariables_Page;
}

void HPDVADensityVariablePage::createProjectInfoTable() {
    projectInfoTable = new QTableWidget(2,5);
    projectInfoTable->horizontalHeader()->setDefaultSectionSize(90);
    projectInfoTable->horizontalHeader()->hide();
    projectInfoTable->verticalHeader()->hide();
    projectInfoTable->setShowGrid(false);
}

void HPDVADensityVariablePage::createWindowTitleTable() {
    windowTitleTable = new QTableWidget(1,2);
    windowTitleTable->horizontalHeader()->setDefaultSectionSize(90);
    windowTitleTable->horizontalHeader()->hide();
    windowTitleTable->verticalHeader()->hide();
    windowTitleTable->setShowGrid(false);
}

void HPDVADensityVariablePage::fillWindowTitleTable() {
    QFont aFont;
    aFont.setItalic(true);

    QString  theInfoString;
    QTableWidgetItem *titleDescriptionItem;
    QTableWidgetItem *dummyWidgetItem; // for no select

    dummyWidgetItem = new QTableWidgetItem("");
    dummyWidgetItem->setFlags(Qt::NoItemFlags);
    windowTitleTable->setItem(0, 0, dummyWidgetItem);

    titleDescriptionItem = new QTableWidgetItem;
    titleDescriptionItem->setFlags(Qt::NoItemFlags);
    titleDescriptionItem->setTextColor(Qt::red);
    titleDescriptionItem->setFont(aFont);
    theInfoString = QString(tr("INPUT Fortran statements for the density function fden(x). (Here fden(x) has the ordinary deterministic meaning for a function of x)."));

    titleDescriptionItem->setText(theInfoString);

    windowTitleTable->setItem(0,1, titleDescriptionItem );
    windowTitleTable->resizeColumnToContents(1);
}

void HPDVADensityVariablePage::createExampleTable() {
    QStringList labels;
    labels  << tr("Example Fortran Code for fden(x) that represents the density of") + theVariableName << "  ";
    exampleTable = new QTableWidget(4,2);
    exampleTable->horizontalHeader()->setDefaultSectionSize(90);
    exampleTable->setHorizontalHeaderLabels(labels);
    exampleTable->horizontalHeaderItem(0)->setTextColor(Qt::red);
    exampleTable->horizontalHeaderItem(0)->setTextAlignment(Qt::AlignLeft);
    exampleTable->verticalHeader()->hide();
    exampleTable->setShowGrid(false);
    exampleTable->resizeColumnsToContents();
}

void HPDVADensityVariablePage::fillExampleTable() {
    QTableWidgetItem *dummyWidgetItem; // for no select

    for (int i = 0; i < 4; i++){
         for (int j = 1; j < 2; j++){
          dummyWidgetItem = new QTableWidgetItem("");
          dummyWidgetItem->setFlags(Qt::NoItemFlags);
          exampleTable->setItem(i, j, dummyWidgetItem);
         }
    }

    QTableWidgetItem *titleDescriptionItem;
    titleDescriptionItem = new QTableWidgetItem;
    titleDescriptionItem->setText(tr("beta = 25.5"));
    titleDescriptionItem->setFlags(Qt::NoItemFlags);
    titleDescriptionItem->setTextColor(Qt::black);
    exampleTable->setItem(0,0, titleDescriptionItem );

    titleDescriptionItem = new QTableWidgetItem;
    titleDescriptionItem->setText(tr("fden = (beta*x)**exp(-(x)**beta)"));
    titleDescriptionItem->setFlags(Qt::NoItemFlags);
    titleDescriptionItem->setTextColor(Qt::black);
    exampleTable->setItem(1,0, titleDescriptionItem );

    titleDescriptionItem = new QTableWidgetItem;
    titleDescriptionItem->setText
            (tr("ENTER Fortran Statement(s) for fden Below "));
    titleDescriptionItem->setFlags(Qt::NoItemFlags);
    titleDescriptionItem->setTextColor(Qt::red);
    exampleTable->setItem(3,0, titleDescriptionItem );

    exampleTable->resizeColumnsToContents();
}

void HPDVADensityVariablePage::createFortanCode() {
    FortranCodeInfo = new QTextEdit(this);
}

void HPDVADensityVariablePage::fillProjectInfoTable() {
    QTableWidgetItem *dummyWidgetItem; // for no select

    for (int i = 0; i <= 4; i++){
        for (int j= 0; j <= 1; j++){
          dummyWidgetItem = new QTableWidgetItem("");
          dummyWidgetItem->setFlags(Qt::NoItemFlags);
          projectInfoTable ->setItem(j, i, dummyWidgetItem);
        }
    }

    QTableWidgetItem *projectInfoItem;

    QString projectType = HPDVAToolsPagePtr->getVAtoolsName();

    projectInfoItem = new QTableWidgetItem(tr("Density function for:  "));
    projectInfoItem ->setFlags(Qt::NoItemFlags);
    projectInfoItem ->setTextColor(Qt::black);
    projectInfoTable->setItem(0, 1, projectInfoItem);  // row 0, col 1

    projectInfoItem = new QTableWidgetItem(theVariableName);
    projectInfoItem ->setFlags(Qt::NoItemFlags);
    projectInfoItem->setTextColor(Qt::red);
    projectInfoTable->setItem(0, 2, projectInfoItem);  // row 0, col 2

    projectInfoItem = new QTableWidgetItem(tr("Tool You Selected:  "));
    projectInfoItem ->setFlags(Qt::NoItemFlags);
    projectInfoItem ->setTextColor(Qt::black);
    projectInfoTable->setItem(1, 3, projectInfoItem);  // row 1, col 3

    projectInfoItem = new QTableWidgetItem(projectType);
    projectInfoItem ->setFlags(Qt::NoItemFlags);
    projectInfoItem->setTextColor(Qt::red);
    projectInfoTable->setItem(1, 4, projectInfoItem);  // row 1, col 4

    projectInfoItem = new QTableWidgetItem(tr("Project Name:"));
    projectInfoItem ->setFlags(Qt::NoItemFlags);
    projectInfoItem ->setTextColor(Qt::black);
    projectInfoTable->setItem(1, 1, projectInfoItem);  // row 1 col 1

    projectInfoItem = new QTableWidgetItem(projectName);
    projectInfoItem ->setFlags(Qt::NoItemFlags);
    projectInfoItem->setTextColor(Qt::red);
    projectInfoTable->setItem(1, 2, projectInfoItem);  // row 1 col 2

    projectInfoTable->resizeColumnsToContents();
}

bool HPDVADensityVariablePage::validatePage() {
    int len;
    if (currentVariableIndex == fdenVariables.size() - 1){
     // for last fden variable
       generateFden();
       generateFdenHeading();
       // compile with Fortran compiler
       // if ok, it validates, but if not, present the error and stay on the page
       len = compileFden();
       return ( len == 0 );  // when error, stay on page

    } else {
        generateFden();
        generateFdenHeading();
        // compile with Fortran compiler
        // if ok, it validates, but if not, present the error and stay on the page
        len = compileFden();
        if (len != 0)

        { return false;}  // error to stay on page

        // go to next variable
        currentVariableIndex++;
        theVariableName = fdenVariables[currentVariableIndex];
        // reset the variable name in projectInfoTable
        projectInfoTable->item(0, 2)->setText(theVariableName); // row 0, col 2
        // clear out the textEdit for the Fortran
        FortranCodeInfo->clear();
        return false;  // stay on page
    }
 //   return ( len == 0 );  // when error, stay on page
}

void  HPDVADensityVariablePage::generateFden() {
     // only written for a new project
    if ( HPDVAToolsPagePtr->getProjectState() != HPDVAToolsPagePtr->testNewState()){
        return;  // without writing
    }
    QString aLine;
    QString theCode;
    QStringList aSplit;
    QString aName;
    QStringList theCodeList;
    QString theVariableInfo;
    int il = 0;
    QString theFileName = theVariableName + "k.f";
    QString codeFileName = theVariableName + ".tmp";

    // write to the density function file in the project
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile denFile(dir.absoluteFilePath(theFileName));
    QFile theCodeFile(dir.absoluteFilePath(codeFileName));

    if (denFile.open(QIODevice::WriteOnly) &&
            theCodeFile.open(QIODevice::WriteOnly))
    {
      QTextStream output(&denFile);
      QTextStream anotherOutput(&theCodeFile);
      theCode =         tr("       real function fden(x) ");
      aLine = theCode + "\n";
      output<< aLine;

      theVariableInfo = tr("ccccc  Fortran Code for fden(x) that represents the density of ") + theVariableName;
      aLine = theVariableInfo + + "\n";
      output<< aLine;
      theCode =  tr("ccccc  as a function of x ");
      aLine = theCode  + "\n";
      output<< aLine;
      theCode = FortranCodeInfo->toPlainText() ;
      anotherOutput << theCode;
      theCodeList << theCode.split('\n');
      for (int i = 0; i < theCodeList.size(); i++){
          aLine = theCodeList[i];
          // Search for y
          if (aLine.contains('=')){
              aSplit = aLine.split('=');
              aName = aSplit[0].remove(' ');
              if (aName.size() == 1  && aName[0] == 'y' ){
                 il = aLine.indexOf('y');
                 aLine[il] = QChar(' ');
                 aLine = aLine.insert(il,"fden");
             if (il < 6)  // need to take care of comments and continue and sequence nos.
             { aLine = aLine.insert(0,QString("       "));}
             } else {
              // is a statement but not y = ...
              // for now just insert blanks
               aLine = aLine.insert(0,QString("       "));
             }
          }
          aLine = aLine  + "\n";
          output<< aLine;
      }
      theCode = tr("       return ");
      aLine = theCode + "\n";
      output<< aLine;
      theCode = tr("       end ");
      aLine = theCode + "\n";
      output<< aLine;
      denFile.close();
    }
}

int  HPDVADensityVariablePage::compileFden() {
     // only written for a new project
    if ( HPDVAToolsPagePtr->getProjectState() != HPDVAToolsPagePtr->testNewState()){

        return 0;  // without writing
    }
    QString aCommand;
    char command[256];
    int len;
    QByteArray ba;
    const char * str;

    QString theFileName = theVariableName + "k.f";
    QString theObjectName = theVariableName +"k.o";
    QString theScriptName = "tempscript.sh";
    QString prog = "ifort -mcmodel=medium -diag-file=errorfile.txt  -c -o "
            + theObjectName + " " + theFileName;

    // compile the density function file in the project
    QString aName = homeDir.absoluteFilePath(projectName);
    QDir::setCurrent(aName);
    QFile scriptFile(theScriptName);
    QString aLine;
    QString theCommand;
    if (scriptFile.open(QIODevice::WriteOnly))
    {
      QTextStream output(&scriptFile);

      theCommand =  "#! /bin/tcsh ";
      aLine = theCommand + "\n";
      output<< aLine;

      aLine = prog + "\n";
      output << aLine;
      scriptFile.close();
    }
    aCommand = "/bin/chmod 777 " + theScriptName;
    ba = aCommand.toLatin1();
    str = ba.data();
 //   len = strlen(str);
    sprintf(command, "%s", str);

    len = system(command);
    // just checking for syntax errors

    aCommand = aName +"/tempscript.sh";
    ba = aCommand.toLatin1();
    str = ba.data();
 //   len = strlen(str);
    // does the compile of the density function to check syntax errors
    sprintf(command, "%s", str);
    // check that errorfile.txt is empty, if not, there was a syntax error
    len = system(command);

    QFile theErrors("errorfile.txt");
    len = len + int(theErrors.size());
    if (len != 0){
        // display error, and return to page
        fortranErrorMsg();
    }
    return len;
}

bool HPDVADensityVariablePage::fortranErrorMsg() {

        QString theErrors;
        QMessageBox msgBox;

        QFile inputFile("errorfile.txt");

        inputFile.open(QIODevice::ReadOnly);

        QTextStream in(&inputFile);

        theErrors = tr(" The following syntax error was found: \n") +
                in.readAll();
        msgBox.setIcon(QMessageBox::Critical);

        msgBox.setText(theErrors);
        msgBox.setStandardButtons(QMessageBox::Ok);
        msgBox.setDefaultButton(QMessageBox::Ok);
        msgBox.exec();
        // display error, and return to page
        return false;
}

//  need to complete the file in the output variables page because two possible block files
// one for z is an expression or subroutine and the other for datafile
// on successful compile of fden
// generate the initial fden to create the density file for the variable
void  HPDVADensityVariablePage::generateFdenHeading() {
 // first create the Fortran code using the source file for the density and
 // header information

     // only written for a new project
    if ( HPDVAToolsPagePtr->getProjectState() != HPDVAToolsPagePtr->testNewState()){

        return;  // without writing
    }
    QString aLine;
    QString theFileName = theVariableName + ".f";
    QString theDensityFile = theVariableName + ".den";

    // write to the density function file  in the project
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile denFile(dir.absoluteFilePath(theFileName));

    if (denFile.open(QIODevice::WriteOnly))
    {
      QTextStream output(&denFile);

      aLine =   "      character*20 denfile ";
      output << aLine + "\n";

      aLine =  "      denfile='" + theDensityFile + "' ";
      output << aLine + "\n";

      aLine =  "      xmin=" + fdenMins[currentVariableIndex];
      output << aLine + "\n";

      aLine =  "      xmax=" + fdenMaxs[currentVariableIndex];
      output << aLine+ "\n";

      denFile.close();
    }
}

void  HPDVADensityVariablePage::fillCodeField() {
    QString theFileName = theVariableName + ".tmp";

    // write to the density function file  in the project
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile denCodeFile(dir.absoluteFilePath(theFileName));

    if (denCodeFile.open(QIODevice::ReadOnly))
    { QString theCode;
      QTextStream input(&denCodeFile);
      theCode= input.readAll();
      FortranCodeInfo->setText(theCode);
    } else {
      FortranCodeInfo->setText("");
    }
}
