// copyright 2020 Variability Associates

#include <QtGui>
#include "VariabilityWizard.h"
#include "HPDVA/HPDVAToolsPage.h"
#include "HPDVA/HPDVARandomVariablesPage.h"
#include "HPDVA/HPDVAConstraintVariablesPage.h"
#include "HPDVA/HPDVADensityVariablePage.h"
#include "HPDVA/HPDVAOutputVariablesPage.h"
#include "HPDVA/HPDVAOldProjectPage.h"
#include "HPDVA/HPDVAOptionsPage.h"
#include "HPDVA/HPDVAResultsPage.h"
#include "HPDVA/FilesDialog.h"

extern HPDVAToolsPage * HPDVAToolsPagePtr;
extern HPDVARandomVariablesPage *HPDVARandomVariablesPagePtr;
extern HPDVAConstraintVariablesPage *HPDVAConstraintVariablesPagePtr;
extern HPDVAOutputVariablesPage *HPDVAOutputVariablesPagePtr;
extern HPDVAOldProjectPage *HPDVAOldProjectPagePtr;
extern HPDVAOptionsPage *HPDVAOptionsPagePtr;
extern HPDVAResultsPage *HPDVAResultsPagePtr;
extern VariabilityWizard *HPDVariabilityWizardPtr;

HPDVAOutputVariablesPage::HPDVAOutputVariablesPage(QWidget *parent)
    : QWizardPage(parent)
{
    homeDir = QDir::homePath();
    createProjectInfoTable();

    theAccurFile     = "R000.accur"; // currently set to "4"

    theFirstPermFile = "R000.pe1";  // has 6 numbers;
                                    // 1. number random variables
                                    // 2. number constraint equations
                                    // constraint number is 1 except for
                                    // failure rate projects
                                    // 3. tool number
                                    // 4. spread number
                                    // spread is 1 except for the
                                    // data option
                                    //  5. nunmber of segmentation levels
                                    // segmentation levels is usually 1
                                    //  6.  number of integrations
                                    //  this number is dependent currently
                                    //  only on the number of random variables
    theSecondPermFile = "R000.pe2"; // has a sequence of numbers
    theThirdPermFile  = "R000.pe3"; // has a sequence of letters
    theRawCodeFile    = "R000.tmp"; // user input for the definition of z
    theDatFile        = "R000.dat";
    theOutFile        = "R000.out";
    theDenFile        = "R000.den";   // file generated from execution, has the density distribution
    theCumFile        = "R000.cum";   // file generated from execution, has the cumulative distribution
    theAnsFile        = "R000.ans";
    anotherAnsFile    = "R000.scr";   // Linz-2 results
    theTmpAnsFile     = "tmp.out";    // file generated from execution of sensit within TAVA
                                      // added to the answer file
    theRunFile        = "R000.run";   // has the number of runs
    theRunListFile    = "R000.runs";  // has a list of run numbers
    theTopFile        = "R000.top";   // has user defined random variables
    theFortranFile    = "R000.f";     // has the user statement plus subprogram and terminators
                                      // is a compilable program
    anObjectFile      = "R000.o";     // result of compilation of R000.f
    theExeFile        = "R000s.exe";  // executable for sensitivity analysis
    anExeFile         = "R000.exe";   // executable for TAVA
    theSensitFile     = "sensit.o";
    theZSensitFile    = "zsensit.o";  // sensit with full sensit analysis
    thePartialZSensit = "zsensit2.o"; // sensit with partial sensit analysis

    TavaSensitFile    = "sensitiv.o";
    TavaWSensitFile   = "sensitiv2.o";

    TavaZSensitFile   = "zsensitiv.o";  // Tava z data with no previous sensit
    TavaPrevZSensit   = "zsensitiv2.o"; // Tava z data with previous sensit
    theLinearObjectFile = "Linear.o";   // Linear
    theLinzObjectFile = "Linz.o";       // Linz
    theZMomentFile    = "Zmoment.dat";  // used for non normal Linz variable

    RedefSensit       = "sendef.o";     // Redefines Sensitivity
    MMTSimulFile      = "simul.o";
    MMTZSimulFile     = "zsimul.o";
    MMTExeFile        = "simul.exe";
    MMTHistExeFile    = "rdhist5.exe";
    MMTNumfile        = "simul.num";     // Number of simulations in MMT
    MMTOptFile        = "opt.dat";       // Also an MMT Option, but always has "2 5"
    MMTOptionFile     = "MMT.opt";      // MMT Option file has '1' or '2', 2 means simulation only
    OptionFile        = "UMDFL.opt";  // option for expression, subroutine,"
    PearsonExeFile    = "pearsonfit.exe"; // Pearson fit
    PearsonParmFile   = "pearson.par";    // parameters for Pearson fit plot
    PearsonFormulaFile = "pearsonformula.txt";
    PearsonDataFile   = "ff.dat";         // fit data
    PearsonDenFile    = "ff.den";
    theVarFile        = "R000.var";   // random variable names
    theSubFile        = "sense.sub";  // name of subroutine for TAVA after Sensit
    theTmpDatFile     = "tmp.dat";    // contains paths to various files, and
                                      // parameters such as number of variables,
                                      // important to the
                                      // Fortran execuables
    theTmpOutFile     = "tmp.out";

    theDenPlotFile    = "out.den";    // data for xyplot of density distribution
    theCumPlotFile    = "out.cum";    // data for xyplot of cumulative distribution

    theDenJpegFile    = "outden.jpeg";
    theCumJpegFile    = "outcum.jpeg";

    theDenPsFile      = "outden.ps";
    theCumPsFile      = "outcum.ps";

    theDenParmFile    = "den.par";    // parameter file for density plot
    theThickDenParmFile = "denThick.par"; // parameter file for density plot with bold font and thick lines
    theCumParmFile    = "cum.par";    // parameter file for cumulative plot

    theMaxFile        = "R000.max";
    theMuxFile        = "R000.mux";
    theNumFile        = "R000.num";
    theContribFile    = "R000.cntrb";
    thePlotFile       = "R000.plt";
    theHistFile       = "hist.den";
    theNewHistFile    = "Hist.den";

    theMainFile       = "R000m.f";

    // TAVA object files
    TavaOneRVFile     = "fprog1d-3.o";   // z formula 1 random variable
    TavaMoreRVFile    = "fprog10d-3.o";  // z formula > 1 random variable
    ZTavaOneRVFile    = "zfprog1d-3.o";  // z data 1 random variable
    ZTavaMoreRVFile   = "zfprog10d-3.o"; // z data > 1 random variable

    TavaMinFile       = "smin.o";
    TavaProbability   = "fzpa.o";

    FRateOneRVFile    = "prog-1-1d.o";
    FRate2OneRVFile   = "prog1N.o";  // Advanced Failure Rate for one variable
    FRateMoreRVFile   = "prog-1-10c.o";
    FRate2MoreRVFile  = "prog10N.o"; // Advanced Failure Rate for more than one variable

    FRate2Pzs         = "pzs.o";  // pz1, pz2, pz3
    FRate2Utils       = "sxutil.o";
    // limited to 9 variables
    ZFRateOneRVFile   = "zprog-1-1d.o";
    ZFRate2OneRVFile  = "zprog1N.o"; // Advanced Failure Rate of one z data
    ZFRateMoreRVFile  = "zprog-1-10c.o";
    ZFRate2MoreRVFile = "zprog10N.o"; // Advanced Failure Rate of more than one z data

    // Contribution analysis files
    angleContribFile     = "Contribs.txt";
    theCAAnsFile         = "CAAns.txt";
    theTextFile          = "TextAns.txt";
    theSimpleSpreadsFile = "CrossSimple.txt"; // CrossTerms without extra html
                                              // and with variable names
    theSimpleAnsFile     = "CASimple.txt";  // Answer File without the extra html for spacing

    theSpreadsFile       = "Spreads.txt";

    theZDataName         = "R000.zfile";
    theConstraintFile    = "R000.tp3";    // constraints for FRate

    momentExeFile        = "momentfit.exe";  // does fit for Linz

    SensitOptFile        = "Sensit.opt";
    SubNamesFile         = "subs.txt";
    zNamesFile           = "data.txt";
    theAdustedDenFile    = "R000.DENA";

    FilesToCopy << theTopFile << theOutFile << theAnsFile << theRawCodeFile << theMaxFile <<
                   theMuxFile << theNumFile << theContribFile << theFortranFile <<
                   theDenFile << theCumFile << theDenPlotFile << theCumPlotFile <<
                   theDenParmFile << theThickDenParmFile <<theCumParmFile << MMTNumfile << PearsonParmFile  << PearsonDenFile <<
                   thePlotFile << theHistFile << theNewHistFile << theConstraintFile << theVarFile << theZDataName <<
                   theDenJpegFile << theCumJpegFile  << theCAAnsFile <<
                   theTextFile << theSpreadsFile << theSimpleSpreadsFile << theSimpleAnsFile <<
                   theDenPsFile << theCumPsFile << theAdustedDenFile <<
                   anotherAnsFile << PearsonFormulaFile << "z.tmp" <<
                   "za.tmp" << "zb.tmp" << "zc.tmp"  << "zd.tmp" << "ze.tmp" <<
                   "zf.tmp" << "zg.tmp" << "zh.tmp" << "zi.tmp" << "zj.tmp";

    theDenFileNames <<  "denf2.o" <<  "denf3.o" <<  "denf4.o" <<  "denf5.o" <<  "denf6.o" <<  "denf7.o" <<  "denf8.o" <<  "denf9.o" <<  "denf10.o" ;

    someFortranSource = QCoreApplication::applicationDirPath() + "/HPDVA/Fortran/CompiledTools/Sources/";
    theCompiledTools  = QCoreApplication::applicationDirPath() + "/HPDVA/Fortran/CompiledTools/Objects/";
    thePlotParameters = QCoreApplication::applicationDirPath() + "/PlotParms/";

    OutputVariablesComplete  << " " << " " << " " << " " << " " << " " << " " << " " << " " << " " << " ";
    dataFiles  << " " << " " << " " << " " << " " << " " << " " << " " << " " << " " << " ";
    subprogramFiles   << " " << " " << " " << " " << " " << " " << " " << " " << " " << " " << " ";


    theVariableNumber = 0;  // for constraint variables
    theVariableName = "z";  // for default variable name

    enterText = tr("ENTER Fortran Statement(s) for ") ;

    createExampleTable();
    fillExampleTable();
    createFortanCode();
    createMMTSamplesTable();
}

void  HPDVAOutputVariablesPage::initializePage()
{
    QTableWidgetItem *dummyWidgetItem;
    QStringList labels;
    projectType = HPDVAToolsPagePtr->getVAtoolsName() ;
    if (HPDVAToolsPagePtr->getProjectState() == HPDVAToolsPagePtr->testNewState() ||
        HPDVAToolsPagePtr->getProjectState() == HPDVAToolsPagePtr->testrerunState()){
        projectName = HPDVAToolsPagePtr->getVAprojectName();
     }
     if (HPDVAToolsPagePtr->getProjectState() == HPDVAToolsPagePtr->testOldState() ){
         projectName = HPDVAOldProjectPagePtr->getVAprojectName();
     }

    defineLayout();

    QTableWidgetItem *ToolSelected   = new QTableWidgetItem(tr("Tool You Selected: "));
    QTableWidgetItem *aToolItem      = new QTableWidgetItem(projectType);
    QTableWidgetItem *DefinitionFor  = new QTableWidgetItem(tr("Definition for: "));
    QTableWidgetItem *aVariableItem  = new QTableWidgetItem(theVariableName);
    QTableWidgetItem *ProjectName    = new QTableWidgetItem(tr("Project Name: "));
    QTableWidgetItem *aProjectName;

    QTableWidgetItem *variablesLabel = new QTableWidgetItem(tr("Random Variable Names: "));
    QTableWidgetItem *variablesDescriptionItem = new QTableWidgetItem(HPDVARandomVariablesPagePtr->getVariableList());

    ToolSelected->setFlags( Qt::NoItemFlags ); // no user interaction
    ToolSelected->setTextColor( Qt::black );

    aToolItem->setFlags( Qt::NoItemFlags ); // no user interaction

    DefinitionFor->setFlags( Qt::NoItemFlags ); // no user interaction
    DefinitionFor->setTextColor( Qt::black );

    aVariableItem->setFlags( Qt::NoItemFlags ); // no user interaction

    ProjectName->setFlags( Qt::NoItemFlags ); // no user interaction
    ProjectName->setTextColor( Qt::black );

    variablesLabel->setFlags( Qt::NoItemFlags ); // no user interaction
    variablesLabel->setTextColor( Qt::black );

    variablesDescriptionItem->setFlags( Qt::NoItemFlags ); // no user interaction

    readTypeNumber();
    readSuprogramInfo();
    readZDataInfo();
    aProjectName   = new QTableWidgetItem(projectName);
    aProjectName->setFlags( Qt::NoItemFlags ); // no user interaction

    numberVariables = HPDVARandomVariablesPagePtr->getNumberVariables();
    numberVariablesString = QString::number(numberVariables);
    variableNames   = HPDVARandomVariablesPagePtr->getVariableNames();

    aToolItem->setTextColor(Qt::red);
    aProjectName->setTextColor(Qt::red);
    aVariableItem->setTextColor(Qt::red);
    variablesDescriptionItem->setTextColor(Qt::red);

    if ( projectType  == "FRate"  || projectType == "Sensit" || projectType  == "MMT" || projectType  == "TAVA"  ||
          projectType  == "Linz"   || projectType == "Linear" || projectType == "FRate-2" ){

        QFont aFont;
        aFont.setItalic(true);

        if (projectType  == "FRate" || projectType == "FRate-2"){

            QStringList theNames = HPDVAConstraintVariablesPagePtr->getConstraintNames();

            theVariableName = theNames[theVariableNumber];

            setTitle(tr("Define ") + theVariableName + " Page ");
            fillExampleTable();
         }
        if (projectType == "MMT"){
            fillMMTSamplesTable();
        }
        labels << " " << tr("CHOOSE an option for the definition of ") + theVariableName << " ";

        // set column 0 not selectable
        for (int i = 0; i <= 1; i++){

           dummyWidgetItem = new QTableWidgetItem("");
           dummyWidgetItem->setFlags(Qt::NoItemFlags);
           projectInfoTable->setItem(i, 0, dummyWidgetItem);
        }

        projectInfoTable->setItem(0, 1, ToolSelected);
        projectInfoTable->setItem(0, 2, aToolItem);
        projectInfoTable->setItem(0, 3, ProjectName);
        projectInfoTable->setItem(0, 4, aProjectName);

        projectInfoTable->setItem(1, 1, DefinitionFor);
        projectInfoTable->setItem(1, 2, aVariableItem);

        projectInfoTable->setItem(1, 3, variablesLabel);
        projectInfoTable->setItem(1, 4, variablesDescriptionItem);

        projectInfoTable->resizeColumnsToContents();

        if ( HPDVAToolsPagePtr->getProjectState() == HPDVAToolsPagePtr->testrerunState()){

            displayOldCode();
        }

        if ( HPDVAToolsPagePtr->getProjectState() == HPDVAToolsPagePtr->testOldState()){

            displayOldCode();
        }
        if ( typeNumber == "1" && HPDVAOptionsPagePtr->getFormulaState()==
             HPDVAOptionsPagePtr->formula){

            createFormulaButton();
        }
        if (typeNumber == "2"){

            createSubprogramButton();
        }
        if (typeNumber == "3"){

            createDataButton();
        }
   }
   FortranCodeInfo->setTextColor(Qt::red);
}

int HPDVAOutputVariablesPage::nextId() const {
    HPDVAOutputVariablesPagePtr->resetButtons();  // has back button

    if ( HPDVARandomVariablesPagePtr->getMasterState()){
         if (typeNumber == "1"  && HPDVAOptionsPagePtr->getFormulaState() !=
                 HPDVAOptionsPagePtr->formula)
         HPDVAOutputVariablesPagePtr->displayMasterCode();
    }

 //   if ( HPDVAOutputVariablesPagePtr->projectType  == "FRate" ||
  //           HPDVAOutputVariablesPagePtr->projectType  == "FRate-2"){
  //          // update page with new variable name
  //          HPDVAOutputVariablesPagePtr->updateName();
 //     }
    if ( HPDVAToolsPagePtr->getProjectState() == HPDVAToolsPagePtr->testrerunState()){
         if (typeNumber != "3")
         HPDVAOutputVariablesPagePtr->displayOldCode();
    }
    if ( HPDVAToolsPagePtr->getProjectState() == HPDVAToolsPagePtr->testOldState()){
         if (typeNumber != "3")
         HPDVAOutputVariablesPagePtr->displayOldCode();
    }
    if ( HPDVAOutputVariablesPagePtr->projectType  == "FRate" ||
         HPDVAOutputVariablesPagePtr->projectType  == "FRate-2"){
        // update page with new variable name
         HPDVAOutputVariablesPagePtr->updateName();
    }
    return VariabilityWizard::HPD_VA_Results_Page;
}

void HPDVAOutputVariablesPage::defineLayout() {

    QScreen *screen = QGuiApplication::primaryScreen();
    QRect theDisplayRect = screen->availableGeometry();
    int theDisplayHeight = theDisplayRect.height();
    int theDisplayWidth = theDisplayRect.width();

    int aHeight;
    int aWidth;

    aHeight = (80*theDisplayHeight)/100; //int(0.80*theDisplayHeight);
    aWidth  = (85*theDisplayWidth)/100; //int(0.85*theDisplayWidth);

    QVBoxLayout *layout = new QVBoxLayout;

    layout->addWidget(projectInfoTable , 1);
    layout->addWidget(exampleTable, 5);
    layout->addWidget(FortranCodeInfo, 10);
    if (projectType == "MMT"){
        layout->addWidget(samplesTable, 1);
    }
    setLayout(layout);
    setTitle(tr("Define z Page"));
    setMinimumSize(aWidth,aHeight);
    resize(aWidth,aHeight);
}

void HPDVAOutputVariablesPage::createProjectInfoTable()
{
     projectInfoTable = new QTableWidget(2,7);
     projectInfoTable->horizontalHeader()->setDefaultSectionSize(90);
     projectInfoTable->horizontalHeader()->hide();
     projectInfoTable->verticalHeader()->hide();
     projectInfoTable->setShowGrid(false);
}

void HPDVAOutputVariablesPage::createExampleTable() {
    exampleTable = new QTableWidget(5,4);
    exampleTable->verticalHeader()->hide();
    exampleTable->horizontalHeader()->hide();
    exampleTable->setShowGrid(false);
}

void HPDVAOutputVariablesPage::reInitExampleTable() {
  // clear contents
  exampleTable->clearContents();
  // remove sensit buttons if they exist
  if (exampleTable->cellWidget(1,2) != nullptr)
      exampleTable->removeCellWidget(0,1);
  if (exampleTable->cellWidget(2,2) != nullptr)
      exampleTable->removeCellWidget(1,1);
  exampleTable->setColumnWidth(1, 500);
  exampleTable->setColumnWidth(2, 200);
  exampleTable->setColumnWidth(3, 500);
}

void HPDVAOutputVariablesPage::fillExampleTable() {
    if (typeNumber != "3"){
 //   QTableWidgetItem *dummyWidgetItem;
    QTableWidgetItem *titleDescriptionItem;
    QString labelText = tr("Example Fortran Statements for defining ")
                        + theVariableName ;

    exampleTable->setSelectionMode(QAbstractItemView::NoSelection);

    titleDescriptionItem = new QTableWidgetItem(labelText);
    titleDescriptionItem->setFlags( Qt::NoItemFlags ); // no user interaction

    exampleTable->setItem(0, 1, titleDescriptionItem);
    exampleTable->item(0,1)->setTextColor(Qt::red);

    titleDescriptionItem = new QTableWidgetItem();
    titleDescriptionItem->setText(tr("   pi = 3.14159"));
    titleDescriptionItem->setFlags( Qt::NoItemFlags ); // no user interaction
    titleDescriptionItem->setTextColor(Qt::black);
    exampleTable->setItem(1, 1, titleDescriptionItem );

    titleDescriptionItem = new QTableWidgetItem;
    titleDescriptionItem->setText( "   " + theVariableName + tr(" = x**2 + pi + y"));
    titleDescriptionItem->setFlags( Qt::NoItemFlags ); // no user interaction
    titleDescriptionItem->setTextColor(Qt::black);
    exampleTable->setItem(2, 1, titleDescriptionItem );

    titleDescriptionItem = new QTableWidgetItem;

    titleDescriptionItem->setText( enterText +
            theVariableName  + tr(" Below ") );

    titleDescriptionItem->setTextColor(Qt::red);
    titleDescriptionItem->setBackgroundColor(Qt::cyan);
    titleDescriptionItem->setFlags( Qt::NoItemFlags ); // no user interaction
    exampleTable->setItem(4,1, titleDescriptionItem );
    exampleTable->setColumnWidth(1, 500);
    exampleTable->setColumnWidth(2, 200);
    exampleTable->setColumnWidth(3, 500);
}
    // set column 0 not selectable
        QTableWidgetItem *dummyWidgetItem;
    for (int i = 0; i <= 4; i++){

          dummyWidgetItem = new QTableWidgetItem("");
          dummyWidgetItem->setFlags(Qt::NoItemFlags);
          exampleTable->setItem(i, 0, dummyWidgetItem);

    }
    // set columns 2 and 3 not selectable
    for (int i = 2; i <= 3; i++){
        for (int j= 0; j <= 4; j++){
          dummyWidgetItem = new QTableWidgetItem("");
          dummyWidgetItem->setFlags(Qt::NoItemFlags);
          exampleTable->setItem(j, i, dummyWidgetItem);
        }
    }
    // and column 1 row 3 not selectable
    dummyWidgetItem = new QTableWidgetItem("");
    dummyWidgetItem->setFlags(Qt::NoItemFlags);
    exampleTable->setItem(3, 1, dummyWidgetItem);
}

void HPDVAOutputVariablesPage::clearExampleTable() {
    exampleTable->item(0, 1)->setText("");
    exampleTable->item(1, 1)->setText("");
    exampleTable->item(2, 1)->setText("");
    exampleTable->item(3, 1)->setText("");
    exampleTable->item(4, 1)->setText("");
    exampleTable->item(4,1)->setBackgroundColor(Qt::white);
    exampleTable->setColumnWidth(1, 500);
    exampleTable->setColumnWidth(2, 200);
    exampleTable->setColumnWidth(3, 500);
    exampleTable->item(4,1)->setFlags(Qt::ItemIsAutoTristate);
    exampleTable->item(4, 1)->setText("");
}

void HPDVAOutputVariablesPage::createFortanCode() {
    FortranCodeInfo = new QTextEdit(this);
    FortranCodeInfo->setTextColor(Qt::red);
}

bool HPDVAOutputVariablesPage::validatePage() {
    // write to the file in the project
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile aFile(dir.absoluteFilePath(theFortranFile));
    int len = 0;
    QString aText;
    bool numOK;
    QString theErrors;

    if (typeNumber == "1"  || typeNumber == "2"){
        if (!checkFortranEntry()){
        if ( typeNumber == "1" && HPDVAOptionsPagePtr->getFormulaState()==
                 HPDVAOptionsPagePtr->formula){
             QMessageBox::warning(this, "", tr("Not able to find the Surrogate Model file !"));
        }else{
             QMessageBox::warning(this, "", tr("Please Enter Fortran Statement(s) for z !"));
        }
            return false;  // stay on page
        }
    }
    if (typeNumber == "2"){
        subProgramName = subprogramFiles[theVariableNumber];
        if (!checkSubFile()){
            QMessageBox::warning(this, "", tr("No subprogram file specified!"));
           // return false;  // stay on page  Not necessarily an error, for now continue
        }
    }
    if (typeNumber == "3"){
        if (!checkZFile()){
            QMessageBox::warning(this, "", tr("Not able to find the data file !"));
            return false;  // stay on page
        }
        writeZDataNameFile();
        if ( projectType == "Sensit" && theSensitDataState == "partial" ){
        //     partialSensitRadioButton->isChecked()) {
             // only for sensit analysis
             copyInternalZData();
             writeSingleLineFile(SensitOptFile, "2", projectName);
         }
         else {
             generateInternalZData();
             writeSingleLineFile(SensitOptFile, "1", projectName);
         }
    }
      // stay on same page for next constraint variable definition
    if (projectType == "FRate" || projectType == "FRate-2"){  // generates a file with the constraint rules
    if (theVariableNumber   <  HPDVAConstraintVariablesPagePtr->getNumberConstraints()){
        if (theVariableNumber  + 1 <  HPDVAConstraintVariablesPagePtr->getNumberConstraints()){
               writeFortranFile();  // for intermediate variables, then last constraint written with others
               generateFortranTmpFile();  // saving user input
               generateFortranCodeFile();
               len = checkFortranCode(projectName);   // compiles the subprogram for syntax errors
               if ( len == 0){
               theVariableNumber++;
               // update page with new variable name
               updateName();
               // clear the text edit table on a new run
                   if ( HPDVAToolsPagePtr->getProjectState() == HPDVAToolsPagePtr->testNewState())
                        FortranCodeInfo->clear();
               }
               return false;  // to stay on page // also need to check valid source
        } else{
            // last entry
            int a = 1;
            a++;
        }
       }
    }
    if (projectType == "FRate" || projectType == "FRate-2"){  // generates a file with the constraint rules
           writeConstraintFile();
    }
       if (projectType == "MMT"){
           aText = samplesTable->item(0,2)->text();
           if(aText == tr("< ENTER the Number of Monte Carlo simulations here >") ) {
               //user needs to enter a number
               QMessageBox::warning(this, "", "Please enter a value for the number of simulations!");
               return false;
           }
           // now test it is a number
           if (!aText.toInt(&numOK)){
               QMessageBox::warning(this, "", "Please correct the value for the number of simulations!");
               return false;
           }
       }
       writeAccurFile();
       writeFirstPermFile();
       writeSecondPermFile();
       writeThirdPermFile();
       writeFortranFile();
       generateFortranTmpFile();
       generateFortranCodeFile();
       if (projectType == "TAVA" ){
           generateFortranMainFile();  // generates a main program for TAVA
       }
       if (projectType == "FRate" ) {  // add the fzpn.f files to the Fortran code
           int j, j1;
           QString aName;
           QString aLines;
           j = HPDVAConstraintVariablesPagePtr->getNumberConstraints() + 1;
           j1 = numberVariables  - 1;

           if (aFile.open(QIODevice::Append))
           {
             QTextStream output(&aFile);
             while (j <= j1){
                 aName = "fzp" + QString::number(j) + ".f";
                 QFile bFile(someFortranSource + aName);
                 if (bFile.open(QIODevice::ReadOnly)  )
                 {
                    QTextStream input(&bFile);
                    aLines =  input.readAll();

                    bFile.close();

                    output << aLines;
                 }
                 j++;
             } // end while
             aFile.close();
           } // end if open
       } // end if FRate
   // sabina 11/13/19 ?    if ( projectType != "FRate" && projectType != "FRate-2")
            writeFortranDensityFiles(); // generates, compiles and executes for density do not do for FRate
                                        // or for FRate-2
       len = checkFortranCode(projectName);   // compiles the subprograms for syntax errors
                                   // returns 0 if ok
       if( len == 0){
                   len = compileLinkFortanCode();

                   if (len != 0){ // linker error
                           QMessageBox msgBox;
                           QByteArray line ;
                           QFile inputFile2(dir.absoluteFilePath("linkErrfile.txt"));

                         inputFile2.open(QIODevice::ReadOnly | QIODevice::Text);


                            //while (! inputFile2.atEnd()) {
                                 line =  inputFile2.readAll();
                             //   process_line(line);
                         //   }
                          inputFile2.close();

                           theErrors = tr(" The following linker error was found: \n") +
                                   line;
                           msgBox.setIcon(QMessageBox::Critical);

                           msgBox.setText(theErrors);
                           msgBox.setStandardButtons(QMessageBox::Ok);
                           msgBox.setDefaultButton(QMessageBox::Ok);
                           msgBox.exec();
                           // display error, and return to page

                       return false; // to stay on page

               }
               } else {
                   // check syntax error displayed
                   return false;
              }

       writeTmpDatFile();
       if ( projectType == "MMT" ) {
           writeMMTNumFile();
       }
       runAnalysis();             // executes analysis to display on the results page
       preparePlots(projectType, projectName, theDenFile);  // generates the plot files
       contributionAnalysis();  // for TAVA and Sensit old projects
       copyOutputs(projectName, theRunNumber);
       saveSuprogramInfo();
       saveZDataInfo();
     //  copyMMTFiles();

    if ( len == 0) {
        // if R000.exit exists, the Fortran program returned an error,
        // display the message in the file and stay on the page
        // ?or an early exit
        QFile aFile(dir.absoluteFilePath("R000.exit"));
        QMessageBox msgBox;
        if (aFile.exists()){

            aFile.open(QIODevice::ReadOnly);

            QTextStream in(&aFile);

            theErrors = tr(" The following execution error was found: \n") +
                    in.readAll();

            msgBox.setIcon(QMessageBox::Critical);

            msgBox.setText(theErrors);
            msgBox.setStandardButtons(QMessageBox::Ok);
            msgBox.setDefaultButton(QMessageBox::Ok);
            msgBox.exec();
            // display error, and return to page
            return false;
        } else {

            return true;
        }

    } else {
        return false;
    }
}

void  HPDVAOutputVariablesPage::runAnalysis() {
    QString aCommand;
    QFile outputFile(theAnsFile);

    int len = 0;

    // establish the run number
      readRunList();
      theRunNumber  = theRunList.last();
    // execute the program

    if (projectType == "FRate" || projectType == "FRate-2"){
        //  R000.exe tmp.dat R000.var
        aCommand = "./"+ anExeFile + " " + theTmpDatFile + " "  + theVarFile;
        len = executeCommand(aCommand, projectName);
    }
    if (projectType == "Sensit"){
         //  R000s.exe tmp.dat R000.var
        aCommand = "./"+ theExeFile + " " + theTmpDatFile + " " + theVarFile;
        len = executeCommand(aCommand, projectName);

        QFile inputFile(theTmpAnsFile);
        if (outputFile.open(QIODevice::WriteOnly)  && inputFile.open(QIODevice::ReadOnly))
        {
           QTextStream in(&inputFile);
           QTextStream out (&outputFile);
           while ( !in.atEnd() )
           {
              QString lines = in.readAll();

              out << lines;
           }
           inputFile.close();
           outputFile.close();
        }
    }
    if ( projectType == "TAVA" ){
        //  R000.exe tmp.dat R000.var
        aCommand = "./"+ anExeFile + " " + theTmpDatFile + " "  + theVarFile;
        len = executeCommand(aCommand, projectName);

        //  R000s.exe tmp.dat R000.var
        aCommand =  "./"+ theExeFile + " " + theTmpDatFile + " "  + theVarFile;
        len = executeCommand(aCommand, projectName);
        // output is in tmp.out, need to concatinate it to the Ans file and then
        // remove tmp.out

        QFile inputFile(theTmpAnsFile);
        if (outputFile.open(QIODevice::Append)  && inputFile.open(QIODevice::ReadOnly))
        {
           QTextStream in(&inputFile);
           QTextStream out (&outputFile);
           while ( !in.atEnd() )
           {
              QString lines = in.readAll();
              out << lines;
           }
           inputFile.close();
           outputFile.close();
           QFile removeFile(theTmpAnsFile);
           removeFile.remove();
        }
    }
    if (projectType == "MMT"){
        theOption = "1";
        //  simul.exe tmp.dat R000.var
        aCommand = "./"+ MMTExeFile + " " + theTmpDatFile + " "  + theVarFile;
        len = executeCommand(aCommand, projectName);
        // rdhist5.exe
        aCommand = theCompiledTools + MMTHistExeFile;
        len = executeCommand(aCommand, projectName);

        /* execute pearsonfit.exe */
        aCommand = theCompiledTools + PearsonExeFile;
        len = executeCommand(aCommand, projectName);

        //execute if MMT.opt has a '1'
        QFile optionFile(MMTOptionFile);
        if (optionFile.open(QIODevice::ReadOnly))
        {
           QTextStream in(&optionFile);

           while ( !in.atEnd() )
           {
              theOption = in.readLine();
           }
           optionFile.close();
        }
        if (theOption == "1"){
        //  R000s.exe tmp.dat R000.var
          aCommand =  "./"+ theExeFile + " " + theTmpDatFile + " "  + theVarFile;
          len = executeCommand(aCommand, projectName);
        }
        // copy R000.cum to out.cum
        copyCumFile(projectName);

        histResult();

        copyDenFiles(projectName);

        // output is in tmp.out, need to concatinate it to the Ans file and then
        // remove tmp.out

        QFile inputFile(theTmpAnsFile);
        if (outputFile.open(QIODevice::Append)  && inputFile.open(QIODevice::ReadOnly))
        {
           QTextStream in(&inputFile);
           QTextStream out (&outputFile);
           while ( !in.atEnd() )
           {
              QString lines = in.readAll();
              out << lines;
           }
           inputFile.close();
           outputFile.close();
           QFile removeFile(theTmpAnsFile);
           removeFile.remove();
        }
    }
    if ( projectType == "Linz" ){
        //  R000.exe tmp.dat R000.var
        aCommand = "./"+ anExeFile + " " + theTmpDatFile + " "  + theVarFile;
        len = executeCommand(aCommand, projectName);
        // output is in tmp.out, need to copy it to the Ans file and then
        // remove tmp.out

        if (!HPDVARandomVariablesPagePtr->getLinzAllNormal()){
            aCommand = theCompiledTools + momentExeFile;
            len = executeCommand(aCommand, projectName);
        }
        QFile inputFile(theTmpAnsFile);
        if (outputFile.open(QIODevice::WriteOnly)  && inputFile.open(QIODevice::ReadOnly))
        {
           QTextStream in(&inputFile);
           QTextStream out (&outputFile);
           while ( !in.atEnd() )
           {
              QString lines = in.readAll();
              out << lines;
           }
           inputFile.close();
           outputFile.close();
           QFile removeFile(theTmpAnsFile);
           removeFile.remove();
        }
    }

    if ( projectType == "Linear" ){
        //  R000.exe tmp.dat R000.var
        aCommand = "./"+ anExeFile + " " + theTmpDatFile + " "  + theVarFile;
        len = executeCommand(aCommand, projectName);
        // output is in tmp.out, need to copy it to the Ans file and then
        // remove tmp.out

        QFile inputFile(theTmpOutFile);
        if (outputFile.open(QIODevice::WriteOnly)  && inputFile.open(QIODevice::ReadOnly))
        {
           QTextStream in(&inputFile);
           QTextStream out (&outputFile);
           while ( !in.atEnd() ){
              QString lines = in.readAll();
              out << lines;
           }
           inputFile.close();
           outputFile.close();
           QFile removeFile(theTmpOutFile);
           removeFile.remove();
        }
    }

    len++;  // need to test for error -- should be zero before this increment --
            // only incremented to avoid compiler warning of set but not used
}

void  HPDVAOutputVariablesPage::copyOutputs(QString project, QString aRunNumber){
    // copy files to ones suffixed with the run number

    QDir dir(homeDir.absoluteFilePath(project));

    QFile aFile(dir.absoluteFilePath("tmp.out"));
    QStringList theFilesToCopy;

    theFilesToCopy << "R000.top" << "R000.out" << "R000.ans" << "R000.tmp" << "R000.max" <<
                   "R000.mux" << "R000.num" << "R000.cntrb" << "R000.f" <<
                   "R000.den" << "R000.cum" << "out.den" << "out.cum" <<
                   "den.par" << "cum.par" << "simul.num" << "pearson.par"  << "ff.den" <<
                   "R000.plt" << "Hist.den" << "hist.den" << "R000.tp3" << "R000.var" << "R000.zfile" <<
                   "outden.jpeg" << "outcum.jpeg" << "outthickden.jpeg" <<
                   "outden.ps" << "outcum.ps" << "R000.DENA" << "z.tmp" <<
                   "za.tmp" << "zb.tmp" << "zc.tmp"  << "zd.tmp" << "ze.tmp" <<
                   "zf.tmp" << "zg.tmp" << "zh.tmp" << "zi.tmp" << "zj.tmp" <<
                   "CAAns.txt" <<   "Spreads.txt" << "TextAns.txt" << "R000.scr" << "pearsonformula.txt" <<
                   "CrossSimple.txt" << "CASimple.txt" ;

    if (aFile.exists()){
        aFile.copy("tmp.out", "R000.ans");
    }
    for (int i = 0 ; i < theFilesToCopy.size(); i++) {
        copyFile(theFilesToCopy[i], project, aRunNumber);
     }
}

void HPDVAOutputVariablesPage::copyFile(QString fileName, QString project, QString aRunNumber){
    // copy file to one suffixed with the run number
    QString newName;

    QDir dir(homeDir.absoluteFilePath(project));

    QFile aFile(dir.absoluteFilePath(fileName));

    newName = fileName + ".run" + aRunNumber;

    if (aFile.exists()){
        aFile.copy(fileName, newName);
    }
}

// place MMT file in FCN
void HPDVAOutputVariablesPage::copyMMTFiles() {
    if (projectType == "MMT"){

        // the hist.den to DAT with the project name.run#.dat
        QString newName;

        QDir dir(homeDir.absoluteFilePath(projectName));

        QFile formulaFile(dir.absoluteFilePath(PearsonFormulaFile + ".run" + theRunNumber));

        /* do not copy dat

         newName  = QDir::homePath() + "/DAT/" + projectName + ".dat.run" + theRunNumber;
        if (histFile.exists()){
            histFile.copy( newName);

        }
        */
        /*  do not copy R000.den
        newName  = QDir::homePath() + "/DEN/" + projectName + ".den.run" + theRunNumber;
        if (denFile.exists()){
            denFile.copy( newName);

        }
        */
        newName  = QDir::homePath() + "/FCN/" + projectName + ".run" + theRunNumber + ".txt";
        if (formulaFile.exists()){
            formulaFile.copy( newName);

        }
    }
}

void HPDVAOutputVariablesPage::copyCumFile(QString project){  // maybe do not need seems theCumFile == theCumPlotFile
    // copy to out.cum
    QDir dir(homeDir.absoluteFilePath(project));
    QFile aFile(dir.absoluteFilePath(theCumFile));
    QFile a2File(dir.absoluteFilePath(theCumPlotFile));

    if (aFile.exists()){
        a2File.remove();
        aFile.copy(theCumPlotFile);
    }
}

void HPDVAOutputVariablesPage::copyDenFiles(QString project){
    // for MMT, currently the density is in R000.plt
    // and the parameters in pearson.par
    // so putting the density in out.den
    // and the parameters in den.par

    QDir dir(homeDir.absoluteFilePath(project));

    QFile aFile(dir.absoluteFilePath(thePlotFile));
    QFile a2File(dir.absoluteFilePath(theDenPlotFile));
    QFile bFile(dir.absoluteFilePath(PearsonParmFile));
    QFile b2File(dir.absoluteFilePath(theDenParmFile));
    QFile cFile(dir.absoluteFilePath(theThickDenParmFile));

    if (aFile.exists()){
        a2File.remove();
        aFile.copy(theDenPlotFile);
    }
    if (bFile.exists()){
        b2File.remove();
        bFile.copy(theDenParmFile);
    }
    if (cFile.exists()){
        cFile.remove();
        cFile.copy(theThickDenParmFile);
    }
 }

void  HPDVAOutputVariablesPage::readRunList(){
    QDir homeDir = QDir::homePath();
    QString aLine;
    int theCount = 1;

    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile aFile(dir.absoluteFilePath(theRunFile));
    QFile aListFile(dir.absoluteFilePath(theRunListFile));

    // if the run list file exists, add the run number to the file list and rewrite the file
    if (aListFile.exists()){
        if (aListFile.open(QIODevice::ReadOnly))
        {
         QTextStream input(&aListFile);

         aLine = input.readLine();

         theRunList = aLine.split(" "); // = aLine + " " + theRunNumber;

         aFile.close();

         theRunNumber = theRunList.last();
        }
    } else{
        aLine = "1" ;
        theRunNumber = "1";
        theCount = 1;
    // if the run file does not exist set the run number to 1 and write the file
        writeSingleLineFile(theRunListFile, aLine, projectName);

        //  rewrite the file with the count of runs

        writeSingleLineFile(theRunFile, QString::number(theCount), projectName);

    }
}

void  HPDVAOutputVariablesPage::writeAccurFile(){

  // write to the Option file  for the accuracy in the project

  QString typeNumber;

  typeNumber = "4";  // means normal precision

  writeSingleLineFile(theAccurFile, typeNumber, projectName);

 }

void  HPDVAOutputVariablesPage::writeFirstPermFile(){

     QString firstPermData;
     QString numberConstraints;
     int n;
     QString toolNumber;
     QString toolSpread;
     QString numberLevels;  //segmentation levels
     QString numberIntegrations;

     n = HPDVAConstraintVariablesPagePtr->getNumberConstraints();
     if (n == 0) { numberConstraints = "1";}  // always at least 1
     else { numberConstraints = QString::number (n);}
     toolNumber = HPDVAToolsPagePtr->getToolNumber();
     toolSpread = HPDVAToolsPagePtr->getToolSpread();
     numberLevels = HPDVARandomVariablesPagePtr->getSegmentationLevels();
     numberIntegrations = HPDVARandomVariablesPagePtr->getNumberIntegrations();
     firstPermData = numberVariablesString + " " + numberConstraints + " " + toolNumber + " " + toolSpread +
               " " + numberLevels + " " + numberIntegrations;
     writeSingleLineFile( theFirstPermFile, firstPermData, projectName);
}

void  HPDVAOutputVariablesPage::writeSecondPermFile(){

     int theNumberConstraints;

     QString secondPermData =  "1 0 0 0 0 0 0 0 0 0";

     if ( projectType == "FRate" || projectType == "FRate-2"){
         theNumberConstraints = HPDVAConstraintVariablesPagePtr->getNumberConstraints();
         for (int i = 0; i < theNumberConstraints; i++) {
                     secondPermData.replace(i*2,1, "1");  // set position i to a "1"
         }  //end for
     }  // end if FRate or FRate-2

     writeSingleLineFile( theSecondPermFile, secondPermData, projectName);
}

void  HPDVAOutputVariablesPage::writeThirdPermFile(){

    QDir dir(homeDir.absoluteFilePath(projectName));

    QStringList theVariables = HPDVARandomVariablesPagePtr->getVariableNames();
    QStringList theVariableTypes = HPDVARandomVariablesPagePtr->getVariableTypes();
    QStringList theDataFileNames = HPDVARandomVariablesPagePtr->getDataFileNames();
    QStringList names;
    QString thirdPermData;
    names << "a" << "b" << "c" << "d" << "e" << "f" << "g" << "h" << "i" << "j"
          << "k" << "l" << "m" << "n" << "o" << "p" << "q" << "r" << "s" << "t"
          << "u" << "v" << "w" << "x" << "y" << "z"
          << "A" << "B" << "C" << "D" << "E" << "F" << "G" << "H" << "I" << "J"
          << "K" << "L" << "M" << "N" << "O" << "P" << "Q" << "R" << "S" << "T"
          << "U" << "V" << "W" << "X"
             ;

    for (int i = 0; i < theVariables.size(); i++)
    {
       // if the variable is a type 5 variable, a .f file will exist
       // with the name of the variable
        QString theFileName = theVariables[i] + ".f";       // such as MU.den
        QFile aFile(dir.absoluteFilePath(theFileName));
        // put the file name in place of the letter
        if (aFile.exists()) {
            names[i] = theVariables[i] + ".den";
         }
        // if the variable is a type 4 variable, a density file will exist
        if (theVariableTypes[i] == "*Datafile" ||
            theVariableTypes[i] == "Data"){
            names[i] = theDataFileNames[i];
            // put the filename in place of the letter
        }
     }
    // Join the names into a string separated by spaces
    // and write out to a file
    thirdPermData = names.join(" ");
    writeSingleLineFile( theThirdPermFile, thirdPermData, projectName);
}

void  HPDVAOutputVariablesPage::writeSingleLineFile(QString fileName, QString theData, QString project){
    bool opensOK;
    QDir homeDir = QDir::homePath();
    // write to the file in the project
    QDir dir(homeDir.absoluteFilePath(project));
    QFile aFile(dir.absoluteFilePath(fileName));
    if (((fileName == theRawCodeFile)  ||
          fileName == theZDataName )&& ((projectType == "FRate")||
                                        (projectType == "FRate-2"))){
        if(theVariableNumber == 0){
           opensOK = aFile.open(QIODevice::WriteOnly);
        }else{
           opensOK = aFile.open(QIODevice::Append);
        }
    }    else{
       opensOK = aFile.open(QIODevice::WriteOnly);
    }

    if (opensOK){
     QTextStream output(&aFile);

     if (((fileName == theRawCodeFile)  ||
          fileName == theZDataName )  && ((projectType == "FRate")||
                                          (projectType == "FRate-2"))){
         output << theData + "\n";  // to separate the outputs // later add a comment?
     }else{
         output << theData;
     }
     aFile.close();
    }
}

void  HPDVAOutputVariablesPage::writeFortranFile(){
     QString theCode;
     int functionNumber;
     QString functionString;

    if (typeNumber == "1"  || typeNumber == "2"){
        // when a formula, call processFormula to generate the code
        // otherwise, just take the code from the window
        if ( typeNumber == "1" && HPDVAOptionsPagePtr->getFormulaState()==
             HPDVAOptionsPagePtr->formula){
            theCode = processFormula();
        } else {

          theCode = FortranCodeInfo->toPlainText () ;
        }
    } else {
        if (projectType == "FRate-2"){
         functionNumber = numberVariables ;
         } else {
         functionNumber = numberVariables - theVariableNumber;
        }
         functionString = functionString.number(functionNumber);
         theCode = theVariableName + "=" + theVariableName + "fnc" + functionString + "()";
    }
    writeSingleLineFile(theRawCodeFile, theCode, projectName);
 }

void HPDVAOutputVariablesPage::writeFortranDensityFiles(){
    // for each type 5 variable, the "any other" type variable
    // create a file to calculate the density by concatenation of
    // one of the block files with the previously created .f file
    // together with the previously created k.f file for the variable

    QString FortranPrograms = "/HPDVA/Fortran/";
    QString theBlockNormalFile = "block.den";
    QString theBlockDataFile  = "block_4K.den";
    QString theBlockFile;
    QString aLine;
    QString theFileName;     // such as P.f
    QString anotherFileName; // such as Pk.f
    QStringList theVariables;
    // write to the density function file  in the project
    QDir dir(homeDir.absoluteFilePath(projectName));
    if (typeNumber == "1" || typeNumber == "2")
    {theBlockFile = theBlockNormalFile;}
    else
    {theBlockFile = theBlockDataFile;}

    QFile blockFile(QCoreApplication::applicationDirPath() + FortranPrograms  + theBlockFile);

    theVariables = HPDVARandomVariablesPagePtr->getVariableNames();
    int numberRandomVariables = HPDVARandomVariablesPagePtr->getNumberVariables();
    for (int i = 0; i < numberRandomVariables; i++) {
       // if the variable is a type 5 variable, a .f file will exist
       // with the name of the variable

       theFileName = theVariables[i] + ".f";       // such as P.f
       anotherFileName = theVariables[i] + "k.f";  // such as Pk.f

        // write to the density function file  in the project
        QFile aFile(dir.absoluteFilePath(theFileName));
        QFile anotherFile(dir.absoluteFilePath(anotherFileName));

        if (aFile.exists()) {

            blockFile.open(QIODevice::ReadOnly  | QIODevice::Text);
            QTextStream input(&blockFile);

            if (aFile.open(QIODevice::ReadWrite | QIODevice::Append))  // open the file to append the block file
            {
             QTextStream output(&aFile);
             aLine = " ";
             while(  aLine !=   "      end"){
                 aLine = input.readLine();
                 output << aLine + "\n";
             }
             blockFile.close();

            // now concatenate the  k.f file for the variable
            if (anotherFile.exists()) {
                anotherFile.open(QIODevice::ReadOnly  | QIODevice::Text);
                QTextStream input(&anotherFile);
                aLine = " ";
                while(  aLine !=   "       end "){  // this end has space after
                    aLine = input.readLine();
                    output << aLine + "\n";
                }
                anotherFile.close();

            }  // end if on anotherFile exists

            aFile.close();

        }  // end if aFile open
            compileFortranDensityFiles(theVariables[i]);

        }  // end if aFile exists

    }  // end for
}

int HPDVAOutputVariablesPage::compileFortranDensityFiles(QString theVariableName){
// this compile is for execution
// syntax check is done on the density variable page

    QString aCommand;
    char command[256];
    int len;
    QByteArray ba;
    const char * str;

    QString theFileName = theVariableName + ".f";
    QString theExeName = theVariableName +".exe";
    QString theScriptName = "script.sh";
    // for debug
//   QString prog = "ifort -debug all  -check all -shared-intel -mcmodel=medium -diag-file=errorfile.txt  -o "
//            + theExeName + " " + theFileName;
// shared  QString prog = "ifort -shared-intel -mcmodel=medium -diag-file=errorfile.txt  -o "
//            + theExeName + " " + theFileName;
   QString prog = "ifort -shared-intel -mcmodel=medium -diag-file=errorfile.txt  -o "
            + theExeName + " " + theFileName;

    // using gfortran
 //   QString prog = "gfortran   -o "
 //           + theExeName + " " + theFileName  + " >& errorfile.txt";
    QString prog2 = "/" + theExeName;

    // compile and execute the density function file in the project
    QString aName = homeDir.absoluteFilePath(projectName);
    QDir::setCurrent(aName);
    QString cdCmd = "cd " + aName;
    QFile scriptFile(theScriptName);
    QString aLine;
    QString theCommand;
    if (scriptFile.open(QIODevice::WriteOnly))
    {
      QTextStream output(&scriptFile);

      theCommand =  "#! /bin/tcsh ";
      aLine = theCommand + "\n";
      output<< aLine;

      aLine = cdCmd + "\n";
      output << aLine;

      aLine = prog + "\n";
      output << aLine;

      aLine = aName + prog2 + "\n";
      output << aLine;

      scriptFile.close();
    }
    aCommand = "/bin/chmod 777 " + theScriptName;
    ba = aCommand.toLatin1();
    str = ba.data();

    sprintf(command, "%s", str);

    len = system(command);

    aCommand = aName + "/" + theScriptName;
    ba = aCommand.toLatin1();
    str = ba.data();
    sprintf(command, "%s", str);

    len = system(command);

    aCommand = aName +"/tempscript.sh";
    ba = aCommand.toLatin1();
    str = ba.data();
    // does the compile and execute of the density function
    // syntax check was done in the density variable page.
    // Here just compile and execute
    sprintf(command, "%s", str);
    len = system(command);

    QFile theErrors("errorfile.txt");
    len = len + int(theErrors.size());
    if (len != 0){
        // display error, and return to page  -- later to check maybe
    }
    return len;
}

void  HPDVAOutputVariablesPage::generateFortranTmpFile(){
    //create tmp file name for the variable
    QString theTmpFileName;
    QString theCode;
    int functionNumber;
    QString functionString;
    QDir dir(homeDir.absoluteFilePath(projectName));
    // write to the file in the project
    theTmpFileName = theVariableName + ".tmp";
    QFile aFile(dir.absoluteFilePath(theTmpFileName));

    if (typeNumber == "1"  || typeNumber == "2"){
        // when a formula, call processFormula to generate the code
        // otherwise, just take the code from the window
        if ( typeNumber == "1" && HPDVAOptionsPagePtr->getFormulaState()==
             HPDVAOptionsPagePtr->formula){
            theCode = processFormula();
        } else {

          theCode = FortranCodeInfo->toPlainText () ;
        }

    } else {
        if (projectType == "FRate-2"){
         functionNumber = numberVariables ;
         } else {
         functionNumber = numberVariables - theVariableNumber;
         }

       functionString = functionString.number(functionNumber);
        theCode = theVariableName + "=" + theVariableName + "fnc" + functionString + "()";
    }

    aFile.open(QIODevice::WriteOnly);
    QTextStream output(&aFile);
    output<< theCode;
    aFile.close();
}

void  HPDVAOutputVariablesPage::generateFortranCodeFile(){
    QString theCode;
    QString aLine;
    QString bLine;
    QString cLine;  // for the continuation in a long expression
    QStringList theLines;
    QStringList theVariables;

    QStringList theSubLines;
    QStringList theSubParms;

    // write to the file in the project
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile aFile(dir.absoluteFilePath(theFortranFile));
    QFile subFile(dir.absoluteFilePath(theSubFile));
    int len;
    int numberSubParams=0;
    int testLen;
    int anIndex;
    int fromIndex;
    bool fileTest;
    QString theSubProgramName;
    int functionNumber;
    QString functionString;

    theVariables = HPDVARandomVariablesPagePtr->getVariableNames();

    for (int i = 0; i < theVariables.size(); i ++){
        QStringList list;

        list = theVariables[i].split(QRegExp("\\s+"),QString::SkipEmptyParts);
        if (list.size() > 0)

            theVariables[i]= list[0];
    }
    // if a formula file was generated in R000.tmp
    //  just append the header and follower to the file
    if ( typeNumber == "1" && HPDVAOptionsPagePtr->getFormulaState()==
         HPDVAOptionsPagePtr->formula){
   //     theCode = processFormula();
        writeFormulaFortran();
        return;
    }
    if (typeNumber == "1"  || typeNumber == "2"){
        theCode = FortranCodeInfo->toPlainText () ;
    } else {
        if (projectType == "FRate-2"){
         functionNumber = numberVariables ;
         } else {
         functionNumber = numberVariables - theVariableNumber;
         }

        functionString = functionString.number(functionNumber);
        theCode = theVariableName + "=" + theVariableName + "fnc" + functionString + "()";
    }

    theLines = theCode.split('\n');

    if (projectType == "FRate" || projectType == "FRate-2"){
        // append the file to allow more than one output subroutine
        if (theVariableNumber == 0){
           fileTest = aFile.open(QIODevice::WriteOnly);
        } else {
           fileTest = aFile.open(QIODevice::Append);
        }
    } else {
        fileTest = aFile.open(QIODevice::WriteOnly);
    }

    if (fileTest)
    {
     QTextStream output(&aFile);
     // output the header for  FRate, FRate-2, TAVA, Sensit, MMT with no segmentation
     QString FortranPrograms = "/HPDVA/Fortran/";
     QString theSubroutineFile = "SubroutineXlim.f";
     QFile headerFile(QCoreApplication::applicationDirPath() + FortranPrograms  + theSubroutineFile);
     headerFile.open(QIODevice::ReadOnly);
     QTextStream input(&headerFile);
     // read and write first two lines of header
      aLine = input.readLine();
      if (projectType == "FRate" || projectType == "FRate-2"){
          QString subName = "xlim" + QString::number(theVariableNumber+1);
          // modify the line to reference the current variable name and the number
          aLine.replace("z", theVariableName);
          aLine.replace("xlim1", subName);
      }
      output << aLine + "\n";  // outputs first line with declaration
      aLine = input.readLine();
      output << aLine + "\n";  // outputs second line with common
      // when FRate or FRate-2, outputs a third line with the commmon for FRate or FRate-2
      aLine = input.readLine();
       if (projectType == "FRate" || projectType == "FRate-2"){
           output << aLine + "\n";
       }
      // if there is a function subprogram,
      // determine the number of parameters
      if (typeNumber == "2" ){
          // user provides the file names

          // what is the subprogram name
     //     theSubProgramName = subProgramName;
          theSubProgramName = subprogramFiles[theVariableNumber];
          theSubProgramName.remove(QChar(' '));
          // if theSubProgram was already generated, do not generate again
          bool wasGenerated = false;
          for (int i = 0; i < theVariableNumber; i++){
              if (theSubProgramName == subprogramFiles[i]) wasGenerated = true;
          }
          if (!wasGenerated){
      //    theSubProgramName.remove(QChar(' '));
          QString localName = theSubProgramName;
          QString theSubProgramFile = QDir::homePath() + "/MF/zSubprograms/" + theSubProgramName;

          if ( projectType == "Sensit"){
              // write out the subprogram name to sense.sub
             subFile.open(QIODevice::WriteOnly);
             QTextStream output(&subFile);
             output << theSubProgramName;
             subFile.close();
          }
          theSubProgramName.remove(".f", Qt::CaseInsensitive);
          QString theSubText;
          QStringList theHeader;
          // copy to the project so as to manipulate
          QFile theSub(homeDir.absoluteFilePath(theSubProgramFile));
          if (theSub.exists()){

              theSub.copy(dir.absoluteFilePath(localName));
              subprogramFiles[theVariableNumber] = localName;
              theSub.open(QIODevice::ReadOnly);
              QTextStream subOrig(&theSub);
              theSubText = subOrig.readAll();

              theSubLines = theSubText.split('\n');
              // search for the function header, " function " followed by the subprogram name
              for (int i = 0; i < theSubLines.size(); i++){
                  QString aLine;
                  aLine = theSubLines[i];
                  if (aLine.contains("function")  && aLine.contains(theSubProgramName)){

                      theHeader = aLine.split(QRegExp("\\W+"), QString::SkipEmptyParts);  // split on separators
                      theSubLines[i] = "       function " + theSubProgramName + "(omeg) \n       dimension omeg(1) \n";
                      // search for the subprogram name in the split header
                      for (int j = 0; j < theHeader.size(); j++){
                          aLine = theHeader[j];
                          if (aLine == theSubProgramName){
                              // the next elements may be random variable names
                              // if a random variable name, add to theSubLines:  random variable = omega(m)
                              for ( int m  = j + 1;  m < theHeader.size(); m ++ ){
                                  aLine = theHeader[m];
                                  // later add check that this is a random variable
                                  theSubParms << theHeader[m];
                                  theSubLines[i] = theSubLines[i] + "       " + aLine + " = omeg(" + QString::number(m-1) + ") \n";
                                  numberSubParams = m - 1;
                              } // end for m

                          }  // end if aLine has a subProgramName

                          }  // end for j

                      }  // end if

                  } // end for i  // processing individual lines and forming theSubLines

              if ( numberSubParams > 0){  // have parameters in subprogram
                  // output dimension for number of parameters
                  aLine  = "      dimension xsub(" + QString::number(numberSubParams) + ") ";
                  output << aLine + "\n";

              } // end  if to add code for parameters

          }  else {  // subprogram file does not exist, ask user to input another name
                     QMessageBox::warning(this, "", "Subprogram file does not exist !");
                      aFile.close();
                      return;
          }
      }
     }
     // then read the lines for the internal variables
     for (int i = 0; i < numberVariables ; i ++)
     {
             aLine = input.readLine();
             output << aLine + "\n";
     }
     // generate the body of the Fortran code
     for (int i = 0; i< theLines.size(); i++){
        // test if a line has a random variable
        aLine = theLines[i];
        cLine = "";

        if (!(aLine[0] == 'c' || aLine[0] == 'C')){ // comment test, also need to test for
                                                 // statement nos (later)
        // check if the line has a possible subprogram
        if (typeNumber == "2" && aLine.contains(theSubProgramName)){
            int nameStart, parenStart, parenEnd;
            QStringList parms;
            // find the start of the name
            nameStart = aLine.indexOf(theSubProgramName, 0);
           // now look for the place of the '('
            parenStart = aLine.indexOf("(", nameStart);
            // and the place of the ')'
            parenEnd = aLine.indexOf(")", parenStart);
            bLine = aLine;
            bLine.remove(0,parenStart+1);
            parms = bLine.split(")",QString::SkipEmptyParts);
            parms = parms[0].split(",",QString::SkipEmptyParts);

            // the next elements may be random variable names
            // if a random variable name, add to the output:  random variable = xsub(m+1)
            for ( int m  = 0;  m < parms.size(); m ++ ){

                // later add check that this is a random variable
             for (int j = 0; j < numberVariables; j++ ){
                 if ( theVariables[j].toLower() == parms[m].toLower() ){
                     bLine =  "        xsub(" + QString::number(m+1) + ") = " + HPDVARandomVariablesPagePtr->getInternalVariableName(j) + " \n";
                     output << "       xsub(" + QString::number(m+1) + ") = " + HPDVARandomVariablesPagePtr->getInternalVariableName(j) + " \n";
                     numberSubParams = m + 1;
                 } // end if
             }// end for j
            } // end for m

            aLine.replace(parenStart, parenEnd - parenStart + 1, "(xsub)");
          }

        for (int j = 0; j < numberVariables; j++){
            fromIndex = 0; // start at beginning of line.  then continue to search remainder of line for the same variable
            while ((anIndex = aLine.indexOf(theVariables[j], fromIndex)) >= 0){
            // if anIndex >= 0, maybe found a variable
                // but next character after the variable must be blank or an operator
                // and previous character before the variable must be blank or an operator
                // or it could be the end of the line.
                len = theVariables[j].size();
                fromIndex = fromIndex + len;
                testLen = len + anIndex;

                if (previousOK (aLine, anIndex, typeNumber) && nextOK (aLine, testLen, typeNumber)  ){
                    QString internalName = HPDVARandomVariablesPagePtr->getInternalVariableName(j);
                    // variable found -- replace with internal variable name except for
                    // type 3
                    if (!(typeNumber == "3")){
                    aLine.insert(anIndex,internalName);

                    fromIndex = anIndex + internalName.size();
                    aLine.remove(fromIndex, len);
                    }
                } // end if

            } // end while

        } //end  for j

        // currently just add 6 blanks in front of line for non comment lines
        aLine = "      " + aLine;

        if (aLine.size() > 72){
            // need to generate 2 or more lines--for now 2
            // with a continuation statement splitting the line at 72
            cLine = aLine;
            cLine.remove(0, 72);
            // add in the continuation
            cLine = "     1" + cLine ; // for the continuation
            aLine.remove(72, aLine.size());

        } else {
            // normal short line
            cLine = "";
        }
        }else {
        } //  treat comments not doing anything


        if (cLine == ""){
        output << aLine + "\n";
        } else {
            output << aLine + "\n";
            output << cLine + "\n";
        }
    } //end i
     // if FRate or FRate-2, add the ksgn statement
     if (projectType == "FRate" || projectType == "FRate-2"){
         aLine = "      " + theVariableName + " = ksgn(" + QString::number(theVariableNumber+1) + ") * " + theVariableName;
         output << aLine + "\n";
     }
     // add the return
        aLine = "      return ";
        output << aLine + "\n";
     // add the end
        aLine = "      end ";
        output << aLine + "\n";

        // add in the subroutine function if this one has not been added


        for (int i = 0; i < theSubLines.size(); i++){
            output << theSubLines[i] + " \n";
        }

        aFile.close();
  }//file open test
}

bool  HPDVAOutputVariablesPage::nextOK (QString aLine, int testLen, QString type){
    bool result;
    result = true;
    if (testLen < aLine.size()){
        if (type == "1"){
            result = ( aLine[testLen] == ' ' || aLine[testLen] == '+' || aLine[testLen] == '-' || aLine[testLen] == '*' ||
               aLine[testLen] == '/' || aLine[testLen] == '(' || aLine[testLen] == ')' );
        }
        if (type == "2"){
            result = ( aLine[testLen] == ',' || aLine[testLen] == ' ' || aLine[testLen] == '+' || aLine[testLen] == '-' || aLine[testLen] == '*' ||
               aLine[testLen] == '/' || aLine[testLen] == '(' || aLine[testLen] == ')' );
        }
    }
    return result;
}

bool   HPDVAOutputVariablesPage::previousOK (QString aLine, int anIndex, QString type){
    bool result;
    int testLen = anIndex - 1;
    result = true;

    if (testLen >= 0){

       if (type == "1"){
           result = ( aLine[testLen] == ',' || aLine[testLen] == ' ' || aLine[testLen] == '+' || aLine[testLen] == '-' || aLine[testLen] == '*' ||
               aLine[testLen] == '/' || aLine[testLen] == '(' || aLine[testLen] == ')'  ||
               aLine[testLen] == '=' );
      }
      if (type == "2"){
            result = ( aLine[testLen] == ',' || aLine[testLen] == ' ' || aLine[testLen] == '+' || aLine[testLen] == '-' || aLine[testLen] == '*' ||
                               aLine[testLen] == '/' || aLine[testLen] == '(' || aLine[testLen] == ')'  ||
                               aLine[testLen] == '=' );
      }
   }
   return result;
}

int HPDVAOutputVariablesPage::checkFortranCode(QString project){

    QDir  homeDir = QDir::homePath();
    QString aName = homeDir.absoluteFilePath(project);

    int len;

    QString theFileName   = aName + "/" + theFortranFile;
    QString theObjectName = aName + "/" + anObjectFile;
    QFile theRawCode(theRawCodeFile);
    QFile theFortanCode(theFortranFile);
    QMessageBox msgBox;
    QString theErrors;
    // for debug
 //   QString prog = "ifort -debug all  -check all -shared-intel -mcmodel=medium -diag-file=errorfile.txt  -c -o "
 //          + theObjectName + " " + theFileName;
 //shared   QString prog = "ifort -shared-intel -mcmodel=medium -diag-file=errorfile.txt  -c -o "
 //          + theObjectName + " " + theFileName;
      QString prog = "ifort -shared-intel -mcmodel=medium -diag-file=errorfile.txt  -c -o "
               + theObjectName + " " + theFileName;
    // using gfortran
//    QString prog = "gfortran  -c -o "
//            + theObjectName + " " + theFileName  + " >& errorfile.txt";

    // compile
    len = executeCommand(prog, project);

    if (len != 0){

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
        // remove raw code and subroutine
        theRawCode.remove();
        theFortanCode.remove();
        theVariableNumber = 0;
    } else {
        // also check if an assignment to the variable z
        // has been made, ie z = ...
        // if not set len and declare an error
        QFile inputFile(theRawCodeFile);
        QString theStatements;
        QStringList StatementList;
        bool foundZ = false;
        int loc;
        inputFile.open(QIODevice::ReadOnly);

        QTextStream in(&inputFile);
        theStatements = in.readAll();
        StatementList = theStatements.split("\n");
        for (int i = 0; i < StatementList.size(); i++){
            // remove blanks
            StatementList[i].remove(QChar(' '));
            loc = StatementList[i].indexOf(theVariableName);
            if (loc == 0){
                // the variable was found, now see if it is followed by '='
                loc = StatementList[i].indexOf('=');
                if (loc == theVariableName.size())
                    foundZ = true;
            }
        }
        if (!foundZ) {
            theErrors = tr("  Assignment to ");
            theErrors = theErrors + theVariableName;
            theErrors = theErrors + tr(" missing or incorrect ");
            msgBox.setIcon(QMessageBox::Critical);

            msgBox.setText(theErrors);
            msgBox.setStandardButtons(QMessageBox::Ok);
            msgBox.setDefaultButton(QMessageBox::Ok);
            msgBox.exec();
            // display error, and return to page
            // remove raw code and subroutine
            theRawCode.remove();
            theFortanCode.remove();
            theVariableNumber = 0;
            len = 999;
        }
    }
    return len;
 }

int   HPDVAOutputVariablesPage::compileLinkFortanCode(){

    int len = 0;
    QString SensitName;
    QString zfuncName;
    QString redefName;
    QString theExeName = theExeFile;
    QString iFort   = "ifort -shared-intel -mcmodel=medium -diag-file=errorfile.txt  -O -o ";
    QString linkErr = " >& linkErrfile.txt";

    QString prog;  // compile and link command

    int NumberConstraints = HPDVAConstraintVariablesPagePtr->getNumberConstraints();

    // Compile for sensitivity analysis.  There are several cases:
    // If in TAVA, but Sensit has not been run previously for this project, then use sensitiv,
    // otherwise use sensitiv2.
    // These are previously compiled files
    // If in Sensit, use sensit.o except for zdata files in which case
    // use zsensit.o as well as the zfnc#.o where # is the number of
    // random variables
    // For all project types, use the redefinition function
    redefName = theCompiledTools + RedefSensit;

    if ( projectType == "Sensit" ) {
        if ((typeNumber == "1")  || (typeNumber == "2" )){
            SensitName = theSensitFile;
            zfuncName = "";
        }else {  // assumes typeNumber 3, z data file
              if (theSensitDataState == "full")
              SensitName = theZSensitFile;

              if (theSensitDataState == "partial")
              SensitName = thePartialZSensit;
            zfuncName = theCompiledTools + "zfnc" + numberVariablesString + ".o";
        }
    }

    if ( ( projectType == "TAVA" )&& HPDVAToolsPagePtr->getToolSense()  == "2") {
         if ((typeNumber == "1")  || (typeNumber == "2" )){
              SensitName = TavaWSensitFile;
              zfuncName = "";
         }else {
              SensitName = TavaPrevZSensit;
              zfuncName = theCompiledTools + "zfnc" + numberVariablesString + ".o";
         }
    }
    if ( ( projectType == "TAVA" ) && HPDVAToolsPagePtr->getToolSense()  != "2") {
         if ((typeNumber == "1")  || (typeNumber == "2" )){
              SensitName = TavaSensitFile;
              zfuncName = "";
         }else { // assumes typeNumber 3, z data file
             SensitName  = TavaZSensitFile;
             zfuncName = theCompiledTools + "zfnc" + numberVariablesString + ".o";
         }
    }
    if ( projectType == "MMT"){ ////SensitName = TavaSensitFile;
        if ((typeNumber == "1")  || (typeNumber == "2" )){
             SensitName = TavaSensitFile;
             zfuncName = "";
        }else { // assumes typeNumber 3, z data file
            SensitName  = TavaZSensitFile;
            zfuncName = theCompiledTools + "zfnc" + numberVariablesString + ".o";
        }
    }

    // Prepare for sensitivity analysis
    if ( projectType == "Sensit" || projectType == "TAVA"  || projectType == "MMT" ){
       QString theSensitName = theCompiledTools + SensitName;

       // this is for the "full option"  Add code for sensit only?
       prog = iFort + theExeName + " " + theSensitName + " " + redefName + " " + theFortranFile + " " + zfuncName + linkErr;
       // using gfortran
 //      prog = "gfortran  -o " + theExeName + " " + theSensitName + " " + redefName + " " + theFortranFile + " " + zfuncName + " >& errorfile.txt";

       // compile and link
       len = executeCommand(prog, projectName);
       if (len != 0) return len;
    }

    if ( projectType == "TAVA" ){
        theExeName = anExeFile;
        QString theDenFileName;
        QString RVFile;
        QString anObjectName = theCompiledTools + TavaMinFile;
        QString anotherObjectName = theCompiledTools + TavaProbability;

        if ( numberVariables > 1 ){
           theDenFileName = theDenFileNames[numberVariables - 2];  // list starts with denfile for 2 random variables
           theDenFileName = theCompiledTools + theDenFileName;
           if ((typeNumber == "1")  || (typeNumber == "2" )){
               RVFile = theCompiledTools + TavaMoreRVFile;
           }else{
               RVFile = theCompiledTools + ZTavaMoreRVFile;
           }
        }

        if ( numberVariables == 1 ) {
            if ((typeNumber == "1")  || (typeNumber == "2" )){
                RVFile = theCompiledTools + TavaOneRVFile;
            }else{
                RVFile = theCompiledTools + ZTavaOneRVFile;
            }
        }
        if ( numberVariables == 1 ) {

           prog = iFort + theExeName + " " + RVFile + " " + theFortranFile + " " + anotherObjectName + " " + zfuncName + linkErr;
            // using gfortran
     //       prog = "gfortran  -o " + theExeName + " " + RVFile + " " + theFortranFile + " " + anotherObjectName + " " + zfuncName + " >& errorfile.txt";

        } else {
           prog = iFort + theExeName + " " + theMainFile + " " + RVFile + " " + theDenFileName + " " + theFortranFile + " "
                    + anObjectName + " " + anotherObjectName + " " + zfuncName + linkErr;
            // using gfortran
      //      prog = "gfortran  -o " + theExeName + " " + theMainFile +  " " + RVFile + " " + theDenFileName + " " + theFortranFile + " "
      //              + anObjectName + " " + anotherObjectName + " " + zfuncName + " >& errorfile.txt";
        }

        // compile and link
        len = executeCommand(prog, projectName);
        if (len != 0) return len;
     }

     if (projectType == "MMT"){
         QString theSimulFile;
         if ((typeNumber == "1")  || (typeNumber == "2" )){
             theSimulFile =  theCompiledTools + MMTSimulFile;
             zfuncName = "";
         }else {
             theSimulFile =  theCompiledTools + MMTZSimulFile;
             zfuncName = theCompiledTools + "zfnc" + numberVariablesString + ".o";
         }

         prog = iFort + MMTExeFile +  " " + theFortranFile + " " + theSimulFile + " " + zfuncName + linkErr;
         // using gfortran
  //       prog = "gfortran  -o "  + MMTExeFile +  " " + theFortranFile + " " + theSimulFile + " " + zfuncName + " >& errorfile.txt";
         len = executeCommand(prog, projectName);
         if (len != 0) return len;
     }

     if (typeNumber == "3" && projectType == "TAVA"){
             theExeName = theExeFile;
             SensitName = theCompiledTools + TavaZSensitFile;
             zfuncName = theCompiledTools + "zfnc" + numberVariablesString + ".o";
             prog = iFort + theExeName + " " + SensitName  + " " + redefName +  " " + theFortranFile + " " + zfuncName + linkErr;
             // using gfortran
   //          prog = "gfortran  -o "  + theExeName + " " + SensitName  + " " + redefName +  " " + theFortranFile + " " + zfuncName + " >& errorfile.txt";

             len = executeCommand(prog, projectName);
             if (len != 0) return len;
     }

     if (projectType == "Linz"){
         QString theLinzFile;

         theLinzFile =  theCompiledTools + theLinzObjectFile;
         zfuncName = "";

         prog = iFort + anExeFile +  " " + theLinzFile + " "  + redefName +  " " + theFortranFile + linkErr;
         // using gfortran
 //        prog = "gfortran  -o " + anExeFile +  " " + theLinzFile + " "  + redefName +  " " + theFortranFile + " >& errorfile.txt";

         len = executeCommand(prog, projectName);
         if (len != 0) return len;
     }

     if (projectType == "Linear"){
         QString theLinearFile;

         theLinearFile =  theCompiledTools + theLinearObjectFile;
         zfuncName = "";

        prog = iFort + anExeFile +  " " + theLinearFile + " "  + redefName +  " " + theFortranFile + linkErr;
         // using gfortran
   //      prog = "gfortran  -o " + anExeFile +  " " + theLinearFile + " "  + redefName +  " " + theFortranFile + " >& errorfile.txt";

         len = executeCommand(prog, projectName);
         if (len != 0) return len;
     }

     if (projectType == "FRate" || projectType == "FRate-2"){  // if only one rv, allow only one constraint
         QString aFRateRVFile;
         QString theFRateRVFile;
         QString anotherObjectName;
         QString fzfuncName;
         QString aFRatePZsFile;
         QString aFRateUtilFile;

         QString sprogFile;
         QString sminFile;
         QString aszpFile;

         theExeName = anExeFile;

         anotherObjectName = theCompiledTools + TavaProbability;
         if (typeNumber == "3"){
             if (projectType == "FRate"){
                aFRateRVFile = theCompiledTools + ZFRateOneRVFile;
                theFRateRVFile = theCompiledTools + ZFRateMoreRVFile;
             } else {
                 // in the FRate-2 case
                aFRateRVFile = theCompiledTools + ZFRate2OneRVFile;
                theFRateRVFile = theCompiledTools + ZFRate2MoreRVFile;
             }
             fzfuncName = theCompiledTools + "fzfnc" + numberVariablesString +
                     + "-" + QString::number(NumberConstraints) + ".o";
             sminFile = theCompiledTools + "FRsmin.o";
         } else {  // typeNumber 1 or 2
             if (projectType == "FRate"){
                aFRateRVFile = theCompiledTools + FRateOneRVFile;
                theFRateRVFile = theCompiledTools + FRateMoreRVFile;
                aFRatePZsFile = "";
                aFRateUtilFile = "";
                fzfuncName = "";
                sprogFile = theCompiledTools + "sprog" + numberVariablesString + ".o";
                sminFile = theCompiledTools + "FRsmin.o";
                aszpFile = theCompiledTools + "aszp" + QString::number(NumberConstraints) + ".o";

             } else {
                 // in the FRate-2 case
                 aFRateRVFile = theCompiledTools + FRate2OneRVFile;
                 aFRatePZsFile = theCompiledTools + FRate2Pzs;
                 theFRateRVFile = theCompiledTools + FRate2MoreRVFile;
                 aFRateUtilFile = theCompiledTools + FRate2Utils;
                 fzfuncName = "";
                 sprogFile = theCompiledTools + "sprogs" + numberVariablesString + ".o";
                 sminFile = theCompiledTools + "FRsmin.o";
                 aszpFile = "";
             }
         }

         // 3 major cases; 2 minor cases
         //  FRate-2 always has two constraints

         if (projectType == "FRate" && numberVariables > 1 && NumberConstraints == 1) {
         // 1 constraint and more than 1 random variable, only for FRate
             sprogFile = theCompiledTools + "sprog" + numberVariablesString + ".o";
             sminFile = theCompiledTools + "FRsmin.o";
             prog = iFort + theExeName +  " " + theFRateRVFile +  " " + sprogFile  +  " " + anObjectFile
                          +  " " + sminFile +  " " + anotherObjectName + " " + fzfuncName + linkErr;
             // using gfortran
    //         prog = "gfortran  -o " + theExeName +  " " + theFRateRVFile +  " " + sprogFile  +  " " + anObjectFile
    //                 +  " " + sminFile +  " " + anotherObjectName + " " + fzfuncName + " >& errorfile.txt";

             len = executeCommand(prog, projectName);
             if (len != 0) return len;
         }

         if (projectType == "FRate-2" &&
           numberVariables == 1 && NumberConstraints == 2) {
         // 2 constraints and  1  random variable
             aFRatePZsFile = theCompiledTools + FRate2Pzs;
             sprogFile = theCompiledTools + "sprog" + numberVariablesString + ".o";
             sminFile = theCompiledTools + "FRsmin.o";
             aFRateUtilFile = theCompiledTools + FRate2Utils;

             prog = iFort + theExeName +  " " + aFRateRVFile  +  " " + anObjectFile
                     + " " + fzfuncName  +
                     +  " " + aFRatePZsFile + " " + aFRateUtilFile + linkErr;
             // using gfortran
   //          prog = "gfortran  -o " + theExeName +  " " + aFRateRVFile  +  " " + anObjectFile
    //                 + " " + fzfuncName  +
     //                +  " " + aFRatePZsFile + " " + aFRateUtilFile + " >& errorfile.txt";
             len = executeCommand(prog, projectName);
             if (len != 0) return len;
         }

         if (projectType == "FRate-2" &&
             numberVariables > 1 && NumberConstraints == 2) {
         // 2 constraints and  more than  random variable
             aFRatePZsFile = theCompiledTools + FRate2Pzs;
             sprogFile = theCompiledTools + "sprogs" + numberVariablesString + ".o";

             aFRateUtilFile = theCompiledTools + FRate2Utils;
             if (typeNumber == "3"){
                 // use the polylab files for FRate-2
                 fzfuncName = theCompiledTools + "polylab_" + numberVariablesString +
                         +  ".o";
             } else {
                 fzfuncName = "";
             }

             prog = iFort + theExeName +  " " + theFRateRVFile  +  " " + anObjectFile
                          + " " + fzfuncName +  " " + sminFile + " " + sprogFile
                          +  " " + aFRatePZsFile + " " + aFRateUtilFile + linkErr;
             // using gfortran
       //      prog = "gfortran  -o " + theExeName +  " " + theFRateRVFile  +  " " + anObjectFile
       //              + " " + fzfuncName +  " " + sminFile + " " + sprogFile
       //              +  " " + aFRatePZsFile + " " + aFRateUtilFile + " >& errorfile.txt";

             len = executeCommand(prog, projectName);
             if (len != 0) return len;
         }

         if (projectType == "FRate" &&
            numberVariables == 1  && NumberConstraints == 1){
                 prog = iFort + theExeName +  " " + aFRateRVFile   +  " " + anObjectFile
                              +  " " + sminFile +  " " + anotherObjectName + " " + fzfuncName + linkErr;
                 // using gfortran
     //            prog = "gfortran  -o " + theExeName +  " " + aFRateRVFile   +  " " + anObjectFile
      //                   +  " " + sminFile +  " " + anotherObjectName + " " + fzfuncName + " >& errorfile.txt";

                len = executeCommand(prog, projectName);
                if (len != 0) return len;
         }

         // more than 1 constraint and more than 1 random variable for FRate
         if (projectType == "FRate" &&
             numberVariables > 1 && NumberConstraints > 1) {
             sprogFile = theCompiledTools + "sprog" + numberVariablesString + ".o";
             aszpFile = theCompiledTools + "aszp" + QString::number(NumberConstraints) + ".o";

          prog = iFort + theExeName +  " " + theFRateRVFile +  " " + sprogFile   +  " " + anObjectFile
                      + " " + aszpFile + " " + sminFile + " " + anotherObjectName + " " + fzfuncName + linkErr;
          // using gfortran
   //       prog = "gfortran  -o " + theExeName +  " " + theFRateRVFile +  " " + sprogFile   +  " " + anObjectFile
  //                + " " + aszpFile + " " + sminFile + " " + anotherObjectName + " " + fzfuncName + " >& errorfile.txt";

          len = executeCommand(prog, projectName);
          if (len != 0) return len;
        }
   }
     return len;
 }


void  HPDVAOutputVariablesPage::writeMMTNumFile(){
    QString someNums = "2 5";

    writeSingleLineFile(MMTNumfile, NumberMMTSamples, projectName);
    writeSingleLineFile(MMTOptFile, someNums, projectName);
}

void  HPDVAOutputVariablesPage::writeTmpDatFile(){

    QString aName = homeDir.absoluteFilePath(projectName);
    QDir::setCurrent(aName);

    QFile tmpdata(theTmpDatFile);
    QString aLine;

    int theNumberConstraints = HPDVAConstraintVariablesPagePtr->getNumberConstraints();

    if (tmpdata.open(QIODevice::WriteOnly))
    {
      QTextStream output(&tmpdata);

      aLine = aName + "/" + theDatFile  + "\n";
      output<< aLine;

      aLine = aName + "/" + theOutFile  + "\n";
      output << aLine;

      aLine = aName + "/" + theThirdPermFile + "\n";
      output << aLine;

      if ( projectType == "FRate" || projectType == "FRate-2" ){
        aLine = aName + "/" + theConstraintFile + "\n";
      } else {
        aLine = aName + "/" + theDenFile + "\n";
      }
      output << aLine;

      aLine = aName + "/" + theAnsFile + "\n";
      output << aLine;

      aLine = "7 ";
      aLine = aLine + numberVariablesString;
      if ( projectType == "FRate" || projectType == "FRate-2" ){
           // number of constraint variables for failure rate
          aLine = aLine + " " + QString::number(theNumberConstraints) + " ";
      } else {
          aLine = aLine + " 1 ";
      }
      aLine = aLine + HPDVARandomVariablesPagePtr->getNumberIntegrations();
      if (projectType =="MMT"){
       // number samples for MMT at end of line

          aLine = aLine + " " + NumberMMTSamples;
      }
      output << aLine + "\n";

      aLine =  "1 0 0 0 0 0 0 0 0 0";  // will be different for failure rate
      if ( projectType == "FRate" || projectType == "FRate-2" ){
    //      theNumberConstraints = HPDVAConstraintVariablesPagePtr->getNumberConstraints();
          for (int i = 0; i < theNumberConstraints; i++) {
                      aLine.replace(i*2,1, "1");  // set position i to a "1"
          }  //end for
      }  // end if FRate or FRate-2
      output << aLine ;

      tmpdata.close();
    }
}

void   HPDVAOutputVariablesPage::generateFortranMainFile(){

    // generate the Fortran Main Program for a TAVA project
    QString aName = homeDir.absoluteFilePath(projectName);
    QDir::setCurrent(aName);

    QFile main(theMainFile);
    QString aLine;

    int integrations = HPDVARandomVariablesPagePtr->getNumberIntegrations().toInt();
    int dimension = 1;
    QString dimensionString;

    for (int i=0; i < numberVariables ; i++){
        dimension = dimension * integrations;
    }

    dimensionString = QString::number(dimension);

    if (main.open(QIODevice::WriteOnly))
    {
      QTextStream output(&main);

      aLine = "       program tavam " ;
      output<< aLine + "\n";

      aLine = "       dimension zval(" + dimensionString + ")";
      output << aLine + "\n";

      aLine = "       call tava(zval)";
      output << aLine + "\n";

      aLine = "       stop ";
      output << aLine + "\n";

      aLine = "       end ";
      output << aLine + "\n";

      main.close();
    }
}

int  HPDVAOutputVariablesPage::executeCommand (QString aCommand, QString project) {

    QString theScriptName = "tempscript.sh";

    char command[512];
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

       theCommand =  "#!/bin/bash ";
       aLine = theCommand + "\n";
       output<< aLine;
       theCommand = "source /opt/intel/bin/compilervars.sh intel64";
       aLine = theCommand + "\n";
       output<< aLine;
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

   sprintf(command, "%s", str);
   len = system(command);

   // does the compilation contain syntax errors?
  // check that errorfile.txt is empty, if not, there was a syntax error

  QFile theErrors("errorfile.txt");
  len = len + int(theErrors.size());

  return len;
}

void  HPDVAOutputVariablesPage::preparePlots(QString projectType, QString project, QString denFile) {

    if ( projectType == "TAVA" )    {
       fixCumFile(project);
       fixDenFile(project);
       createCumParameters("cumtail.par",project);
       createDenParameters(project);
       createThickDenParameters(project);
       correctParmsForScale(project, denFile);
    //   correctParmsForThickness(project);
       generateCumPlot(project);
       generateDenPlot(project);
       generateThickDenPlot(project);
    }

    if (projectType == "MMT") {
        createPearsonParameters(project);
        createCumParameters("PScumtail.par", project);
        createDensity(project);
        // copy R000.plt to out.den and pearson.par to den.par
        copyDenFiles(project);
        correctParmsForScale(project,denFile);
        generateCumPlot(project);
        generateDenPlot(project);
    }
    if ( projectType == "Linz" ) {
        // for the normal case
        if (HPDVARandomVariablesPagePtr->getLinzAllNormal()){
           // generate just the cum plot
            // copy R000.cum to out.cum
            copyCumFile(project);

            createCumParameters("cumtail.par",project);
            correctParmsForScale(project,denFile);
            generateCumPlot(project);
        }else {
            // for Linz-2, also generate den
            createPearsonParameters(project);
            // copy R000.cum to out.cum
            copyCumFile(project);
            fixDenFile(project);
            copyDenFiles(project);
            createCumParameters("cumtail.par",project);
            correctParmsForScale(project, denFile);
            generateCumPlot(project);
            generateDenPlot(project);
       }
   }
}

void  HPDVAOutputVariablesPage::fixCumFile(QString project) {
    // create the file for the plot by removing the first line by
    // setting it to the initial x value with a y value of 0.0
    // and adding a line with the final x value and a y value of 1.0

    QString theHome = QDir::homePath() + "/" + project + "/";
    // write to the file in the project
    QString theCumFileName = theHome + "R000.cum";
    QString theCumPlotFileName = theHome + "out.cum";

    QFile origFile(theCumFileName);
    QFile plotFile(theCumPlotFileName);

    QString aLine;
    QString newLine;
    QStringList numbers;
    int numLine;
    QString theZeroValue = "0.0";
    QString theOneValue  = "1.0";

    // open the file to create
    // a file with just the x y data
    if (origFile.exists()  &&  origFile.open(QIODevice::ReadOnly) && plotFile.open(QIODevice::ReadWrite )) {

        QTextStream input(&origFile);
        QTextStream output(&plotFile);

        aLine = input.readLine();
        // line has 4 numbers, split it
        numbers = aLine.split(QRegExp("\\s+"));
        // split has a null for the [0] element and 6.0 for the [1] element
        // number  at the [2] element is the starting value for x
        newLine = numbers[2] +  "  " + theZeroValue;

        output << newLine + "\n";

        // number at the [3] element is the ending value for x
        newLine = numbers[3] + "  "  + theOneValue;

        // number  at the [4] element is the number of lines with x y data

        numLine = numbers[4].toInt();
        // copying the lines
        for( int i = 0; i < numLine; i++){
            aLine = input.readLine();
            output << aLine + "\n";
        }

        // add the final line

        output << newLine + "\n";

        origFile.close();
        plotFile.close();

    }  // end if
}

void  HPDVAOutputVariablesPage::fixDenFile(QString project) {
    // create the file for the plot by removing the first line by
    // setting it to the initial x value with a y value of 0.0
    // and adding a line with the final x value and a y value of 0.0
    QString theHome = QDir::homePath() + "/" + project + "/";
    QString theDenFileName = theHome + "R000.den";
    QString theDenPlotFileName = theHome + "out.den";

    QFile origFile(theDenFileName);
    QFile plotFile(theDenPlotFileName);

    QString aLine;
    QString newLine;
    QStringList numbers;
    int numLine;
    QString theZeroValue = "0.0";

    // open the file to create
    // a file with just the x y data
    if (origFile.exists()  &&  origFile.open(QIODevice::ReadOnly) && plotFile.open(QIODevice::ReadWrite )) {

        QTextStream input(&origFile);
        QTextStream output(&plotFile);

        aLine = input.readLine();
        // line has 4 numbers, split it
        numbers = aLine.split(QRegExp("\\s+"));
        // split has a null for the [0] element and 6.0 for the [1] element
        // number  at the [2] element is the starting value for x
        newLine = numbers[2] +  "  " + theZeroValue;

        output << newLine + "\n";

        // number at the [3] element is the ending value for x
        newLine = numbers[3] + "  "  + theZeroValue;

        // number  at the [4] element is the number of lines with x y data

        numLine = numbers[4].toInt();
        // copying the lines
        for( int i = 0; i < numLine; i++){
            aLine = input.readLine();
            output << aLine + "\n";
        }

        // add the final line
        output << newLine + "\n";

        origFile.close();
        plotFile.close();

    }  // end if
}

void  HPDVAOutputVariablesPage::createCumParameters(QString theTail, QString project){
    QString theHome = QDir::homePath() + "/" + project + "/";
    QString theCumParmFileName = theHome + "cum.par";
    // create subtitle
    QDateTime today = QDateTime::currentDateTime();
    QString aLine = tr("   subtitle ") + '"' + tr("Project Name:  ")  + project + " -  Run " + theRunNumber
                                                  + today.toString("  (MM/dd/yy)")  + '"';
    QString plotHeadParamFile = QCoreApplication::applicationDirPath() + "/PlotParms/cumhead.par";
    QString plotTailParamFile = QCoreApplication::applicationDirPath() + "/PlotParms/" + theTail;
    QString aLines;

    QFile headFile(plotHeadParamFile);
    QFile tailFile(plotTailParamFile);
    QFile cumParmFile(theCumParmFileName);  //cum.par

    if (headFile.exists()  &&  tailFile.exists() && cumParmFile.open(QIODevice::WriteOnly) &&
        headFile.open(QIODevice::ReadOnly) && tailFile.open(QIODevice::ReadOnly)) {
        QTextStream inputHead(&headFile);
        QTextStream inputTail(&tailFile);
        QTextStream output(&cumParmFile);
        // read the head file and write to cum.par  along with the subtitle
        aLines = inputHead.readAll();
        output << aLines + aLine + "\n";
        // then read the tail file and add it to cum.par
        aLines = inputTail.readAll();
        output << aLines;
        headFile.close();
        tailFile.close();
        cumParmFile.close();
     }  //end if
}

void HPDVAOutputVariablesPage::createPearsonParameters(QString project){

    QString theHome = QDir::homePath() + "/" + project + "/";

    QDir dir(homeDir.absoluteFilePath(project));
    QFile varFile(dir.absoluteFilePath("ff.dat"));

    QString PearsonParmFileName = theHome + "pearson.par";
    QString PlotParameters  = QCoreApplication::applicationDirPath() + "/PlotParms/";
    QString aLine;
    QString yLine;
    QStringList numbers;
    QString theType;
    QString theCoeffs;
    QString theFormula;
    QString theBetas;
    QString theZmean;

    // create title
    QDateTime today = QDateTime::currentDateTime();

    aLine = tr("   title ") + '"' + tr("Density Distribution:  ")  + project + " -  Run " + theRunNumber
                            + today.toString("  (MM/dd/yy)")  + '"';

    QString plotHeadParamFile = PlotParameters + "p1.par";
    QString plotTailParamFile = PlotParameters + "p2.par";
    QString plotSub3ParmFile  = PlotParameters + "p3.par";
    QString plotSub4ParmFile  = PlotParameters + "p4.par";
    QString plotSub5ParmFile  = PlotParameters + "p5.par";

    if (projectType == "Linz"){
        plotSub3ParmFile  = PlotParameters + "p3Linz.par";  // for solid line
        plotSub5ParmFile  = PlotParameters + "p5Linz.par";  // for no legend
    }
    QString aLines;

    QFile headFile(plotHeadParamFile);     // p1.par
    QFile tailFile(plotTailParamFile);     // p2.par
    QFile sub3ParamFile(plotSub3ParmFile); // p3.par
    QFile sub4ParamFile(plotSub4ParmFile); // p4.par
    QFile sub5ParamFile(plotSub5ParmFile); // p5.par

    QFile denParmFile(PearsonParmFileName);  // pearson.par

    if (headFile.exists()  &&  tailFile.exists() && denParmFile.open(QIODevice::WriteOnly) &&
        headFile.open(QIODevice::ReadOnly) && tailFile.open(QIODevice::ReadOnly)) {
        QTextStream inputHead(&headFile);
        QTextStream inputTail(&tailFile);
        QTextStream output(&denParmFile);
            // read the head file and write to pearson.par  along with the title
            aLines = inputHead.readAll();
            output << aLines + aLine + "\n";  //putting the title between head and tail
            aLines = inputTail.readAll();
            output << aLines;

            headFile.close();
            tailFile.close();
            denParmFile.close();
        }

    if (varFile.open(QIODevice::ReadOnly))
    {
      QTextStream input(&varFile);

       aLine = input.readLine();

         // line has 13 numbers, split it
       numbers = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);

       varFile.close();

        // numbers[0] has Pearson fit type
        // form the subtitle
        switch(numbers[0].toInt()){
        case 1 :
              theType = tr("Type I");
              theCoeffs = tr("y0=")  + numbers[7] + ", " + tr("m1=") + numbers[4] +
                      ", " + tr("m2=") + numbers[5] + ", " + tr("A1=") + numbers[2] + ", " + tr("A2=") + numbers[3];
              theFormula =  tr("f(Z)=y0*(Z-Zmean-A1)**m1*(A2-(Z-Zmean)**m2");
              break;
        case 2 :
             theType = tr("Type II");
             theCoeffs = tr("y0=")  + numbers[7] + ", " + tr("m=") + numbers[4] +
                    ", "  + tr("A=") + numbers[2];
             theFormula = tr("f(Z)=y0*(A**2 -(Z-Zmean)**2)**m)");
             break;
        case 3 :
             theType = tr("Type III");
             theCoeffs =  tr("y0=")  + numbers[7] + ", " + tr("b0=") + numbers[2] +
                    ", " + tr("b1=") + numbers[3] + ", " + tr("m=") + numbers[4];
             theFormula = tr("f(Z)=y0*(b0-b1*(Z-Zmean)**m*exp((Z-Zmean)/b1)");
             break;
        case 4  :
             theType = tr("Type IV");
             theCoeffs =  tr("y0=")  + numbers[7] + ", " + tr("C0=") + numbers[2] +
                      ", " + tr("C1=") + numbers[3] + ", " + tr("b2=") + numbers[4] +
                      ", " + tr("C2=") + numbers[5] + ", " + tr("C3=") + numbers[6];
             theFormula = tr("f(Z)=y0*(-C0-b2*(Z-Zmean+C1)**2)**(0.5/b2)*exp(C2*arctan((Z-Zmean+C1)/C3))");
             break;
         case 5 :
             theType = tr("Type V");
             theCoeffs = tr("y0=")  + numbers[7] + ", " + tr("C1=") + numbers[2] +
                      ", " + tr("C2=") + numbers[4] + ", " + tr("b2=") + numbers[3];
             theFormula = tr("f(Z)=y0*(Z-Zmean+C1)**(1./b2)*exp(C2/(Z-Zmean+C1))") ;
              break;
        case 6 :
             theType = tr("Type VI");
             theCoeffs =  tr("y0=")  + numbers[7] + ", " + tr("m1=") + numbers[4] +
                    ", " + tr("m2=") + numbers[5] + ", " + tr("A1=") + numbers[2] + ", " + tr("A2=") + numbers[3];
             theFormula = tr("f(Z)=y0*(Z-Zmean-A1)**m1*(Z-Zmean-A2)**m2");
             break;
        case 7:
             theType = tr("Type VII");
             theCoeffs = tr("y0=")  + numbers[7] + ", " + tr("b0=") + numbers[2] +
                      ", " + tr("b2=") + numbers[3];
             theFormula = tr("f(Z)=y0*(-b0-b2*(Z-Zmean)**2)**(0.5/b2)");
             break;
        case 8:
             theType = tr("Normal distribution");
             theCoeffs = tr("sigma=")  + numbers[2];
             theFormula = tr("f(Z)=(0.39894/sigma)*exp(-0.5*((Z-Zmean)/sigma)**2)");
             break;
        default:
            // error?  for now let be normal
             theType = tr("Normal distribution");
             theCoeffs = tr("sigma=")  + numbers[2];
             theFormula = tr("f(Z)=(0.39894/sigma)*exp(-0.5*((Z-Zmean)/sigma)**2)");
        } // end switch
        theBetas = tr("beta1 = ") + numbers[10] + tr("beta2 = ") + numbers[11];
        aLine = tr("   subtitle ") + '"' + theCoeffs +  '"';
        yLine = tr("   yaxis  label ") + '"' + theFormula  +  '"';
        theZmean = numbers[1];
        writeFormulaFile(theType,theCoeffs,theFormula,theZmean);

     }  //end if open

        if ( denParmFile.open(QIODevice::Append) && sub3ParamFile.open(QIODevice::ReadOnly) &&
             sub4ParamFile.open(QIODevice::ReadOnly) && sub5ParamFile.open(QIODevice::ReadOnly)){
             QTextStream output(&denParmFile);
             QTextStream inputTail3(&sub3ParamFile);
             QTextStream inputTail4(&sub4ParamFile);
             QTextStream inputTail5(&sub5ParamFile);
             output << aLine + "\n";  // write out the subtitle

             aLines = inputTail3.readAll();  //read p3
             output << aLines + "\n";  // adding the  parameter set

               // fprintf(fp,"   xaxis  label \"Z      ( %s, Zmean = %s )\" \n",ndata1,ndata2);
             aLine = tr("   xaxis  label ") + '"' + tr("Z      ( ")  + theType + ",  " + tr("Zmean = ") +
                      numbers[1] + ")" + '"' ;

             output << aLine + "\n";

             aLines = inputTail4.readAll();  // read p4

             output << aLines;

            // aLine = yLine;

             output << yLine + "\n";

             aLines = inputTail5.readAll();  // read p5

             output << aLines;

             denParmFile.close();
             sub3ParamFile.close();
             sub4ParamFile.close();
             sub5ParamFile.close();
        }
}

void  HPDVAOutputVariablesPage::createDenParameters(QString project){
    QString theHome = QDir::homePath() + "/" + project + "/";
    QString theDenParmFileName = theHome + theDenParmFile;

    // create subtitle
    QDateTime today = QDateTime::currentDateTime();

    QString aLine = tr("   subtitle ") + '"' + tr("Project Name:  ")  + project + " -  Run " + theRunNumber
                            + today.toString("  (MM/dd/yy)")  + '"';
    QString thePlotParameters = QCoreApplication::applicationDirPath() + "/PlotParms/";

    QString plotHeadParamFile =  thePlotParameters + "denhead.par";
    QString plotTailParamFile =  thePlotParameters + "dentail.par";
    QString aLines;

    QFile headFile(plotHeadParamFile);
    QFile tailFile(plotTailParamFile);
    QFile denParmFile(theDenParmFileName);  //den.par

    if (headFile.exists()  &&  tailFile.exists() && denParmFile.open(QIODevice::WriteOnly) &&
        headFile.open(QIODevice::ReadOnly) && tailFile.open(QIODevice::ReadOnly)) {
        QTextStream inputHead(&headFile);
        QTextStream inputTail(&tailFile);
        QTextStream output(&denParmFile);
        // read the head file and write to den.par  along with the subtitle
        aLines = inputHead.readAll();
        output << aLines + aLine + "\n";
        aLines = inputTail.readAll();
        output << aLines;

        headFile.close();
        tailFile.close();
        denParmFile.close();
     }  //end if
}

void  HPDVAOutputVariablesPage::createThickDenParameters(QString project){
    QString theHome = QDir::homePath() + "/" + project + "/";
    QString theThickDenParmFileName = theHome + theThickDenParmFile;

    // create subtitle
    QDateTime today = QDateTime::currentDateTime();

    QString aLine = tr("   subtitle ") + '"' + tr("Project Name:  ")  + project + " -  Run " + theRunNumber
                            + today.toString("  (MM/dd/yy)")  + '"';
    QString thePlotParameters = QCoreApplication::applicationDirPath() + "/PlotParms/";

    QString plotThickHeadParamFile =  thePlotParameters + "denthickhead.par";
    QString plotThickTailParamFile =  thePlotParameters + "denthicktail.par";
    QString aLines;

    QFile headFile(plotThickHeadParamFile);
    QFile tailFile(plotThickTailParamFile);
    QFile denParmFile(theThickDenParmFileName);  //denThick.par

    if (headFile.exists()  &&  tailFile.exists() && denParmFile.open(QIODevice::WriteOnly) &&
        headFile.open(QIODevice::ReadOnly) && tailFile.open(QIODevice::ReadOnly)) {
        QTextStream inputHead(&headFile);
        QTextStream inputTail(&tailFile);
        QTextStream output(&denParmFile);
        // read the head file and write to den.par  along with the subtitle
        aLines = inputHead.readAll();
        output << aLines + aLine + "\n";
        aLines = inputTail.readAll();
        output << aLines;

        headFile.close();
        tailFile.close();
        denParmFile.close();
     }  //end if
}

// use xmgrace to generate a jpeg  and a ps file of the cumulative density plot
void  HPDVAOutputVariablesPage::generateCumPlot(QString project){
    QString plotCumCmd = "xmgrace -hardcopy -hdevice JPEG -autoscale xy -printfile outcum.jpeg -p cum.par out.cum";
    executeCommand(plotCumCmd, project);
    plotCumCmd = "xmgrace -hardcopy -hdevice PostScript -autoscale xy -printfile outcum.ps -p cum.par out.cum";
    executeCommand(plotCumCmd, project);
}

// use xmgrace to generate a jpeg file  and a ps file of the density plot
void  HPDVAOutputVariablesPage::generateDenPlot(QString project){
    QString plotCmd = "xmgrace -hardcopy -hdevice JPEG -autoscale xy -printfile outden.jpeg -p den.par out.den";
    executeCommand(plotCmd, project);
    plotCmd = "xmgrace -hardcopy -hdevice PostScript -autoscale xy -printfile outden.ps -p den.par out.den";
    executeCommand(plotCmd,project);
    // and generate with thick lines and bold font
    plotCmd = "xmgrace -hardcopy -hdevice JPEG -autoscale xy -printfile outthickden.jpeg -p denThick.par out.den";
    executeCommand(plotCmd, project);
 }

// use xmgrace to generate a jpeg file  and a ps file of the density plot
void  HPDVAOutputVariablesPage::generateThickDenPlot(QString project){
    QString plotCmd = "xmgrace -hardcopy -hdevice JPEG -autoscale xy -printfile thickeroutden.jpeg -p thickDen.par out.den";
    executeCommand(plotCmd, project);
    plotCmd = "xmgrace -hardcopy -hdevice PostScript -autoscale xy -printfile thickeroutden.ps -p thickDen.par out.den";
    executeCommand(plotCmd,project);
 }


void HPDVAOutputVariablesPage::samplesChanged(QTableWidgetItem* theItem){
    int theRow, theCol;
    QString aValue;
    theRow = theItem->row();  theCol = theItem->column();
    if ( theRow == 0 && theCol == 2 ){
      aValue = theItem->text();
      NumberMMTSamples = aValue;
    }
}

void  HPDVAOutputVariablesPage::histResult(){
    // calculates a result for zmin and zmax
    // based on the histogram data in out.cum
    // the result will be stored in the .ans file
    QFile fp (theCumPlotFile);
    QFile fp1(theAnsFile);
       float x,y;
       float lastxmin, lastymin, lastxmax, lastymax;
       float xmin, ymin, xmax, ymax;
       float zmin, zmax;
       int   minfound, maxfound;

       QString aLine;
       QStringList numbers;
       minfound = 0;
       maxfound = 0;

       zmin = 0.0;
       zmax = 0.0;

       // display result on screen first,
       // then add the results to the ans file

       if (fp.exists()  &&  fp1.exists() && fp.open(QIODevice::ReadOnly) && fp1.open(QIODevice::Append)) {
           QTextStream input(&fp);
           QTextStream output(&fp1);

          lastxmin = 0.0;  lastymin = 0.0;
          lastxmax = 0.0;  lastymax = 0.0;

          output <<  " Using the Histogram \n \n" ;
          output <<  " For spread EQUIVALENT to 6 sigma ( i.e., F(zmin)=0.00135  F(zmax)=0.99865 ), \n \n" ;
          while (!input.atEnd() && (!minfound || !maxfound)){
          // search for a point > .00135 in the file
             aLine = input.readLine();
             numbers = aLine.split(QRegExp("\\s+"));
             x = numbers[1].toFloat();
             y = numbers[2].toFloat();

             if (y >= float(0.00135) && !minfound ) {
                 xmin = x; ymin = y;
                 zmin = lastxmin + (xmin-lastxmin)*(float(0.00135) - lastymin)/(ymin-lastymin);
                 minfound = 1;
             }else{
                 lastxmin = x;  lastymin=y;
             } // end if
          // search for a point > .99865 in the file
             if (y > float(0.99865)  && !maxfound){
                 xmax = x; ymax = y;
                 zmax = lastxmax + (xmax-lastxmax)*(float(0.99865) - lastymax)/(ymax-lastymax);
                 maxfound = 1;
             }else{
                 lastxmax = x; lastymax = y;
             }  // end if
          } // end while
          fp.close();
          output << " THE LOWER & UPPER z VALUES ARE:  zmin = " << zmin <<  ",  zmax = "<< zmax << "\n \n" ;
          output << "  The total spread z is: " << zmax-zmin << "\n \n" ;

          output << " ***************************************************************************** \n" ;
         fp1.close();
      } // end if
}

void  HPDVAOutputVariablesPage::createDensity(QString project){

// Modify a density file
// for input to another level
// based on the histogram data in R000.plt
// the result will be stored in the newHist.den and newHIst.run#.den
// The first line has 6.0 followed by the first non zero value
// in the file (the minimum), followed by the last value
// in the file (the maximum), followed by the number of
// values in the file
// Note that the original ff.den has both the histogram
// followed by an '&' and then the fitted data from
// a Pearson fit
   QString theHome = QDir::homePath();
   QString thePlotFileName = theHome + "/" + project  + "/" + thePlotFile;
   QString theNewHistFileName = theHome + "/" + project  + "/" + theNewHistFile;
   QString thePrunedFileName;
   QString thePrunedRunFileName;
   double  lowVal, firstVal, secondVal, midVal, nextToLastVal;
   QFile fp(thePlotFileName);
   QFile fp1(theNewHistFileName);
   int   valCount;
   QStringList numbers;
   QString aLine;
   bool done = false;

   // Read the file plot file
   // Find the first and last point and the number of points before the '&'
   midVal = 0.0;
   if ( fp.open(QIODevice::ReadOnly)) {
      QTextStream input(&fp);
      QTextStream output(&fp1);
      aLine = input.readLine(); // R000.plt first line is 0.0 so discard
      aLine = input.readLine();
      // discard leading blanks
      aLine = aLine.trimmed();
      numbers = aLine.split(QRegExp("\\s+"));
      firstVal = numbers[0].toDouble();  // second line has the first value in first column
      aLine = input.readLine();
      // discard leading blanks
      aLine = aLine.trimmed();
      numbers = aLine.split(QRegExp("\\s+"));
      secondVal = numbers[0].toDouble();
      lowVal = 0.5 * (firstVal + secondVal);
      valCount = 0;
      nextToLastVal = 0.0;
      while ((!aLine.contains('&'))&& (!input.atEnd() && (!done))){
          aLine = input.readLine();
          if (aLine.contains('&')) {
          //    highVal = 0.5*(firstVal+secondVal); // last midpoint
              done = true;
          } else {
          // discard leading blanks
          aLine = aLine.trimmed();
          numbers = aLine.split(QRegExp("\\s+"));
          firstVal = numbers[0].toDouble();
          aLine = input.readLine();
          if (aLine.contains('&')) {
          //    highVal = midVal;
              valCount++;
              done = true;
          } else {
          // discard leading blanks
          aLine = aLine.trimmed();
          numbers = aLine.split(QRegExp("\\s+"));
          secondVal = numbers[0].toDouble();
          midVal = 0.5 * (firstVal + secondVal);
          nextToLastVal = midVal;
          valCount ++;
          }
        }
      } // end while

      input.readAll(); // to get to end
      fp.close();

      // Now create the density file that can be read into another tool

      if ( fp.open(QIODevice::ReadOnly) && fp1.open(QIODevice::WriteOnly)) {
           fp.seek(0); //rewind to flush
          output << "6.0 " << QString::number(lowVal,'g')  << " " << QString::number(nextToLastVal,'g') << " " << valCount << "\n" ;

          aLine = input.readLine(); // R000.plt first line is 0.0 so discard

          done = false;
          while ((!aLine.contains('&'))&& (!input.atEnd() && (!done))){
          // copy the data to theHistFile
          // reading pairs and calculating midpoints
                aLine = input.readLine(); // for firstVal
                if (!aLine.contains('&')){
                // discard leading blanks
                    aLine = aLine.trimmed();
                    numbers = aLine.split(QRegExp("\\s+"));
                    firstVal = numbers[0].toDouble();
                    aLine = input.readLine(); // for secondVal
                    if (!aLine.contains('&')){
                 // discard leading blanks
                       aLine = aLine.trimmed();
                       numbers = aLine.split(QRegExp("\\s+"));
                       secondVal = numbers[0].toDouble();
                       midVal = 0.5 * (firstVal + secondVal);
                       output << QString::number(midVal,'g') + "  " + numbers[1] + "\n" ;
                    } else {
                        done = true;
                     }
                } else {
                    done = true;
                }
          } // end while
         fp.close();
         fp1.close();
      } // end if
   } // end if open
   // reduce the number of points in R000.den by half
   thePrunedFileName = project + ".den";

   thePrunedRunFileName = project + ".den.run" + theRunNumber;
   pruneFile (theDenFile, thePrunedFileName);
   // copy file to one with run number
   copyData(thePrunedFileName, thePrunedRunFileName );
}

void HPDVAOutputVariablesPage::createFormulaButton(){
  //  QRect aRect;
    formulaPushButton = new QPushButton(tr("Click to Import Surrogate Model"));
    formulaPushButton->setStyleSheet("background-color: rgb(0, 255, 255); color: rgb(255,0, 0); margin-left: 75px;margin-right: 125px");

  //  QTableWidgetItem *anotherLabel;
 //   QTableWidgetItem *titleDescriptionItem;
    QTableWidgetItem *MoreInfoItem;
    QTableWidgetItem *AndMoreInfoItem;
    QTextEdit *homeDirTextAreaA = new QTextEdit(this);

  //  QStringList  labels;

    homeDirTextAreaA->setFrameStyle(QFrame::NoFrame);
 //   labels << " " <<  tr("Example Fortran Statements using subprogram MyFunction ") << " " << " " ;

 //   anotherLabel = new QTableWidgetItem(tr("Example Fortran Statements using subprogram MyFunction "));
  //  exampleTable->setItem(0,1,anotherLabel);
  //  exampleTable->item(0,1)->setTextColor(Qt::red);

   homeDirTextAreaA->setLineWrapMode(QTextEdit::NoWrap);
   homeDirTextAreaA->setHtml(tr("<font color=black>The Surrogate file must be in your </font><font color=red>MF/SurrogateModels directory</font>"));
   homeDirTextAreaA->setTextInteractionFlags(Qt::NoTextInteraction);
   MoreInfoItem    = new QTableWidgetItem (tr(" "));
   MoreInfoItem->setFlags(Qt::NoItemFlags);
   AndMoreInfoItem = new QTableWidgetItem (tr("If needed, see directions in the user manual."));
   AndMoreInfoItem->setFlags(Qt::NoItemFlags);
   AndMoreInfoItem->setTextColor(Qt::black);

 //  titleDescriptionItem = new QTableWidgetItem();
 //  titleDescriptionItem->setFlags(Qt::NoItemFlags);
 //  titleDescriptionItem->setTextColor(Qt::black);

 //  titleDescriptionItem->setText(tr("   pi = 3.14159"));
  // exampleTable->setItem(1, 1, titleDescriptionItem );

  // titleDescriptionItem = new QTableWidgetItem;
  // titleDescriptionItem->setText( "   " + theVariableName + tr(" = pi*MyFunction(x,y) + v"));
  // titleDescriptionItem->setFlags(Qt::NoItemFlags);
  // titleDescriptionItem->setTextColor(Qt::black);

   //exampleTable->setItem(2,1, titleDescriptionItem );

   clearExampleTable();
   exampleTable->setCellWidget(1, 1, formulaPushButton );
   exampleTable->setCellWidget(0, 1, homeDirTextAreaA);
   exampleTable->setItem(2,1, AndMoreInfoItem );

   exampleTable->resizeColumnsToContents();
   exampleTable->setColumnWidth(1, 500);
   exampleTable->setColumnWidth(2, 200);
   exampleTable->setColumnWidth(3, 500);

   // when an "old project", set the formula file name
   if (HPDVAToolsPagePtr->getProjectState() == HPDVAToolsPagePtr->testOldState() ){
  //     formulaFileName =
   }

   connect(formulaPushButton, SIGNAL(clicked(bool)), this,  SLOT(formulaButtonSelected(bool)));
}


void HPDVAOutputVariablesPage::createSubprogramButton(){
  //  QRect aRect;
    subProgramPushButton = new QPushButton(tr("Click to Import Subprogram"));
    subProgramPushButton->setStyleSheet("background-color: rgb(0, 255, 255); color: rgb(255,0, 0); margin-left: 75px;margin-right: 125px");

    QTableWidgetItem *anotherLabel;
    QTableWidgetItem *titleDescriptionItem;
    QTableWidgetItem *MoreInfoItem;
    QTableWidgetItem *AndMoreInfoItem;
    QTextEdit *homeDirTextAreaA = new QTextEdit(this);

    QStringList  labels;

    homeDirTextAreaA->setFrameStyle(QFrame::NoFrame);
    labels << " " <<  tr("Example Fortran Statements using subprogram MyFunction ") << " " << " " ;

    anotherLabel = new QTableWidgetItem(tr("Example Fortran Statements using subprogram MyFunction "));
    exampleTable->setItem(0,1,anotherLabel);
    exampleTable->item(0,1)->setTextColor(Qt::red);

   homeDirTextAreaA->setLineWrapMode(QTextEdit::NoWrap);
   homeDirTextAreaA->setHtml(tr("<font color=black>The Subprogram file must be in your </font><font color=red>MF/zSubprograms directory</font>"));
   homeDirTextAreaA->setTextInteractionFlags(Qt::NoTextInteraction);
   MoreInfoItem    = new QTableWidgetItem (tr(" "));
   MoreInfoItem->setFlags(Qt::NoItemFlags);
   AndMoreInfoItem = new QTableWidgetItem (tr("If needed, see directions in the user manual."));
   AndMoreInfoItem->setFlags(Qt::NoItemFlags);
   AndMoreInfoItem->setTextColor(Qt::black);

   titleDescriptionItem = new QTableWidgetItem();
   titleDescriptionItem->setFlags(Qt::NoItemFlags);
   titleDescriptionItem->setTextColor(Qt::black);

   titleDescriptionItem->setText(tr("   pi = 3.14159"));
   exampleTable->setItem(1, 1, titleDescriptionItem );

   titleDescriptionItem = new QTableWidgetItem;
   titleDescriptionItem->setText( "   " + theVariableName + tr(" = pi*MyFunction(x,y) + v"));
   titleDescriptionItem->setFlags(Qt::NoItemFlags);
   titleDescriptionItem->setTextColor(Qt::black);

   exampleTable->setItem(2,1, titleDescriptionItem );

   exampleTable->setCellWidget(0, 3, subProgramPushButton );
   exampleTable->setCellWidget(1, 3, homeDirTextAreaA);
   exampleTable->setItem(2,3, AndMoreInfoItem );
  //exampleTable->resizeRowsToContents();
   exampleTable->resizeColumnsToContents();
   exampleTable->setColumnWidth(1, 500);
   exampleTable->setColumnWidth(2, 200);
   exampleTable->setColumnWidth(3, 500);

   // when an "old project", set the subprogram file names
   if (HPDVAToolsPagePtr->getProjectState() == HPDVAToolsPagePtr->testOldState() ){
       subProgramName = subprogramFiles[theVariableNumber];
   }

   connect(subProgramPushButton, SIGNAL(clicked(bool)), this,  SLOT(subprogramButtonSelected(bool)));
}

void  HPDVAOutputVariablesPage::subprogramButtonSelected( bool ) {

    // prepare to execute the dialog, fileDialog
    int ret;

    // use a dialog to select the file name
     FilesDialog fileDialog(this, "/MF/zSubprograms/", "HPD_VA Subprogram File", "all");

     ret = fileDialog.exec();

     if (ret) {
         subProgramName = fileDialog.getFileName();
         // display feedback to user about subprogram
         displayNameInFortran(subProgramName, theVariableName + " = ?");
         subprogramFiles[theVariableNumber]= subProgramName;
     }
}

void  HPDVAOutputVariablesPage::formulaButtonSelected(bool){

    // prepare to execute the dialog, fileDialog
    int ret;

    // use a dialog to select the file name
    FilesDialog fileDialog(this, "/MF/SurrogateModels/", "HPD_VA Surrogate Model File", "all");

    ret = fileDialog.exec();

    if (ret) {
        formulaFileName = fileDialog.getFileName();
    }
}

void HPDVAOutputVariablesPage::createDataButton(){
 //   QTableWidgetItem *labelItem;
    QTableWidgetItem *MoreInfoItem;
    QTableWidgetItem *AndMoreInfoItem;

    QTextEdit *homeDirTextAreaA = new QTextEdit(this);
    QTableWidgetItem * titleDescriptionItem;
    QStringList  labels;

    //clearExampleTable();
    reInitExampleTable();
    homeDirTextAreaA->setFrameStyle(QFrame::NoFrame);
    homeDirTextAreaA->setLineWrapMode(QTextEdit::NoWrap);
    homeDirTextAreaA->setTextInteractionFlags(Qt::NoTextInteraction);
    dataPushButton = new QPushButton(tr("Click to Import zDataFile"));
    dataPushButton->setStyleSheet("background-color: rgb(0, 255, 255); color: rgb(255,0, 0); margin-left: 75px;margin-right: 125px");

    //ask for entry of the datafile name

 //   if (projectType == "Sensit"){
 //          fillSensitOptions();  // resets the labels
  //  }

    dataFileName = "";
    homeDirTextAreaA->setHtml(tr(
             "<font color=black>The Data File must be in your </font><font color=red>MF/zDataFiles directory</font>"));

    homeDirTextAreaA->setTextInteractionFlags(Qt::NoTextInteraction);
       MoreInfoItem    = new QTableWidgetItem (tr(" "));
       MoreInfoItem->setFlags(Qt::NoItemFlags);
       titleDescriptionItem = new QTableWidgetItem(tr(" "));
       titleDescriptionItem->setFlags(Qt::NoItemFlags);

       AndMoreInfoItem   = new QTableWidgetItem (tr("If needed, see directions in the user manual."));
       AndMoreInfoItem->setFlags(Qt::NoItemFlags);
       AndMoreInfoItem->setTextColor(Qt::black);
       exampleTable->setCellWidget(0,1,homeDirTextAreaA);
       exampleTable->setCellWidget(1,1, dataPushButton);
       exampleTable->setItem(2,1, AndMoreInfoItem );
       exampleTable->setItem(3,1, titleDescriptionItem);
       theVariableNumber = 0;
       // when an "old project", display the zdata file name
       if (HPDVAToolsPagePtr->getProjectState() == HPDVAToolsPagePtr->testOldState() ){
           dataFileName=dataFiles[theVariableNumber];
       }
//       FortranCodeInfo->setText("");

       exampleTable->resizeColumnsToContents();
       exampleTable->setColumnWidth(1, 500);
       exampleTable->setColumnWidth(2, 200);
       exampleTable->setColumnWidth(3, 500);
       connect(dataPushButton, SIGNAL(clicked(bool)), this,  SLOT(dataButtonSelected(bool)));
}

void  HPDVAOutputVariablesPage::dataButtonSelected(bool){

    QTableWidgetItem *MoreInfoItem;
    QTableWidgetItem *AndMoreInfoItem;

    QTextEdit *homeDirTextAreaA = new QTextEdit(this);
    QTableWidgetItem * titleDescriptionItem;
    QStringList  labels;
    int ret;
    homeDirTextAreaA->setFrameStyle(QFrame::NoFrame);
    homeDirTextAreaA->setTextInteractionFlags(Qt::NoTextInteraction);

    theSensitDataState = "full";
    if (projectType == "Sensit"){
         // need to select partial or full to select correct data file
         QMessageBox msgBox;
         QPushButton *partialButton = msgBox.addButton(tr("Simple Sensit Analysis"), QMessageBox::ActionRole);
         QPushButton *fullButton = msgBox.addButton(tr("Full Sensit Analysis"), QMessageBox::ActionRole);

         msgBox.exec();

         if ( msgBox.clickedButton() == partialButton ) {
             theSensitDataState = "partial";
         } else if (msgBox.clickedButton() == fullButton) {
            // full sensit
            theSensitDataState = "full";
           }
        }

  //  //ask for entry of the datafile name

       dataFileName = "";

       FilesDialog fileDialog(this, "/MF/zDataFiles/", "HPD_VA z Data File", theSensitDataState);

       ret = fileDialog.exec();

       if (ret) {
           dataFileName = fileDialog.getFileName();
           dataFiles << dataFileName;
           // display feedback to user about data file name
           displayNameInFortran(dataFileName,"");
        }

       homeDirTextAreaA->setHtml(tr(
             "<font color=black>This file must be in your </font><font color=red>MF/zDataFiles directory</font>"));
       homeDirTextAreaA->setTextInteractionFlags(Qt::NoTextInteraction);
       MoreInfoItem    = new QTableWidgetItem (tr(" "));
       MoreInfoItem->setFlags(Qt::NoItemFlags);
       titleDescriptionItem = new QTableWidgetItem(tr(" "));
       titleDescriptionItem->setFlags(Qt::NoItemFlags);

       AndMoreInfoItem   = new QTableWidgetItem (tr("If needed, see directions in the user manual."));
       AndMoreInfoItem->setFlags(Qt::NoItemFlags);
       AndMoreInfoItem->setTextColor(Qt::black);

       // when an "old project", display the zdata file name
       if (HPDVAToolsPagePtr->getProjectState() == HPDVAToolsPagePtr->testOldState() ){

           dataFileName=dataFiles[theVariableNumber];
           displayNameInFortran(dataFileName, "");

       }
   //    FortranCodeInfo->setText("");

       exampleTable->resizeColumnsToContents();
       exampleTable->setColumnWidth(1, 500);
       exampleTable->setColumnWidth(2, 200);
       exampleTable->setColumnWidth(3, 500);
}

// prepares the file with the constraints skipping over the empty constraints
void  HPDVAOutputVariablesPage::writeConstraintFile(){

 //   QDir  homeDir = QDir::homePath();

    // write to the file in the project
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile inputFile(dir.absoluteFilePath(theTopFile));
     // read the lines for each random variable

    QFile outputFile(dir.absoluteFilePath(theConstraintFile));

    if (inputFile.open(QIODevice::ReadOnly)  && outputFile.open(QIODevice::WriteOnly))
    {
       QTextStream in(&inputFile);
       QTextStream out (&outputFile);

       QString aLine;
       QStringList bLine;
       QStringList cLine;

       //  read one line for each random variable

       for (int i = 0; i < numberVariables ; i++){
           aLine = in.readLine();
       }

       // then read the constraints
       while ( !in.atEnd() )
       {
           aLine = in.readLine();

           bLine = aLine.split("<", QString::SkipEmptyParts);
           cLine = aLine.split(">", QString::SkipEmptyParts);

           if ( bLine.size()>= 2 ||  cLine.size()>= 2 ){
               out<< aLine + " \n";
           }
       }
       inputFile.close();
       outputFile.close();

   }  //end if on open files
}

void  HPDVAOutputVariablesPage::updateName(){
    // only for failure rate does the name change
    QStringList theNames = HPDVAConstraintVariablesPagePtr->getConstraintNames();

    theVariableName = theNames[theVariableNumber];

    setTitle(tr("Define ")  + HPDVAOutputVariablesPagePtr->theVariableName +  tr(" Page "));

//    theVariableName = theNames[theVariableNumber];
    QTableWidgetItem *DefinitionFor = new QTableWidgetItem(tr("Definition for: "));
    QTableWidgetItem *aVariableItem = new QTableWidgetItem(theNames[theVariableNumber]);

    DefinitionFor->setFlags(Qt::NoItemFlags);
    DefinitionFor->setTextColor(Qt::black);

    aVariableItem->setFlags(Qt::NoItemFlags);
    aVariableItem->setTextColor(Qt::red);
    projectInfoTable->setItem(1, 1, DefinitionFor);
    projectInfoTable->setItem(1, 2, aVariableItem);

    fillExampleTable();
    if (typeNumber == "1"){
        displayOldCode();
    }
    if(typeNumber == "2"){

       if (HPDVAToolsPagePtr->getProjectState() == HPDVAToolsPagePtr->testOldState() ||
               HPDVAToolsPagePtr->getProjectState() == HPDVAToolsPagePtr->testrerunState() ){
           if (subprogramFiles[theVariableNumber] != " "){
               subProgramName = subprogramFiles[theVariableNumber];
               theVariableName = theNames[theVariableNumber];
               dataFileName   = dataFiles[0];

       }
           displayOldCode();
    }
    }
    if(typeNumber == "3"){
        dataFileName = dataFiles[0];
   }
    if ( subProgramName != ""){
        subProgramName = subprogramFiles[theVariableNumber];  //ck
    }

    FortranCodeInfo->setTextColor(Qt::red);
    FortranCodeInfo->setFocus();
}

void  HPDVAOutputVariablesPage::displayOldCode(){

    QDir dir(homeDir.absoluteFilePath(projectName));
    QString aLine;
    if( typeNumber == "3") {
        FortranCodeInfo->clear();
        displayNameInFortran(dataFileName,"");

        // set the partial of full button
        // according to the contents of Sensit.opt
        QFile opt(dir.absoluteFilePath(SensitOptFile));
        if (opt.exists() && opt.open(QIODevice::ReadOnly) ) {
            QTextStream input(&opt);
            aLine = input.readLine();
            if (aLine.contains("1")){
                theSensitDataState = "full";
      //          fullSensitRadioButton->setChecked(true);
     //           partialSensitRadioButton->setChecked(false);
            }
            if (aLine.contains("2")){
                theSensitDataState = "partial";
       //         partialSensitRadioButton->setChecked(true);
       //        fullSensitRadioButton->setChecked(false);
            }
        }
        return;
    }  //
    QStringList theNames = HPDVAConstraintVariablesPagePtr->getConstraintNames();

     QString theVariableFileName;
  //   QString theRunNumber = HPDVAResultsPagePtr->getCurrentToolRun();
     QString theRunNumber = HPDVAResultsPagePtr->getPreviousToolRun();
     if ( projectType == "FRate" || projectType == "FRate-2" ){
        theVariableName = theNames[theVariableNumber];
     }
     theVariableFileName = theVariableName + ".tmp.run" + theRunNumber;

     QFile fp(dir.absoluteFilePath(theVariableFileName));

     if (fp.exists()  &&  fp.open(QIODevice::ReadOnly) ) {
         QTextStream input(&fp);
         FortranCodeInfo->clear();
         while ( !input.atEnd() )
         {
            aLine = input.readLine();

            FortranCodeInfo->append(aLine);
         }
         fp.close();
      }
}

void  HPDVAOutputVariablesPage::writeZDataNameFile(){
    QString theLine = " Name of " + theVariableName + "_datafile :  ";
    QString aFileName = dataFileName;
    aFileName = aFileName.remove(' ');
    theLine = theLine + aFileName;
    writeSingleLineFile(theZDataName, theLine, projectName);
    // also save the name in an internal list
    dataFiles[theVariableNumber] = aFileName;
}

void  HPDVAOutputVariablesPage::copyInternalZData(){

    // create internal file from data in MF/zDataFiles directory
    QString theInternalFileName;
    QString theDataFileName;

    theInternalFileName = "R000" + theVariableName + ".file";
    theDataFileName = dataFileName;
    theDataFileName = QDir::homePath() + "/MF/zDataFiles/" + theDataFileName.remove(' ');

    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile inputFile(theDataFileName);
    QString outputFileName = dir.absoluteFilePath(theInternalFileName);
    if (inputFile.exists()){
        inputFile.copy(outputFileName);
    }
}

void  HPDVAOutputVariablesPage::generateInternalZData(){
    // create internal file from data in MF/zDataFiles directory
    QString theInternalFileName;
    QString theDataFileName;

    theInternalFileName = "R000" + theVariableName + ".file";
    theDataFileName = dataFileName;
    theDataFileName = QDir::homePath() + "/MF/zDataFiles/" + theDataFileName.remove ( ' ' );
    QDir  homeDir = QDir::homePath();
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile inputFile(homeDir.absoluteFilePath(theDataFileName));

    bool result = true;
    QFile outputFile(dir.absoluteFilePath(theInternalFileName));

    if ( inputFile.open(QIODevice::ReadOnly)  && outputFile.open(QIODevice::WriteOnly) ){
       QTextStream in(&inputFile);
       QTextStream out(&outputFile);

       QString aLine;
       QStringList aDataNumber;
       int theNumber = 0;

       int lineNo;
       // read first line of data file, it should have a number indicating

       result = false;
       while (!result){
         aLine = in.readLine();
         aDataNumber = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
         result = aDataNumber.size() == 1;
         if (in.atEnd() ){
             QMessageBox::warning(this, "", "The data File has a bad format, will exit!");
             exit(1);
          }
          // should have one number which is output Provide error?
          if (aDataNumber.size() == 1){
              theNumber = aDataNumber[0].toInt();
              out << aLine + "\n";  // output the number
          }
       }
       result = false;
       // look for a line with numbers, but do not output
       while (!result){
         aLine= in.readLine();
         aDataNumber = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
         result = aDataNumber.size() > 0;
         if (in.atEnd() ){
             QMessageBox::warning(this, "", "The data File has a bad format, will exit!");
             exit(1);
          }

       // should have 3 numbers?

      }

       result = false;
       lineNo = 0;
       // read and write theNumber non blank lines
       while (!result){
           aLine = in.readLine();
           aDataNumber = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
           if (aDataNumber.size() > 0){
               out << aLine + "\n"; // does  get output
               lineNo ++;
               result = lineNo == theNumber;
           }
          if (in.atEnd() ){
               QMessageBox::warning(this, "", "The data File has a bad format, will exit!");
               exit(1);
           }
       }

       // now read all the lines and output as individual numbers
       while ( !in.atEnd() ){
          aLine = in.readLine();
          aDataNumber = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
          if (aDataNumber.size() > 0){
             for ( int i = 0; i < aDataNumber.size(); i++){
              out << aDataNumber[i] + "\n";
             }
          }
       }
       inputFile.close();
       outputFile.close();
    } else {
        if (!inputFile.open(QIODevice::ReadOnly)){
            QMessageBox::warning(this, "", "The data file does not exist or cannot be read!");
            result = false;
        }
        if (!outputFile.open(QIODevice::WriteOnly)){
            QMessageBox::warning(this, "", "An error with the internal data file.  It cannot be written !");
            result = false;
        }
    }
    if (!result){
    QMessageBox::warning(this, "", "File error!, will exit");
    exit(0);
    } // end if on opens test
}

bool HPDVAOutputVariablesPage::checkZFile(){
    // test if the data file exists
    QString theDataFileName = dataFileName;
    theDataFileName = theDataFileName.remove(' ');
    if (theDataFileName == "")
        return false;
    theDataFileName = QDir::homePath() + "/MF/zDataFiles/" + theDataFileName.remove(' ');

    QFile inputFile(homeDir.absoluteFilePath(theDataFileName));
    return inputFile.exists();
}

bool HPDVAOutputVariablesPage::checkSubFile(){
    // test if the subroutine file exists
    QString theSubFileName = subProgramName;
    theSubFileName = theSubFileName.remove(' ');
    if (theSubFileName == "")
        return false;
    theSubFileName = QDir::homePath() + "/MF/zSubprograms/" + theSubFileName.remove(' ');
    QDir  homeDir = QDir::homePath();
    QFile inputFile(homeDir.absoluteFilePath(theSubFileName));
    return inputFile.exists();
}

bool HPDVAOutputVariablesPage::checkFortranEntry(){
    // test if the user has typed something
    QString theCode = FortranCodeInfo->toPlainText ();
    theCode = theCode.remove(' ');
    // if a formula check that the file exists
    if ( typeNumber == "1" && HPDVAOptionsPagePtr->getFormulaState()==
         HPDVAOptionsPagePtr->formula){
         theFormulaName = formulaFileName;
         theFormulaName = theFormulaName.remove(' ');
         if (theFormulaName == "")
            return false;
         theFormulaName =  "MF/SurrogateModels/" + theFormulaName.remove(' ');

         QFile inputFile(homeDir.absoluteFilePath(theFormulaName));
         return inputFile.exists();
    }
    if (theCode == "")
        return false;
    // later check that there is
    // a.  z= something
    // b.  if a subprogram, that it is referenced
    // c.  with the proper parameters
    return true;
}

void HPDVAOutputVariablesPage::readTypeNumber(){
  //  QDir  homeDir = QDir::homePath();
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile optionFile(dir.absoluteFilePath(OptionFile));

    if (optionFile.open(QIODevice::ReadOnly))
    {
       QTextStream in(&optionFile);

       while ( !in.atEnd() )
       {
          typeNumber = in.readLine();
          typeNumber = typeNumber.remove(' ');
       }
       optionFile.close();
    }
}

void HPDVAOutputVariablesPage::saveSuprogramInfo(){
    // write list of subprograms to file
 //   QDir  homeDir = QDir::homePath();
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile subFile(dir.absoluteFilePath(SubNamesFile));

    if (subFile.open(QIODevice::WriteOnly))
    {
       QTextStream out(&subFile);
       QString theData = "";
       for (int i = 0; i < subprogramFiles.size(); i++)
       {
           theData = theData + subprogramFiles[i] + "\n";
       }
       out << theData;
       subFile.close();
    }
}

void HPDVAOutputVariablesPage::saveZDataInfo(){
    // write list of zdata files to file
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile zFile(dir.absoluteFilePath(zNamesFile));
    if (zFile.open(QIODevice::WriteOnly))
    {
       QTextStream out(&zFile);
       QString theData = "";
       for (int i = 0; i < dataFiles.size(); i++)
       {
           theData = theData + dataFiles[i] + "\n";
       }
       out << theData;
       zFile.close();
    }
}

void HPDVAOutputVariablesPage::readSuprogramInfo(){
    // read list of subprograms from file
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile subFile(dir.absoluteFilePath(SubNamesFile));
    subprogramNames.clear();
    if (subFile.open(QIODevice::ReadOnly))
    {
       QTextStream in(&subFile);
       QString theData = "";
       for (int i = 0; i < subprogramFiles.size(); i++)
       {
          theData = in.readLine();
          subprogramFiles[i] = theData.remove(' ');
          if (!subprogramNames.contains(subprogramFiles[i])){
              subprogramNames << subprogramFiles[i];
           }
       }

       subFile.close();
    }
}

void HPDVAOutputVariablesPage::readZDataInfo(){
    // read list of zdata files from file
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile zFile(dir.absoluteFilePath(zNamesFile));

    if (zFile.open(QIODevice::ReadOnly))
    {
       QTextStream in(&zFile);
       QString theData = "";
       for (int i = 0; i < dataFiles.size(); i++)
       {
           theData = in.readLine();
           dataFiles[i] = theData.remove(' ');
       }
       dataFileName = dataFiles[0];
       zFile.close();
    }
}

void  HPDVAOutputVariablesPage::displayMasterCode(){

    QDir dir(homeDir.absoluteFilePath("MF/MasterFiles"));  // master files
    QString aLine;

     QString theMasterFileName = HPDVARandomVariablesPagePtr->getMasterFileName();
     bool done;
     QStringList firstSplit;

     QFile fp(dir.absoluteFilePath(theMasterFileName));

     if (fp.exists()  &&  fp.open(QIODevice::ReadOnly) ) {
         QTextStream input(&fp);
         FortranCodeInfo->clear();
         done = false;
         // wait until we have four items
         while (!done){
             aLine = input.readLine();
             firstSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
             if (firstSplit.size() !=4 ){
                 done = true;
             }
         }
         done = false;
         // then wait until we no longer have four items
         while (!done){
            aLine = input.readLine();
            firstSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
            if (firstSplit.size() !=4 ){
                done = true;
            }
         }

         while ( !input.atEnd() )
         {
            aLine = input.readLine();

            FortranCodeInfo->append(aLine);
         }
         fp.close();
     }
}

// xaxis and y axis format for density plot
/*
void  HPDVAOutputVariablesPage::correctParmsForThickness(QString project){

    QString theHome = QDir::homePath() + "/" + project + "/";

    QString thickDenParmFileName = theHome + "thickDen.par";
    QString denParmFileName = theHome + "den.par";
    QFile thickDenParmFile(thickDenParmFileName);  // thickDen.par
    QFile denParmFile(denParmFileName);

    QString newXAxisFormat, newXAxisFont;
    QString newYAxisFormat, newYAxisFont;
    QString newXAxisTickLabelFormat, newYAxisTickLabelFormat;

    QString newS0Format;
    QString newS1Format;

    copyData("den.par", "thickDen.par");

    thickDenParmFile.open(QIODevice::Append);
    QTextStream output(&thickDenParmFile);


    newXAxisFormat = "    xaxis  bar linewidth 6.0 ";
    output <<  newXAxisFormat + "\n";  //adding the new Format to the parameter file
    newYAxisFormat = "    yaxis  bar linewidth 6.0 ";
    output <<  newYAxisFormat + "\n";  //adding the new Format to the parameter file

    newS0Format = "    S0  line linewidth 6.0 ";
    newS1Format = "    S1  line linewidth 6.0 ";

    newXAxisTickLabelFormat = "     xaxis  ticklabel font 2 ";
    newYAxisTickLabelFormat = "     yaxis  ticklabel font 2 ";

    thickDenParmFile.close();

}
*/
// xaxis and y axis format and precision for density plot
void  HPDVAOutputVariablesPage::correctParmsForScale(QString project, QString denFile){

    QString theHome = QDir::homePath() + "/" + project + "/";

    QString denParmFileName = theHome + "den.par";
    QFile denParmFile(denParmFileName);  // den.par

    QString theCumParmFileName = theHome + "cum.par";

    QFile cumParmFile(theCumParmFileName);  //cum.par

    QString newXFormat, newXPrecision;
    QString newYFormat, newYPrecision;

    double theZMax, fZMean;

    denParmFile.open(QIODevice::Append);
    QTextStream output(&denParmFile);

    cumParmFile.open(QIODevice::Append);
    QTextStream output2(&cumParmFile);

    // test the max value of z for E format
    theZMax = getZMax(project, denFile).toDouble();
    if (theZMax <= 0.1  || theZMax >= 100000.0){
        newXFormat = "    xaxis  ticklabel format exponential";
        output << newXFormat + "\n";  //adding the new Format to the parameter file
        output2 << newXFormat + "\n";  //adding the new Format to the parameter file
    }
    newXPrecision = "";
       // test the mean for precision

    if (theZMax  >   1000.0) {
        newXPrecision = "    xaxis  ticklabel prec 1";
    }
    if (theZMax >= 10000.0) {
       newXPrecision = "    xaxis  ticklabel prec 0";
    }
    if (newXPrecision != ""){
        output << newXPrecision + "\n";  //adding the new precision to the parameter file
        output2 << newXPrecision + "\n";
    }
    fZMean = getFZMax(project);

    if (fZMean <= 0.1  || fZMean >= 100000.0){
        newYFormat = "    yaxis  ticklabel format exponential";
        output << newYFormat + "\n";  //adding the new Format to the parameter file
    }

    newYPrecision = "";
       // test the mean for precision
    if (fZMean  >   1000.0) {
        newYPrecision = "    yaxis  ticklabel prec 1";
    }
    if (fZMean >= 10000.0) {
       newYPrecision = "    yaxis  ticklabel prec 0";
    }
    if (newYPrecision != ""){
        output << newYPrecision + "\n";  //adding the new precision to the parameter file
    }
    denParmFile.close();
    cumParmFile.close();
}

double  HPDVAOutputVariablesPage::getFZMax(QString project){
   // read from out.den to determine the max

   QDir dir(homeDir.absoluteFilePath(project));
   QFile fZFile(dir.absoluteFilePath("out.den"));
   QString aLine;
   QStringList firstSplit;
   double theMax, aNum;
   fZFile.open(QIODevice::ReadOnly);
   QTextStream input(&fZFile);

    theMax = 0.0;
    while (!input.atEnd()){
       aLine = input.readLine();
       firstSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
       if (firstSplit.size() > 1){
       aNum = firstSplit[1].toDouble();
       if (aNum > theMax){
           theMax = aNum;
       }
       }
    }
    return theMax;
}

QString HPDVAOutputVariablesPage::getZMax(QString project, QString denFile){
    QDir dir(homeDir.absoluteFilePath(project));  // project files
    QFile densFile(dir.absoluteFilePath(denFile));
    QString aLine;
    QStringList nums;

    double zMaxDouble;
    if ( densFile.open(QIODevice::ReadOnly)){
         QTextStream input(&densFile);
         aLine = input.readLine();
         nums = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);

         zMaxDouble = nums[2].toDouble();
         densFile.close();
         return (QString::number(zMaxDouble,'E',3));
    }
    return ("***");
}

void  HPDVAOutputVariablesPage::createMMTSamplesTable(){
    samplesTable  = new QTableWidget(1,3);  // Table has 1 row and 3 columns
    samplesTable->horizontalHeader()->hide();
    samplesTable->verticalHeader()->hide();
    samplesTable->setShowGrid(false);
}

void  HPDVAOutputVariablesPage::fillMMTSamplesTable(){

     QTableWidgetItem *aLabel;

     QTableWidgetItem *theNumber;

     QColor color( Qt::cyan );

     aLabel = new QTableWidgetItem(QString(tr("Number of Simulations:  ")));
     aLabel->setFlags( Qt::NoItemFlags ); // no user interaction
     aLabel->setTextColor( Qt::black );

     theNumber = new QTableWidgetItem(QString (tr("< ENTER the Number of Monte Carlo simulations here >")));

     theNumber->setBackgroundColor( color );

     samplesTable->setItem(0, 1, aLabel);
     samplesTable->setItem(0, 2, theNumber);

     samplesTable->resizeColumnsToContents();

     samplesTable->setMaximumHeight(40);

     connect(samplesTable, SIGNAL(itemChanged(QTableWidgetItem*)), this, SLOT(samplesChanged(QTableWidgetItem*)));
}

void  HPDVAOutputVariablesPage::resetButtons(){
    QList<QWizard::WizardButton> buttonlayout;
    buttonlayout << QWizard::Stretch  << QWizard::BackButton
           << QWizard::NextButton << QWizard::CancelButton ;
    wizard()->setButtonLayout(buttonlayout);
 //   setButtonText(QWizard::CancelButton, "Exit");
}

void  HPDVAOutputVariablesPage::contributionAnalysis(){
    // Do not do contribution analysis here if a new project
    // It will be done in the Variable Dialog after seeing the first results
    if (HPDVAToolsPagePtr->getProjectState() != HPDVAToolsPagePtr->testOldState()  ){
        // when the run number is 1
        if (theRunNumber == "1"){
        //    HPDVAResultsPagePtr->setToggle(false);  // because analysisShow
           return;
        }
    }
    // Do contribution analysis for TAVA and Sensit when angles
    if ( projectType == "TAVA" || projectType == "Sensit" ||
         ( projectType == "MMT"  && theOption == "1" )){
            setAnglesInfo();
           if (theAngles.size() != 0){
               readContribs();
               saveTheOutFile();
               doRuns();
               saveAns();
               restoreTheOutFile();
    }
        //HPDVAResultsPagePtr->setToggle(true);
    }
}

void HPDVAOutputVariablesPage::writeAns(QString text, QString fileName){

    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile ansFile(dir.absoluteFilePath(fileName));

    if (ansFile.open(QIODevice::WriteOnly)) {
          QTextStream output(&ansFile);
          output<<text;
          ansFile.close();
   }
}
void HPDVAOutputVariablesPage::doRuns(){
    QString thePiTools  = QCoreApplication::applicationDirPath() + "/HPDVA/Fortran/";
    QString thePies = thePiTools + "pidata" +
                      QString::number(theAngles.size()) + ".dat";
    QString aLine;
    QString aCommand;
    QStringList aSplit;
    QFile piFile(thePies);
    int retValue;
    double sum;
    int  runCount;
    piFile.open(QIODevice::ReadOnly);
    runCount = 1;
    // save R000.dat
    copyData("R000.dat", "R000.datSav");
    copyData("tmp.out", "tmp.outSAV");
    while (!piFile.atEnd()){
        aLine = piFile.readLine();
        aSplit  = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
        reformData(aSplit);

        // copy the newData to R000.dat
        copyData("newData.dat","R000.dat");

       // run sensit
        //  R000s.exe tmp.dat R000.var
       aCommand = "./"+ theExeFile + " " + theTmpDatFile + " " + theVarFile;
       retValue = executeCommand(aCommand, projectName);

 //       retValue = system("./R000s.exe tmp.dat R000.var");
        retValue++; // for compiler warning - unused result from system
        extractContribs("tmp.out");
        if (extractCrossTerms("tmp.out"))
            extractSpreads("tmp.out");

        runCount++;
    }
    // average the values
    for (int i=0; i < numberVariables; i++){
        contribValues[i] = contribValues[i]/numberContribs;
        if (spreadValues.size()>0)
        spreadValues[i]  = spreadValues[i]/numberContribs;
    }
    if (spreads.size()>0)
    for (int i=0; i < spreads.size(); i++){
        spreads[i] = spreads[i]/counts[i];
    }
    // Normalize the results
    sum = 0.0;
    for (int i=0; i < numberVariables; i++){
        sum = sum + contribValues[i];
    }
    for (int i=0; i < numberVariables; i++){
        contribValues[i] = 100.0 * contribValues[i]/ sum;
    }
    // restore the data file  to the original
    copyData("R000.datSav", "R000.dat");
    copyData("tmp.outSAV", "tmp.out");
}

void HPDVAOutputVariablesPage::reformData(QStringList theSplit){

    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile dataFile(dir.absoluteFilePath("R000.dat"));
    QFile newDataFile(dir.absoluteFilePath("newData.dat"));

    int count=0;

    if (dataFile.open(QIODevice::ReadOnly) && newDataFile.open(QIODevice::WriteOnly)) {
          QString aLine, bLine;
          QStringList aSplit;
          QTextStream output(&newDataFile);
          // first copy first line
          aLine = dataFile.readLine();
          output << aLine ;
          for (int i = 0; i < numberVariables; i++){
              aLine = dataFile.readLine();

          // Then read each line from the data file and replace with pi data if
          // the variable is an angle
              if (angleVariables[i]){
              // the ith variable is an angle
              // replace the min, max with data from the Split
              aSplit  = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);

              switch (theSplit.size()){

              case 2: // one angle variable
                  //min is theSplit[0] and aSplit[1]
                  aSplit[1] = theSplit[0];
                  aSplit[2] = theSplit[1];
                  break;
              case 4: // two angle variables
                  if (count == 0){
                      // the first angle
                      aSplit[1] = theSplit[0];
                      aSplit[2] = theSplit[1];
                  } else {
                      // the second angle
                      aSplit[1] = theSplit[2];
                      aSplit[2] = theSplit[3];
                  }
                  break;
              case 6: // three angle variables
                  if (count == 0){
                      // the first angle
                      aSplit[1] = theSplit[0];
                      aSplit[2] = theSplit[1];
                  }
                  if (count == 1){
                      // the second angle
                      aSplit[1] = theSplit[2];
                      aSplit[2] = theSplit[3];
                  }
                  if (count == 2){
                      // the second angle
                      aSplit[1] = theSplit[4];
                      aSplit[2] = theSplit[5];
                  }
                  break;
              default:
                  // error
                  break;
              }
              // put back together the line
              bLine = aSplit.join(" ");
              output << bLine +"\n";
              count ++;
          } else {
              // just copy
              output << aLine ;
          }
      }
          dataFile.close();
          newDataFile.close();
   }
}

void HPDVAOutputVariablesPage::copyData(QString fromFile, QString toFile){

    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile fromDataFile(dir.absoluteFilePath(fromFile));
    QFile toDataFile(dir.absoluteFilePath(toFile));

    if (toDataFile.exists()){
        toDataFile.remove();
    }
    fromDataFile.copy(toFile);

 }

void HPDVAOutputVariablesPage::setAnglesInfo(){

    // set theAngles from AngleVariables.txt
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile angleFile(dir.absoluteFilePath("AngleVariables.txt"));
    QString aLine;
    QStringList aSplit;
    angleVariables.clear();
    if (angleFile.open(QIODevice::ReadOnly)) {
          QTextStream input(&angleFile);


          while(!input.atEnd()){
              aLine = angleFile.readLine();
              // need to eliminate \n
              aSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
              if (aSplit.size() > 0)
                  theAngles << aSplit[0];  // variable names that have angles info
          }
          angleFile.close();
     }
    for (int i = 0; i < variableNames.size(); i++){
        angleVariables << false;
        for (int j = 0; j < theAngles.size(); j++){
            if (variableNames[i]==theAngles[j]){
                angleVariables[i] = true;
            }
        }
    }
}

void HPDVAOutputVariablesPage::extractContribs(QString aFileName){

    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile ansFile(dir.absoluteFilePath(aFileName));
    QStringList aSplit;
    bool ok;
    bool done = false;

     if (ansFile.open(QIODevice::ReadOnly)) {

          QString aLine, bLine;
          // first search for a line with "---"
          while (!done  && !(ansFile.atEnd()) ){
              aLine = ansFile.readLine();
              done = aLine.contains("---");
          }
          // then extract the contributions
          for (int i = 0; i < numberVariables; i++){
              aLine = ansFile.readLine();
              bLine = ansFile.readLine();  // to discard
              aSplit  = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);

              if (firstTime){
                  contribValues << aSplit[1].toDouble(&ok);
              } else {
                  contribValues[i] = contribValues[i] + aSplit[1].toDouble(&ok);
              }
          }
          ansFile.close();
     }
     firstTime =false;
}

void HPDVAOutputVariablesPage::extractSpreads(QString aFileName){

    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile ansFile(dir.absoluteFilePath(aFileName));
    QStringList aSplit;
    bool ok;
    bool done = false;

     if (ansFile.open(QIODevice::ReadOnly)) {

          QString aLine;
          // first search for a line with "Spreads due to SINGLE"
          while (!done  && !(ansFile.atEnd()) ){
              aLine = ansFile.readLine();
              done = aLine.contains("Spreads due to SINGLE");
          }
          done = false;
          // then skip a line
          aLine = ansFile.readLine();

          // then extract the spreads
          for (int i = 0; i < numberVariables; i++){
              aLine = ansFile.readLine();

              aSplit  = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
        //
              if (firstTimeSpread){
                  spreadValues << aSplit[1].toDouble(&ok);
              } else {
                  spreadValues[i] = spreadValues[i] + aSplit[1].toDouble(&ok);
              }
          }
          ansFile.close();
     }
     firstTimeSpread =false;
}

bool HPDVAOutputVariablesPage::extractCrossTerms(QString aFileName){

    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile ansFile(dir.absoluteFilePath(aFileName));
    QStringList aSplit;
    bool ok;
    bool done = false;
    bool crossExists = false;
    bool factorFound;

     if (ansFile.open(QIODevice::ReadOnly)) {

          QString aLine;
          // first search for a line with "Spreads due to CROSSED"
          while (!done  && !(ansFile.atEnd()) ){
              aLine = ansFile.readLine();
              done = aLine.contains("Spreads due to CROSSED");
          }
          done = false;
          // then skip a line
          aLine = ansFile.readLine();
          // check if there is existance of at least one cross term
          aLine = ansFile.readLine();
          if (aLine.contains("None")) {
              ansFile.close();
              crossExists = false;
              return crossExists;
          }
          crossExists = true;
          // skip two more lines
          aLine = ansFile.readLine();
          aLine = ansFile.readLine();
          // then extract the spreads
          done = false;
          while (!done  && !(ansFile.atEnd()) ){

              aLine = ansFile.readLine();
              done = aLine.contains("---") || aLine.size() < 10;
              if (!done){
                aLine.replace(',', " ");
                aSplit  = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
        //
                if (aSplit.size() == 5){
                if (firstCross){
                    factorA << aSplit[1];
                    factorB << aSplit[2];
                    spreads << aSplit[4].toDouble(&ok);
                    counts  << 1;
                    crossExists = true;
                } else {
                 // maybeA = aSplit[1];
                 // maybeB = aSplit[2];
                    factorFound = false;
                    for (int i = 0; i < factorA.size(); i++){
                      // search for a factorA, factorB in the list

                        if (factorA[i] == aSplit[1]  && factorB[i] == aSplit[2]){
                            factorFound = true;
                          // add to the spreads
                            spreads[i] = spreads[i] + aSplit[4].toDouble(&ok);
                            counts[i] = counts[i] + 1;
                        }// end if

                    } // end for
                    if (!factorFound){
                        // add to the lists
                        factorA << aSplit[1];
                        factorB << aSplit[2];
                        spreads << aSplit[4].toDouble(&ok);
                        counts  << 1;
                        crossExists = true;
                    }
                }  // end if first cross
                } // end if 5
              } // end if !done
          }
          ansFile.close();
     }  // if open
     firstCross =false;
     return crossExists;
}

void HPDVAOutputVariablesPage::saveAns(){
    QString theName;
    QString theContrib, theSpread;
    QString theText, theOutAns, theSimpleAns;
    QString theBlanks;


    int noBlanks, noBlanks2;
    QString extraBlanks;
    QString moreBlanks;
    QString directionsSensit = tr("\n(After clicking \"OK,\" when you then click \"Print Full Report,\" the Printout will show BOTH the Averaged CA Results AND those from this particular Sensit Run.   \nALSO, it will show CROSS term effects of importance.)");
    QString directionsTAVA = tr("\nAfter clicking \"OK,\" when you then click \"Print Full Report,\" the Printout of the Contrib. Analysis part of the results will show BOTH the Averaged CA Results AND those from this particular TAVA Run   \n(also, that page will show CROSS term effects of importance).");
    QString directions;
    QString htmlBlanks, htmlBlanks2;
    theText = "";
    theOutAns = "";
    theSimpleAns = "";
    if (projectType == "Sensit"){
        directions = directionsSensit;
    }
    if (projectType == "TAVA"){
        directions = directionsTAVA;
    }
    for (int i=0; i < numberVariables; i++){

        theName = variableNames[i];

        theContrib = QString::number(contribValues[i],'f',1);
        if (spreadValues.size() > 0){
            theSpread  = QString::number(spreadValues[i], 'g' ,4);
        } else {
            theSpread = "";
        }
        noBlanks =  15 - theName.size() - theContrib.size();
        noBlanks2 = 18 - theSpread.size();
        theBlanks =  theBlanks.fill(' ', noBlanks);
        moreBlanks = moreBlanks.fill(' ',6);
        htmlBlanks = ""; htmlBlanks2 = "";
        for (int i=0; i < noBlanks; i++){
            htmlBlanks = htmlBlanks + "&nbsp;";
        }
        if (theSpread != "")
        for (int i=0; i < noBlanks2; i++){
            htmlBlanks2 = htmlBlanks2 + "&nbsp;";
        }
        if (theContrib.size() == 3){
            extraBlanks = "   ";
        }else{
            extraBlanks = "";
        }
        theText = theText +  theName +  theBlanks + "\t" + extraBlanks + theContrib +
                 "\n";
        theOutAns = theOutAns + "<p align=\"center\" style=\" font-size:10pt;\">" + theName +  "&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;"  +
                htmlBlanks +  theContrib + htmlBlanks2 + theSpread + "  </p>";

        theSimpleAns = theSimpleAns + theName + "     " + theContrib + "     " +
                theSpread + "\n" ;

   }

    writeAns(theOutAns, theCAAnsFile);

    theText = theText + directions;

    writeAns(theText, theTextFile);

    writeAns(theSimpleAns, theSimpleAnsFile);

    writeSpreads(); // cross terms and average spread
}

void HPDVAOutputVariablesPage::readContribs(){
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile contribFile(dir.absoluteFilePath(angleContribFile));
    firstTime = true;
    firstTimeSpread = true;
    firstCross = true;
    QString aLine;
    QStringList aSplit;
    if (contribFile.open(QIODevice::ReadOnly)) {
          QTextStream input(&contribFile);

          aLine = input.readLine();
          aSplit  = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);

          numberContribs = aSplit[1].toInt();  // second number in file

          contribFile.close();
     }
}

QString HPDVAOutputVariablesPage::processFormula(){
    QString theCode="";
    QString aLine;
    int count;  // number of a's  == number variables
    bool started = false;
    bool counted = false;
    bool zReached = false;
    QString xVariable, yVariable;
    QString theInsert;
    QStringList theMeans;
     QFile inputFile(homeDir.absoluteFilePath(theFormulaName));
     count = 0;
    if (inputFile.open(QIODevice::ReadOnly)) {
          QTextStream inputText(&inputFile);
          while ( !started && !(inputText.atEnd()) ){
             aLine = inputText.readLine();
             // search for start z0=
             if (aLine.contains("z0=")){
                 theCode = aLine + "\n";
                 started = true;
                 count = 0;
             }
          }
          // determine number variables
          while ( !counted && !(inputText.atEnd())){
             aLine = inputText.readLine();
             theCode = theCode + aLine + "\n";
             count++;
             if (aLine.contains("b00=")){
                 counted = true;
                 count--;
             }
          }
          if (count != numberVariables){
              // error exit for now
              QMessageBox msgBox;
              QString theErrors;

              theErrors = tr(" A serious error was found.  \n ") +
                      tr("The Number of Variables does not match the number in the formula! ");

                  msgBox.setIcon(QMessageBox::Critical);

                  msgBox.setText(theErrors);
                  msgBox.setStandardButtons(QMessageBox::Ok);
                  msgBox.setDefaultButton(QMessageBox::Ok);
                  msgBox.exec();
                  exit(22);
          }
          // copy until z=z0
          while ( !zReached && !(inputText.atEnd())){
             aLine = inputText.readLine();

             if (aLine.contains("z=z0")){
                 zReached = true;
             }else {
                  theCode = theCode + aLine + "\n";
             }
          }
          // insert the Means
          theMeans = HPDVARandomVariablesPagePtr->getVariableParameters1();

          for (int i=0; i<numberVariables;i++){
              // form the Variables Y0n= x0n - the mean for x0n
              yVariable = "Y0" + QString::number(i+1);
              xVariable = "x0" + QString::number(i+1);
              theInsert = "       " + yVariable + "="
                      +  xVariable + "-" + theMeans[i] + "\n";
              theCode = theCode + theInsert;
          }
          // replace x's with Y's for z
          aLine = aLine.replace("x0","Y0");
          theCode = theCode + aLine + "\n"; // for z=
          // for the rest of the formula
          while ( !(inputText.atEnd())){
             aLine = inputText.readLine();
             // replace x's with Y's for z
             aLine = aLine.replace("x0","Y0");

             theCode = theCode + aLine + "\n";

          }
          inputFile.close();
    }
    return theCode;
}

void HPDVAOutputVariablesPage::writeFormulaFortran(){
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile aFile(dir.absoluteFilePath(theFortranFile));
    QString aLine;
    bool fileTest;
    QString theCode = processFormula();
    QStringList theLines;
    theLines = theCode.split('\n');
    fileTest = aFile.open(QIODevice::WriteOnly);
    if (fileTest)
    {
     QTextStream output(&aFile);
     // output the header for  FRate, FRate-2, TAVA, Sensit, MMT with no segmentation
     QString FortranPrograms = "/HPDVA/Fortran/";
     QString theSubroutineFile = "SubroutineXlim.f";
     QFile headerFile(QCoreApplication::applicationDirPath() + FortranPrograms  + theSubroutineFile);
     headerFile.open(QIODevice::ReadOnly);
     QTextStream input(&headerFile);
     // read and write first two lines of header
      aLine = input.readLine();
      output << aLine + "\n";  // outputs first line with declaration
      aLine = input.readLine();
      output << aLine + "\n";  // outputs second line with common
      aLine = input.readLine();
      // then read the lines for the internal variables
      for (int i = 0; i < numberVariables ; i ++)
      {
          aLine = input.readLine();
          output << aLine + "\n";
      }
      // generate the body of the Fortran code
      for (int i = 0; i< theLines.size(); i++){
         aLine = theLines[i];
         output << aLine + "\n";
      }
      // add the return
         aLine = "      return ";
         output << aLine + "\n";
      // add the end
         aLine = "      end ";
         output << aLine + "\n";

      aFile.close();
   }
}
// Writes a file with the Pearson fit information
void HPDVAOutputVariablesPage::writeFormulaFile(QString Type,QString Coeffs,QString Formula,QString zMean){
        QDir dir(homeDir.absoluteFilePath(projectName));
        QFile aFile(dir.absoluteFilePath(PearsonFormulaFile));
        QString aLine;
        bool fileTest;

        fileTest = aFile.open(QIODevice::WriteOnly);
        if (fileTest)
        {
         QTextStream output(&aFile);
          aLine = Type;
          output << aLine + "\n";  // outputs first line with Pearson fit type
          aLine = zMean;
          output << "Zmean=" + zMean + "\n"; // outputs second line with zMean
          aLine = Coeffs;
          output << aLine + "\n";  // outputs third line with Coefficients for formula
          aLine = Formula;
          output << aLine + "\n";  // outputs fourth line with the formula

          aFile.close();
       }
}

void HPDVAOutputVariablesPage::writeSpreads(){
//    QString projectName = HPDVAResultsPagePtr->getProjectName();
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile spreadsFile(dir.absoluteFilePath(theSpreadsFile));
    QFile simpleSpreadsFile(dir.absoluteFilePath(theSimpleSpreadsFile));
    QString theFactors, theSpread, theCount;
    QString theOutAns;
    QString simpleOutAns;
    QString theBlanks;

    int noBlanks, noBlanks2;

    QString htmlBlanks, htmlBlanks2;

    theOutAns = "<p align=\"center\" style=\" font-size:10pt;\">";
    if (spreads.size() > 0){
       for (int i=0; i < spreads.size(); i++){

           theFactors = "(" + factorA[i] + "," +
                           factorB[i] + ")";

           theSpread  = QString::number(spreads[i], 'e' ,3);

           theCount   = QString::number(counts[i]);
           noBlanks =  18 - theFactors.size();
           noBlanks2 = 20 - theSpread.size();
           theBlanks =  theBlanks.fill(' ', noBlanks);
           htmlBlanks = ""; htmlBlanks2 = "";
          for (int j=0; j < noBlanks; j++){
            htmlBlanks = htmlBlanks + "&nbsp;";
          }
          for (int j=0; j < noBlanks2; j++){
            htmlBlanks2 = htmlBlanks2 + "&nbsp;";
          }
          theOutAns = theOutAns + theFactors   +
                      htmlBlanks +  theSpread + htmlBlanks2 + theCount  + "  &nbsp;<br>";
          simpleOutAns = simpleOutAns + theFactors + " " + theSpread + " " + theCount + "\n";
        }
    } else {
        theOutAns = "None that are significant";
        simpleOutAns = theOutAns;
    }
    theOutAns = theOutAns + "</p>";
    simpleOutAns = simpleOutAns + "\n";
    if (spreadsFile.open(QIODevice::WriteOnly)) {
          QTextStream output(&spreadsFile);
          output<<theOutAns;
          spreadsFile.close();
    }
    if (simpleSpreadsFile.open(QIODevice::WriteOnly)) {
          QTextStream output(&simpleSpreadsFile);
          output<<simpleOutAns;
          simpleSpreadsFile.close();
    }
}

void HPDVAOutputVariablesPage::saveTheOutFile(){
    // save R000.out to R000.out.sav

    QString newName, fileName;

    fileName = "R000.out";
    newName = "R000.out.sav";
    QDir dir(homeDir.absoluteFilePath(projectName));

    QFile aFile(dir.absoluteFilePath("R000.out"));

    QFile bFile(dir.absoluteFilePath(newName));

    if (bFile.exists()){
        bFile.remove();
    }
    aFile.copy(fileName, newName);
}

void HPDVAOutputVariablesPage::restoreTheOutFile(){
    // restore R000.out.sav to R000.out
    QString newName, fileName;

    fileName = "R000.out.sav";
    newName = "R000.out";

    QDir dir(homeDir.absoluteFilePath(projectName));

    QFile aFile(dir.absoluteFilePath("R000.out.sav"));

    QFile bFile(dir.absoluteFilePath(newName));

    if (bFile.exists()){
        bFile.remove();
    }
        aFile.copy(fileName, newName);
}

void HPDVAOutputVariablesPage::pruneFile ( QString aFileName, QString bFileName ){
    // read from file a, output to file b file with half the number of points

    QDir dir(homeDir.absoluteFilePath(projectName));

    QFile aFile(dir.absoluteFilePath(aFileName));

    QFile bFile(dir.absoluteFilePath(bFileName));

    QString aLine;
    QStringList numbers;
    int origNumber;
    int newNumber;
    bool odd;
    QString fixedNumber;
    QString origLow;
    QString origHigh;

    QTextStream input(&aFile);
    QTextStream output(&bFile);

    if ( aFile.open(QIODevice::ReadOnly) &&  bFile.open(QIODevice::WriteOnly)) {

         // first line has 4 numbers
            aLine = input.readLine();
            aLine = aLine.trimmed();
            numbers = aLine.split(QRegExp("\\s+"));
            fixedNumber = numbers[0]; // always 6.0
            origNumber = numbers[3].toInt();
            origLow    = numbers[1];
            origHigh   = numbers[2];
            newNumber  = origNumber/2;
            odd        = origNumber%2 == 1;

            newNumber ++;

            // first line of pruned file
            output << "   " + fixedNumber + "   " + origLow + "   " +
                     origHigh+ "   " + QString::number(newNumber) + "\n";

           while (!input.atEnd()){
               aLine = input.readLine();
               output << aLine + "\n";
               aLine = input.readLine();

            }

           if (!odd){
              output << aLine + "\n";  // extra line for even number of points
           }

           aFile.close();
           bFile.close();
   }
}
// display feedback to user about subprogram
void HPDVAOutputVariablesPage::displayNameInFortran(QString aName, QString extra){
         QString aLine;
         FortranCodeInfo->clear();
         aLine = "C      " + aName + " has been imported \n" ;
         aLine = aLine + extra;
         FortranCodeInfo->setText(aLine);
}

QStringList HPDVAOutputVariablesPage::generateSublines(){
         QString aLine;
         QStringList theLines;
         theLines << aLine;
         return theLines;

}
