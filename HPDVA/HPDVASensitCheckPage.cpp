// copyright 2019 Variability Associates

#include <QtGui>
#include "VariabilityWizard.h"
#include "HPDVA/HPDVAToolsPage.h"
#include "HPDVA/HPDVAOptionsPage.h"
#include "HPDVA/HPDVAOutputVariablesPage.h"
#include "HPDVA/HPDVASensitCheckPage.h"
#include "HPDVA/HPDVAResultsPage.h"
extern HPDVAToolsPage * HPDVAToolsPagePtr;
extern HPDVAOptionsPage * HPDVAOptionsPagePtr;
extern HPDVAOutputVariablesPage *HPDVAOutputVariablesPagePtr;
extern HPDVASensitCheckPage *HPDVASensitCheckPagePtr;
extern HPDVAResultsPage *HPDVAResultsPagePtr;

HPDVASensitCheckPage::HPDVASensitCheckPage(QWidget *parent)
    : QWizardPage(parent)
{
    MaxNumberVariables = 20;
    theVariableNumber = 0;
    VariableChecked  << " " << " " << " " << " " << " " << " " << " " << " " << " " << " " ;
    typeNames << tr(" Normal")    << tr(" Uniform") << tr(" Exponential ")
              <<  tr("*Datafile") << tr("*Any other function");
    theInternalVariableNames << "x01" << "x02" << "x03" << "x04" << "x05" << "x06" << "x07" << "x08" << "x09" << "x10"
                             << "x11" << "x12" << "x13" << "x14" << "x15" << "x16" << "x17" << "x18" << "x19" << "x20";
    IntegrationNumbers << "29" <<  "29" <<  "29" << "29" << "25" << "23" <<  "17" <<  "13" <<  "9" ;

    theSelectedVariableNames.clear();
    theUnSelectedVariableNames.clear();
    theUnSelectedVariableMeans.clear();
    theSelectedContribs.clear();
    theUnSelectedContribs.clear();
    theContribs.clear();
    for (int i = 0; i < MaxNumberVariables; i++)
    {
        theDataFileNames << " ";
    }
    QFont aFont;
    aFont.setBold(true);

    homeDir = QDir::homePath();

 //   theAngleFile      = "AngleVariables.txt";
    theCAFile           = "printCA.pdf";
    aCAFile             = "CAAns.txt";
    aSimpleAnsFile      = "CASimple.txt";
    theSimpleCrossFile  = "CrossSimple.txt";
    aSpreadFile         = "Spreads.txt";
    theSensitRunFile       = "R000.srun";
    theRunFile             = "R000.run";   // has the number of runs
    theRunListFile         = "R000.runs";  // has the list of runs

    // for Tava also write 1 run to R000.run and R000.runs
    theVariableFile     = "R000.top";
    theFortranFile      = "R000.f";     // has the user statement plus subprogram and terminators
                                      // is a compilable program
    anObjectFile        = "R000.o";
    theRawCodeFile      = "R000.tmp";
    theDatFile          = "R000.dat";
    theOutFile          = "R000.out";
    theDenFile          = "R000.den";   // file generated from execution, has the density distribution
    theCumFile          = "R000.cum";   // file generated from execution, has the cumulative distribution
    theAnsFile          = "R000.ans";
    theTmpAnsFile       = "tmp.out";    // file generated from execution of sensit within TAVA
                                      // added to the answer file
    theMaxFile          = "R000.max";
    theMuxFile          = "R000.mux";
    theSMuxFile         = "S000.mux";
    theSNumFile         = "S000.num";
    theNumFile          = "R000.num";
    theContribFile      = "R000.cntrb";
    theSelectedContribFile = "R000.CNTRB";
    theOptionFile       = "UMDFL.opt";
    theAccurFile        = "R000.accur";
    theFirstPermFile    = "R000.pe1";  // has 6 numbers;                                    // 1. number random variables
    theSecondPermFile   = "R000.pe2"; // has a sequence of numbers
    theThirdPermFile    = "R000.pe3"; // has a sequence of letters

    anotherVariableFile = "R000.ntop";  // same as theVariableFile except with there
                                        // are type 5 density distributions
    yetAnotherVariableFile = "R000.ntp"; // same as theVariableFile except for spaces
                                     // instead of commas
    theDataFile      = "R000.dat";   // file for random variables, reorganized
                                     // for Fortran programs
    theDensityNameFile = "R000.rvn"; // file with names of random variables
                                     // that have a function definition
                                     // for their density
    theExternalNameFile = "R000.var"; // file with a list of the random variables
                                      // using the external names, one name per line
    theTmpDatFile     = "tmp.dat";  // file names for execution
    theSubFile  = "sense.sub";  // file for subroutine option
    SensitOptFile = "Sensit.opt";  // file for sensit option -- full or simple analysis

    theSenseFile = "R000.sense";
    theZDataName = "R000.zfile";
    theTopFile   = "top.file";

    SubNamesFile = "subs.txt";
    theSDataFile = "S000z.file";
    zDataFile    = "R000z.file";
    zNamesFile   = "data.txt";

    theMainFile       = "R000m.f";
    theExeFile        = "R000s.exe";  // executable for sensitivity analysis
    anExeFile         = "R000.exe";   // executable for TAVA
    theVarFile        = "R000.var";

    RedefSensit       = "sendef.o";     // Redefines Sensitivity

    theZSensitFile    = "zsensit.o";  // sensit with full sensit analysis
    thePartialZSensit = "zsensit2.o"; // sensit with partial sensit analysis

    TavaSensitFile    = "sensitiv.o";
    TavaWSensitFile   = "sensitiv2.o";

    TavaZSensitFile   = "zsensitiv.o";  // Tava z data with no previous sensit
    TavaPrevZSensit   = "zsensitiv2.o"; // Tava z data with previous sensit

    // TAVA object files
    TavaOneRVFile     = "fprog1d-3.o";   // z formula 1 random variable
    TavaMoreRVFile    = "fprog10d-3.o";  // z formula > 1 random variable
    ZTavaOneRVFile    = "zfprog1d-3.o";  // z data 1 random variable
    ZTavaMoreRVFile   = "zfprog10d-3.o"; // z data > 1 random variable

    TavaMinFile       = "smin.o";
    TavaProbability   = "fzpa.o";
    theSimpleSpreadsFile = "CrossSimple.txt"; // CrossTerms without extra html
                                              // and with variable names
    theSimpleAnsFile     = "CASimple.txt";  // Answer File without the extra html for spacing

    theCompiledTools     = QCoreApplication::applicationDirPath() + "/HPDVA/Fortran/CompiledTools/Objects/";

    theDenFileNames <<  "denf2.o" <<  "denf3.o" <<  "denf4.o" <<  "denf5.o" <<  "denf6.o" <<  "denf7.o" <<  "denf8.o" <<  "denf9.o" <<  "denf10.o" ;

    // files with a run number
    FilesToCopy << theVariableFile << theRawCodeFile << theMaxFile <<
                   theMuxFile << theNumFile << theContribFile << aCAFile << aSpreadFile <<
                   theSimpleAnsFile << theSimpleSpreadsFile << aSimpleAnsFile << theSimpleCrossFile;


    // files without a run number
    OtherFilesToCopy << theOptionFile <<  theSubFile <<
                     theAccurFile << theSecondPermFile << SensitOptFile <<
                     theZDataName << SubNamesFile << zNamesFile << zDataFile <<
                     theCAFile << aSpreadFile << theSimpleAnsFile << theSimpleCrossFile <<
                      theSensitRunFile << theSenseFile << theRunListFile;
    filesToRename << theMuxFile << theNumFile << zDataFile;
    newName << theSMuxFile << theSNumFile << theSDataFile;

    resultsLabel = new QLabel();
    resultsLabel->setText(tr("<font color = black>  &nbsp;  &nbsp;  &nbsp;      Spread due to Cross Factors (showing only significant terms). &nbsp;  &nbsp;  &nbsp;      </font><font size = 4 color = red>COMPARE </font>Spreads below with those from Single Factors to properly choose HC's."));
    resultsLabel->setFont(aFont);
}

void  HPDVASensitCheckPage::initializePage() {
    projectName =  HPDVAResultsPagePtr->getTAVAProjectName();
    if (projectName == ""){
        projectName = HPDVAToolsPagePtr->getVAprojectName();
    }
    resultsNext = false;

    copyOutputsFromSensit();

    createProjectInfoTable();

    createMoreInfoTable();

    createVariablesTable();

    createResultsTable();

    defineLayout();
    fillProjectInfoTable();
    fillMoreInfoTable();
    fillVariablesTable();
    fillResultsTable();
    QList<QWizard::WizardButton> buttonlayout;
    buttonlayout << QWizard::Stretch  << QWizard::NextButton
           << QWizard::CancelButton ;
    wizard()->setButtonLayout(buttonlayout);
}

int HPDVASensitCheckPage::nextId() const {
  HPDVASensitCheckPagePtr->fillProjectInfoTable();
  if (resultsNext)
  {return VariabilityWizard::HPD_VA_TAVAResults_Page;}
    else
  {return VariabilityWizard::HPD_VA_SensitCheck_Page;}
}

void HPDVASensitCheckPage::createVariablesTable() {
    QStringList labels;
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile aFile(dir.absoluteFilePath(aSimpleAnsFile));

    if (aFile.exists()){
        labels <<  " " << tr("RV") << tr("%Contribution") << tr("Single Factor Spread") << " " <<
                   " " << " " << " " << " " << " " << " " << " ";
    }else {

        labels << " " << tr("RV") << tr("%Contribution") << tr("Sensitivity") << tr("Mean") <<
              tr("Delta -") << tr("Delta +") << tr("Xmin") << tr("Xmax") <<
              tr("Distribution") << tr("Q#")  << tr("Single Factor Spread");
    }
    variablesTable = new QTableWidget;
    variablesTable->horizontalHeader()->setDefaultSectionSize(90);

    variablesTable->setColumnCount(12);
    variablesTable->setHorizontalHeaderLabels(labels);

    variablesTable->verticalHeader()->hide();
    variablesTable->setShowGrid(false);
}

void HPDVASensitCheckPage::defineLayout(){
    QVBoxLayout *layout = new QVBoxLayout;
    QScreen *screen = QGuiApplication::primaryScreen();
    QRect theDisplayRect = screen->availableGeometry();
    int theDisplayHeight = theDisplayRect.height();
    int theDisplayWidth = theDisplayRect.width();

    int aHeight;
    int aWidth;

    QString theSelect;
    QString theTAVA;

    aHeight = (80*theDisplayHeight)/100; //int(0.80*theDisplayHeight);
    aWidth  = (85*theDisplayWidth)/100; //int(0.85*theDisplayWidth);

    layout->addWidget(projectInfoTable , 2);
    layout->addWidget(moreInfoTable , 2);

    layout->addWidget(variablesTable,10);
    layout->addWidget(resultsLabel,1);
    layout->addWidget(resultsTable, 5);  //was 3

    setLayout(layout);

    theSelect = tr("<font color=red>SELECT </font>");
    theTAVA  = tr("<font color=black>RVs for TAVA </font>");

    setTitle(theSelect+theTAVA);

    setMinimumSize(aWidth,aHeight);
    resize(aWidth,aHeight);
}

void HPDVASensitCheckPage::createProjectInfoTable() {
    projectInfoTable = new QTableWidget(2,5);
    projectInfoTable->horizontalHeader()->hide();
    projectInfoTable->verticalHeader()->hide();
    projectInfoTable->setShowGrid(false);
}

void HPDVASensitCheckPage::fillProjectInfoTable() {
    QTableWidgetItem *dummyWidgetItem;
    QFont aFont;
    aFont.setItalic(true);

    QTableWidgetItem *projectInfoItem;
    QTableWidgetItem *sensitProjectDescriptionItem;
    QTableWidgetItem *sensitRunDescriptionItem;
    QTableWidgetItem *sensitRunNumberItem;

    numberSensitRun   = HPDVAResultsPagePtr->getCurrentToolRun();
    sensitProjectName = HPDVAResultsPagePtr->getSensitProjectName();

    if (sensitProjectName == ""){
        sensitProjectName = HPDVAToolsPagePtr->getSensitProjectName();
        numberSensitRun = "1";  // to fix at one run
    }
    // making column 0 not selectable
    dummyWidgetItem = new QTableWidgetItem("");
    dummyWidgetItem->setFlags(Qt::NoItemFlags);
    projectInfoTable->setItem(0, 0, dummyWidgetItem);
    dummyWidgetItem = new QTableWidgetItem("");
    dummyWidgetItem->setFlags(Qt::NoItemFlags);
    projectInfoTable->setItem(1, 0, dummyWidgetItem);
    // column 3, row 0 not selectable
    dummyWidgetItem = new QTableWidgetItem("");
    dummyWidgetItem->setFlags(Qt::NoItemFlags);
    projectInfoTable->setItem(0, 3, dummyWidgetItem);

    projectInfoItem = new QTableWidgetItem(tr("TAVA Project Name:  "));
    projectInfoItem->setFlags(Qt::NoItemFlags);
    projectInfoItem->setTextColor(Qt::black);
    projectInfoTable->setItem(0, 1, projectInfoItem);

    projectInfoItem = new QTableWidgetItem(projectName);
    projectInfoItem->setFlags(Qt::NoItemFlags);
    projectInfoItem->setTextColor(Qt::red);
    projectInfoTable->setItem(0, 2, projectInfoItem);

    sensitProjectDescriptionItem = new QTableWidgetItem(tr("Sensit Project Name:  "));
    sensitProjectDescriptionItem->setFlags(Qt::NoItemFlags);
    sensitProjectDescriptionItem->setTextColor(Qt::black);
    projectInfoTable->setItem(1, 1, sensitProjectDescriptionItem);

    sensitProjectDescriptionItem = new QTableWidgetItem(sensitProjectName);
    sensitProjectDescriptionItem->setFlags(Qt::NoItemFlags);
    sensitProjectDescriptionItem->setTextColor(Qt::red);
    projectInfoTable->setItem(1, 2, sensitProjectDescriptionItem);

    sensitRunDescriptionItem = new QTableWidgetItem(tr("Sensit Run Number:"));
    sensitRunDescriptionItem->setFlags(Qt::NoItemFlags);
    sensitRunDescriptionItem->setTextColor(Qt::black);
    projectInfoTable->setItem(1,3, sensitRunDescriptionItem);

    sensitRunNumberItem = new QTableWidgetItem (numberSensitRun);
    sensitRunNumberItem->setFlags(Qt::NoItemFlags);
    sensitRunNumberItem->setTextColor(Qt::red);
    projectInfoTable->setItem(1,4, sensitRunNumberItem);

    projectInfoTable->resizeColumnsToContents();
}

void HPDVASensitCheckPage::createMoreInfoTable() {
    moreInfoTable = new QTableWidget(2,2);
    moreInfoTable->horizontalHeader()->hide();
    moreInfoTable->verticalHeader()->hide();
    moreInfoTable->setShowGrid(false);
}

void HPDVASensitCheckPage::fillMoreInfoTable() {
    QTableWidgetItem *dummyWidgetItem;
    QFont aFont;
    aFont.setItalic(true);

    QTableWidgetItem *projectDirectionItem;
    QTableWidgetItem *additionalProjectDirectionItem;

    // making column 0 not selectable
    dummyWidgetItem = new QTableWidgetItem("");
    dummyWidgetItem->setFlags(Qt::NoItemFlags);
    moreInfoTable->setItem(0, 0, dummyWidgetItem);
    dummyWidgetItem = new QTableWidgetItem("");
    dummyWidgetItem->setFlags(Qt::NoItemFlags);
    moreInfoTable->setItem(1, 0, dummyWidgetItem);

    projectDirectionItem = new QTableWidgetItem;
    projectDirectionItem->setFlags(Q_NULLPTR);  // clear all flags
    projectDirectionItem->setTextColor(Qt::red);
    projectDirectionItem->setFont(aFont);
    projectDirectionItem->setText(tr("CHOOSE the high contributors for this TAVA run"));
    moreInfoTable->setItem(0, 1, projectDirectionItem);

    additionalProjectDirectionItem = new QTableWidgetItem;
    additionalProjectDirectionItem->setFlags(Q_NULLPTR);  // clear all flags
    additionalProjectDirectionItem->setTextColor(Qt::red);
    additionalProjectDirectionItem->setFont(aFont);
    additionalProjectDirectionItem->setText(tr("(This option is for a run with selected High Contributors)"));
    moreInfoTable->setItem(1, 1, additionalProjectDirectionItem);
    moreInfoTable->resizeColumnsToContents();
}

void HPDVASensitCheckPage::createResultsTable() {
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile aFile(dir.absoluteFilePath(aSimpleAnsFile));

    QStringList labels;

    resultsTable = new QTableWidget;

    if ( aFile.exists() ){
        labels << " " << tr("Factors") << tr("Spread") << tr("Count");
    }else {
        labels << " " << tr("Factors") << tr("Spread");
    }

    labels << " " << tr("Factors") << tr("Spread");
    resultsTable->horizontalHeader()->setDefaultSectionSize(150);
    resultsTable->setColumnCount(4);
    resultsTable->setHorizontalHeaderLabels(labels);
    resultsTable->verticalHeader()->hide();
    resultsTable->setShowGrid(false);
}

void HPDVASensitCheckPage::fillResultsTable() {
   QDir dir(homeDir.absoluteFilePath(sensitProjectName));
   QFile spreadFile(dir.absoluteFilePath(theSimpleCrossFile));
    // display the crossed terms spread
   QString theFactorText;
   QTableWidgetItem *theFactors;
   QTableWidgetItem *theSpread;
   QTableWidgetItem *theCount;

   // two kinds:  one for non-unique variable dist. and one
   //             for unique variable dist.

   // test if already filled
   if (resultsTable->rowCount() == 0){
       // test for non-unique
       if (spreadFile.exists() ){
           NumberCrossFactorSpreads = 0;
           spreadFile.open(QIODevice::ReadOnly);
           QTextStream input(&spreadFile);
           QString aLine;
           QStringList aSplit;
           while(!input.atEnd()){
               aLine = input.readLine();
               if (aLine.size() > 0){
                 aSplit = aLine.split(QRegExp("\\s+"));
                 resultsTable->insertRow(NumberCrossFactorSpreads);

                 theFactors = new QTableWidgetItem(aSplit[0]);
                 theFactors->setFlags(Qt::NoItemFlags);
                 theFactors->setTextColor(Qt::black);

                 theSpread = new QTableWidgetItem(aSplit[1]);
                 theSpread->setFlags(Qt::NoItemFlags);
                 theSpread->setTextColor(Qt::black);

                 theCount  = new QTableWidgetItem(aSplit[2]);
                 theCount->setFlags(Qt::NoItemFlags);
                 theCount->setTextColor(Qt::black);

                 resultsTable->setItem(NumberCrossFactorSpreads, 1, theFactors);
                 resultsTable->item(NumberCrossFactorSpreads, 1)->setTextAlignment(Qt::AlignCenter);
                 resultsTable->setItem(NumberCrossFactorSpreads, 2, theSpread);
                 resultsTable->item(NumberCrossFactorSpreads, 2)->setTextAlignment(Qt::AlignCenter);

                 resultsTable->setItem(NumberCrossFactorSpreads, 3, theCount);
                 resultsTable->item(NumberCrossFactorSpreads, 3)->setTextAlignment(Qt::AlignCenter);

                 NumberCrossFactorSpreads++;
               }
           }
           spreadFile.close();

       } else {  // unique case
   if (NumberCrossFactorSpreads > 0){

     for (int i = 0; i < NumberCrossFactorSpreads ; i++){
       resultsTable->insertRow(i);
       theFactorText = "(" + theFirstCrossFactors[i] +
               "," + theSecondCrossFactors[i] + ")";
       theFactors = new QTableWidgetItem(theFactorText);
       theFactors->setFlags(Qt::NoItemFlags);
       theFactors->setTextColor(Qt::black);

       theSpread = new QTableWidgetItem(theCrossVariableSpreads[i]);
       theSpread->setFlags(Qt::NoItemFlags);
       theSpread->setTextColor(Qt::black);

       resultsTable->setItem(i, 1, theFactors);
       resultsTable->item(i, 1)->setTextAlignment(Qt::AlignCenter);

       resultsTable->setItem(i, 2, theSpread);
       resultsTable->item(i, 2)->setTextAlignment(Qt::AlignCenter);
     }
   }
   }

   }
}

void HPDVASensitCheckPage::fillVariablesTable() {
    QString theVariableFile   =  "R000.ans.run" + numberSensitRun;

    bool NoCrossTerms;
    NumberVariables = 0;
    NumberCrossFactorSpreads = 0;
    theVariableNames.clear();
    theVariableContributions.clear();
    theVariableSensitivities.clear();
    theVariableMeans.clear();
    theVariableDeltaMinuses.clear();
    theVariableDeltaPluses.clear();
    theVariableXMins.clear();
    theVariableXMaxes.clear();
    theVariableTypes.clear();
    theVariableQs.clear();
    theVariableSpreads.clear();
    theFirstCrossFactors.clear();
    theSecondCrossFactors.clear();
    theCrossVariableSpreads.clear();

    int numberRead = 0;
    bool done = false;
    // read the number from the file in the project
    QDir dir(homeDir.absoluteFilePath(sensitProjectName));
    QFile varFile(dir.absoluteFilePath(theVariableFile));
    QFile simpleFile(dir.absoluteFilePath(aSimpleAnsFile));
    if (varFile.open(QIODevice::ReadOnly))
    {
      QTextStream input(&varFile);
      QString aLine;

      QStringList firstSplit;
      QStringList secondSplit;
      int splitSize;
      done = false;
      while (! done){
          // dump all lines up to line containing "----"
          aLine = input.readLine();
          numberRead = aLine.size();
          firstSplit = aLine.split(QRegExp("\\s+"));  // split on whitespace
          splitSize = firstSplit.size();

          if (firstSplit[1].contains("---") || numberRead == 0){
              done = true;
          }
      }

      done = false;
      while (!done){

       aLine = input.readLine();
       numberRead = aLine.size();
       firstSplit = aLine.split(QRegExp("\\s+"));  // split on whitespace
       splitSize = firstSplit.size();

       if (firstSplit[1].contains("---") || numberRead == 0 ){
           done = true;
       } else {

         NumberVariables++;
         theVariableNames << firstSplit[1];
         theVariableContributions << aLine.mid(11,5);
         theVariableSensitivities << aLine.mid(16,11);
         theVariableMeans << aLine.mid(27,12);
         theVariableDeltaMinuses << aLine.mid(39,14);
         theVariableXMins << aLine.mid(53,15);
         theVariableTypes << firstSplit[splitSize-2];
         theVariableQs << firstSplit[splitSize -1];
         //  read the second line for the delta plus and the xmax
         aLine = input.readLine();
         theVariableDeltaPluses << aLine.mid(39,14);
         theVariableXMaxes      << aLine.mid(53,15);
       }
    }
    // now read spread info for each variable
    aLine = input.readLine();
    while (!aLine.contains("---")){
        aLine = input.readLine();
    }
    done = false;
    while (!done){

     aLine = input.readLine();
     numberRead = aLine.size();
     firstSplit = aLine.split(QRegExp("\\s+"));  // split on whitespace

     if (firstSplit[1] == "" || firstSplit[1].contains("---") || numberRead == 0 ){
         done = true;
     } else {
         theVariableSpreads  << firstSplit[2];
     }
    }

    // now read spread info for each crossed term
    // will be displayed in the results table

    aLine = input.readLine();
    NoCrossTerms = false;
    while (!aLine.contains("---")){ // the first ---..
        aLine = input.readLine();
        if (aLine.contains("None that are significant")){
            NoCrossTerms = true;
        }
    }
    if (!NoCrossTerms){
    aLine = input.readLine();
    while (!aLine.contains("---")){ // the second ---..
        aLine = input.readLine();
    }
    done = false;

    while (!done){
        aLine = input.readLine();
        numberRead = aLine.size();
        firstSplit = aLine.split(QRegExp("[(),]"));
        if (firstSplit.size() < 3 || numberRead == 0 ){
            done = true;
        } else {
        secondSplit = firstSplit[3].split(QRegExp("\\s+"));

        if (secondSplit[1] == "" || secondSplit[1].contains("---") || numberRead == 0 ){
            done = true;
        } else {
            NumberCrossFactorSpreads++;
            theFirstCrossFactors << firstSplit[1];
            theSecondCrossFactors << firstSplit[2];
            theCrossVariableSpreads  << secondSplit[1];
        }
        }
      }
     }
     varFile.close();
     // display the random variables
    bool newTable;
    QTableWidgetItem *theName;
    QTableWidgetItem *theContribution;
    QTableWidgetItem *theSensitivity;
    QTableWidgetItem *theMean;
    QTableWidgetItem *theDeltaMinus;
    QTableWidgetItem *theDeltaPlus;
    QTableWidgetItem *theXMin;
    QTableWidgetItem *theXMax;
    QTableWidgetItem *theType;
    QTableWidgetItem *theQ;
    QTableWidgetItem *theSpread;

    // test if already filled
    if (variablesTable->rowCount() == 0){
        newTable = true;
    } else {
        newTable = false;
    }

    // Set the contribution analysis and spread values
    // when angles are used by reading the information from aSimpleAnsFile

    if (simpleFile.exists()){
        QTextStream input(&simpleFile);
        QString aLine;
        QStringList aSplit;

        theVariableContributions.clear();
        theVariableSpreads.clear();
        simpleFile.open(QIODevice::ReadOnly);

        while (!input.atEnd()){
              aLine = input.readLine();
              aSplit = aLine.split(QRegExp("\\s+"));
              theVariableContributions << aSplit[1];
              theVariableSpreads << aSplit[2];
        }

        for (int i = 0; i < NumberVariables ; i++){
          if (newTable) variablesTable->insertRow(i);
          theName = new QTableWidgetItem(theVariableNames[i]);
          theName->setFlags(Qt::NoItemFlags);
          theName->setTextColor(Qt::black);

          theContribution = new QTableWidgetItem(theVariableContributions[i]);
          theContribution->setFlags(Qt::NoItemFlags);
          theContribution->setTextColor(Qt::black);

          theSpread = new QTableWidgetItem(theVariableSpreads[i]);
          theSpread->setFlags(Qt::NoItemFlags);
          theSpread->setTextColor(Qt::black);

          if (newTable) {
              aCheckBox = new QCheckBox();
              checkBoxList <<  aCheckBox;
              variablesTable->setCellWidget(i, 0, checkBoxList[i]);
          }
          variablesTable->setItem(i, 1, theName);
          variablesTable->setItem(i, 2, theContribution);
          variablesTable->setItem(i, 3, theSpread);
      }

        // Set the cross spread values
        // when angles are used by reading the information from theSimpleCrossFile

    } else {
      for (int i = 0; i < NumberVariables ; i++){
        if (newTable) variablesTable->insertRow(i);
        theName = new QTableWidgetItem(theVariableNames[i]);
        theName->setFlags(Qt::NoItemFlags);
        theName->setTextColor(Qt::black);

        theContribution = new QTableWidgetItem(theVariableContributions[i]);
        theContribution->setFlags(Qt::NoItemFlags);
        theContribution->setTextColor(Qt::black);

        theSensitivity = new QTableWidgetItem(theVariableSensitivities[i]);
        theSensitivity->setFlags(Qt::NoItemFlags);
        theSensitivity->setTextColor(Qt::black);

        theMean = new QTableWidgetItem(theVariableMeans[i]);
        theMean->setFlags(Qt::NoItemFlags);
        theMean->setTextColor(Qt::black);

        theDeltaMinus = new QTableWidgetItem(theVariableDeltaMinuses[i]);
        theDeltaMinus->setFlags(Qt::NoItemFlags);
        theDeltaMinus->setTextColor(Qt::black);

        theDeltaPlus = new QTableWidgetItem(theVariableDeltaPluses[i]);
        theDeltaPlus->setFlags(Qt::NoItemFlags);
        theDeltaPlus->setTextColor(Qt::black);

        theXMin = new QTableWidgetItem(theVariableXMins[i]);
        theXMin->setFlags(Qt::NoItemFlags);
        theXMin->setTextColor(Qt::black);

        theXMax = new QTableWidgetItem(theVariableXMaxes[i]);
        theXMax->setFlags(Qt::NoItemFlags);
        theXMax->setTextColor(Qt::black);

        theType = new QTableWidgetItem(theVariableTypes[i]);
        theType->setFlags(Qt::NoItemFlags);
        theType->setTextColor(Qt::black);

        theQ = new QTableWidgetItem(theVariableQs[i]);
        theQ->setFlags(Qt::NoItemFlags);
        theQ->setTextColor(Qt::black);

        if(!NoCrossTerms){
            theSpread = new QTableWidgetItem(theVariableSpreads[i]);
            theSpread->setFlags(Qt::NoItemFlags);
            theSpread->setTextColor(Qt::black);
        } else {
            theSpread = new QTableWidgetItem("");
            theSpread->setFlags(Qt::NoItemFlags);
            theSpread->setTextColor(Qt::black);
        }
        if (newTable) {
            aCheckBox = new QCheckBox();
            checkBoxList <<  aCheckBox;
            variablesTable->setCellWidget(i, 0, checkBoxList[i]);
        }

        variablesTable->setItem(i, 1, theName);
        variablesTable->setItem(i, 2, theContribution);
        variablesTable->setItem(i, 3, theSensitivity);
        variablesTable->setItem(i, 4, theMean);
        variablesTable->setItem(i, 5, theDeltaMinus);
        variablesTable->setItem(i, 6, theDeltaPlus);
        variablesTable->setItem(i, 7, theXMin);
        variablesTable->setItem(i, 8, theXMax);
        variablesTable->setItem(i, 9, theType);
        variablesTable->setItem(i, 10, theQ);
   ////     if(!NoCrossTerms){
            variablesTable->setItem(i, 11, theSpread);}
    ////    }
    }
    for (int i = 0; i < NumberVariables; i++){
        for (int j = 1; j < 12; j++){
            if (variablesTable->item(i,j) !=  nullptr)
              variablesTable->item(i,j)->setTextAlignment(Qt::AlignHCenter);
        }
    }
    variablesTable->resizeColumnsToContents ();
  }
}

bool HPDVASensitCheckPage::validatePage () {
    int len;
    QString theErrors;
     // prepare and write a file with information for TAVA project
    //  that uses Sensit results
    QString aName = homeDir.absoluteFilePath(projectName);
    QDir::setCurrent(aName);
    QString theRunNumber;

    // user must check at least one variable
    if (!atLeastOne()){
        // warn user
        QMessageBox::warning(this, "", "Please choose at least one variable !");

        return false;
    }
    writeSenseFile();  // set the sense file to indicate TAVA after Sensit
    writeRunNumberInfo();
    readOptionFile();
    copyOtherSensitFiles();
    readVariablesFile();
    theContribs.clear();
    theContribs << readContribs();
    setSelections();

    writeChosenData(); // the chosen random variables  information

    rewriteOutputVariable();  // subsituting mean information for variables not chosen
    //copy rewritten file to run1
    writeChosenContribs();
    HPDVAOutputVariablesPagePtr->writeAccurFile();
    writeFirstPermFile();
    writeThirdPermFile();
    translateZDataFile();
    generateFortranCodeFile();
    generateFortranMainFile();
/// ? need to treat type 5             writeFortranDensityFiles(); // generates, compiles and executes for density do not do for FRate

    len = HPDVAOutputVariablesPagePtr->checkFortranCode(projectName);   // compiles the subprogram for syntax errors
                                // returns 0 if ok
    if( len == 0){
        compileLinkFortanCode();
    } else {
        resultsNext = false;
      //  return false;  // to stay on page
        return true;  // to stay on page
    }
    writeTmpDatFile();

    runAnalysis();
//    theRunNumber = HPDVAResultsPagePtr->getCurrentToolRun();
    theRunNumber = "1";

    HPDVAOutputVariablesPagePtr->preparePlots("TAVA", projectName, "R000.den");
    HPDVAOutputVariablesPagePtr->copyOutputs(projectName, theRunNumber);

    if (len == 0){
        resultsNext = true;

        // if R000.exit exists, the Fortran program returned an error,
        // display the message in the file and stay on the page
        // ?or an early exit
        QDir dir(homeDir.absoluteFilePath(projectName));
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
            // display error, and stay on page
            return false;
       } else {
            return true;
        }
    }
    // stay on current page
    return false;
}

void HPDVASensitCheckPage::writeRunNumberInfo() {
    QString runInfo;
    QString theRunNumber = "1";  // just one run no edit

    QString SensitPath = homeDir.absoluteFilePath(sensitProjectName);
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile runFile(dir.absoluteFilePath(theSensitRunFile));
    QFile runNumberFile(dir.absoluteFilePath(theRunFile));
    QFile runListFile(dir.absoluteFilePath(theRunListFile));
    // write the info for the chosen run to the TAVA project
    runInfo = HPDVAResultsPagePtr->getSensitProjectName();
    runInfo = runInfo + " " + SensitPath;
    runInfo = runInfo + " " + numberSensitRun;
    if (runFile.open(QIODevice::WriteOnly))
    {
            QTextStream output(&runFile);
            output << runInfo;
    }
    runFile.close();

    if (runNumberFile.open(QIODevice::WriteOnly))
    {
            QTextStream output(&runNumberFile);
            output << theRunNumber;
    }
    runNumberFile.close();
    if (runListFile.open(QIODevice::WriteOnly))
    {
            QTextStream output(&runListFile);
            output << theRunNumber;
    }
    runListFile.close();

    // copy over the chosen run files to the Tava project

    copyOutputsFromSensit();
}

bool HPDVASensitCheckPage::writeChosenData() {

    QString aLine;  // output line with commas
    QString bLine;  // output line without commas
    QString dLine;  // output line for spread plus top  info

    QString newFileName;  // for type 4,datafile type variable

    // rename the variables

    // write to the Variable file  in the project
    // and to the "anotherVariable file"
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile varFile(dir.absoluteFilePath(theVariableFile));
    QFile anotherVarFile(dir.absoluteFilePath(anotherVariableFile));
    QFile yetAnotherVarFile(dir.absoluteFilePath(yetAnotherVariableFile));
    QFile dataFile(dir.absoluteFilePath(theDataFile));

    varFile.open(QIODevice::WriteOnly);
    anotherVarFile.open(QIODevice::WriteOnly);
    yetAnotherVarFile.open(QIODevice::WriteOnly);

    dataFile.open(QIODevice::WriteOnly);
    QTextStream output(&varFile);
    QTextStream anotherOutput(&anotherVarFile);
    QTextStream yetAnotherOutput(&yetAnotherVarFile);
    QTextStream dataOutput(&dataFile);
    // rename the variables
    // save the selected names
    // and the selected variable numbers 1,2 ...

    if (typeNumber == "3"){  // write top.file for zdata case
        HPDVAOutputVariablesPagePtr->writeSingleLineFile( theTopFile, SelectedNums, projectName);
    }

    dLine = getSensitToolSpread() + "\n";
    dataOutput << dLine;

    for (int i = 0; i < theSelectedNumberVariables; i++){
        for (int j = 0; j < NumberVariables; j++){
            if (theSelectedVariableNames[i] == inputNames[j]){
                // write out the data to theVariableFile with the new internal name

                aLine = " " + theInternalVariableNames[i] + " = " +
                              theSelectedVariableNames[i] + " , " +
                              inputTypes[j] + " , " +
                              inputParm1[j] + " , " +
                              inputParm2[j] + "\n";
                bLine = " " + theInternalVariableNames[i] + " = " +
                              theSelectedVariableNames[i] + " " +
                              inputTypes[j] + " " +
                              inputParm1[j] + " " +
                              inputParm2[j] + "\n";
               dLine = inputTypes[j] + " " +
                       inputParm1[j] + " " +
                       inputParm2[j] + " " +
                       theInternalVariableNames[i] + "\n";

               output << aLine;
               yetAnotherOutput << bLine;
               // If a density type variable, add the name to the
               // list of such variables to output to the
               // density names file and alter the output to
               // the other variable file
               if ( inputTypes[j] == "5" ){ // signifies a density function
                    densityNames << theSelectedVariableNames[i];
                    // the other variable file contains a line with
                    // the name of the density
                    aLine = " " + theInternalVariableNames[i] + " = " +
                                  theSelectedVariableNames[i] + " , " +
                                  inputTypes[j] + " , " +
                                  theSelectedVariableNames[i] + ".den "+ "\n";
                   dLine = inputTypes[j] + " " +
                                   inputParm1[j] + " " +
                                   inputParm2[j] + " " +
                                   theInternalVariableNames[i] +  " " +
                                    "expr" + QString::number(i + 1) + "\n";
                   anotherOutput << aLine;
                   dataOutput<< dLine;

            } else {
                    if (inputTypes[j] == "4"){ // signifies density data file
                        newFileName = inputParm1[j];
                        aLine = " " + theInternalVariableNames[i] + " = " +
                                      theSelectedVariableNames[i] + " , " +
                                      inputTypes[j] + " , " +
                                      inputParm1[j] + "\n";
                                        // copy the specified file from the DEN
                                        // directory to the project directory
                                        QString denPath= QDir::homePath()+ "/DEN";
                                        QDir denDir(denPath);
                                        QFile aDenFile(denDir.absoluteFilePath(newFileName));
                                        if (!aDenFile.exists()){
                                                QMessageBox::warning(this, "", tr("The specified file does not exist !"));

                                                return false;
                                        }else {
                                             //   QFile newDenFile(dir.absoluteFilePath(newFileName));
                                                theDataFileNames[i] = newFileName;
                                                aDenFile.copy(dir.absoluteFilePath(newFileName));
                                        // read the first line of the file specified to populate
                                        // the variable parameters

                                                aDenFile.open(QIODevice::ReadOnly);

                                                QTextStream input(&aDenFile);
                                                QString aLine;
                                                QStringList firstSplit;
                                                aLine = input.readLine();
                                                firstSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
                                                if (firstSplit.size() ==4 ){
                                                    inputParm1[i] = firstSplit[1];
                                                    inputParm2[i] = firstSplit[2];
                                                } else {
                                                    // file format problem
                                                    QMessageBox::warning(this, "", "The Density File has a bad format !");
                                                    aDenFile.close();
                                                    return false;
                                                }


                                               aDenFile.close();
                                        } // end density file

                                        dLine = inputTypes[j] + " " +
                                                inputParm1[j] + " " +
                                                inputParm2[j] + " " +
                                                theInternalVariableNames[i] +  " " +
                                                "expr" + QString::number(i + 1) + "\n";
                                        anotherOutput << aLine;
                                        dataOutput<< dLine;
                                } else {

                                    anotherOutput << aLine;
                                    dataOutput << dLine;
                                    }
                                } // end test on type 4
                            } // end if test on ==
                      }  // end for j
    } // end for i

                            varFile.close();
                            anotherVarFile.close();
                            yetAnotherVarFile.close();
                            dataFile.close();
                            // now write to the file with the external names
                            QFile externalNameFile(dir.absoluteFilePath(theExternalNameFile));
                            if (externalNameFile.open(QIODevice::WriteOnly))
                            {
                              QTextStream output(&externalNameFile);
                              QString aLine;

                              for (int i = 0; i < theSelectedNumberVariables; i++){

                                  aLine = " " + theSelectedVariableNames[i] + "\n";
                                  output << aLine;
                               }
                                externalNameFile.close();
                             }  // end if test on open for external names file

                            // If any density type variables,
                            // write the names to the density names file
                            if (densityNames.size() > 0 ) {
                               QFile densityNameFile(dir.absoluteFilePath(theDensityNameFile));
                               if (densityNameFile.open(QIODevice::WriteOnly))
                               {
                                   QTextStream output(&densityNameFile);
                                   QString aLine;
                                   for (int i = 0; i < densityNames.size(); i++) {
                                       aLine = densityNames[i] + "\n";
                                       output << aLine;
                                   }
                               }
                               densityNameFile.close();
                            } // end if test on density type variables, type 5

                            return true;
}

void  HPDVASensitCheckPage::copyOutputsFromSensit() {
    // copy the specified run files to the TAVA project
    // leaving off the run number and making them run1 and without run
    sensitProjectName = HPDVAResultsPagePtr->getSensitProjectName();
    QDir SensitProjDir = homeDir.absoluteFilePath(sensitProjectName);
    QDir dir(homeDir.absoluteFilePath(projectName));

    QString theRunNumber =  HPDVAResultsPagePtr->getCurrentToolRun();
    QString theSensitFileName;
    QString theHCFileNewName;
    QString theHCFileNoRunName;
    QString theHCFileRunName;

    for (int i = 0 ; i < FilesToCopy.size(); i++) {

        theSensitFileName = FilesToCopy[i] + ".run" + theRunNumber;
        theHCFileNewName =  FilesToCopy[i]+ ".run1" ;
        QFile theSensitFile(SensitProjDir.absoluteFilePath(theSensitFileName));
        QFile theHCFile(dir.absoluteFilePath(theHCFileNewName));
        QFile theOtherHCFile(dir.absoluteFilePath(FilesToCopy[i]));

        if (theHCFile.exists()){
            theHCFile.remove();
        }
        if (theOtherHCFile.exists()){
            theOtherHCFile.remove();

        }
        theSensitFile.copy(dir.absoluteFilePath(theHCFileNewName));
        theSensitFile.copy(dir.absoluteFilePath(FilesToCopy[i]));

    } //end for

    // copy files without a run number

    for (int i = 0 ; i < OtherFilesToCopy.size(); i++) {

        theSensitFileName = OtherFilesToCopy[i];
        QFile theSensitFile(SensitProjDir.absoluteFilePath(theSensitFileName));
        theSensitFile.copy(dir.absoluteFilePath(OtherFilesToCopy[i]));

    } //end for
}

void  HPDVASensitCheckPage::readVariablesFile() {

    // read the number from the file in the project
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile varFile(dir.absoluteFilePath(theVariableFile));
    if (varFile.open(QIODevice::ReadOnly))
    {
      QTextStream input(&varFile);
      QString aLine;

      QStringList firstSplit;
      inputNames.clear();
      inputTypes.clear();
      inputParm1.clear();
      inputParm2.clear();
      for (int i = 0; i < NumberVariables; i++){

         aLine = input.readLine();
         firstSplit = aLine.split(QRegExp("\\s+"));  // split on whitespace
     // size should be 10 -- need to add check
         inputNames << firstSplit[3];  // the name
         inputTypes << firstSplit[5];  // the type
         inputParm1 << firstSplit[7];  // the first parameter
         inputParm2 << firstSplit[9];  // the second parameter
     }

    varFile.close();
  }
}

QString HPDVASensitCheckPage::getSensitToolSpread() {
    // reads the first line of the sensit project data file to geet the spread

    QDir SensitProjDir = homeDir.absoluteFilePath(sensitProjectName);
    QFile dataFile(SensitProjDir.absoluteFilePath(theDataFile));
    QString aLine;

    if (dataFile.open(QIODevice::ReadOnly))
    {
      QTextStream input(&dataFile);

       aLine = input.readLine();
       dataFile.close();
    }
    return aLine;
}

void HPDVASensitCheckPage::rewriteOutputVariable() {

    QString     aLine;
    QStringList theLines;
    int fromIndex;
    int anIndex;
    int testLen;
    int len;

    // write to the file in the project
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile aFile(dir.absoluteFilePath(theRawCodeFile));
    QFile bFile(dir.absoluteFilePath(theRawCodeFile + ".run1"));

    aFile.open(QIODevice::ReadOnly);  // add test on open?
    QTextStream input(&aFile);

    while (!input.atEnd() ){
       aLine = input.readLine();
       theLines << aLine;

    }
    aFile.close();

    aFile.open(QIODevice::WriteOnly);  // add test on open?
    QTextStream output(&aFile);
    for (int i = 0; i < theLines.size(); i++){
        aLine = theLines[i];
    for (int j = 0; j < theUnSelectedVariableNames.size(); j++){
        fromIndex = 0; // start at beginning of line.  then continue to search remainder of line for the same variable

        while ((anIndex = aLine.indexOf(theUnSelectedVariableNames[j], fromIndex)) >= 0){
        // if anIndex >= 0, maybe found a variable
            // but next character after the variable must be blank or an operator
            // and previous character before the variable must be blank or an operator
            // or it could be the end of the line.
            len = theUnSelectedVariableNames[j].size();
            fromIndex = fromIndex + len;
            testLen = len + anIndex;

            if (HPDVAOutputVariablesPagePtr->previousOK (aLine, anIndex, typeNumber) &&
                HPDVAOutputVariablesPagePtr->nextOK (aLine, testLen, typeNumber)  ){
                QString theMean = theUnSelectedVariableMeans[j];
                // variable found -- replace with its mean

                aLine.insert(anIndex,theMean);

                fromIndex = anIndex + theMean.size();
                aLine.remove(fromIndex, len);
            } // end if

        } // end while

    } //end  for j
    // if not formula

    if (HPDVAOptionsPagePtr->getFormulaState()!= HPDVAOptionsPagePtr->formula) {
    // strip out spaces
    aLine.replace(" ","");  // remove blanks
    }
    output << aLine + "\n";
 } // end for i
    aFile.close();
    // copy to run 1 for print
    if (bFile.exists()){
        bFile.remove();
    }
    aFile.copy(theRawCodeFile + ".run1");
}

void HPDVASensitCheckPage::writeFirstPermFile() {
     QString firstPermData;
     QString aName = homeDir.absoluteFilePath(projectName);
     QString fileName = aName + "/" + theFirstPermFile;
     QString numberVariables;
     QString numberConstraints;

     QString toolNumber;
     QString toolSpread;
     QString numberLevels;  //segmentation levels
     QString numberIntegrations;
     numberVariables = QString::number(theSelectedVariableNames.size());
     numberConstraints = "1";
     toolNumber = "6"; //HPDVAToolsPagePtr->getToolNumber();
     toolSpread = getSensitToolSpread();
     numberLevels = "1";  // ?
     numberIntegrations = IntegrationNumbers[theSelectedVariableNames.size() - 1];
     firstPermData = numberVariables + " " + numberConstraints + " " + toolNumber + " " + toolSpread +
               " " + numberLevels + " " + numberIntegrations;
     HPDVAOutputVariablesPagePtr->writeSingleLineFile( fileName, firstPermData, projectName);
}

void  HPDVASensitCheckPage::writeThirdPermFile() {

    QString aName = homeDir.absoluteFilePath(projectName);
    QString fileName = aName + "/" + theThirdPermFile;
    QDir dir(homeDir.absoluteFilePath(projectName));

    QStringList names;
    QString thirdPermData;
    names << "a" << "b" << "c" << "d" << "e" << "f" << "g" << "h" << "i" << "j"
          << "k" << "l" << "m" << "n" << "o" << "p" << "q" << "r" << "s" << "t";

    for (int i = 0; i < theSelectedVariableNames.size(); i ++)
    {

        // if the variable is a type 5 variable, a .den file will exist
        // with the name of the variable in the sensit project
        // copy the file to the project and put the file name in place of the
        // letter

        QString VASensitProjectName = HPDVAToolsPagePtr->getSensitProjectName();
        QDir SensitProjDir = homeDir.absoluteFilePath(VASensitProjectName);
        QString theSensitFileName = theSelectedVariableNames[i] + ".den";
        QFile theSensitFile(SensitProjDir.absoluteFilePath(theSensitFileName));

        if (theSensitFile.exists()){
           theSensitFile.copy(dir.absoluteFilePath(theSensitFileName));
           names[i] = theSensitFileName;
        }

        // if the variable is a type 4 variable, a density file will exist
        if (theSelectedVariableTypes[i] == "Data"){
            names[i] = theDataFileNames[i];
            // put the filename in place of the letter
        }

     }
    // Join the names into a string separated by spaces
    // and write out to a file
    thirdPermData = names.join(" ");
    HPDVAOutputVariablesPagePtr->writeSingleLineFile( fileName, thirdPermData, projectName);
}

void  HPDVASensitCheckPage::generateFortranCodeFile() {

    QString aLine;
    QString bLine;
    QString cLine;
    QString theCode;

    QStringList theLines;

    QStringList theSubLines;
    QStringList theSubParms;

    // write to the file in the project
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile aFile(dir.absoluteFilePath(theFortranFile));
    int len;
    int numberSubParams=0;
    int testLen;
    int anIndex;
    int fromIndex;

    QString theSubProgramName;

    if (typeNumber == "1" || typeNumber == "2"){
    theLines = readFortranFile();
    } else {
        int functionNumber = theSelectedNumberVariables - theVariableNumber;
        QString functionString = functionString.number(functionNumber);
        theCode =  " z = zfnc" + functionString + "()";
        theLines.clear();
        theLines<<theCode;
    }

    aFile.open(QIODevice::WriteOnly);

    QTextStream output(&aFile);
    // output the header for  TAVA with no segmentation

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

    // if there is a function subprogram,
    // determine the number of parameters
    if (typeNumber == "2" ){
    // user provides the file name
    // stored in sense.sub
    QFile subFile(dir.absoluteFilePath(theSubFile));
    subFile.open(QIODevice::ReadOnly);
    QTextStream input2(&subFile);
     // what is the subprogram name
    theSubProgramName = input2.readLine();
    subFile.close();
    QString theSubProgramFile =  QDir::homePath() + "/MF/zSubprograms/" + theSubProgramName;

    QString theSubText;
    QStringList theHeader;

    QFile theSub(homeDir.absoluteFilePath(theSubProgramFile));
    if (theSub.exists()){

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
                      numberSubParams = theHeader.size() - 2;
                      theSubProgramName = theHeader[1];  // name is after function

                      theSubLines[i] = "       function " + theSubProgramName + "(omeg) \n       dimension omeg(" +  QString::number(numberSubParams) + ") \n";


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

      }  // end test on subroutine exists
    } // end test on subroutine type
     // then read the lines for the internal variables
     for (int i = 0; i < theSelectedVariableNames.size() ; i ++)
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
                bLine = "";
                // later add check that this is a random variable
             for (int j = 0; j < theSelectedVariableNames.size(); j++ ){
                 if ( theSelectedVariableNames[j].toLower() == parms[m].toLower() ){
                     bLine =  "        xsub(" + QString::number(m+1) + ") = " +  theInternalVariableNames[j] + " \n";
                     output << "       xsub(" + QString::number(m+1) + ") = " +  theInternalVariableNames[j] + " \n";
                     numberSubParams = m + 1;

                 }    // end if
             }// end for j
             if (bLine == ""){
                 bLine =  "        xsub(" + QString::number(m+1) + ") = " +  parms[m] + " \n";  // substituting the mean
                 output << "       xsub(" + QString::number(m+1) + ") = " +  parms[m] + " \n";
             }

            } // end for m

            aLine.replace(parenStart, parenEnd - parenStart + 1, "(xsub)");

          } // end subroutine parameters

        // add test for not zdata type
        if (typeNumber != "3"){
            for (int j = 0; j < theSelectedVariableNames.size(); j++){
            fromIndex = 0; // start at beginning of line.  then continue to search remainder of line for the same variable
            while ((anIndex = aLine.indexOf(theSelectedVariableNames[j], fromIndex)) >= 0){
            // if anIndex >= 0, maybe found a variable
                // but next character after the variable must be blank or an operator
                // and previous character before the variable must be blank or an operator
                // or it could be the end of the line.
                len = theSelectedVariableNames[j].size();
                fromIndex = fromIndex + len;
                testLen = len + anIndex;

                if (HPDVAOutputVariablesPagePtr->previousOK (aLine, anIndex, typeNumber) && HPDVAOutputVariablesPagePtr->nextOK (aLine, testLen, typeNumber)  ){
                    QString internalName = theInternalVariableNames[j];
                    // variable found -- replace with internal variable name

                    aLine.insert(anIndex,internalName);

                    fromIndex = anIndex + internalName.size();
                    aLine.remove(fromIndex, len);
                } // end if

            } // end while

        } //end  for j
        }// end not type 3
        // test for surrogate and add 6 blanks if not surrogate
        // if not formula
        if (HPDVAOptionsPagePtr->getFormulaState()!= HPDVAOptionsPagePtr->formula) {

        // currently just add 6 blanks in front of line for non comment lines
        aLine = "      " + aLine;
        }
        // because mean substitution could result in too long line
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
       //  treat comments? not doing anything now
        }else {
        } //  treat comments not doing anything

        if (cLine == ""){
            output << aLine + "\n";
        } else {
            output << aLine + "\n";
            output << cLine + "\n";
        }

   } //end i

     // add the return
        aLine = "      return ";
        output << aLine + "\n";
     // add the end
        aLine = "      end ";
        output << aLine + "\n";

        // add in the subroutine
        for (int i = 0; i < theSubLines.size(); i++){
            output << theSubLines[i] + " \n";
        }

        aFile.close();
}

QStringList  HPDVASensitCheckPage::readFortranFile() {

    QDir dir(homeDir.absoluteFilePath(projectName));

    QFile fp(dir.absoluteFilePath(theRawCodeFile));
    QString aLine;
    QStringList theCode;
     if (fp.exists()  &&  fp.open(QIODevice::ReadOnly) ) {
         QTextStream input(&fp);

         while ( !input.atEnd() )
         {
            aLine = input.readLine();

            theCode << aLine;
         }
         fp.close();
     }
    return theCode;
 }

QStringList  HPDVASensitCheckPage::readContribs() {

    QDir dir(homeDir.absoluteFilePath(projectName));

    QFile fp(dir.absoluteFilePath(theContribFile + ".run1"));
    QString aLine;
    QString theLines;

    QStringList contribs;
     if (fp.exists()  &&  fp.open(QIODevice::ReadOnly) ) {
         QTextStream input(&fp);

         while ( !input.atEnd() )
         {
            aLine = input.readLine();
            theLines = theLines + aLine;
         }
         contribs = theLines.split(QRegExp("\\s+"),QString::SkipEmptyParts);

         fp.close();
    }
    return contribs;
 }

void  HPDVASensitCheckPage::generateFortranMainFile() {

      // only written for a new project

    // generate the Fortran Main Program for a TAVA project
    QString aName = homeDir.absoluteFilePath(projectName);
    QDir::setCurrent(aName);

    QFile main(theMainFile);
    QString aLine;
    int NumberRVs = theSelectedNumberVariables;
    int integrations = IntegrationNumbers[NumberRVs-1].toInt();
    int dimension = 1;
    QString dimensionString;

    for (int i=0; i < NumberRVs ; i++){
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

void   HPDVASensitCheckPage::compileLinkFortanCode() {

   QString aName = homeDir.absoluteFilePath(projectName);

    int len;

    QString SensitName;
    QString zfuncName;
    QString redefName;
    QString theExeName = aName + "//" + theExeFile;
    // for debug
//    QString iFort = "ifort -debug all  -check all -shared-intel -mcmodel=medium -diag-file=errorfile.txt  -O -o ";

    QString iFort = "ifort  -mcmodel=medium -diag-file=errorfile.txt  -O -o ";
    QString prog;  // compile and link command
    int NumberRVs = theSelectedNumberVariables;

    // Compile for sensitivity analysis.  There are several cases:
    // If in TAVA, but Sensit has not been run previously for this project, then use sensitiv, otherwise use sensitiv2.
    // These are previously compiled files

    redefName = theCompiledTools + RedefSensit;

    getToolSense();
    if ( toolSense  == "2") {
         if ((typeNumber == "1")  || (typeNumber == "2" )){
              SensitName = TavaWSensitFile;
              zfuncName = "";
         }else {
              SensitName = TavaPrevZSensit;
              zfuncName = theCompiledTools + "zfnc" + QString::number(NumberRVs) + ".o";
         }
    }
    if ( toolSense  != "2") {
         if ((typeNumber == "1")  || (typeNumber == "2" )){
              SensitName = TavaSensitFile;
              zfuncName = "";
         }else { // assumes typeNumber 3, z data file
             SensitName  = TavaZSensitFile;
             zfuncName = theCompiledTools + "zfnc" + QString::number(NumberRVs) + ".o";
         }
    }

    // Prepare for sensitivity analysis
      QString theSensitName = theCompiledTools + SensitName;

       // this is for the "full option"  
       prog = iFort + theExeName + " " + theSensitName + " " + redefName +  " " + theFortranFile + " " + zfuncName;

       // compile and link
       len = HPDVAOutputVariablesPagePtr->executeCommand(prog, projectName);
       if (len != 0){
        // display error, and return to page
       }
        theExeName = anExeFile;
        QString theDenFileName;
        QString RVFile;
        QString anObjectName = theCompiledTools + TavaMinFile;
        QString anotherObjectName = theCompiledTools + TavaProbability;
        if ( NumberRVs > 1 ){
           theDenFileName = theDenFileNames[NumberRVs - 2];  // list starts with denfile for 2 random variables
           theDenFileName = theCompiledTools + theDenFileName;
           if ((typeNumber == "1")  || (typeNumber == "2" )){
               RVFile = theCompiledTools + TavaMoreRVFile;
           }else{
               RVFile = theCompiledTools + ZTavaMoreRVFile;
           }
        }

        if ( NumberRVs == 1 ) {
            if ((typeNumber == "1")  || (typeNumber == "2" )){
                RVFile = theCompiledTools + TavaOneRVFile;
            }else{
                RVFile = theCompiledTools + ZTavaOneRVFile;
            }
        }
        if ( NumberRVs == 1 ) {
            prog = iFort + theExeName + " " + RVFile + " " + theFortranFile + " " + anotherObjectName + " " + zfuncName;
        } else {
            prog = iFort + theExeName + " " + theMainFile + " " + RVFile + " " + theDenFileName + " " + theFortranFile + " "
                    + anObjectName + " " + anotherObjectName + " " + zfuncName;
        }
        // compile and link
        len = HPDVAOutputVariablesPagePtr->executeCommand(prog, projectName);
        if (len != 0){
         // display error, and return to page
        }
}

void   HPDVASensitCheckPage::writeTmpDatFile() {

    QString aName = homeDir.absoluteFilePath(projectName);
    QDir::setCurrent(aName);

    QFile tmpdata(theTmpDatFile);
    QString aLine;
    int NumberRVs = theSelectedNumberVariables;

    if (tmpdata.open(QIODevice::WriteOnly))
    {
      QTextStream output(&tmpdata);

      aLine = aName + "/" + theDatFile  + "\n";
      output<< aLine;

      aLine = aName + "/" + theOutFile  + "\n";
      output << aLine;

      aLine = aName + "/" + theThirdPermFile + "\n";
      output << aLine;

      aLine = aName + "/" + theDenFile + "\n";

      output << aLine;

      aLine = aName + "/" + theAnsFile + "\n";
      output << aLine;

      aLine = "7 ";
      aLine = aLine + QString::number(NumberRVs);

      aLine = aLine + " 1 ";

      aLine = aLine + IntegrationNumbers[NumberRVs-1];

      output << aLine + "\n";

      aLine =  "1 0 0 0 0 0 0 0 0 0";

      output << aLine ;

      tmpdata.close();
    }
}

void  HPDVASensitCheckPage::writeChosenContribs() {

  // write out the contributions for the chosen variables

        QString aName = homeDir.absoluteFilePath(projectName);
        QDir::setCurrent(aName);

        QFile contrib(theSelectedContribFile);
        QString aLine;
        int NumberContribs= theSelectedNumberVariables;

        if (contrib.open(QIODevice::WriteOnly))
        {
          QTextStream output(&contrib);
          for (int i=0; i < NumberContribs ; i++){

               aLine = theSelectedContribs[i];
               output<< aLine + "\n";
          }
          contrib.close();
        }
}

void  HPDVASensitCheckPage::runAnalysis() {

    QString aCommand;
    QString theHome = QDir::homePath();
    QString aName = theHome + "/" + projectName + "/";
    QString anExeName = aName + anExeFile;
    QString theExeName = aName + theExeFile;

    QString theTmpDataName = aName + theTmpDatFile;
    QString theVarName = aName + theVarFile;
    int len;
        //  R000.exe tmp.dat R000.var
    aCommand = anExeName + " " + theTmpDataName + " "  + theVarName;
    len = HPDVAOutputVariablesPagePtr->executeCommand(aCommand, projectName);
        //  R000s.exe tmp.dat R000.var
    aCommand = theExeName + " " + theTmpDataName + " "  + theVarName;
    len = HPDVAOutputVariablesPagePtr->executeCommand(aCommand, projectName);
        // output is in tmp.out, used to concatenate it to the Ans file and then
        // remove tmp.out, now just leave it there

    len++;  // need to add error checking on len
            // incremented only to prevent compiler warning
}

void  HPDVASensitCheckPage::readOptionFile() {

    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile optionFile(dir.absoluteFilePath(theOptionFile));
    if (optionFile.open(QIODevice::ReadOnly))
    {
      QTextStream input(&optionFile);
      QString aLine;

      aLine = input.readLine();
      optionFile.close();

      typeNumber = aLine[0];
    }
}

void  HPDVASensitCheckPage::getToolSense() {

    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile senseFile(dir.absoluteFilePath(theSenseFile));

    if (senseFile.open(QIODevice::ReadOnly))
    {
      QTextStream input(&senseFile);
      QString aLine;

      aLine = input.readLine();
      senseFile.close();

      toolSense = aLine;
    }
}

void HPDVASensitCheckPage::copyOtherSensitFiles() {
    QDir dir(homeDir.absoluteFilePath(projectName));
    QString theSensitFileName;

    // when a z data type, rename some files from R000.xxx to S000.xxx
    if (typeNumber == "3"){
        for (int i = 0; i < filesToRename.size(); i++){
            theSensitFileName = filesToRename[i];
            QFile theSensitFile(dir.absoluteFilePath(theSensitFileName));
            theSensitFile.rename(dir.absoluteFilePath(newName[i]));
        }
    }
}

void HPDVASensitCheckPage::translateZDataFile() {
    QString fileName = "z";
    int len = 0;
    if (typeNumber == "3")  {
        fileName = fileName + QString::number(NumberVariables) +
                "xtr" + QString::number(theSelectedNumberVariables) +  ".exe";
        fileName = theCompiledTools + fileName;
        len = HPDVAOutputVariablesPagePtr->executeCommand(fileName, projectName);
    }
    len++;  // need to add error checking on len
            // should be 0 before increment
            // increment only to avoid compiler warning on unused variable
 }

void HPDVASensitCheckPage::writeSenseFile() {

     QString aName = homeDir.absoluteFilePath(projectName);
     QString fileName = aName + "/" + theSenseFile;

     QString senseNumber;

     senseNumber = "2";

     HPDVAOutputVariablesPagePtr->writeSingleLineFile( fileName, senseNumber, projectName);
}

void HPDVASensitCheckPage::setSelections() {
    // save the selected names
    // and the selected variable numbers 1,2 ...
    SelectedNums = "";
    theSelectedVariableNames.clear();
    theSelectedVariableTypes.clear();
    theSelectedContribs.clear();
    theUnSelectedVariableNames.clear();
    //theUnSelectedVariableTypes.clear();
    theUnSelectedContribs.clear();

    for (int i = 0; i < NumberVariables; i++){
        if (checkBoxList[i]->isChecked())
        {
            theSelectedVariableNames << theVariableNames[i];
            theSelectedVariableTypes << theVariableTypes[i];
            theSelectedContribs << theContribs[i];
            SelectedNums = SelectedNums + QString::number(i+1) + " ";
        } else {
            theUnSelectedVariableNames << theVariableNames[i];
            theUnSelectedVariableMeans << theVariableMeans[i];
            theUnSelectedContribs << theContribs[i];
        }
    }
    theSelectedNumberVariables = theSelectedVariableNames.size();
}

bool HPDVASensitCheckPage::atLeastOne() {
   bool oneChecked = false;
   for (int i = 0; i < NumberVariables; i++){
   if (checkBoxList[i]->isChecked()){
        oneChecked = true;
     }
   }
   return oneChecked;
}
