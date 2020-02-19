// copyright 2019 Variability Associates

#include <QtGui>
#include "VariabilityWizard.h"
#include "HPDVA/HPDVAOutputVariablesPage.h"
#include "HPDOpt/HPDOptToolsPage.h"
#include "HPDOptVariableSelect.h"
#include "HPDOpt/HPDOptOptionsPage.h"
extern HPDVAOutputVariablesPage *HPDVAOutputVariablesPagePtr;
extern HPDOptOptionsPage *HPDOptOptionsPagePtr;
extern HPDOptToolsPage *HPDOptToolsPagePtr;
extern HPDOptVariableSelect *HPDOptVariableSelectPtr;

HPDOptOptionsPage::HPDOptOptionsPage(QWidget *parent)
    : QWizardPage(parent)
{
    homeDir = QDir::homePath();
    projectTypes << "?" << "FRate" << "Sensit" << "MMT" << "Linz" << "dRSS" << "TAVA" << "Linear";
    // files to copy from TAVA
    theMainFile        = "R000m.f";
    theFunctionFile    = "R000.f";
    theVarFile         = "R000.var";
    theVariableFile    = "R000.top";
    theFirstParamFile  = "R000.pe1";
    theThirdParamFile  = "R000.pe3";
    theDatFile         = "R000.dat";
    theExeFile         = "R000.exe";
    anExeFile          = "R000_o.exe";     // for lab data
    mainSourceFile     = "R000m_s.f";      // for lab data
    subprogramSourceFile = "R000t_s.f";    // for lab data
    theTmpDataFile     = "tmp.dat";
    theLabDataFile     = "R000z.file";
    labMean            = "tzmean.dat";
    labSigma           = "tzsigma.dat";
    TAVANameFile       = "two.file";
    someFortranSource  = QCoreApplication::applicationDirPath() + "/HPDOpt/Fortran/CompiledTools/Sources/";
    tavaFortranObjects = QCoreApplication::applicationDirPath() + "/HPDVA/Fortran/CompiledTools/Objects/";
    optFortranObjects  = QCoreApplication::applicationDirPath() + "/HPDOpt/Fortran/CompiledTools/Objects/";
    FilesToCopy << theMainFile << theFunctionFile << theVarFile << theFirstParamFile
                << theVariableFile << theThirdParamFile << theDatFile << theExeFile
                << theTmpDataFile << theLabDataFile;

    theCompiledTools  = QCoreApplication::applicationDirPath() + "/HPDOpt/Fortran/CompiledTools/Objects/";

    createProjectInfoTables();

    createWindowInfoTables();

    createTavaInfoTables();
}

void  HPDOptOptionsPage::initializePage() {
    layout = nullptr;
    OptToolsName = HPDOptToolsPagePtr->getOptToolsName();
}

int HPDOptOptionsPage::nextId() const {
    HPDOptOptionsPagePtr->reinit();
    HPDOptOptionsPagePtr->resetButtons();

    if ( typeNumber == "1" )
         return VariabilityWizard::HPD_Opt_VariableSelect_Page;

    return VariabilityWizard::HPD_Opt_VariableDefinition_Page;
}

void HPDOptOptionsPage::defineLayout1() {
    QScreen *screen = QGuiApplication::primaryScreen();
    QRect theDisplayRect = screen->availableGeometry();
    int theDisplayHeight = theDisplayRect.height();
    int theDisplayWidth = theDisplayRect.width();

    int aHeight;
    int aWidth;

    aHeight = (80*theDisplayHeight)/100; //int(0.80*theDisplayHeight);
    aWidth  = (85*theDisplayWidth)/100; //int(0.85*theDisplayWidth);

    if (layout == nullptr) {

     layout = new QGridLayout;

     layout->addWidget( projectInfoTable1, 0 , 0 );
     layout->addWidget( windowInfoTable1, 1,  0 );
     layout->addWidget( windowInfoTable3, 2, 0 );
     layout->addWidget( TAVATable1, 3, 0 );

     setLayout(layout);
     if ( OptToolsName == "CC"  && ( typeNumber == "2" || typeNumber == "3" ) ) {
         setTitle( tr("<font color=red>SELECT </font><font color=black>Previously prepared (format 2) DATAFILE NAME</font>" ) );
     } else {
         setTitle( tr("<font color=red>SELECT </font><font color=black>Previously Run TAVA Project NAME</font>" ) );
     }
     setMinimumSize(aWidth,aHeight);
     resize(aWidth,aHeight);
    }
}

void HPDOptOptionsPage::defineLayout2() {
    QScreen *screen = QGuiApplication::primaryScreen();
    QRect theDisplayRect = screen->availableGeometry();
    int theDisplayHeight = theDisplayRect.height();
    int theDisplayWidth = theDisplayRect.width();

    int aHeight;
    int aWidth;

    aHeight = ( 80*theDisplayHeight )/100; //int(0.80*theDisplayHeight);
    aWidth  = ( 85*theDisplayWidth )/100; //int(0.85*theDisplayWidth);


    if (layout == nullptr) {

     layout = new QGridLayout;

     layout->addWidget( projectInfoTable1, 0, 0 );
     layout->addWidget( projectInfoTable2, 0, 1 );

     layout->addWidget( windowInfoTable1, 1, 0 );
     layout->addWidget( windowInfoTable2, 1, 1 );
     layout->addWidget( windowInfoTable3, 2, 0, 1, 2 );  // span 2 columns

     layout->addWidget( TAVATable1, 3, 0 );
     layout->addWidget( TAVATable2, 3, 1 );

     setLayout(layout);

     if ( OptToolsName == "CC"  && (typeNumber == "2" || typeNumber == "3" ) ) {
         setTitle( tr( "<font color=red>SELECT </font><font color=black>Previously Prepared DataFile NAMES</font>" ) );
     } else {
         setTitle( tr( "<font color=red>SELECT </font><font color=black>Previously Run TAVA Project NAMES</font>" ) );
     }
     setMinimumSize( aWidth, aHeight );
     resize( aWidth, aHeight );
    }
}

void  HPDOptOptionsPage::resetButtons() {
    // no back button has cancel button
    QList<QWizard::WizardButton> buttonlayout;
    buttonlayout << QWizard::Stretch  << QWizard::NextButton
                 << QWizard::CancelButton ;
    wizard()->setButtonLayout(buttonlayout);
}

void HPDOptOptionsPage::createProjectInfoTables() {
    projectInfoTable1 = new QTableWidget(1,5);
    projectInfoTable1->horizontalHeader()->setDefaultSectionSize(90);
    projectInfoTable1->horizontalHeader()->hide();
    projectInfoTable1->verticalHeader()->hide();
    projectInfoTable1->setShowGrid(false);

    projectInfoTable2 = new QTableWidget(1,5);
    projectInfoTable2->horizontalHeader()->setDefaultSectionSize(90);
    projectInfoTable2->horizontalHeader()->hide();
    projectInfoTable2->verticalHeader()->hide();
    projectInfoTable2->setShowGrid(false);
}

void HPDOptOptionsPage::fillProjectInfoTables() {
    QTableWidgetItem *dummyWidgetItem;

    for ( int i = 0; i <= 4; i++ ){
          dummyWidgetItem = new QTableWidgetItem( "" );
          dummyWidgetItem->setFlags( Qt::NoItemFlags);
          projectInfoTable1->setItem( 0, i, dummyWidgetItem );
          dummyWidgetItem = new QTableWidgetItem( "" );
          dummyWidgetItem->setFlags( Qt::NoItemFlags);
          projectInfoTable2->setItem( 0, i, dummyWidgetItem );
    }

    projectType = HPDOptToolsPagePtr->getOptToolsName() ;

    QTableWidgetItem *ToolSelected   = new QTableWidgetItem(tr("Path Selected: "));
                      ToolSelected->setFlags(Qt::NoItemFlags);
                      ToolSelected->setTextColor(Qt::black);

    QTableWidgetItem *aToolItem      = new QTableWidgetItem(projectType);
                      aToolItem->setFlags(Qt::NoItemFlags);
                      aToolItem->setTextColor(Qt::red);

    QTableWidgetItem *ProjectName    = new QTableWidgetItem(tr("Project Name: "));
                      ProjectName->setFlags(Qt::NoItemFlags);
                      ProjectName->setTextColor(Qt::black);

    QTableWidgetItem *aProjectName;

    projectName = HPDOptToolsPagePtr->getOptProjectName();

    typeNumber = HPDOptToolsPagePtr->getTypeNumber();
    withTarget = HPDOptToolsPagePtr->getZTargetNumber() == "2" ;

    aProjectName   = new QTableWidgetItem(projectName);
    aProjectName->setFlags(Qt::NoItemFlags);
    aProjectName->setTextColor(Qt::red);
    // for analytical z, choose a Tava project
    if (typeNumber == "1" || typeNumber == "3") {

    projectInfoTable1->setItem(0,1, ToolSelected);
    projectInfoTable1->setItem(0,2, aToolItem);
    projectInfoTable1->setItem(0,3, ProjectName);
    projectInfoTable1->setItem(0,4, aProjectName);
    } else {
    projectInfoTable1->setItem(0,1, ToolSelected);
    projectInfoTable1->setItem(0,2, aToolItem);
    projectInfoTable2->setItem(0,1, ProjectName);
    projectInfoTable2->setItem(0,2, aProjectName);
    }
    projectInfoTable1->resizeColumnsToContents();

    projectInfoTable1->setMaximumHeight(50);

    projectInfoTable2->resizeColumnsToContents();

    projectInfoTable2->setMaximumHeight(50);
}

void HPDOptOptionsPage::createWindowInfoTables() {
    windowInfoTable1 = new QTableWidget(1,2);
    windowInfoTable1->horizontalHeader()->hide();
    windowInfoTable1->verticalHeader()->hide();
    windowInfoTable1->setShowGrid(false);

    windowInfoTable2 = new QTableWidget(1,2);
    windowInfoTable2->horizontalHeader()->hide();
    windowInfoTable2->verticalHeader()->hide();
    windowInfoTable2->setShowGrid(false);

    windowInfoTable3 = new QTableWidget(1,2);
    windowInfoTable3->horizontalHeader()->hide();
    windowInfoTable3->verticalHeader()->hide();
    windowInfoTable3->setShowGrid(false);

    windowInfoTable1->setMaximumHeight(35);
    windowInfoTable2->setMaximumHeight(35);
    windowInfoTable3->setMaximumHeight(35);
}

void HPDOptOptionsPage::fillWindowInfoTables() {
    QString Line0 = tr(" IDENTIFY your TAVA Project. ");
    QString Line1 = tr(" IDENTIFY your TAVA Project for z mean. ");
    QString Line1c = tr(" IDENTIFY your (format 2) DATAFILE for z mean. ");
    QString Line2 = tr(" IDENTIFY your TAVA Project for z sigma. ");
    QString Line2c = tr(" IDENTIFY your (format 2) DATAFILE for z sigma. ");
    QString Line3 = tr(" <font color=red>CLICK</font> on \'Name\' to show projects in alphabetical order.");
    QString Line3c = tr(" <font color=red>CLICK</font> on \'Name\' to show datafiles in alphabetical order.");
    QString Line4 = tr(" <font color=red>CLICK</font> on \'Date\' to show most recent projects first.");
    QString Line4c = tr(" <font color=red>CLICK</font> on \'Date\' to show most recent datafiles first.");

    QLabel *           toolInfo;
    QTableWidgetItem * firstInfo;
    QTableWidgetItem * secondInfo;

    QTableWidgetItem *dummyWidgetItem;

    toolInfo   = new QLabel("");
    firstInfo  = new QTableWidgetItem("");
    secondInfo = new QTableWidgetItem("");
    // for analytical z, choose a Tava project
    if (typeNumber == "1") {

        dummyWidgetItem = new QTableWidgetItem("");
        dummyWidgetItem->setFlags(Qt::NoItemFlags);

        firstInfo->setText(Line0);
        firstInfo->setFlags(Qt::NoItemFlags);

        windowInfoTable1->setItem(0,0, dummyWidgetItem);
        windowInfoTable1->setItem(0,1, firstInfo);

        dummyWidgetItem = new QTableWidgetItem("");
        dummyWidgetItem->setFlags(Qt::NoItemFlags);

        toolInfo->setText(Line3 + Line4);
        toolInfo->setTextInteractionFlags(Qt::NoTextInteraction);

        windowInfoTable3->setItem(0,0, dummyWidgetItem);
        windowInfoTable3->setCellWidget(0,1,toolInfo);
    }

    // for lab data z mean and z sigma, choose 2 Tava projects or 2 datafiles
    if (typeNumber == "2") {
        if (OptToolsName == "CC"){
            firstInfo->setText(Line1c);
            secondInfo->setText(Line2c);
            toolInfo->setText(Line3c + Line4c);
        } else {
            firstInfo->setText(Line1);
            secondInfo->setText(Line2);
            toolInfo->setText(Line3 + Line4);
        }
        firstInfo->setFlags(Qt::NoItemFlags);
        secondInfo->setFlags(Qt::NoItemFlags);
        toolInfo->setTextInteractionFlags(Qt::NoTextInteraction);

        dummyWidgetItem = new QTableWidgetItem("");
        dummyWidgetItem->setFlags(Qt::NoItemFlags);

       windowInfoTable1->setItem(0,0, dummyWidgetItem);
       windowInfoTable1->setItem(0, 1, firstInfo);

       dummyWidgetItem = new QTableWidgetItem("");
       dummyWidgetItem->setFlags(Qt::NoItemFlags);

       windowInfoTable2->setItem(0,0, dummyWidgetItem);
       windowInfoTable2->setItem(0, 1, secondInfo);

       firstInfo->setTextColor(Qt::red);
       secondInfo->setTextColor(Qt::red);

       dummyWidgetItem = new QTableWidgetItem("");
       dummyWidgetItem->setFlags(Qt::NoItemFlags);

       windowInfoTable3->setItem(0,0, dummyWidgetItem);

       windowInfoTable3->setCellWidget(0,1, toolInfo);
    }
    // for lab data z mean, choose 1 Tava project or one datafile
    if (typeNumber == "3") {
        if (OptToolsName == "CC"){
            firstInfo->setText(Line1c);
            toolInfo->setText(Line3c + Line4c);
        } else {
            firstInfo->setText(Line1);
            toolInfo->setText(Line3 + Line4);
        }

        firstInfo->setFlags(Qt::NoItemFlags);
        firstInfo->setTextColor(Qt::red);
        secondInfo->setFlags(Qt::NoItemFlags);
        secondInfo->setTextColor(Qt::red);
        toolInfo->setTextInteractionFlags(Qt::NoTextInteraction);

        dummyWidgetItem = new QTableWidgetItem("");
        dummyWidgetItem->setFlags(Qt::NoItemFlags);

        windowInfoTable1->setItem(0,0, dummyWidgetItem);

        windowInfoTable1->setItem(0,1, firstInfo);

        dummyWidgetItem = new QTableWidgetItem("");
        dummyWidgetItem->setFlags(Qt::NoItemFlags);
        windowInfoTable3->setItem(0,0, dummyWidgetItem);

        windowInfoTable3->setCellWidget(0,1, toolInfo);
    }

    firstInfo->setFlags(Qt::NoItemFlags);
    firstInfo->setTextColor(Qt::red);
    secondInfo->setFlags(Qt::NoItemFlags);
    secondInfo->setTextColor(Qt::red);
    toolInfo->setTextInteractionFlags(Qt::NoTextInteraction);


    windowInfoTable1->resizeColumnsToContents();
    windowInfoTable2->resizeColumnsToContents();
    windowInfoTable3->resizeColumnsToContents();
}

bool HPDOptOptionsPage::validatePage()
{
    int theRow = TAVATable1->currentRow();

    if (OptToolsName == "CC"  && (typeNumber == "2" || typeNumber == "3")) { // lab data for CC
         // use mean name as Tava ProjectName
        TAVAProjectName =     TAVAProjectName = TAVATable1->item(theRow,1)->text();  // analytical or zmean
        if (typeNumber == "2"){
            theRow = TAVATable2->currentRow();
            TAVASigmaProject = TAVATable2->item(theRow,1)->text();
        }
        writeTAVAName();
        copyLabData();
        generateFortran();
        compileLabFortran();
        // next set names for display
        // done on distributions page
        return true;
    }
    if ( typeNumber == "1" ) { // analytical
         copyOutputsFromTAVA();
         writeTAVAName();

    if ( OptToolsName != "FF" ){
        // check for all normal variables in CC and Mixed
        return testForNormal();
    }
    }
    if ( (OptToolsName == "FF" ) && (typeNumber == "2" || typeNumber == "3")){  //lab data for FF
        copyOutputsFromTAVA();
        writeTAVAName();
        prepareMainProgram();
        prepareTAVASubprogram();
        compileLinkFortanCode();
        HPDOptVariableSelectPtr->rewriteTmpdataFile(projectName, TAVAProjectName);
        HPDOptVariableSelectPtr->rewriteDataFile(projectName);
        HPDOptVariableSelectPtr->writeAccuracyFile(projectName, numberVars);
    }
    return true;
}

void  HPDOptOptionsPage::createTavaInfoTables(){

    TAVATable1 = new QTableWidget;  // one row per project
    TAVATable1->horizontalHeader()->setDefaultSectionSize(90);

    TAVATable1->setColumnCount(5);

    TAVATable1->horizontalHeader()->setDefaultAlignment(Qt::AlignLeft);
    TAVATable1->verticalHeader()->hide();
    TAVATable1->setShowGrid(false);
    connect(TAVATable1->horizontalHeader(), SIGNAL(sectionClicked(int)), this, SLOT(on_section1Clicked(int)));

    TAVATable2 = new QTableWidget;  // one row per project
    TAVATable2->horizontalHeader()->setDefaultSectionSize(90);

    TAVATable2->setColumnCount(5);

    TAVATable2->horizontalHeader()->setDefaultAlignment(Qt::AlignLeft);
    TAVATable2->verticalHeader()->hide();
    TAVATable2->setShowGrid(false);
    connect(TAVATable2->horizontalHeader(), SIGNAL(sectionClicked(int)), this, SLOT(on_section2Clicked(int)));
}

void  HPDOptOptionsPage::fillTavaInfoTables(){

    QStringList dirs;
    QString dirName = "*";
    homeDir = QDir::homePath();
    dirs = homeDir.entryList(QStringList(dirName),
                             QDir::Dirs | QDir::NoDotAndDotDot);
    // if analytical
    if (typeNumber == "1"){
       dirs = findDirs(dirs);  // eliminates directories w/o R000.pe1
    } else {
       dirs = findLabDirs(dirs);  // eliminates directories w/0 R000z.file
    }
    showDirs(TAVATable1, dirs,"TAVA");
    showDirs(TAVATable2, dirs,"TAVA");
    TAVATable1->setSelectionBehavior(QAbstractItemView::SelectRows);
    TAVATable2->setSelectionBehavior(QAbstractItemView::SelectRows);
}

QStringList HPDOptOptionsPage::findDirs(const QStringList &dirs)
{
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

QStringList HPDOptOptionsPage::findLabDirs(const QStringList &dirs)
{
    QStringList foundDirs;
    for (int i = 0; i < dirs.size(); ++i) {

        QDir dir(homeDir.absoluteFilePath(dirs[i]));
        QFile file(dir.absoluteFilePath("R000.pe1"));
        QFile uFile(dir.absoluteFilePath("UMDFL.opt"));
        QFile zFile(dir.absoluteFilePath("R000z.file"));

        // Does directory have files named UMDFL.opt and R000.pe1?  If so, it is a Variablilty Analysis Project
        if ( uFile.exists() && file.exists() && zFile.exists()){
            foundDirs << dirs[i];
        }
    }
    return foundDirs;
}

// Display projects of the chosen project type or datafiles of format 2
void HPDOptOptionsPage::showDirs(QTableWidget *theTable, const QStringList &dirs, const QString projectType)
{
    QString aName;
    QFileInfo fileInfo;
    QStringList labels;

    int row;

    theTable->clear();

    int currentRowCt = theTable->rowCount();
    for (int i = currentRowCt - 1; i >= 0; i--){
        theTable->removeRow(i);
    }

    row = 0;

    if (OptToolsName == "CC"  && (typeNumber == "2" || typeNumber == "3") ){
        labels << tr(" ") << tr("Name") << " " << tr("Date") << "";
    } else {
        labels << tr(" ") << tr("Name") << tr("# Runs") << tr("Date") << "";
    }

    theTable->setHorizontalHeaderLabels(labels);

    if (OptToolsName == "CC"  && (typeNumber == "2" || typeNumber == "3")){
        QStringList filters;
        QDir dir(homeDir.absoluteFilePath("MF/zDataFiles"));
        QString aPath = QDir::homePath();
        filters << "*.dat" << "*.file";
        QStringList fileNames;
        QDateTime fileDate;
        QString fileDateString;
        dir.setNameFilters(filters);
        dir.setFilter(QDir::Files);
        dir.setSorting(QDir::Time | QDir::Reversed);
        aPath = QDir::homePath() + "/MF/zDataFiles/";
        fileNames = dir.entryList();
        for (int i = 0; i < fileNames.size(); i++){
            bool formatDataType = findDataFileType(fileNames[i]);  // format 1 test
            if (formatDataType){
                QTableWidgetItem *dirNamesItem = new QTableWidgetItem(fileNames[i]);

                QTableWidgetItem *dirDatesItem = new QTableWidgetItem();
                row = theTable->rowCount();
                theTable->insertRow(row);
                theTable->setItem(row, 1, dirNamesItem);
                fileInfo = QFileInfo(aPath + fileNames[i]);
                fileDate = fileInfo.lastModified();
                fileDateString = fileInfo.lastModified().toString("MMMM d yyyy");
                dirDatesItem->setData(0, fileDate);
                theTable->setItem(row, 3,  dirDatesItem);
            }
        }
    } else {
    for (int i = 0; i < dirs.size(); ++i) {
        QDir dir(homeDir.absoluteFilePath(dirs[i]));

        QTableWidgetItem *dirNameItem = new QTableWidgetItem(dirs[i]);
        QString fileProjectType = findProjectType(dirs,i);

        if (fileProjectType == projectType){

           QString projectRuns = findProjectRuns(dirs,i);

           QTableWidgetItem *dirRunsItem = new QTableWidgetItem(projectRuns);

           QTableWidgetItem *dirDatesItem = new QTableWidgetItem();

           aName = dir.dirName();
           row = theTable->rowCount();
           theTable->insertRow(row);
           theTable->setItem(row, 1, dirNameItem);

           theTable->setItem(row, 2, dirRunsItem);
        // treat this as the date for the run
           fileInfo = QFileInfo(homeDir.absoluteFilePath(dirs[i]));
           projectDate = fileInfo.lastModified();
           projectDateString = fileInfo.lastModified().toString("MMMM d yyyy");

           dirDatesItem->setData(0, projectDate);
           theTable->setItem(row, 3,  dirDatesItem);
        }
     }
  }
    // show projects or datafiles in order of most recent
    theTable->resizeColumnsToContents();
}

QString HPDOptOptionsPage::findProjectType(const QStringList &dirs, const int i)
{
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
    if (third > 7){
        third = 0;  // unknown type
    }
    // but Sensit has a TAVA number in pe1
    if (third == 6){
        // check if this is a Sensit project

        if (inputFile2.exists())
        {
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

bool  HPDOptOptionsPage::findDataFileType(QString aFileName){
    // check if file starts with one number followed by  integers or
    // a float number
    // if integer, then it is not type one
    QDir dir(homeDir.absoluteFilePath("MF/zDataFiles"));
    QFile inputFile(dir.absoluteFilePath(aFileName));
    QString aLine;
    QStringList aSplit;
    int possibleNoVars;
    bool done = false;

    bool result = false;
    if (inputFile.exists()){
        inputFile.open(QIODevice::ReadOnly);
        QTextStream in(&inputFile);
        aLine = in.readLine();
        aSplit =  aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
        if (aSplit.size() != 1){  // first entry should be number of variables
            result = false;
            inputFile.close();
            return result;
        }
        // maybe have a data file

         possibleNoVars = aSplit[0].toInt();
         if (!(possibleNoVars > 0 && possibleNoVars < 7)){ // ???
               result = false;
               inputFile.close();
               return result;
         }
         // the next non-blank line should have a float
         // if it is float, then it is format 1
         while (!done && !in.atEnd()){
             aLine = in.readLine();

             aSplit =  aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
             if ( aSplit.length() != 0 ){ // do not test blank lines
                 // is this a float?
                 //format 1 or simple format
                     result = aSplit[0].contains(".");
                     done   = true;
                     inputFile.close();
                     return result;
             }

         }

        result = true;
        inputFile.close();
    }
    return result;
}

QString HPDOptOptionsPage::findProjectRuns(const QStringList &dirs, const int i) {
    QDir dir(homeDir.absoluteFilePath(dirs[i]));
    QFile inputFile(dir.absoluteFilePath("R000.run"));
    inputFile.open(QIODevice::ReadOnly);
    QTextStream in(&inputFile);
    QString runs;
    in >> runs;  // the number of project runs
    inputFile.close();
    return runs;
}

void HPDOptOptionsPage::on_section1Clicked(int theCol){

    if ( theCol == 1){  // sort by name

        // show projects in alphabetic order
        TAVATable1->sortByColumn(1,Qt::AscendingOrder);

        TAVATable1->selectRow(0);
        currentProjectName1 = TAVATable1->item(0,1)->text();
    }
    if ( theCol == 3 ){ // sort by date/time

        // show projects in order of most recent
        TAVATable1->sortByColumn(3,Qt::DescendingOrder);
        TAVATable1->selectRow(0);

        currentProjectName1 = TAVATable1->item(0,1)->text();
    }
}

void HPDOptOptionsPage::on_section2Clicked(int theCol) {

    if ( theCol == 1){  // sort by name

        // show projects in alphabetic order
        TAVATable2->sortByColumn(1,Qt::AscendingOrder);

        TAVATable2->selectRow(0);
        currentProjectName2 = TAVATable2->item(0,1)->text();

    }
    if ( theCol == 3 ){ // sort by date/time

        // show projects in order of most recent
        TAVATable2->sortByColumn(3,Qt::DescendingOrder);
        TAVATable2->selectRow(0);

        currentProjectName2 = TAVATable2->item(0,1)->text();

    }
}

void HPDOptOptionsPage::copyOutputsFromTAVA() {
    // copy the specified  files to the Optimization project
    // and split any lab data to data files for mean and sigma
    int theRow;

    QString theTAVAFileName;
    QString fullTAVAPath;
    QString fullNewPath;
    QString newName1 = "R000z1.file";
    QString newName2 = "R000z2.file";

    QString fullNewName;
    theRow = TAVATable1->currentRow();

    currentProjectName1 = TAVATable1->item(theRow,1)->text();

    TAVAProjectName = TAVATable1->item(theRow,1)->text();  // analytical or zmean

    for (int i = 0 ; i < FilesToCopy.size(); i++) {
        theTAVAFileName = FilesToCopy[i];
        fullTAVAPath = QDir::homePath() + "/" + TAVAProjectName + "/" + FilesToCopy[i];
        fullNewPath = QDir::homePath() + "/" + projectName + "/" + FilesToCopy[i];
        QFile::copy ( fullTAVAPath, fullNewPath ) ;
    } //end for

    // change lab data file name
    fullTAVAPath = QDir::homePath() + "/" + TAVAProjectName + "/R000z.file" ;
    fullNewName = QDir::homePath() + "/" + projectName + "/R000z1.file" ;
    QFile::copy(fullTAVAPath,fullNewName);

    if (typeNumber == "2") {
        // also copy for sigma
        theRow = TAVATable2->currentRow();
        currentProjectName2 = TAVATable2->item(theRow,1)->text();

        TAVASigmaProject = TAVATable2->item(theRow,1)->text();
        fullTAVAPath = QDir::homePath() + "/" + TAVASigmaProject + "/R000z.file" ;
        fullNewPath = QDir::homePath() + "/" + projectName + "/R000z2.file";
        QFile::copy ( fullTAVAPath, fullNewPath ) ;
    }
    splitLabData(newName1, labMean);
    splitLabData(newName2, labSigma);
}

void HPDOptOptionsPage::reinit(){

    if (layout == nullptr){
      fillProjectInfoTables();
      fillWindowInfoTables();
      fillTavaInfoTables();

      on_section1Clicked(3);
      on_section2Clicked(3);

    }
    // if analytical or z mean lab data, layout 1
    if (typeNumber == "2") {
    // to allow defining 2 tava projects, layout 2
       defineLayout2();
    }else {
       defineLayout1();
    }
}

void HPDOptOptionsPage::splitLabData(const QString newName, const QString labData) {

    QDir dir(homeDir.absoluteFilePath(projectName));

    QFile labFile(dir.absoluteFilePath(newName));
    QFile dataFile(dir.absoluteFilePath(labData));

    if (labFile.open(QIODevice::ReadOnly) &&
        dataFile.open(QIODevice::WriteOnly)) {
        QTextStream input(&labFile);
        QTextStream output(&dataFile);
        QString aLine;
        QStringList firstSplit;
        // read the number of variables from the first line
        aLine = input.readLine();
        firstSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
        numberVars = firstSplit[0].toInt();
        // then read that number of lines
        for (int i = 0; i < numberVars; i ++) {
            aLine = input.readLine();
        }
        // copy the remaining lines to the data file
        while (!input.atEnd()){
            aLine = input.readLine();
            output << aLine + "\n";
        }
        labFile.close();
        dataFile.close();
    }
}

void HPDOptOptionsPage::prepareMainProgram() {
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile oldMain(dir.absoluteFilePath("R000m.f"));
    QFile labMain(dir.absoluteFilePath("R000m_s.f"));
    QFile aFile( someFortranSource + "f3.txt");

    QString parameterString;

    if (oldMain.open(QIODevice::ReadOnly) &&
        labMain.open(QIODevice::WriteOnly)) {

        QTextStream input(&oldMain);
        QTextStream output(&labMain);

        QString aLine;
        QString noVar = QString::number(numberVars);

        if (numberVars == 1){  // when one variable
            aLine = "       program tava";
            output << aLine + "\n";
            aLine = "       dimension zval(24389)";
            output << aLine + "\n";
        } else {
       // copy first two lines of old to new main
            aLine = input.readLine();
            output << aLine + "\n";
            aLine = input.readLine();
            output << aLine + "\n";
        }

        // add a line with the maximum number variables
            parameterString =  "       parameter(maxv=" + noVar + ")";
            output << parameterString + "\n";
        // add fixed text for lab data

         if (aFile.open(QIODevice::ReadOnly)  )
         {
            QTextStream input(&aFile);
            aLine =  input.readAll();

            aFile.close();

            output << aLine;
            aFile.close();
         }
         oldMain.close();
         labMain.close();
   }
 }

void HPDOptOptionsPage::prepareTAVASubprogram() {
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile oldSub(dir.absoluteFilePath("R000.f"));
    QFile labSub(dir.absoluteFilePath("R000t_s.f"));
    QFile bFile( someFortranSource + "f1.txt");
    QFile cFile( someFortranSource + "f2.txt");

    if (oldSub.open(QIODevice::ReadOnly) &&
        labSub.open(QIODevice::WriteOnly)) {

        QTextStream input(&oldSub);
        QTextStream output(&labSub);

        QString aLine;
        QString noVar = QString::number(numberVars);

       // read first two lines of old
        aLine = input.readLine();
        aLine = input.readLine();

        // add fixed text for lab data

        if (bFile.open(QIODevice::ReadOnly)  )
        {
             QTextStream input(&bFile);
             aLine =  input.readAll();
             output << aLine;
             bFile.close();
        }

        //then add the lines from the input down to z=
        aLine = input.readLine();
        while (!aLine.contains("z=")){
             output << aLine + "\n";
             aLine= input.readLine();
         }

        aLine = "       zmean=zfnc" + noVar +
                "(zab1,zbc1,zca1,zhigh1,zmid1,zlow1,zdata1,x)";
        output << aLine + "\n";

        // add fixed text for lab data

        if (cFile.open(QIODevice::ReadOnly)  )
         {
                QTextStream input(&cFile);
                aLine =  input.readAll();
                output << aLine;
                cFile.close();
        }
        oldSub.close();
        labSub.close();
   }
 }

void HPDOptOptionsPage::compileLinkFortanCode() {

    int len;
    QString aName = homeDir.absoluteFilePath(projectName);

    QString prog;  // compile and link command
    QString iFort = "ifort -diag-file=errorfile.txt  -O -o ";
    QString fprogName;
    QString sminName;
    QString denName;
    QString sdenName;
    QString fzpaName;
    QString zfuncName;

    QDir::setCurrent(aName);

    if (HPDOptToolsPagePtr->getComputationMethod() == "1" ||
            typeNumber == "3") {
        // tava computation
       fprogName = tavaFortranObjects  + "zfprog10d-3.o";
       sminName  = tavaFortranObjects + "smin.o" ;
       denName   = tavaFortranObjects + "denf" + QString::number(numberVars) + ".o";
       fzpaName  = tavaFortranObjects + "fzpa.o" ;
       zfuncName = optFortranObjects  + "zfnc" + QString::number(numberVars) + ".o";
       prog = iFort + theExeFile + " " + mainSourceFile + " "  + subprogramSourceFile + " "
               + fprogName + " " + sminName + " " + denName + " "
               + fzpaName + " " + zfuncName;

    } else {
        // direct computation
        fprogName = optFortranObjects + "zfprog10d-3.o";
        sminName  = optFortranObjects + "smin.o" ;
        denName   = optFortranObjects + "zdenf" + QString::number(numberVars) + ".o";
        sdenName  = optFortranObjects + "sdenf" + QString::number(numberVars) + ".o";
        zfuncName = optFortranObjects + "zfnc" + QString::number(numberVars) + ".o";
        prog = iFort + theExeFile + " " + mainSourceFile + " "  + subprogramSourceFile + " "
                + fprogName + " " + sminName + " " + denName + " "
                + sdenName + " " + zfuncName;
    }
     // compile and link
    len = HPDVAOutputVariablesPagePtr->executeCommand(prog, projectName);
    if (len != 0){
         // display error, and return to page
     }
}

void  HPDOptOptionsPage::writeTAVAName() {
    twoNames = TAVAProjectName;
    if (typeNumber == "2")
        twoNames = twoNames + " " + TAVASigmaProject;
    HPDOptToolsPagePtr->writeSingleLineFile(TAVANameFile,twoNames,projectName);
}

QString HPDOptOptionsPage::getDisplayNames() {
   QString displayNames;
   QString Spaces = QString(QChar::Nbsp) +
           QString(QChar::Nbsp) +
           QString(QChar::Nbsp) +
           QString(QChar::Nbsp);
   displayNames  = TAVAProjectName;
   if (typeNumber == "2")
       displayNames = displayNames + Spaces + TAVASigmaProject;
   return displayNames;
}

bool HPDOptOptionsPage::testForNormal() {
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile varDef(dir.absoluteFilePath("R000.top"));
    bool result;
    result = true;
    if (varDef.open(QIODevice::ReadOnly) ) {
        QString aLine;
        QStringList aSplit;
        QTextStream input(&varDef);

        while (!input.atEnd()){
            aLine = input.readLine();
            aSplit =  aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
            if (aSplit[4] != "1") {
                // non Normal case
                result = false;
            }
        }
        varDef.close();
        if (!result) {
            // error if not all normal for
            // CC and Mixed optimization
            QMessageBox::warning(this, "", "Other than normal distribution type detected. \n All distribution types of your TAVA run must be normal.\n Go back to your TAVA run & change it.");
        }
    }
    return result;
}

void HPDOptOptionsPage::copyLabData() {
    // copy the specified  files to the Optimization project
    // and use zsiml.exe to generate the coefficient files
    int theRow;
    int len;

    QString CompiledToolsLocation = theCompiledTools +"/LabData/";
    QString dirName = homeDir.absoluteFilePath(projectName);
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile dataFile(dir.absoluteFilePath("R000Zsimp.file"));

    QString fullDataPath;
    QString fullNewPath;

    QString prog;  // execute command

    QString fullNewName;

    theRow = TAVATable1->currentRow();

    dir.cd(dirName);
    QDir::setCurrent(dirName);

    theDataFileName = TAVATable1->item(theRow,1)->text();  // zmean file

    fullDataPath = QDir::homePath() + "/MF/zDataFiles/" + theDataFileName;
    fullNewPath  = dirName + "/R000z1.file";
    QFile::copy ( fullDataPath, fullNewPath );

    // then copy to R000Zsimp.file
    if (dataFile.exists()){dataFile.remove();}
    fullNewPath = dirName + "/R000Zsimp.file";
    QFile::copy ( fullDataPath, fullNewPath );

    // generate Coef.file and Z000.file
    prog = CompiledToolsLocation + "zsimu1.exe";

   //  by executing zsimul.exe
   len = HPDVAOutputVariablesPagePtr->executeCommand(prog, projectName);

   // copy outputs to new names
   fullDataPath = dirName + "/Coef.file" ;
   fullNewName = dirName + "/Coef1.file" ;
   QFile::copy(fullDataPath,fullNewName);
   fullDataPath = dirName + "/Z000.file" ;
   fullNewName = dirName + "/Z0001.file" ;
   QFile::copy(fullDataPath,fullNewName);

   if (typeNumber == "2"){  // same for the sigmas
       theRow = TAVATable2->currentRow();
       theSigmaFileName = TAVATable2->item(theRow,1)->text();
       fullDataPath = QDir::homePath() + "/MF/zDataFiles/" + theSigmaFileName;
       fullNewPath = dirName + "/R000z2.file";
       QFile::copy ( fullDataPath, fullNewPath );

       // then copy to R000Zsimp.file
       if (dataFile.exists()){dataFile.remove();}
       fullNewPath = dirName + "/R000Zsimp.file";
       QFile::copy ( fullDataPath, fullNewPath );

      // execute again
      len = HPDVAOutputVariablesPagePtr->executeCommand(prog, projectName);

     // copy outputs to new names
     fullDataPath = dirName + "/Coef.file" ;
     fullNewName = dirName + "/Coef2.file" ;
     QFile::copy(fullDataPath,fullNewName);
     fullDataPath = dirName + "/Z000.file" ;
     fullNewName = dirName + "/Z0002.file" ;
     QFile::copy(fullDataPath,fullNewName);
   }
   len++; // to remove compiler warning, should do error check
}

void HPDOptOptionsPage::generateFortran() {
    QString fullDataPath;
    QString fullNewName;
    QString dirName = homeDir.absoluteFilePath(projectName);
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile xlim1(dir.absoluteFilePath("xlim1.f"));
    QFile xlim2(dir.absoluteFilePath("xlim2.f"));

    QFile z0001(dir.absoluteFilePath("Z0001.file"));
    QFile z0002(dir.absoluteFilePath("Z0002.file"));

    QString aLine;
    // copy header for xlim1
    fullDataPath = someFortranSource + "f1s1.txt" ;
    fullNewName = dirName + "/xlim1.f" ;
    QFile::copy(fullDataPath,fullNewName);

    xlim1.open(QIODevice::Append);
    z0001.open(QIODevice::ReadOnly);
    QTextStream output(&xlim1);
    QTextStream input(&z0001);

    // add the code in z0001 to xlim1
    while(!input.atEnd()){
        aLine = input.readLine();
        output << aLine + "\n";
    }
    aLine = "      return";
    output << aLine + "\n";
    aLine = "      end";
    output << aLine + "\n";

    z0001.close();
    xlim1.close();

    // if lab has sigma, also generate xlim2
    if (typeNumber == "2"){
        QTextStream output(&xlim2);
        QTextStream input(&z0002);
        // copy header for xlim1
        fullDataPath =  someFortranSource + "/f1s2.txt" ;
        fullNewName = dirName + "/xlim2.f" ;
        QFile::copy(fullDataPath,fullNewName);
        xlim2.open(QIODevice::Append);
        z0002.open(QIODevice::ReadOnly);
        // add the code in z0001 to xlim1
        while(!input.atEnd()){
            aLine = input.readLine();
            output << aLine + "\n";
        }
        aLine = "      return" ;
        output << aLine + "\n";
        aLine = "      end";
        output << aLine + "\n";

        z0002.close();
        xlim2.close();
    }

    // if lab does not have sigma, copy from sources
    // directory
    if (typeNumber == "3"){

        // copy header for xlim1
        fullDataPath = someFortranSource + "/xlim2.f" ;
        fullNewName = dirName + "/xlim2.f" ;
        QFile::copy(fullDataPath,fullNewName);
    }
}

void HPDOptOptionsPage::compileLabFortran() {
    int len;
    QString prog;  // compile and link command
    QString iFort = "ifort -Bstatic -diag-file=errorfile.txt  -O -o ddmean2_1.exe ";
    QString fprogName = optFortranObjects + "ddmean2_35.o ";
    QString subName = optFortranObjects + "ddsub1.o ";

    if (withTarget){
        if (typeNumber == "2"){
            // mean and sigma lab data
            iFort = "ifort -Bstatic -diag-file=errorfile.txt  -O -o tzmain.exe ";
            fprogName =   optFortranObjects + "tzmain1_35.o ";
            prog = iFort + fprogName + " xlim1.f xlim2.f";
            len = HPDVAOutputVariablesPagePtr->executeCommand(prog, projectName);

            iFort = "ifort -Bstatic -diag-file=errorfile.txt  -O -o minsig.exe ";
            fprogName = optFortranObjects + "minsig.o ";

            prog = iFort + fprogName  + " xlim1.f xlim2.f";
        }
        if (typeNumber == "3"){
            // no sigma lab data
            iFort = "ifort -Bstatic -diag-file=errorfile.txt  -O -o tzmain.exe ";
            fprogName = optFortranObjects + "tzmain2_35.o ";
            prog = iFort + fprogName + " xlim1.f";
        }
    } else {
            prog = iFort + fprogName + subName + " xlim2.f";
    }

     // compile and link
    len = HPDVAOutputVariablesPagePtr->executeCommand(prog, projectName);
    if (len != 0){
         // display error, and return to page
     }
 }

QString  HPDOptOptionsPage::getLabDisplayNames() {

    QString Spaces = QString( QChar::Nbsp ) +
                     QString( QChar::Nbsp ) +
                     QString( QChar::Nbsp ) +
                     QString( QChar::Nbsp );
    QString displayNames;
    displayNames = theDataFileName;
    if ( typeNumber == "2" )
        displayNames = displayNames + Spaces + theSigmaFileName;
    return displayNames;
}
