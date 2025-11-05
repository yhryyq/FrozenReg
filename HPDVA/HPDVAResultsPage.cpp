// copyright 2019 Variability Associates

#include "VariabilityWizard.h"
#include "HPDVA/HPDVAToolsPage.h"
#include "HPDVA/HPDVARandomVariablesPage.h"
#include "HPDVA/HPDVAOutputVariablesPage.h"
#include "HPDVA/HPDVAOldProjectPage.h"
#include "HPDVA/HPDVAResultsPage.h"
#include "HPDVA/HPDVAVariableDialog.h"
#include "HPDVA/HPDVAPrinterDialog.h"

#include <QRegExp>
#include <QSyntaxHighlighter>
#include <QAbstractItemView>
#include <QDialog>
#include <QPrinter> //Paint device that paints on a printer
#include <QPrinterInfo> //Gives access to information about existing printers

extern HPDVAToolsPage * HPDVAToolsPagePtr;
extern HPDVARandomVariablesPage *HPDVARandomVariablesPagePtr;
extern HPDVAOutputVariablesPage *HPDVAOutputVariablesPagePtr;
extern HPDVAResultsPage *HPDVAResultsPagePtr;
extern HPDVAOldProjectPage *HPDVAOldProjectPagePtr;

HPDVAResultsPage::HPDVAResultsPage(QWidget *parent)
    : QWizardPage(parent)
{
    homeDir                = QDir::homePath();
    doubleName             = "";
    theDenFile             = "R000.den";
    theOutFile             = "R000.out";
    theAnsFile             = "R000.ans";
    anotherAnsFile         = "R000.scr";
    theTextFile            = "TextAns.txt";
    theStatementFile       = "R000.tmp";
    theZNamesFile          = "R000.zfile";
    theConstraintsFile     = "R000.tp3";
    theRunFile             = "R000.run";   // has the number of runs
    theRunListFile         = "R000.runs";  // has the list of runs
    theVariablesFile       = "R000.var";   // names of random variables
    theVariableTopFile     = "R000.top";
    theSelectedContribFile = "R000.CNTRB";
    aCAFile                = "CAAns.txt";
    aSpreadFile            = "Spreads.txt";
    theOptionFile          = "UMDFL.opt";  // option for expression, subroutine,
                                           // or data for output variable
    MMTNumfile             = "simul.num";  // count of samples for MMT
    theHighContribFile     = "highContrib.txt";
    theSavedFile           = "SavedName.txt";  // name of file saved in the DEN directory
    FailureZStringFile     = "LinFR.cstinfo";  // string for constraint
    theLinAnsFile          = "LinFR.rst";
    theCpkFile             = "LinCpk.rst";     // result from Linear on multiple Cpks
    theWarnFile            = "warn.out";       // for warnings from the Cpks
    theHistDenFile         = "hist.den";
    theNewHistDenFile      = "Hist.den";
    theMMTOptionFile       = "MMT.opt";        // for continuous or disjoint
    CASimpleFile           = "CASimple.txt";
    theSimpleCrossFile     = "CrossSimple.txt";
    CAPrintFile            = "CA.txt";  // for display of corrected contrib.
    SensitOptFile          = "Sensit.opt";
    fileSelected           = false;
}

void HPDVAResultsPage::defineLayout() {
    QVBoxLayout *layout = new QVBoxLayout;
    QScreen *screen = QGuiApplication::primaryScreen();
    QRect theDisplayRect = screen->availableGeometry();
    int theDisplayHeight = theDisplayRect.height();
    int theDisplayWidth = theDisplayRect.width();

    int aHeight;
    int aWidth;

    aHeight = (80*theDisplayHeight)/100; //int(0.80*theDisplayHeight);
    aWidth  = (85*theDisplayWidth)/100; //int(0.85*theDisplayWidth);

    QString theResults;
    QString theScroll;
    QString theChoice;

    layout->addWidget(projectInfoTable, 1);
    layout->addWidget(AnalysisResults, 10);
    if ( projectType == "Linear"){
         layout->addWidget(linearOptions, 1);
         theResults  = tr("<font color=red>Results for Variability Analysis      </font>");
    } else {
         theResults  = tr("<font color=red>Results      </font>");
    }
     if ( projectType == "FRate" ||
          projectType == "FRate-2"  ){
          layout->addWidget(buttonOptionsTable, 2);
     } else {
          layout->addWidget(buttonOptionsTable, 4);
     }
    setLayout(layout);

    theScroll   = QString(QChar::Nbsp) + QString(QChar::Nbsp)  + QString(QChar::Nbsp) + QString(QChar::Nbsp) +tr ("<font color=black font-weight = bold>   ( </font><font color=red font-weight = bold>   BE SURE </font><font color = black size = 1 font-weight = normal > <nbsp/>  </font><font color=black size = 1 font-weight = normal>   to </font><font color=red size = 1 font-weight = normal>   SCROLL </font><font color=black size = 1 font-weight = normal >to see complete text results </font><font color=black font-weight = bold>   ) </font>");
    // No choice of View Plots in the title if a FRate, FRate-2 or Sensit project
    if ( projectType == "FRate"   || projectType == "Sensit" ||
         projectType == "FRate-2" || projectType == "Linear" ){
         theChoice = " ";
    } else {
        if ( projectType == "Linz" && allNormal ){
             // just the cum plot
             theChoice   = QString(QChar::Nbsp) + QString(QChar::Nbsp)  + QString(QChar::Nbsp) + QString(QChar::Nbsp) +tr ("<font color = black size = 1 >    (  </font><font color=red size = 1 >CHOOSE  Cum Plot </font><font color=black size = 1 >to see the cumulative density plot  ) </font>");
        } else {
             theChoice   = QString(QChar::Nbsp) + QString(QChar::Nbsp)  + QString(QChar::Nbsp) + QString(QChar::Nbsp) +tr ("<font color = black size = 1 >    (  </font><font color=red size = 1 >CHOOSE View Plots </font><font color=black size = 1 >to see density plots  ) </font>");
        }
    }
    setTitle( theResults + theScroll + theChoice);
    setMinimumSize(aWidth,aHeight);
    resize(aWidth,aHeight);
}

void HPDVAResultsPage::initializePage() {
    QTableWidgetItem *dummyWidgetItem;
    // set the printers to the default printer
    QPrinterInfo myPrinterInfo = QPrinterInfo::defaultPrinter();
    thePrinter = new QPrinter(myPrinterInfo);
    theOtherPrinter = new QPrinter(myPrinterInfo);
    FileNameRow     = 0;
    FileNameColumn  = 0;
    noBackButton    = false;
    numberVariables = 0;
    newEdit         = true;  // show request for angle
    aCount          = 0;

    if (HPDVAToolsPagePtr->getSensitBeforeState()){
        projectType = "Sensit";
        newEdit = false;  // do not show request for angle
    }else{
        projectType  = HPDVAToolsPagePtr->getVAtoolsName() ;
    }
    createProjectInfoTable();
    createResultsArea();
    createPrintArea();
    createButtonOptions();
    createLinearOptionsArea();
    fillLinearOptionsArea();
    defineLayout();

    // Fill in directions to user
    QTableWidgetItem *DirectionItem = new QTableWidgetItem(tr("Be Sure to SELECT the Run Number to View its Results Before CHOOSING Action"));
    DirectionItem->setFlags(Qt::NoItemFlags);
    DirectionItem->setTextColor(Qt::red);
    DirectionItem->setBackgroundColor(Qt::cyan);

    projectInfoTable->setItem(1, 5, DirectionItem);

    if (HPDVAToolsPagePtr->getProjectState() == HPDVAToolsPagePtr->testNewState() ||
        HPDVAToolsPagePtr->getProjectState() == HPDVAToolsPagePtr->testrerunState()){
        projectName = HPDVAToolsPagePtr->getVAprojectName();
     }
     if (HPDVAToolsPagePtr->getProjectState() == HPDVAToolsPagePtr->testOldState()  ||
         HPDVAToolsPagePtr->getSensitBeforeState()    ){
        projectName = HPDVAOldProjectPagePtr->getVAprojectName();
     }

    readRunList();
    readOptionFile();
    getSensitOption();
    theCurrentRun    = theRunList.last();
    thePreviousRun   = theCurrentRun;

    if (projectType  == "FRate"  || projectType == "Sensit" || projectType  == "MMT" || projectType  == "TAVA" || projectType == "Linz"
        ||  projectType  == "FRate-2"  || projectType == "Linear"){

        theVariableNames = readVariables();
        QTableWidgetItem *ToolSelected   = new QTableWidgetItem(tr("Tool You Selected: "));  // row 0, col 1
                          ToolSelected->setFlags(Qt::NoItemFlags);
                          ToolSelected->setTextColor(Qt::black);
        QTableWidgetItem *aToolItem      = new QTableWidgetItem(projectType); // row 0, col 2
                          aToolItem->setFlags(Qt::NoItemFlags);
                          aToolItem->setTextColor(Qt::red);

        QTableWidgetItem *projectRunItem = new QTableWidgetItem( tr("Run Number:  "));       // row 1, col 1
                          projectRunItem->setFlags(Qt::NoItemFlags);
                          projectRunItem->setTextColor(Qt::black);

        QTableWidgetItem *projectNameItem   = new QTableWidgetItem(tr("Project Name:  "));   // row 0, col 3
                          projectNameItem->setFlags(Qt::NoItemFlags);
                          projectNameItem->setTextColor(Qt::black);

        QTableWidgetItem *aProjectName      = new QTableWidgetItem(projectName);             // row 0, col 4
                          aProjectName->setFlags(Qt::NoItemFlags);
                          aProjectName->setTextColor(Qt::red);

        QTableWidgetItem *variablesNameItem = new QTableWidgetItem(tr("RV Names: "));        // row 1, col 3
                          variablesNameItem->setFlags(Qt::NoItemFlags);
                          variablesNameItem->setTextColor(Qt::black);

        QTableWidgetItem *aVariablesList    = new QTableWidgetItem(theVariableNames);       // row 1, col 4
                          aVariablesList->setFlags(Qt::NoItemFlags);
                          aVariablesList->setTextColor(Qt::red);
         // making column 0 not selectable
         dummyWidgetItem = new QTableWidgetItem("");
         dummyWidgetItem->setFlags(Qt::NoItemFlags);
         projectInfoTable->setItem(0, 0, dummyWidgetItem);
         dummyWidgetItem = new QTableWidgetItem("");
         dummyWidgetItem->setFlags(Qt::NoItemFlags);
         projectInfoTable->setItem(1, 0, dummyWidgetItem);
         // column 5, row 0 not selectable
         dummyWidgetItem = new QTableWidgetItem("");
         dummyWidgetItem->setFlags(Qt::NoItemFlags);
         projectInfoTable->setItem(0, 5, dummyWidgetItem);

        projectInfoTable->setItem(0, 1, ToolSelected);

        projectInfoTable->setItem(0, 2, aToolItem);

        projectInfoTable->setItem(1, 1, projectRunItem);

        projectInfoTable->setCellWidget(1,2, runComboBox);
        runComboBox->addItems(theRunList);
        for (int i = 0; i < runComboBox->count(); i++)
        {
            runComboBox->setItemData(i, QColor(Qt::red), Qt::ForegroundRole);
        }
        int anIndex = runComboBox->count() - 1;
        runComboBox->setCurrentIndex(anIndex);
        projectInfoTable->setItem(0, 3, projectNameItem);

        projectInfoTable->setItem(0, 4, aProjectName);

        projectInfoTable->setItem(1, 3, variablesNameItem);

        projectInfoTable->setItem(1, 4, aVariablesList);

        projectInfoTable->resizeColumnsToContents();
    }
    fillButtonOptions();
    if (projectType == "MMT") readMMTOptionFile(); // sets theMMTOption

    QList<QWizard::WizardButton> buttonlayout;
    buttonlayout << QWizard::Stretch  << QWizard::NextButton
           << QWizard::CancelButton ;
    wizard()->setButtonLayout(buttonlayout);
    setButtonText(QWizard::CancelButton, "Exit");

    connect(runComboBox, SIGNAL(currentIndexChanged( int )), this, SLOT(comboChange(int)));
    // first time only
    QTimer::singleShot(50, this, SLOT(analysisShown()));
}

int HPDVAResultsPage::nextId() const {

    HPDVAResultsPagePtr->resetButtons();
    HPDVAResultsPagePtr->reinitialize();
    QString  projectType;
    if (HPDVAToolsPagePtr->getSensitBeforeState()){
        projectType = "Sensit";
    }else{
        projectType  = HPDVAToolsPagePtr->getVAtoolsName() ;
    }
    if (HPDVAToolsPagePtr->getProjectState() ==
              HPDVAToolsPagePtr->testNewState())
    {HPDVAToolsPagePtr->setProjectState(HPDVAToolsPage:: rerunProject);}

    if (projectType  == "FRate"  || projectType == "Sensit" || projectType  == "MMT" || projectType  == "TAVA" ||
        projectType  == "FRate-2" || projectType == "Linz" || projectType == "Linear") {

        HPDVAResultsPagePtr->displayResults();
        //reset the variable number to allow going back
        HPDVAOutputVariablesPagePtr->setVariableNumber(0);
    }

    if (projectType  == "TAVA" || projectType == "Linz" || projectType == "MMT" || projectType == "Linear") {
            if (EditRVsRadioButton->isChecked()){
                EditRVsRadioButton->setAutoExclusive(false);
                EditRVsRadioButton->setChecked(false);
                EditRVsRadioButton->setAutoExclusive(true);
                return VariabilityWizard::HPD_VA_RandomVariables_Page;
            }
             // go to view plots
            if (ViewPlotsRadioButton->isChecked()){
                ViewPlotsRadioButton->setAutoExclusive(false);
                ViewPlotsRadioButton->setChecked(false);
                ViewPlotsRadioButton->setAutoExclusive(true);
                return VariabilityWizard::HPD_VA_Plots_Page;
            }

            if (buttonOptionsTable->cellWidget(0,5) ){
              if (ComputeFailureRateButton->isChecked()){
                ComputeFailureRateButton->setAutoExclusive(false);
                ComputeFailureRateButton->setChecked(false);
                ComputeFailureRateButton->setAutoExclusive(true);
                return VariabilityWizard::HPD_VA_Linz_Failure_Rate_Page;
              }
           }
           if (projectType == "Linear" && buttonOptionsTable->cellWidget(0,4)){
               if (EnterCpksButton->isChecked()){

                   EnterCpksButton->setAutoExclusive(false);
                   EnterCpksButton->setChecked(false);
                   EnterCpksButton->setAutoExclusive(true);
                   return VariabilityWizard::HPD_VA_Enter_Cpk_Page;
               }
            }

            return VariabilityWizard::HPD_VA_Results_Page;

        }  // end if TAVA or MMT  or Linz or Linear

        if (projectType == "FRate" || projectType == "FRate-2" || projectType == "Sensit"){

            if (EditRVsRadioButton->isChecked()){
                EditRVsRadioButton->setAutoExclusive(false);
                EditRVsRadioButton->setChecked(false);
                EditRVsRadioButton->setAutoExclusive(true);

                // go back to Random Variables Page
                 return VariabilityWizard::HPD_VA_RandomVariables_Page;
            }
            if (ExecuteHighContributionsRadioButton->isChecked()){
                return VariabilityWizard::HPD_VA_SensitCheck_Page;
            }

            return VariabilityWizard::HPD_VA_Results_Page;

    } // end if TAVA or MMT or FRate or FRate-2

    return VariabilityWizard::HPD_VA_Results_Page;
}

void HPDVAResultsPage::createProjectInfoTable() {
     projectInfoTable = new QTableWidget(2,6);
     projectInfoTable->horizontalHeader()->setDefaultSectionSize(90);
     projectInfoTable->horizontalHeader()->hide();
     projectInfoTable->verticalHeader()->hide();
     projectInfoTable->setShowGrid(false);
     // create the combo box for the run number
     runComboBox = new QComboBox();
}

void HPDVAResultsPage::createResultsArea() {
    // For display
    AnalysisResults = new QTextEdit(this);
    AnalysisResults->setReadOnly(true);
    AnalysisResults->setTextInteractionFlags(Qt::NoTextInteraction);
    AnalysisResults->setFont(getMonospaceFont());
    AnalysisResults->setFontPointSize(9);
}

void HPDVAResultsPage::createPrintArea() {
   // For print
   PrintResults = new QTextEdit(this);
   PrintResults->hide();
   PrintResults->setFont(getMonospaceFont());
   PrintResults->setFontPointSize(9);
}

void HPDVAResultsPage::createButtonOptions() {
    QTableWidgetItem *dummyWidgetItem;

    aLabel = new QTableWidgetItem(tr(" Print Report"));
    aLabel->setTextColor(Qt::red);
    if (projectType == "Sensit"){
        buttonOptionsTable = new QTableWidget(4,7);
        for (int i = 0; i <= 6; i++){
            for (int j= 0; j <= 3; j++){
              dummyWidgetItem = new QTableWidgetItem("");
              dummyWidgetItem->setFlags(Qt::NoItemFlags);
              buttonOptionsTable->setItem(j, i, dummyWidgetItem);
            }
        }
    } else {
        buttonOptionsTable = new QTableWidget(4,7);
        for (int i = 0; i <= 6; i++){
            for (int j= 0; j <= 3; j++){
              dummyWidgetItem = new QTableWidgetItem("");
              dummyWidgetItem->setFlags(Qt::NoItemFlags);
              buttonOptionsTable->setItem(j, i, dummyWidgetItem);
            }
        }
    }

    buttonOptionsTable->horizontalHeader()->setDefaultSectionSize(90);
    buttonOptionsTable->horizontalHeader()->hide();
    buttonOptionsTable->verticalHeader()->hide();
    buttonOptionsTable->setShowGrid(false);

    // create the buttons
    EditRVsRadioButton     = new QRadioButton(tr("Edit RVs and/or z definition    "));
    EditRVsRadioButton->setAutoFillBackground(true);
    EditRVsRadioButton->setStyleSheet("background-color: rgb(255, 255, 255); color: rgb(255,0, 0)");

    DeleteRadioButton      = new QRadioButton(tr("Delete Run    "));
    DeleteRadioButton->setAutoFillBackground(true);
    DeleteRadioButton->setStyleSheet("background-color: rgb(255, 255, 255); color: rgb(255,0, 0)");

    DeleteAllRadioButton      = new QRadioButton(tr("Delete All Runs "));
    DeleteAllRadioButton->setAutoFillBackground(true);
    DeleteAllRadioButton->setStyleSheet("background-color: rgb(255, 255, 255); color: rgb(255,0, 0)");

    PrintRadioButton       = new QRadioButton(tr("Print Full Report   " ));
    PrintRadioButton->setAutoFillBackground(true);
    PrintRadioButton->setStyleSheet("background-color: rgb(255, 255, 255); color: rgb(255,0, 0)");

    PrintToFileRadioButton   = new QRadioButton(tr("   Print to Folder"));
    PrintToFileRadioButton->setAutoFillBackground(true);
    PrintToFileRadioButton->setStyleSheet("background-color: rgb(255, 255, 255); color: rgb(255,0, 0)");

    SendToDefaultPrinterRadioButton  = new QRadioButton(tr("   Send to Default Printer"));
    SendToDefaultPrinterRadioButton->setAutoFillBackground(true);
    SendToDefaultPrinterRadioButton->setStyleSheet("background-color: rgb(255, 255, 255); color: rgb(255,0, 0)");

    SendToOtherPrinterRadioButton = new QRadioButton(tr("   Send to Other Printer"));
    SendToOtherPrinterRadioButton->setAutoFillBackground(true);
    SendToOtherPrinterRadioButton->setStyleSheet("background-color: rgb(255, 255, 255); color: rgb(255,0, 0)");

    ViewPlotsRadioButton   = new QRadioButton(tr("View Plots"));
    ViewPlotsRadioButton->setAutoFillBackground(true);
    ViewPlotsRadioButton->setStyleSheet("background-color: rgb(255, 255, 255); color: rgb(255,0, 0)");

    EnterCpksButton    = new QRadioButton(tr("Enter Cpk Values"));
    EnterCpksButton->setAutoFillBackground(true);
    EnterCpksButton->setStyleSheet("background-color: rgb(255, 255, 255); color: rgb(255,0, 0)");

    ComputeFailureRateButton   = new QRadioButton(tr("Enter Failure Criterion"));
    ComputeFailureRateButton->setAutoFillBackground(true);
    ComputeFailureRateButton->setStyleSheet("background-color: rgb(255, 255, 255); color: rgb(255,0, 0)");

    BothPlotsRadioButton   = new QRadioButton(tr("   Both Plots"));
    JustDensityRadioButton = new QRadioButton(tr("   Just Density Plot"));

    ExecuteHighContributionsRadioButton   = new QRadioButton(tr("EXECUTE TAVA with High Contributors"));
    ExecuteHighContributionsRadioButton->setAutoFillBackground(true);
    ExecuteHighContributionsRadioButton->setStyleSheet("background-color: rgb(255, 255, 255); color: rgb(255,0, 0)");

    connect(ExecuteHighContributionsRadioButton, SIGNAL(clicked(bool)), this, SLOT(ExecuteHighContribSelected(bool)));
    connect(EditRVsRadioButton, SIGNAL(clicked(bool)), this, SLOT(ExecuteHighContribUnSelected()));
    connect(DeleteRadioButton, SIGNAL(clicked(bool)), this, SLOT(ExecuteHighContribUnSelected()));
    connect(DeleteAllRadioButton, SIGNAL(clicked(bool)), this, SLOT(ExecuteHighContribUnSelected()));
    connect(PrintToFileRadioButton, SIGNAL(clicked(bool)), this, SLOT(PrintToFileButtonSelected(bool)));
    connect(ViewPlotsRadioButton, SIGNAL(clicked(bool)), this, SLOT(ExecuteHighContribUnSelected()));
    connect(BothPlotsRadioButton, SIGNAL(clicked(bool)), this, SLOT(ExecuteHighContribUnSelected()));
    connect(JustDensityRadioButton, SIGNAL(clicked(bool)), this, SLOT(ExecuteHighContribUnSelected()));
    connect(EnterCpksButton, SIGNAL(clicked(bool)), this, SLOT(ExecuteHighContribUnSelected()));
    connect(ComputeFailureRateButton, SIGNAL(clicked(bool)), this, SLOT(ExecuteHighContribUnSelected()));

    connect(PrintRadioButton, SIGNAL(clicked(bool)), this, SLOT(ExecuteHighContribUnSelected()));
    connect(SendToOtherPrinterRadioButton, SIGNAL(clicked()),
            this, SLOT(otherPrinter()));
    connect(SendToDefaultPrinterRadioButton , SIGNAL(clicked()),
            this, SLOT(myDefaultPrinter()));
}

void HPDVAResultsPage::ExecuteHighContribSelected( bool b ) {
    QTableWidgetItem *aLabel;
    if (HPDVAToolsPagePtr->getSensitBeforeState()){
       aLabel = new QTableWidgetItem(HPDVAToolsPagePtr->getVAprojectName());
    } else {
       aLabel = new QTableWidgetItem(tr("< ENTER the New TAVA Project Name here >"));
    }
    if (b){
        // and the line edit appears only when the button
        // is selected
        aLabel->setTextColor(Qt::red);
        aLabel->setBackgroundColor(Qt::cyan);
        buttonOptionsTable->setItem(1,5, aLabel);      // row 1, col 5

        buttonOptionsTable->resizeColumnsToContents();
        if (projectType == "Linear"){
            int aSize = 150;
            buttonOptionsTable->setColumnWidth(1,aSize);
        }
        if (FileNameColumn != 0){
           int aSize = 210;
            buttonOptionsTable->setColumnWidth(FileNameColumn,aSize);
        }
    } else {
        // on unselect, remove the line edit
        aLabel->setTextColor(Qt::black);
        aLabel->setBackgroundColor(Qt::white);
    }
}

void HPDVAResultsPage::ExecuteHighContribUnSelected() {
    QString theText;
    QBrush *theBrush;
    theBrush = new QBrush(Qt::white);
    if (buttonOptionsTable->item(1,5)){
        buttonOptionsTable->item(1,5)->setText("");
        buttonOptionsTable->item(1,5)->setBackgroundColor(Qt::white);
    }
    // and the print to file gets cleared if there was no entry
    //, but if it has a file name, still cleared
    if (buttonOptionsTable->item(FileNameRow,FileNameColumn)){
        theText = buttonOptionsTable->item(FileNameRow,FileNameColumn)->text();
        if (theText == tr("< ENTER the Folder Name >")){
        buttonOptionsTable->item(FileNameRow,FileNameColumn)->setText("");
        buttonOptionsTable->item(FileNameRow,FileNameColumn)->setBackgroundColor(Qt::white);
        buttonOptionsTable->item(FileNameRow,FileNameColumn)->setForeground(*theBrush);
        buttonOptionsTable->item(FileNameRow,FileNameColumn)->setSelected(false);
    }
     theText = buttonOptionsTable->item(FileNameRow,FileNameColumn)->text();
     if (theText.size() > 0){
          buttonOptionsTable->item(FileNameRow,FileNameColumn)->setTextColor(Qt::black);
          buttonOptionsTable->item(FileNameRow,FileNameColumn)->setBackgroundColor(Qt::white);
          buttonOptionsTable->item(FileNameRow,FileNameColumn)->setSelected(false);
      }
   }
}

void HPDVAResultsPage::fillButtonOptions() {
   QPalette *paletteButton = new QPalette();
   QTableWidgetItem *InfoItem         = new QTableWidgetItem (tr("No editing option offered   "));
   QTableWidgetItem *MoreInfoItem     = new QTableWidgetItem (tr("since this TAVA run used"));
   QTableWidgetItem *AndMoreInfoItem  = new QTableWidgetItem (tr("a PREVIOUS Sensit run."));
   QList<QWizard::WizardButton> buttonlayout;

   paletteButton->setColor(QPalette::Text, Qt::red);
   QDir dir(homeDir.absoluteFilePath(projectName));
   QFile aFile(dir.absoluteFilePath(theSelectedContribFile));

   QTableWidgetItem *aLabel = new QTableWidgetItem(tr("Print Report"));
   aLabel->setTextColor(Qt::red);

   // if a TAVA run using Sensit results, there will be
   // a CONTRIB file.  In this case do not allow an edit button.
   buttonlayout.clear();

   if(aFile.exists()){
   //  set for no back buttton
       noBackButton = true;
       buttonlayout << QWizard::Stretch  << QWizard::NextButton
              << QWizard::CancelButton ;

       InfoItem->setTextColor(Qt::red);
       MoreInfoItem->setTextColor(Qt::red);
       AndMoreInfoItem->setTextColor(Qt::red);
       buttonOptionsTable->setItem(0,0, InfoItem);
       buttonOptionsTable->setItem(1,0, MoreInfoItem);
       buttonOptionsTable->setItem(2,0, AndMoreInfoItem);
   } else {
       noBackButton = false;
       buttonlayout << QWizard::Stretch  << QWizard::BackButton << QWizard::NextButton
              << QWizard::CancelButton ;
       buttonOptionsTable->setCellWidget(0,0, EditRVsRadioButton);    // row 0, col 0
   }

   wizard()->setButtonLayout(buttonlayout);

   if ( projectType  == "MMT" || projectType  == "TAVA"  || projectType == "Linz") {

       FileNameRow = 3;
       FileNameColumn = 4;
       if (projectType == "Linz"){  // for Linz failure rate in column 5
           buttonOptionsTable->setItem(0,3, aLabel);      // row 0, col 3
           buttonOptionsTable->setCellWidget(FileNameRow ,3, PrintToFileRadioButton );     // row 1, col 4

           buttonOptionsTable->setCellWidget(1,3, SendToDefaultPrinterRadioButton);     // row 2, col 3
           buttonOptionsTable->setCellWidget(2,3, SendToOtherPrinterRadioButton);   // row 3, col 3

           buttonOptionsTable->setCellWidget(0,1, DeleteRadioButton); // row 0, col 1
           buttonOptionsTable->setCellWidget(1,1, DeleteAllRadioButton); // row 1, col 1

           buttonOptionsTable->setCellWidget(0,2, ViewPlotsRadioButton);
           ViewPlotsRadioButton->setText(tr("View Plot "));
           if (!buttonOptionsTable->cellWidget(0,5)){
               buttonOptionsTable->setCellWidget(0,5, ComputeFailureRateButton);
          }

       } else {

    buttonOptionsTable->setItem(0,5, aLabel);      // row 0, col 5
    buttonOptionsTable->setCellWidget(3,5, PrintToFileRadioButton );     // row 1, col 5
    FileNameRow    = 3;
    FileNameColumn = 6;
    buttonOptionsTable->setCellWidget(1,5, SendToDefaultPrinterRadioButton);     // row 1, col 5
    buttonOptionsTable->setCellWidget(2,5, SendToOtherPrinterRadioButton);   // row 2, col 5

    buttonOptionsTable->setCellWidget(0,1, DeleteRadioButton); // row 0, col 1
    buttonOptionsTable->setCellWidget(1,1, DeleteAllRadioButton); // row 1, col 1

    buttonOptionsTable->setCellWidget(0,3, ViewPlotsRadioButton);
    buttonOptionsTable->resizeColumnsToContents();
    if (FileNameColumn != 0){
       int aSize = 210;
        buttonOptionsTable->setColumnWidth(FileNameColumn,aSize);
    }
    if (projectType == "Linear") {
        int aSize = 150;
        buttonOptionsTable->setColumnWidth(1,aSize);
    }
       }

  } else {  // no plot options

    buttonOptionsTable->setCellWidget(0,1, DeleteRadioButton);     // row 0, col 1
    buttonOptionsTable->setCellWidget(1,1, DeleteAllRadioButton);  // row 1, col 1
    if (projectType == "FRate" || projectType == "FRate-2"  ){
       // Failure Rate projects only have full report option and print to file option
       buttonOptionsTable->setCellWidget(0,2, PrintRadioButton); // row 0, col 2
       buttonOptionsTable->setCellWidget(1,2, PrintToFileRadioButton );     // row 1, col 5
       FileNameRow = 1;
       FileNameColumn = 3;
    }
    if ( projectType == "Linear"){
        buttonOptionsTable->setItem(0,2, aLabel);      // row 0, col 5
        buttonOptionsTable->setCellWidget(3,2, PrintToFileRadioButton );     // row 1, col 5
        FileNameRow = 3;
        FileNameColumn = 3;
        buttonOptionsTable->setCellWidget(1,2, SendToDefaultPrinterRadioButton);     // row 1, col 5
        buttonOptionsTable->setCellWidget(2,2, SendToOtherPrinterRadioButton);   // row 2, col 5
    }
    if (projectType == "Sensit") {

        buttonOptionsTable->setItem(0,3, aLabel);      // row 0, col 3
        buttonOptionsTable->setCellWidget(3,3, PrintToFileRadioButton );     // row 1, col 5
        FileNameRow = 3;
        FileNameColumn = 4;
        buttonOptionsTable->setCellWidget(1,3, SendToDefaultPrinterRadioButton);     // row 1, col 5
        buttonOptionsTable->setCellWidget(2,3, SendToOtherPrinterRadioButton);   // row 2, col 5
    }
  }

  if ( projectType == "Linear" ){
       // add button to allow Cpk entry
       buttonOptionsTable->setCellWidget(0,4, EnterCpksButton);    // row 0, col 5
  }

  if ( projectType  == "Sensit" ){
      // add button to select TAVA run
      // but only when more than one variable
      if (numberVariables > 1){
      // but not when zdata simple
      if (!(( zType == "3") && (SensitOption == "2"))){
        buttonOptionsTable->setCellWidget(0,5, ExecuteHighContributionsRadioButton);     // row 0, col 5
      }
      }
  }
   buttonOptionsTable->resizeColumnsToContents();
   if (projectType == "Linz"){
       int aSize = buttonOptionsTable->columnWidth(1);
       buttonOptionsTable->setColumnWidth(2,aSize);
   }
   if (projectType == "Linear"){
       // make print column wider
       int aSize = 150;
       buttonOptionsTable->setColumnWidth(1,aSize);
   }
   if (FileNameColumn != 0){
      int aSize = 210;
       buttonOptionsTable->setColumnWidth(FileNameColumn,aSize);
   }
}

void HPDVAResultsPage::displayResults() {
    QString projectRunNumber;
    projectRunNumber = theCurrentRun;

    QString theZDataFiles = tr("\n Input z Data File \n");
    QString theStatements = tr("\n Input Fortran Statements \n ");
    QString statementSeparator = tr("\n ");
    QString theConstraints = tr("\n Constraint Conditions \n");
    QString theOtherDensities = tr("\n Fortran statment for fden for variable ");
    // results are in output file and answer file

    QString spaces = "           ";
    QString results1 = "";  //for display
    QString results2 = "";  // for print
    QString theResults;
    QString theScroll;
    QString aLine = "";
    QString aAll  = "";
    QString bLine = "";
    QStringList aSplit;
    QFont font("Monospace");
    font.setStyleHint(QFont::TypeWriter);
    QStringList densities;
    QString aDensityFunction;
    QString codeNameFile;
    QString theCode;
    int noBlanks;
    QString theBlanks;
    QString eightyBlanks;

    QDir dir(homeDir.absoluteFilePath(projectName));

    QFile aFile( dir.absoluteFilePath(theOutFile + ".run" + projectRunNumber));
    QFile bFile( dir.absoluteFilePath(theAnsFile + ".run" + projectRunNumber));
    QFile scrFile( dir.absoluteFilePath(anotherAnsFile + ".run" + projectRunNumber));
    QFile cFile( dir.absoluteFilePath( aCAFile   + ".run" + projectRunNumber));
    QFile dFile( dir.absoluteFilePath( CAPrintFile   ));

    QFile statements( dir.absoluteFilePath(theStatementFile + ".run" + projectRunNumber));
    QFile zNames( dir.absoluteFilePath(theZNamesFile + ".run" + projectRunNumber));
    QFile constraints( dir.absoluteFilePath(theConstraintsFile + ".run" + projectRunNumber));

    QFile cpkFile(dir.absoluteFilePath(theCpkFile + ".run" + projectRunNumber));
    QFile failureFile(dir.absoluteFilePath(theLinAnsFile + ".run" + projectRunNumber));

    QFile zStringFile(dir.absoluteFilePath(FailureZStringFile + ".run" + projectRunNumber));
    QFile warnFile(dir.absoluteFilePath(theWarnFile));

    QString theNames = readVariables();
    readRunList();
    theResults  = tr("<font color=red>Combined Results Page      </font>");
    theScroll   = QString(QChar::Nbsp) + QString(QChar::Nbsp)  + QString(QChar::Nbsp) + QString(QChar::Nbsp) +tr ("<font color=black font-weight = bold>   ( </font><font color=red font-weight = bold>   BE SURE </font><font color = black size = 1 font-weight = normal > <nbsp/>  </font><font color=black size = 1 font-weight = normal>   to </font><font color=red size = 1 font-weight = normal>   SCROLL </font><font color=black size = 1 font-weight = normal >to see complete text results </font><font color=black font-weight = bold>   ) </font>");

    // display names of random variables

    projectInfoTable->item(1,4)->setText(theNames);

    if (aFile.exists()){  // The file with the random variables information

         if (aFile.open(QIODevice::ReadOnly)){
             QTextStream input(&aFile);

             while ( !input.atEnd() ){
               aLine = input.readLine();
               if (aLine.indexOf("=") > 0){
                   aLine = aLine.replace(0,8,spaces);  // blank out x01 =
                   aLine = aLine.replace(0,8,"    ");
               }
               results1 = results1 + aLine + "\n";
               results2 = results2 + aLine + "\n";

               // test for density function
               if (aLine.contains("Func") ){
                 // there is a density function
                 // find the name in the line
                   aSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);

                   // form code name
                   codeNameFile = aSplit[0] + "k.f";
                   // Now read code to output to results
                   theCode = " ";
                   QFile densityCode(dir.absoluteFilePath(codeNameFile));
                   if (densityCode.exists()){
                     if (densityCode.open(QIODevice::ReadOnly)){
                         aDensityFunction = "";
                         QTextStream input2(&densityCode);
                         while ( !input2.atEnd() ){
                          bLine = input2.readLine();
                          if (bLine.contains("real function fden") ||
                                  bLine.contains("return") ||
                                  bLine.contains("end")){
                              // do nothing to add
                          } else {
                              // add the line to the code result
                              aDensityFunction = aDensityFunction + bLine + "\n";
                          }

                         }
                         densityCode.close();
                         densities << aDensityFunction;
                    }  // open  function file test
         } // function file definition exists test
               }  // func test
         //    results = input.readAll();
             } // end while
             aFile.close();
         }
    }

    // if there are density functions, add to the results
    for (int i = 0; i < densities.size() ; i++){
        results1 = results1 + densities[i] + "\n";
        results2 = results2 + densities[i] + "\n";
    }
    // for Failure rate, the Fortran statements and the constraints are in separate files
    if ( projectType == "FRate"  || projectType == "FRate-2" ){

        if (zNames.exists()){
            // output the names of the z data files
            results1 = results1 + theZDataFiles;
            results2 = results2 + theZDataFiles;

            if (zNames.open(QIODevice::ReadOnly))
            {
                QTextStream input(&zNames);
                aAll = input.readAll();
                results1 = results1 + aAll;
                results2 = results2 + aAll;
                zNames.close();
              }
              results1 = results1 + statementSeparator;
              results2 = results2 + statementSeparator;
              results1 = results1 + statementSeparator;
              results2 = results2 + statementSeparator;

      } else {
        results1 = results1 + theStatements;
        results2 = results2 + theStatements;

        if (statements.exists()){  // The file with the statements

              if (statements.open(QIODevice::ReadOnly))
              {
                  QTextStream input(&statements);
                  QStringList variableNames = theVariableNames.split(" ",QString::SkipEmptyParts);

                  while(!input.atEnd()){
                     aLine = input.readLine();
                     // replace statement lines with Variable Names
                     // for when Input Statements in terms of x01 etc.
                     if (aLine.contains("x0")) {
                         // possible use of Y0n=x0n
                         QString xVar, yVar;
                         for (int i = 0; i < variableNames.size(); i++){
                             xVar = "x0" + QString::number(i+1);
                             yVar = "Y0" + QString::number(i+1) + "=x0";
                             if (aLine.contains(yVar)){
                                 aLine = aLine.replace(QString(xVar),QString(variableNames[i]));
                             }
                         }
                     }
                     results1 = results1 + " " + aLine + statementSeparator;
                     results2 = results2 + " " + aLine + statementSeparator;
                  }
                   statements.close();
               }
              results1 = results1 + statementSeparator;
              results2 = results2 + statementSeparator;
         }
   }
        results1 = results1 + theConstraints;
        results2 = results2 + theConstraints;

        if (constraints.exists()){  // The file with the constraints

              if (constraints.open(QIODevice::ReadOnly))
              {
                  QTextStream input(&constraints);
                  aAll = input.readAll();
                  results1 = results1 + aAll + "\n ";
                  results2 = results2 + aAll + "\n \n \n";

                  constraints.close();
               }
         }
    } else {
        // display the statements  or the z data file
        if (zNames.exists()){
            // output the names of the z data files
            results1 = results1 + theZDataFiles;
            results2 = results2 + theZDataFiles;

            if (zNames.open(QIODevice::ReadOnly))
            {
                QTextStream input(&zNames);
                aAll = input.readAll();
                results1 = results1 + aAll;
                results2 = results2 + aAll;

                zNames.close();
              }
              results1 = results1 + statementSeparator;
              results2 = results2 + statementSeparator;

              results1 = results1 + statementSeparator;
              results2 = results2 + statementSeparator;

      } else {

        results1 = results1 + theStatements;
        results2 = results2 + theStatements;

        if (statements.exists()){  // The file with the statements

              if (statements.open(QIODevice::ReadOnly))
              {
                  QTextStream input(&statements);
                  QStringList variableNames = theVariableNames.split(" ",QString::SkipEmptyParts);
                  while(!input.atEnd()){
                     aLine = input.readLine();
                     // replace statement lines with Variable Names
                     // for when Input Statements in terms of x01 etc.
                     if (aLine.contains("x0")) {
                         // possible use of Y0n=x0n
                         QString xVar, yVar;
                         for (int i = 0; i < variableNames.size(); i++){
                             xVar = "x0" + QString::number(i+1);
                             yVar = "Y0" + QString::number(i+1) + "=x0";
                             if (aLine.contains(yVar)){
                                 aLine = aLine.replace(QString(xVar),QString(variableNames[i]));
                             }
                         }

                     }
                     results1 = results1 + " " + aLine + statementSeparator;
                     results2 = results2 + " " + aLine + statementSeparator;

                  }
                   statements.close();
               }
                results1 = results1 + statementSeparator;
                results2 = results2 + statementSeparator;
         }
    }
}
    // for Linz-2, the results are also in R000.scr  -- put in front of sensit info
    if (projectType == "Linz"  && scrFile.exists()){
        if (scrFile.open(QIODevice::ReadOnly)){
            results1 =  results1 + getScrFile(projectName, theCurrentRun) ;
            results2 =  results2 + getScrFile(projectName, theCurrentRun);
        }
    }

    if ( bFile.exists() && !cpkFile.exists() ) {  // The file with the results

          if ( bFile.open(QIODevice::ReadOnly) ) {

              bool startRead;
              bool waitForAst;
              bool waitForSecondAst;
              bool oneMoreSpace;
              if (cFile.exists()){
                  readinCAFile();
                  readinCrossFile();
                  preparePrintLines();
              dFile.open(QIODevice::ReadOnly);
              QTextStream input(&bFile);
              QTextStream input2(&dFile);
              startRead = false;
              waitForAst = false;
              waitForSecondAst = false;
              oneMoreSpace = false;
              while ( !input.atEnd() ){
                   aLine = input.readLine();

                   if (projectType == "MMT") {
                       if (aLine.contains("The total spread")){
                           startRead = true;
                       }
                       if (startRead && aLine.contains("*****")){
                           waitForAst = true;
                       }
                       if (waitForAst)
                           bLine = input2.readLine();
                   }

                   if (projectType == "TAVA") {
                       if (aLine.contains("THE TOTAL SPREAD")){
                           startRead = true;
                       }
                       if (waitForAst && aLine.contains("*****")){
                           waitForSecondAst = true;
                       }
                       if (startRead && aLine.contains("*****")){
                           waitForAst = true;
                       }

                       if (waitForSecondAst && oneMoreSpace)
                           bLine = input2.readLine();

                       if (waitForSecondAst) oneMoreSpace = true;
                   }

                   if (projectType == "Sensit" )
                       bLine = input2.readLine();
                   // because Linz's R000.ans has one more space
                   if (projectType == "Linz" && oneMoreSpace){
                       bLine = input2.readLine();
                   } else {
                       oneMoreSpace = true;
                   }
                   // make all aLines 80 characters long
                   if (aLine.size() < 80){
                       // add blanks
                       noBlanks =  80 - aLine.size();
                       theBlanks =  theBlanks.fill(' ', noBlanks);
                       aLine = aLine + theBlanks;
                   }
                   if (aLine.contains("------") && bLine.contains("(")){
                       // means we need an extra lines for the
                       // cross term
                       eightyBlanks = eightyBlanks.fill(' ',80);
                       results1 =  results1 + eightyBlanks + "     " + bLine + "\n";
                       results2 =  results2 + aLine + "\n";
                       // and finish off input2 before continuing with
                       // normal result file
                              while ( !input2.atEnd() ){
                                   bLine = input2.readLine();
                                   results1 =  results1 + eightyBlanks + "     " + bLine + "\n";
                              }
                   } else {
                       results1 =  results1 + aLine + "     " + bLine + "\n";
                       results2 =  results2 + aLine + "\n";
                   }
               }

               bFile.close();
           } else {
                  QTextStream input(&bFile);
                   aAll = input.readAll();
                   results1 = results1 + aAll;
                   results2 =  results2 + aAll;
                   bFile.close();
              }
          }
     }

    if (cpkFile.exists()){
        // special window title for cpk
        setTitle( theResults + theScroll );
        if (cpkFile.open(QIODevice::ReadOnly))
        {
            QTextStream input(&cpkFile);

            aAll = input.readAll();
            results1 = results1 + aAll;
            results2 = results2 + aAll;

             cpkFile.close();
         }
    }

    if (failureFile.exists()  && projectType == "Linear"){

        // display the constraint on z

            if (zStringFile.exists()){
                zStringFile.open(QIODevice::ReadOnly);
                QTextStream input(&zStringFile);
                aLine = input.readLine();
                results1 = results1 + "\n                        Failure criterion   " +
                        aLine ;
                results2 = results2 + "\n                        Failure criterion   " +
                        aLine ;
                zStringFile.close();
            }
        if (failureFile.open(QIODevice::ReadOnly))
        {
            QTextStream input(&failureFile);

            aAll = input.readAll();
            results1 = results1 + aAll;
            results2 = results2 + aAll;


             failureFile.close();
         }
    }

    if ( failureFile.exists()  && projectType == "Linz" ) {
       QString aLine;
        // display the constraint on z
        if ( zStringFile.exists() ){
             zStringFile.open(QIODevice::ReadOnly);
             QTextStream input(&zStringFile);
             aLine = input.readLine();
             results1 = results1 + "\n                        Failure criterion   " +
                        aLine ;
             results2 = results2 + "\n                        Failure criterion   " +
                        aLine ;

             zStringFile.close();
         }

        if ( failureFile.open(QIODevice::ReadOnly) ) {
            QTextStream input(&failureFile);

            results1 = results1 + input.readAll();
            results2 = results2 + input.readAll() + "\n\n";
            failureFile.close();
        }
    }

    if (warnFile.exists()&& cpkFile.exists()){  // warning after cpk results
        if (warnFile.open(QIODevice::ReadOnly))
        {
            QTextStream input(&warnFile);
            aAll = input.readAll();
            results1 = results1 + aAll;
            results2 =  results2 + aAll;

            warnFile.close();
         }
    }

     AnalysisResults->setReadOnly(false);
     AnalysisResults->setPlainText(results1);
     AnalysisResults->setReadOnly(true);
     AnalysisResults->setTextInteractionFlags(Qt::NoTextInteraction);
     PrintResults->setReadOnly(false);
     PrintResults->setPlainText(results2);
     PrintResults->setReadOnly(true);
 }

void HPDVAResultsPage::printHeader() {

    QDir dir(homeDir.absoluteFilePath(projectName));
    QString aFileName = dir.absoluteFilePath(theAnsFile + ".run" + theCurrentRun);

    QFile contribAns(dir.absoluteFilePath(aCAFile   + ".run" + theCurrentRun ));

    QString toolName     = HPDVAToolsPagePtr->getVAtoolsName();
    QString LinzSubName;
    QString MMTSubName;
    QFileInfo theAnsInfo = QFileInfo(aFileName);
    QDateTime theDateInfo = theAnsInfo.lastModified();
    QString lines;
    QString savedDenFile;
    if ( zType == "1"){
        lines =  tr("z given by a functional representation ");
    }
    if ( zType == "2"){
        lines = tr("z expressed in terms of a Fortran function subprogram or a mix of functions and subprograms ");
    }
    if ( zType == "3"){
        lines =   tr("z given by a datafile of z values ");
    }

    QString p1 =
      "<!DOCTYPE HTML PUBLIC \"-//W3C//DTD HTML 4.0//EN\" \"http://www.w3.org/TR/REC-html40/strict.dtd\">";
    QString p2 =
      "\n<html><head><meta name=\"qrichtext\" content=\"1\" /></head><body align=\"center\" style=\" font-family:'Sans'; font-size:14pt; font-weight:400; font-style:normal;\">";
    QString p3 =
      "<p align=\"center\" style=\" font-size:16pt; margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\">";
    QString p4 = "HPD_VA Report";
    QString p5 = "<p align=\"center\" style=\" font-size:11pt;\">";
    QString p6 = tr("<p> </p>Project Name: ") + projectName;
    QString p7 =  "</p>";
    QString p8 = "<p align=\"center\" style=\" font-size:11pt;\">";
    QString p9 = tr("Run: ") + theCurrentRun;
    QString p10 = "</p>";
    QString p11 = tr("Tool: ") + toolName + "</p>";

    QString p12 = tr("<p> </p><p align=\"center\" style=\" font-size:11pt; \">Date: ") + theDateInfo.toString("ddd MMMM d, yyyy hh:mm:ss</p>");
    QString p13 =  "<p>  </p><p> </p><p align=\"left\" style=\" font-size:11pt;\">" + lines + "</p>";

    QString pend =
        "</body></html>";
    QTextEdit *theHeader;
    QString note         = tr("NOTE: Your density distribution is stored in");
    QString normalizedNote = tr("NOTE: Your Normalized Histogram (that can be used as a distribution) is stored in");
    QString fittedNote = tr("          Your FITTED  density distribution is stored in");
    QString noteContinued = tr("(You may wish to copy this file to your DEN directory with a new name<BR>          for later usage.)");
    QString anglesNote = tr("Some input RVs are angles with Non-Unique Distributions");


    if (projectType == "MMT"){  // display the simulation runs
        p13 = p13 + "<p align=\"left\" style=\" font-size:11pt;  \" >" + tr("# Simulations Run: ") +
              readMMTSamples() + "</p>";
    }

    if (projectType == "Linear"){
        p13 = p13 + "<p align=\"left\" style=\" font-size:11pt;  \" >" +
              LinearCalculated() + "</p>" +
                "<p align=\"left\" style=\" font-size:11pt;  \" >" +
                              LinearNote() + "</p> ";
    }
    if (projectType == "MMT"){
        MMTSubName = "MMT-" + readMMTOptionFile();
        p11 = tr("Tool: ") + MMTSubName + "</p>";
    }
    if (projectType == "Linz"){
    //    p11 = tr("Tool: ") + HPDVARandomVariablesPagePtr->getLinzSubName() + "</p>";
        if (allNormal){
            LinzSubName = "Linz-1";
            p11 = tr("Tool: ") + "Linz-1 </p>";

            p13 = p13 + "<p align=\"left\" style=\" font-size:11pt;  \" >" +
              LinzCalculated() + "</p>" +
                "<p align=\"left\" style=\" font-size:11pt;  \" >" +
              LinzNote() + "</p> ";
        } else {
            LinzSubName = "Linz-2";
            p11 = tr("Tool: ") + "Linz-2 </p>";

            p13 = p13 + "<p align=\"left\" style=\" font-size:11pt;  \" >" +
                LinzCalculated() + "</p>";
        }
    }

    if ( projectType == "TAVA" || LinzSubName == "Linz-2" ) {
        // display the note about saving the density
        QString denLocation;
        denLocation  = dir.absoluteFilePath(theDenFile + ".run" + theCurrentRun);
        p13 = p13 + "<p> </p><p align=\"left\" style=\" font-size:11pt;\">" + note ;
        savedDenFile = nameOfSavedFile();
        if( savedDenFile.size() > 0 ){
            p13 = p13 + "<br>                    " + denLocation + "<br>          and in <br>";
            p13 = p13 + "                    " + QDir::homePath() + "/DEN/" + savedDenFile + "</p>";

        } else {
        p13 = p13 + "<br>" + "                    " + denLocation + "</p>";
        }
        p13 = p13 + "<p> </p><p> </p><p align=\"left\" style=\" font-size:11pt;  -qt-block-indent:50px;\">" + "          " +  noteContinued + "</p>";
    }

    if (projectType == "MMT") {
        // display the note about saving the density
        QString denLocation;
        denLocation  = dir.absoluteFilePath(theNewHistDenFile + ".run" + theCurrentRun);
        p13 = p13 + "<p> </p><p align=\"left\" style=\" font-size:11pt;\">" + normalizedNote ;
        p13 = p13 + "<br>" + "                    " + denLocation + "</p>";

        denLocation = dir.absoluteFilePath(theDenFile + ".run" + theCurrentRun );
        p13 = p13 + "<p align=\"left\" style=\" font-size:11pt;\">" + fittedNote ;

        savedDenFile = nameOfSavedFile();
        if( savedDenFile.size() > 0 ){
            p13 = p13 + "<br>                    " + denLocation + "<br>          and in <br>";
            p13 = p13 + "                    " + QDir::homePath() + "/DEN/" + savedDenFile + "</p>";

        } else {
        p13 = p13 + "<br>" + "                    " + denLocation + "</p>";
        }
        p13 = p13 + "<p> </p><p align=\"left\" style=\" font-size:11pt;  -qt-block-indent:50px;\">" + "          " +  noteContinued + "</p>";

    }

    if ((projectType == "Sensit" || projectType == "TAVA" ||
        ( projectType == "MMT" && theMMTOption == "1" ) ) && contribAns.exists()){
        // display the note about angles
        QString denLocation;
        denLocation  = dir.absoluteFilePath(theHistDenFile + ".run" + theCurrentRun);
        p13 = p13 + "<p> </p><p align=\"left\" style=\" font-size:11pt;\">" + anglesNote ;
        p13 = p13 +  "</p>";
    }

    QString Total = p1+p2+p3+p4+p5+p6+p7+p8+p9+p10+p11+p12+p13 +
            pend;

    theHeader = new QTextEdit(Total);

    thePrinter->setOrientation(QPrinter::Portrait);
    thePrinter->setPageMargins(0.0,0.0,0.0,0.0,QPrinter::Inch);
    thePrinter->setFullPage(true);
    theHeader->print(thePrinter);
}

void HPDVAResultsPage::printBoth(){
    // unix printer
    printDensity();
    printCum();
}

void HPDVAResultsPage::printCum(){
    // unix printer
    int len;
    QDir    dir(homeDir.absoluteFilePath(projectName));
    QFile printFile(dir.absoluteFilePath("outcum.ps"));
    QFile runFile(dir.absoluteFilePath("outcum.ps.run" + theCurrentRun));

    QString thePath = QDir::homePath() + "/" + projectName + "/";
    QString runFileName = "outcum.ps.run" + theCurrentRun;
    len = QDir::setCurrent(thePath);
    if (printFile.exists()){
        printFile.remove();
    }
 // add error message if does not exist

    if (runFile.exists()){
        len = runFile.copy(runFileName, "outcum.ps");
    }
    len++;
}

void HPDVAResultsPage::printDensity() {
  // unix printer
    int len;
    QDir    dir(homeDir.absoluteFilePath(projectName));
    QFile printFile(dir.absoluteFilePath("outden.ps"));
    QFile runFile(dir.absoluteFilePath("outden.ps.run" + theCurrentRun));

    QString thePath = QDir::homePath() + "/" + projectName + "/";
    QString runFileName = "outden.ps.run" + theCurrentRun;
    len = QDir::setCurrent(thePath);
    if (printFile.exists()){
        printFile.remove();

    }
 // add error message if does not exist

    if (runFile.exists()){
        len = runFile.copy(runFileName, "outden.ps");
    }

    len = system("lp outden.ps");
    len++;
}

void HPDVAResultsPage::saveRunNumber() {
    // save current run for going back to edit
    writeSingleLineFile("savedRunNumber.txt", theCurrentRun, projectName);
}
bool HPDVAResultsPage::validatePage() {
      QDir dir(homeDir.absoluteFilePath(projectName));
      QString aName = homeDir.absoluteFilePath(projectName);
      QDir::setCurrent(aName);

      theSelectedFile = theSelectedFile = buttonOptionsTable->item(FileNameRow,FileNameColumn)->text();
      //in case of going back

      HPDVARandomVariablesPagePtr->setEditMode(true);
      if (EditRVsRadioButton->isChecked()){
          saveRunNumber(); // for going back
          setRunNumber();
          resetRuns();
//          newEdit = true;
         // for the old project we do not go back
            if (HPDVAToolsPagePtr->getProjectState() == HPDVAToolsPagePtr->testOldState() ){
                return true; // to go to RV page
                             // without going back

                // change to rerun state??
            } else {
              newEdit = true;

              return false;  // to go back
            }
      }
      if ( DeleteRadioButton->isChecked() ){
          DeleteRadioButton->setAutoExclusive(false);
          DeleteRadioButton->setChecked(false);
          DeleteRadioButton->setAutoExclusive(true);
          deleteOneRun();
          if (dir.exists()){
              return true;  //stay on page
          } else {
            exit(1000);
        //       return true;  // start new project
          }
       }

       if (DeleteAllRadioButton->isChecked()){

            deleteAllFiles();
            exit(1000);
            //       return true;  // start new project
       }
       if ( SendToOtherPrinterRadioButton ->isChecked() ){
           fileSelected = false;
           thePrinter = theOtherPrinter;

           if (projectType == "Linz")
                     printLinz();
           if (projectType == "Linear")
                     printLinear();
           if (projectType == "Sensit")
                     printSensit();
           if (projectType == "FRate"|| projectType == "FRate-2")
                     printFailureRate();
           SendToOtherPrinterRadioButton->setAutoExclusive(false);
           SendToOtherPrinterRadioButton->setChecked(false);
           SendToOtherPrinterRadioButton->setAutoExclusive(true);
       }
       if ( SendToDefaultPrinterRadioButton->isChecked()  ){
           fileSelected = false;
           // set the printer to the default printer
           QPrinterInfo myPrinterInfo = QPrinterInfo::defaultPrinter();
           thePrinter = new QPrinter(myPrinterInfo);

           if (projectType == "Linz")
                     printLinz();
           if (projectType == "Linear")
                     printLinear();
           if (projectType == "FRate"|| projectType == "FRate-2")
                     printFailureRate();
           if (projectType == "Sensit")
                     printSensit();
           SendToDefaultPrinterRadioButton->setAutoExclusive(false);
           SendToDefaultPrinterRadioButton->setChecked(false);
           SendToDefaultPrinterRadioButton->setAutoExclusive(true);
       }

      if ( PrintToFileRadioButton->isChecked() ) {
           // print full report for Sensit or Failure Rate to specified file
              fileSelected = true;
              theSelectedFile = buttonOptionsTable->item(FileNameRow,FileNameColumn)->text();
              if ( theSelectedFile != "< ENTER the Folder Name >" ) {
                  // check that the file name does not already exist
                  // if not existing, create the folder for the new printout
                  if (!testReportExists()){
                      return false;
                  }


              } else {
                  QMessageBox::warning(this, "", "Please enter a Folder Name !");
                  return false;
              }

              PrintToFileRadioButton->setAutoExclusive(false);
              PrintToFileRadioButton->setChecked(false);
              PrintToFileRadioButton->setAutoExclusive(true);
              fileSelected = false;

          return true;
      }

       if ( PrintRadioButton->isChecked()){
            QPrintDialog *dialog = new QPrintDialog(thePrinter, HPDVAResultsPagePtr);
            dialog->setWindowTitle(tr("Print Analysis Results"));

            PrintRadioButton->setAutoExclusive(false);
            PrintRadioButton->setChecked(false);
            PrintRadioButton->setAutoExclusive(true);
     ///       if (dialog->exec() != QDialog::Accepted){
      //           return true;  // stay on page
        //    }
 //                return false;??  // stay on page
            if (projectType == "FRate"  || projectType == "FRate-2"){
                printFRate();
            }

       }
       if ( BothPlotsRadioButton->isChecked() ||
            JustDensityRadioButton ->isChecked()){

           QPrintDialog *dialog = new QPrintDialog(thePrinter, HPDVAResultsPagePtr);
           dialog->setWindowTitle(tr("Print Analysis Results"));

           if (dialog->exec() != QDialog::Accepted){
               BothPlotsRadioButton->setAutoExclusive(false);
               BothPlotsRadioButton->setChecked(false);
               BothPlotsRadioButton->setAutoExclusive(true);
               JustDensityRadioButton->setAutoExclusive(false);
               JustDensityRadioButton->setChecked(false);
               JustDensityRadioButton->setAutoExclusive(true);
               return true; // stay on page
           }
      }

       if ( BothPlotsRadioButton->isChecked()){
            printBoth();
            BothPlotsRadioButton->setAutoExclusive(false);
            BothPlotsRadioButton->setChecked(false);
            BothPlotsRadioButton->setAutoExclusive(true);

            return true; // stay on page
       }
       if ( JustDensityRadioButton->isChecked()){
            printDensity();
            JustDensityRadioButton->setAutoExclusive(false);
            JustDensityRadioButton->setChecked(false);
            JustDensityRadioButton->setAutoExclusive(true);
            return true; // stay on page
       }

       if (ViewPlotsRadioButton->isChecked()){
           return true;
       }

       if(buttonOptionsTable->cellWidget(0,5)) { //|| buttonOptionsTable->cellWidget(0,5)){
       if (ComputeFailureRateButton->isChecked()){
           return true;
       }
     }

       if (ExecuteHighContributionsRadioButton->isChecked()){
           if (!setTAVAProjectName()) return false;  // bad name
                                              // unable to
                                             // create project
           formDoubleName();
           // update the project info table with the double name

           return true;
       }
       return true;
}

bool HPDVAResultsPage::deleteOneRun() {

    readRunList();

    QDir dir(homeDir.absoluteFilePath(projectName));
    QFileInfoList theFileList = dir.entryInfoList();
    QFileInfo fileInfo;
    QString fileName;

    // test the number of runs for the selected project
    // if only one run or no runs, delete everything
    // delete the project directory
    // and all the files in the directory
    // then go back to the tools page to allow a new project
    if ( theRunList.count() <= 1 ) {
        int ret = QMessageBox::warning(this, tr("Delete Project?"),
                                            tr("This project has only one run.\n"
                                               "Do you want to delete the entire project?"),                                QMessageBox::Yes | QMessageBox::No);                                 
            switch (ret) {
               case QMessageBox::Yes:
                   // Yes was clicked
                   deleteAllFiles();
                   return false;

               case QMessageBox::No:
                   return false;  // no deletion

               case QMessageBox::Cancel:
                   return false;

               default:
                   // should never be reached
                   return false;

             }  // end switch

        } else {
            // delete current run
            QString   nameFilter;
            QDir DENdir(homeDir.absoluteFilePath("DEN"));
            QDir FCNdir(homeDir.absoluteFilePath("FCN"));

            nameFilter = ".run" + theCurrentRun;
            for (int i=0; i< theFileList.size(); i++){
                fileInfo = theFileList.at(i);
                fileName = fileInfo.fileName();
                if (fileName.endsWith(nameFilter)){
                     QFile::remove(fileInfo.filePath());
                }
            }
            // and then delete from the DEN directory
            deleteCategory(DENdir, projectName + ".run" + theCurrentRun, ".den");
            deleteCategory(DENdir, projectName + "Hist.run" + theCurrentRun, ".den");
            deleteCategory(DENdir, projectName + ".run" + theCurrentRun, ".DENA");
            // and then delete from the FCN directory

            deleteCategory(FCNdir, projectName + ".run" + theCurrentRun, ".txt");

            // delete the run from the run list
            int anIndex = theRunList.indexOf(theCurrentRun);
            theRunList.removeAt(anIndex);

            int aCount = theRunList.count();
            // save run count
            QFile aFile(dir.absoluteFilePath(theRunFile));

            aFile.open(QIODevice::WriteOnly);
            QTextStream output(&aFile);

            output << aCount;
            aFile.close();

            // save the run list
            QString theList = theRunList.join(" ");
            QFile bFile(dir.absoluteFilePath(theRunListFile));

            bFile.open(QIODevice::WriteOnly);
            QTextStream outputb(&bFile);

            outputb << theList;
            bFile.close();

            // update the list of runs on the display

            reinitialize();

            readRunList();

            theCurrentRun    = theRunList.last();
            thePreviousRun   = theCurrentRun;
            runComboBox->clear();
            runComboBox->addItems(theRunList);
            for (int i = 0; i < runComboBox->count(); i++)
           {
                runComboBox->setItemData(i, QColor(Qt::red), Qt::ForegroundRole);
           }
            anIndex = runComboBox->count() - 1;
            runComboBox->setCurrentIndex(anIndex);
         //   return true;
        }  // end else
      return true;
}


QString HPDVAResultsPage::readRunNumber() {

    QDir dir(homeDir.absoluteFilePath(projectName));
    QString aRunNumber;
    QFile runFile(dir.absoluteFilePath(theRunFile));
    QString aLine;
    if ( runFile.exists() ){
        if ( runFile.open(QIODevice::ReadOnly )) {
           QTextStream input(&runFile);
           aLine = input.readLine();
           aRunNumber = aLine.remove(' ');
           runFile.close();
        }
    }
    return aRunNumber;
}

QString HPDVAResultsPage::readVariables() {
    QDir dir(homeDir.absoluteFilePath(projectName));
    QString projectRunNumber = theCurrentRun;
    QFile variables(dir.absoluteFilePath(theVariablesFile + ".run" + projectRunNumber));
    QFile top(dir.absoluteFilePath(theVariableTopFile + ".run" + projectRunNumber));
    QString aLine;
    QString theNames = "";
    QStringList topData;
    allNormal = true;
    numberVariables = 0;
    // display names of random variables
    if (variables.exists()){
        if (variables.open(QIODevice::ReadOnly))
        {
            QTextStream input(&variables);
            while ( !input.atEnd() )
            {
               aLine = input.readLine();

               theNames = theNames + aLine;
               numberVariables++;
            }
            variables.close();
       }
    }
    if (top.exists() && projectType  != "FRate" && projectType != "FRate-2"){
        if (top.open(QIODevice::ReadOnly))
        {
            QTextStream input(&top);
            while ( !input.atEnd() )
            {
               aLine = input.readLine();
               topData = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);

               allNormal = allNormal && topData[4] == "1";
            }

            top.close();
       }
    }
    return theNames;
}

bool HPDVAResultsPage::setTAVAProjectName() {
    TAVAProjectName = buttonOptionsTable->item(1,5)->text();
    //check for existance  -- should not exist and should not be
    // the original text
   return checkTAVAProject();
}

// Use the input project name to create a project directory
bool HPDVAResultsPage::checkTAVAProject() {
    QString projectDirName;
    if (TAVAProjectName == tr("< ENTER the New TAVA Project Name here >")){
        // need to enter a project name
        QMessageBox::warning(this, "", "Please ENTER a new TAVA project name !");

        return false;
    }
    QDir dir(homeDir.absoluteFilePath(TAVAProjectName));

    if (dir.exists()){
        // project name already exists, choose another name
        QMessageBox::warning(this, "", "The project name already exists, choose another name !");
        return false;
    }
    //otherwise, create a new directory with the project name
    projectDirName = homeDir.absoluteFilePath(TAVAProjectName);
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
    len++;

    dir.cd(projectDirName);
    QDir::setCurrent(projectDirName);

    return true;
}

void  HPDVAResultsPage::readRunList() {
    QString aLine;

    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile aListFile(dir.absoluteFilePath(theRunListFile));

    // if the run file exists, increment the run number and rewrite the file
    if (aListFile.exists()){
        if (aListFile.open(QIODevice::ReadOnly))
        {
         QTextStream input(&aListFile);

         aLine = input.readLine();

         theRunList = aLine.split(" ");
         aListFile.close();
        }
   }
}

void  HPDVAResultsPage::comboChange(int i){
    thePreviousRun = theCurrentRun;
    theCurrentRun = runComboBox->itemText(i);
    reinitialize();
    displayResults();
}

void  HPDVAResultsPage::resetRuns() {
    runComboBox->blockSignals(true);
    readRunList();
    theCurrentRun   = theRunList.last();
    runComboBox->clear();
    runComboBox->addItems(theRunList);
    for (int i = 0; i < runComboBox->count(); i++) {
        runComboBox->setItemData(i, QColor(Qt::red), Qt::ForegroundRole);
    }
    int anIndex = runComboBox->count() - 1;
    runComboBox->setCurrentIndex(anIndex);
    runComboBox->blockSignals(false);
}

void  HPDVAResultsPage::reinitialize() {

    QString theChoice, theResults, theScroll;

    if (projectType == "Linear"){
        theResults  = tr("<font color=red>Results for Variability Analysis      </font>");
    } else {
        theResults  = tr("<font color=red>Results      </font>");
    }

    theScroll   = QString(QChar::Nbsp) + QString(QChar::Nbsp)  + QString(QChar::Nbsp) + QString(QChar::Nbsp) +tr ("<font color=black font-weight = bold>   ( </font><font color=red font-weight = bold>   BE SURE </font><font color = black size = 1 font-weight = normal > <nbsp/>  </font><font color=black size = 1 font-weight = normal>   to </font><font color=red size = 1 font-weight = normal>   SCROLL </font><font color=black size = 1 font-weight = normal >to see complete text results </font><font color=black font-weight = bold>   ) </font>");

    if (HPDVAToolsPagePtr->getProjectState() == HPDVAToolsPagePtr->testNewState() ||
        HPDVAToolsPagePtr->getProjectState() == HPDVAToolsPagePtr->testrerunState()){
        projectName = HPDVAToolsPagePtr->getVAprojectName();
    }
    if (HPDVAToolsPagePtr->getProjectState() == HPDVAToolsPagePtr->testOldState()||
        HPDVAToolsPagePtr->getSensitBeforeState()  ){
        projectName = HPDVAOldProjectPagePtr->getVAprojectName();
    }
    if ( HPDVAToolsPagePtr->getSensitBeforeState() ){
        projectType = "Sensit";
    }else{
        projectType  = HPDVAToolsPagePtr->getVAtoolsName() ;
    }

    if ( projectType  == "FRate"   || projectType == "Sensit" || projectType  == "MMT" || projectType  == "TAVA" ||
         projectType  == "FRate-2" ||   projectType == "Linz" || projectType == "Linear"){

        theVariableNames = readVariables();

        if ( doubleName == "" ) {
           projectInfoTable->item(0, 4)->setText(projectName);
        } else {
           projectInfoTable->item(0, 4)->setText(doubleName);
        }

        projectInfoTable->item(1, 4)->setText(theVariableNames);

        projectInfoTable->resizeColumnsToContents();

        // No choice of View Plots in the title if a FRate or FRate-2 or Sensit or Linear  project
        if ( projectType  == "FRate"   || projectType == "Sensit" ||
             projectType  == "FRate-2" || projectType == "Linear" ) {
            theChoice = " ";
            if (projectType == "Linear"){  // for linear failure rate in column 5
               if (!buttonOptionsTable->cellWidget(0,5)){
                     buttonOptionsTable->setCellWidget(0,5, ComputeFailureRateButton);
               }
            }
            if (projectType == "Linz"){  // for Linz failure rate in column 5
               if (!buttonOptionsTable->cellWidget(0,5)){
                          buttonOptionsTable->setCellWidget(0,5, ComputeFailureRateButton);
               }
            }

        } else {

           if (projectType == "Linz") {
               // read top file to get the allNormal value
               readVariables();
          //     if(allNormal){ // allow computation of failure rate
                                // for linz allnormal and not all normal
                // just the cum plot
          //     theChoice   = QString(QChar::Nbsp) + QString(QChar::Nbsp)  + QString(QChar::Nbsp) + QString(QChar::Nbsp) +tr ("<font color = black size = 1 >    (  </font><font color=red size = 1 >CHOOSE View Cum Plot </font><font color=black size = 1 >to see the cumulative density plot  ) </font>");

               if (!buttonOptionsTable->cellWidget(0,5)){
                    buttonOptionsTable->setCellWidget(0,5, ComputeFailureRateButton);
               }
           }
        }
        buttonOptionsTable->resizeColumnsToContents();
        if (projectType == "Linz") {
            int aSize = buttonOptionsTable->columnWidth(1);
            buttonOptionsTable->setColumnWidth(2,aSize);
        }
        if (projectType == "Linear") {
            int aSize = 150;
            buttonOptionsTable->setColumnWidth(1,aSize);
        }

        if (FileNameColumn != 0) {
           int aSize = 210;
            buttonOptionsTable->setColumnWidth(FileNameColumn,aSize);
        }

        setTitle( theResults + theScroll + theChoice);
        displayResults();
    }
}

bool HPDVAResultsPage::isFixedPitch(const QFont & font) {
    const QFontInfo fi(font);
   // qDebug() << fi.family() << fi.fixedPitch();
    return fi.fixedPitch();
}

QFont HPDVAResultsPage::getMonospaceFont() {
    QFont font("monospace");
    if (isFixedPitch(font)) return font;
    font.setStyleHint(QFont::Monospace);
    if (isFixedPitch(font)) return font;
    font.setStyleHint(QFont::TypeWriter);
    if (isFixedPitch(font)) return font;
    font.setFamily("courier");
    if (isFixedPitch(font)) return font;
    return font;
}

void  HPDVAResultsPage::readOptionFile() {
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile aFile(dir.absoluteFilePath(theOptionFile));
    zType = "1";  // default
    if (aFile.exists()){  // The file with the option information

       if (aFile.open(QIODevice::ReadOnly)){
           QTextStream input(&aFile);

           zType = input.readLine();
       }
    } 
 }

QString  HPDVAResultsPage::readMMTOptionFile() {
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile aFile(dir.absoluteFilePath(theMMTOptionFile));
    theMMTOption = "1";  // default
    if (aFile.exists()){  // The file with the option information

       if (aFile.open(QIODevice::ReadOnly)){
           QTextStream input(&aFile);

            theMMTOption = input.readLine();
       }
    }
    return theMMTOption;
 }

QString HPDVAResultsPage::readMMTSamples() {
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile aFile(dir.absoluteFilePath(MMTNumfile));
    QString number = "1000";  // default
    if (aFile.exists()){  // The file with the option information

       if (aFile.open(QIODevice::ReadOnly)){
           QTextStream input(&aFile);

           number = input.readLine();
       }
    }
    return number;
}

QString HPDVAResultsPage::nameOfSavedFile() {
    QDir dir( homeDir.absoluteFilePath( projectName ));
    QFile aFile( dir.absoluteFilePath( theSavedFile  + ".run" + theCurrentRun ));
    QString theName = "";
    if ( aFile.open( QIODevice::ReadOnly )) {
        QTextStream input( &aFile );
        theName = input.readLine();
        aFile.close();
    }
    return theName;
}

QString HPDVAResultsPage::LinzNote() {
    QString theNote = "<br><br>NOTE : ";
    if (allNormal){
        theNote = theNote + "Computed distribution is Normal; </p> <p align=\"left\" style=\" font-size:11pt;  \" > &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp; Goodness of Approximation depends on linearizability  ";
    }
    return theNote;
}

QString HPDVAResultsPage::LinearNote() {
    QString theNote = "<br><br>NOTE : ";

    theNote = theNote + "Tool is for Designers (i.e. coefficents all = 1 in equation). </p> <p align=\"left\" style=\" font-size:11pt;  \" > &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp; And valid if all Inputs are Normal.  ";

    return theNote;
}

QString HPDVAResultsPage::LinearCalculated() {
    QString theCalculated = "<br><br>CALCULATED : ";
    theCalculated = theCalculated + "Corresponding zmin, zmax, sigma for different Cpks </p> <p align=\"left\" style=\" font-size:11pt;  \" > &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp; of what vendor would deliver. (Also, if Worst Case values were used.)";
    return theCalculated;
}

QString HPDVAResultsPage::LinzCalculated() {
    QString theCalculated = "<br><br>CALCULATED : ";
    if (allNormal){
        theCalculated = theCalculated + "Resulting Tolerances/Variability bounds; Sensitivities; </p> <p align=\"left\" style=\" font-size:11pt;  \" > &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp; Cumulative Distribution; (optional) Failure Rate";
    } else {
        theCalculated = theCalculated + "Resulting Tolerances/Variability bounds; Sensitivities; </p> <p align=\"left\" style=\" font-size:11pt;  \" > &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp; Density and Cumulative Distributions";
    }
    return theCalculated;
}

QString HPDVAResultsPage::printFailureRate() {
    QString thePage;
    int     anIndex;
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile aFile(dir.absoluteFilePath(FailureZStringFile));
    QFile bFile(dir.absoluteFilePath(theLinAnsFile));
    QString aLines, bLines;

    thePage =           "                     Failure Rate Analysis \n";
    thePage = thePage + "                     --------------------- \n \n \n";
    thePage = thePage + "    Failure criterion                         Failure Rate \n";
    thePage = thePage + "    -----------------                         ------------  \n \n";

    if (aFile.open(QIODevice::ReadOnly)  )
    {
       QTextStream input(&aFile);
       aLines =  input.readAll();
       aFile.close();
    }

    thePage = thePage + "       " + aLines;

    if (bFile.open(QIODevice::ReadOnly)  )
    {
       QTextStream input(&bFile);
       bLines =  input.readAll();
       bFile.close();
    }
    anIndex = bLines.indexOf("z");
    if (anIndex != -1){
        bLines.remove (0, anIndex + 14);  // should compute size
    }
    thePage = thePage + bLines;
    return thePage;
 }

void  HPDVAResultsPage::createLinearOptionsArea() {
    linearOptions = new QTextEdit();
}

void  HPDVAResultsPage::fillLinearOptionsArea() {
    QString linearOptionsText;
    linearOptionsText = QString("<small><p> &nbsp; </p></small> <p> <font color=red>&nbsp; &nbsp; &nbsp; &nbsp; &nbsp; There are options for computing Variability Results for different")
                      + QString(" Cpks and for Failure Rates.</font></p>");
    linearOptions->setReadOnly(false);
    linearOptions->setHtml(linearOptionsText);
    linearOptions->setMaximumHeight(40);
    linearOptions->moveCursor(QTextCursor::Down);
    linearOptions->setReadOnly(true);
}

// when Sensit is followed by TAVA that uses the Sensit project
// need to display both project names
void  HPDVAResultsPage::formDoubleName() {
    doubleName = projectName + "/" + TAVAProjectName;
    projectInfoTable->item(0, 4)->setText(doubleName);
    // write in the sensit project a HighContrib byte
    writeSingleLineFile(theHighContribFile, "High", projectName);
    writeSingleLineFile(theHighContribFile, "High", TAVAProjectName);
}

void HPDVAResultsPage::analysisShown() {
     aCount++;
     QChar Pi = QChar (0x03C0);
     if (HPDVAToolsPagePtr->getSensitBeforeState()){
         projectType = "Sensit";
         newEdit = false;  // do not show request for angle
     } else {
     QString msgBoxText = "Are there any N-U RVs (angles with <font color=red>2" + QString(Pi) + " range</font> of Var.)?";
     if ( projectType == "Sensit" || projectType == "TAVA" || projectType == "Linz" ||
        ( projectType == "MMT" && theMMTOption == "1" ) ) {

         if (HPDVAToolsPagePtr->getProjectState() == HPDVAToolsPagePtr->testNewState() ||
             HPDVAToolsPagePtr->getProjectState() == HPDVAToolsPagePtr->testrerunState()){
          QMessageBox msgBox;
         //non-unique should be red
        // msgBox.setText("Are there RVs that are angles with <font color=red>non-unique </font>distributions?");
        //  msgBox.setText("Are there RVs that are angles with a <font color=red>2pi range </of Variability?");
             msgBox.setText(msgBoxText);
         msgBox.setStandardButtons(QMessageBox::Yes | QMessageBox::No );
         msgBox.setDefaultButton(QMessageBox::No);
         int ret = msgBox.exec();
         if (ret == QMessageBox::Yes){
             HPDVAVariableDialog varDialog(this);
             ret = varDialog.exec();
             newEdit = false;
             displayResults();  // redisplay
         }

      } else {

      //       displayOneAns();  // old project, show previous results if any in nextid
      }
  }
     newEdit = false;
  }
}

void HPDVAResultsPage::resetButtons() {
    QList<QWizard::WizardButton> buttonlayout;
    buttonlayout << QWizard::Stretch
                 << QWizard::NextButton << QWizard::CancelButton ;
    wizard()->setButtonLayout(buttonlayout);
    setButtonText(QWizard::CancelButton, "Exit");
}

void HPDVAResultsPage::readinCAFile() {
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile cFile( dir.absoluteFilePath( CASimpleFile   + ".run" + theCurrentRun));
    QString aLine;
    QStringList aSplit;
    CANames.clear();
    CAContribs.clear();
    CASingleSpreads.clear();
    if (cFile.open(QIODevice::ReadOnly)  )
    {
       QTextStream input(&cFile);
       while (!input.atEnd()){
         aLine =  input.readLine();
         aSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
         CANames << aSplit[0];
         CAContribs << aSplit[1];
         if (aSplit.size() > 2){
           CASingleSpreads << aSplit[2];
         } else {
           CASingleSpreads << "NA";
         }
       }
       cFile.close();
    }
}

void HPDVAResultsPage::readinCrossFile() {
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile cFile( dir.absoluteFilePath( theSimpleCrossFile   + ".run" + theCurrentRun));
    QString aLine;
    QStringList aSplit;
    CAFactorA.clear();
    CACross.clear();
    CACount.clear();
    if (cFile.open(QIODevice::ReadOnly)  )
    {
       QTextStream input(&cFile);
       while (!input.atEnd()){
         aLine =  input.readLine();
         if (aLine.size() > 0){
         aSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
         CAFactorA << aSplit[0];
         CACross << aSplit[1];
         CACount << aSplit[2];
         }
       }
       cFile.close();
    }
}

void HPDVAResultsPage::preparePrintLines() {
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile cFile(dir.absoluteFilePath( CAPrintFile ));
    QFile runFile(dir.absoluteFilePath(CAPrintFile +".run" + theCurrentRun));
    QString runFileName = CAPrintFile + ".run" + theCurrentRun;

    QString aLine;
    QString newTitle;
    QString otherNewTitle;
    QString addedTitle;
    QString correctedCrossTitle;
    QString anotherShowingTitle;
    QString crossTitle;
    QString fortyBlanks;
    QString twentyBlanks;
    QString fifteenBlanks;
    QString fortyHyphens;
    QString blanks;
    int     len;
    int     noBlanks;
    QString theBlanks;
    fortyBlanks     = "                                        ";
    twentyBlanks    = "                    ";
    fifteenBlanks   = "               ";
    correctedCrossTitle = "Corrected Spreads due to CROSSED TERMS of Factors";
    anotherShowingTitle = "(showing only significant terms)";
    otherNewTitle = "Corrected Spreads due to SINGLE Factors";
    newTitle      = "Corrected CA due to Non-Unique Dists.";
    addedTitle    = "%Contrb";
    crossTitle    = "Factors                 Spread          Count";
    fortyHyphens  = "---------------------------------------------";

    if (cFile.open(QIODevice::WriteOnly)) {
         QTextStream output(&cFile);
         aLine = "   " + newTitle + "\n";
         output << aLine;
         aLine = fifteenBlanks  + addedTitle + "\n\n";
         output << aLine;
         aLine =  fortyHyphens + "\n";
         output << aLine;
         for (int i = 0; i < CANames.size(); i++){
             noBlanks = 5 - CAContribs[i].size();
             theBlanks =  theBlanks.fill(' ', noBlanks);
             aLine =  fifteenBlanks + theBlanks  + CAContribs[i] + "\n\n";
             output << aLine;
         }
         aLine = fortyHyphens + "\n\n";
         output << aLine;
         aLine =  "   " + otherNewTitle + "\n";
         output << aLine;

         aLine = fortyHyphens + "\n";
         output << aLine;
         for (int i = 0; i < CANames.size(); i++){
             blanks = " ";
             for (int j = 1; j < 10 - CANames[i].size(); j++){
                 blanks = blanks + " ";
             }
             aLine =  "          " +CANames[i] + blanks +
                     "          " + CASingleSpreads[i] + "\n";
             output << aLine;
         }
         aLine = "\n";
         output << aLine;
         //Corrected Cross spreads
         aLine =   correctedCrossTitle + "\n";
         output << aLine;
         aLine =  "          " + anotherShowingTitle + "\n";
         output << aLine;
         aLine = fortyHyphens + "\n";
         output << aLine;
         aLine =  crossTitle + "\n";
         output << aLine;
         aLine = fortyHyphens + "\n";

         output << aLine;
         for (int i = 0; i < CAFactorA.size(); i++){
             noBlanks = 23 - CAFactorA[i].size();// + CAFactorB[i].size();
             theBlanks =  theBlanks.fill(' ', noBlanks);
             aLine = CAFactorA[i] + theBlanks +
                     CACross[i] + "          " +
                     CACount[i] + "\n";
             output << aLine;
         }
    }
    cFile.close();
    if (runFile.exists()){
        runFile.remove();
    }
    len = QFile::copy(CAPrintFile,runFileName);
    //    len = runFile.copy(runFileName, CAPrintFile);

    len++;
}

void HPDVAResultsPage::getSensitOption() {
// set the SensitOption value
// according to the contents of Sensit.opt
   QDir dir(homeDir.absoluteFilePath(projectName));
   QFile opt(dir.absoluteFilePath(SensitOptFile));
   QString aLine;
   if (opt.exists() && opt.open(QIODevice::ReadOnly) ) {
       QTextStream input(&opt);
       aLine = input.readLine();
       SensitOption = aLine;
   }
}

QString HPDVAResultsPage::printToDate() {
    // Generate the HTML for the cover page down to the date
    QDir dir(homeDir.absoluteFilePath(projectName));
    QString aFileName = dir.absoluteFilePath(theAnsFile + ".run" + theCurrentRun);

    QString toolName     = HPDVAToolsPagePtr->getVAtoolsName();
    QFileInfo theAnsInfo = QFileInfo(aFileName);
    QDateTime theDateInfo = theAnsInfo.lastModified();
    QString lines;

    if ( zType == "1"){
        lines =  tr("z given by a functional representation ");
    }
    if ( zType == "2"){
        lines = tr("z expressed in terms of a Fortran function subprogram or a mix of functions and subprograms ");
    }
    if ( zType == "3"){
        lines =   tr("z given by a datafile of z values ");
    }

    QString p1 =
      "<!DOCTYPE HTML PUBLIC \"-//W3C//DTD HTML 4.0//EN\" \"http://www.w3.org/TR/REC-html40/strict.dtd\">";
    QString p2 =    "\n<html><head><meta name=\"qrichtext\" content=\"1\" /></head><body align=\"left\" style=\" font-family:'Mono'; font-size:9pt; font-weight:400; font-style:normal;\">";

    QString p3 =
      "<p align=\"center\" style=\" font-size:14pt; font-family:'Sans'; margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\">";
    QString p4 = "HPD_VA Report";
    QString p5 = "<p align=\"center\" style=\" font-size:10pt; font-family:'Sans'; \">";
    QString p6 = tr("Project Name: ") + projectName;
    QString p7 =  "</p>";
    QString p8 = "<p align=\"center\" style=\" font-size:10pt; font-family:'Sans'; \">";
    QString p9 = tr("Run: ") + theCurrentRun;
    QString p10 = "</p>";
    QString p11a = "<p align=\"center\" style=\" font-size:10pt; font-family:'Sans'; \">";
    QString p11 = tr("Tool: ") + toolName + "</p>";
    QString p12 = tr("<p align=\"center\" style=\" font-size:10pt; font-family:'Sans'; \">Date: ") + theDateInfo.toString("ddd MMMM d, yyyy hh:mm:ss</p>");
    QString p13 =  "<p align=\"left\" style=\" font-size:10pt;\">" + lines + "</p>";

    return (p1+p2+p3+p4+p5+p6+p7+p8+p9+p10+p11a+p11+p12+p13);
}

bool HPDVAResultsPage::myPrintDialog() {
    int ret;
    ExecuteHighContribUnSelected();
    QPrintDialog *dialog = new QPrintDialog(theOtherPrinter, HPDVAResultsPagePtr);
    dialog->setWindowTitle(tr("Print Analysis Results"));

    ret = dialog->exec();
    theOtherPrinter = dialog->printer();

    return (ret == QDialog::Accepted);
}

void HPDVAResultsPage::otherPrinter(){
    fileSelected = false;
    ExecuteHighContribUnSelected();

    if (myPrintDialog()){
        // do not choose when Linz or Linear
        thePrinter= theOtherPrinter;
        if (projectType == "Linz" || projectType == "Linear") return;
        // ok, now go display choice dialog
        defaultPrintDialog();
    } else {
        // printer problem
    }
}

bool HPDVAResultsPage::defaultPrintDialog() {
    bool result;

    // when failure rate, do not use the printer dialog
    if (projectType == "FRate" || projectType == "FRate-2"){
        printFRate();
        result = true;
    }else{
      HPDVAPrinterDialog printerDialog(this,"Low",fileSelected,thePrinter);
      printerDialog.setWindowTitle(tr("Print Options"));
      result = printerDialog.exec();
    }
    return result;
}

void HPDVAResultsPage::myDefaultPrinter() {
    // bool aResult = false;
    QPrinterInfo myPrinterInfo = QPrinterInfo::defaultPrinter();
    thePrinter = new QPrinter(myPrinterInfo);
    fileSelected = false;
    // These projects print full report
    if (projectType == "Linz" || projectType == "Linear" || projectType =="Sensit") return;  // only set the printer

    defaultPrintDialog();
}

QString HPDVAResultsPage::getScrFile(QString aProject, QString aRun) {
    QDir dir(homeDir.absoluteFilePath(aProject));
    QFile Ans(dir.absoluteFilePath("R000.scr.run" + aRun)) ;
    QString aAll;
    QString results;

    results = "";
    if (Ans.exists()){  // The file with the result
         if (Ans.open(QIODevice::ReadOnly)){
             QTextStream input(&Ans);

             aAll = input.readAll();
             results = results + aAll;

             Ans.close();
         }
    }
    return results;
}

QString HPDVAResultsPage::getResults(QString aProject, QString aRun) {
    QDir dir(homeDir.absoluteFilePath(aProject));
    QFile Ans(dir.absoluteFilePath("R000.ans.run" + aRun)) ;
    QString aAll;
    QString results;

    results = "";
    if (Ans.exists()){  // The file with the result
         if (Ans.open(QIODevice::ReadOnly)){
             QTextStream input(&Ans);
             aAll = input.readAll();
             results = results + aAll;

             Ans.close();
         }
    }
    return results;
}

void HPDVAResultsPage::PrintToFileSelected() {
    fileSelected = true;
    theSelectedFile = buttonOptionsTable->item(FileNameRow,FileNameColumn)->text();

    QPrinterInfo myPrinterInfo = QPrinterInfo::defaultPrinter();
    thePrinter = new QPrinter(myPrinterInfo);
    // make a folder for the report files in HPDReports
    QString myPath = QDir::homePath() + "/HPDReports/" + theSelectedFile;
    QString userPath = "Home/HPDReports" ;
    // make a folder for the report files in HPDReports
    QString aPath = "HPDReports/" + theSelectedFile;
    QDir myDir = homeDir;
    myDir.QDir::mkdir(aPath);  // creates the folder
    // sends Results.pdf to HPDReports
    thePrinter->setOutputFormat(QPrinter::PdfFormat);
    thePrinter->setOutputFileName(myPath + "/5_Results.pdf");

    if(projectType == "Sensit")
           printSensit();
    if (projectType == "FRate" || projectType == "FRate-2")
           printFRate();
    if (projectType == "TAVA" )
           printTAVA();
    if (projectType == "MMT")
           printMMT();
    if (projectType == "Linz")
           printLinz();
    if (projectType == "Linear")
           printLinear();
    QMessageBox::information(this, tr("Print to Folder"),
                                   tr("Your report is located in  %1.").arg(userPath));
    // remove file name

    ExecuteHighContribUnSelected();
}

void HPDVAResultsPage::printFRate() {
    // first generate the html down to the date
    QString p14 =  printToDate() + "<p> </p><p align=\"left\" style=\" font-size:9pt;\">" + PrintResults->toHtml()+ "</p>";
    QString pend =
        "</body></html>";
    QTextEdit *theHeader;
    QString Total =
            p14+
            pend;

    theHeader = new QTextEdit(Total);
    thePrinter->setOrientation(QPrinter::Portrait);
    thePrinter->setPageMargins(0.0,0.0,0.0,0.0,QPrinter::Inch);
    thePrinter->setFullPage(true);
    if (fileSelected){
        QString aPath;
        aPath = QDir::homePath() + "/HPDReports/";
    //    QDir aDir (aPath);
        // if directory does not exist, it will be created in  printToFile()
   //     aDir.mkdir(theSelectedFile);
        aPath = QDir::homePath() + "/HPDReports/" + theSelectedFile;

        // sends Cover.pdf to HPDReports
        thePrinter->setOutputFormat(QPrinter::PdfFormat);
        thePrinter->setOutputFileName(aPath + "/1_Cover_Input.pdf");
        theHeader->print(thePrinter);
    }else{
        QString aPrinter = thePrinter->printerName();
            QString thePath = QDir::homePath() + "/" + projectName + "/";
   //     aPath = QDir::homePath() + projectName;

        thePrinter->setOutputFormat(QPrinter::PdfFormat);
        thePrinter->setOutputFileName(thePath + "1_Cover_Input.pdf");
        theHeader->print(thePrinter);
        unixPrint(aPrinter, "1_Cover_Input.pdf");

    }

    //theHeader->print(thePrinter);
}

void HPDVAResultsPage::printSensit() {
    HPDVAPrinterDialog *myPrinterDialog;
    myPrinterDialog = new HPDVAPrinterDialog(this,"Low",fileSelected,thePrinter);
    myPrinterDialog->printCoverReport();
    myPrinterDialog->printCAReport();
    myPrinterDialog->printSensitResultsReport();
}

void HPDVAResultsPage::printTAVA() {
    HPDVAPrinterDialog *myPrinterDialog;
    myPrinterDialog = new HPDVAPrinterDialog(this,"Low",fileSelected,thePrinter);
    myPrinterDialog->printCoverReport();
    myPrinterDialog->printCAReport();
    myPrinterDialog->printSensitResultsReport();
    myPrinterDialog->printResultWithPlotsReport();
}

void HPDVAResultsPage::printMMT() {
    HPDVAPrinterDialog *myPrinterDialog;
    myPrinterDialog = new HPDVAPrinterDialog(this,"Low",fileSelected,thePrinter);
    myPrinterDialog->printCoverReport();
//    myPrinterDialog->printCAReport();
    if (theMMTOption != "2"){
        myPrinterDialog->printCAReport();
        myPrinterDialog->printSensitResultsReport();
    }
    myPrinterDialog->printResultWithPlotsReport();
}

void HPDVAResultsPage::printLinz() {
    HPDVAPrinterDialog *myPrinterDialog;
    myPrinterDialog = new HPDVAPrinterDialog(this,"Low",fileSelected,thePrinter);
    myPrinterDialog->printCoverReport();
    myPrinterDialog->printCAReport();
    myPrinterDialog->printLinzResultsReport();
}
/*
void HPDVAResultsPage::printFRate() {
    HPDVAPrinterDialog *myPrinterDialog;
    myPrinterDialog = new HPDVAPrinterDialog(this,"Low",fileSelected,thePrinter);
    myPrinterDialog->printCoverReport();
}
*/

void HPDVAResultsPage::printLinear() {
    HPDVAPrinterDialog *myPrinterDialog;
    myPrinterDialog = new HPDVAPrinterDialog(this,"Low",fileSelected,thePrinter);
    myPrinterDialog->printCoverReport();
    myPrinterDialog->printCAReport();
    myPrinterDialog->printLinearResultsReport();
}

void HPDVAResultsPage::PrintToFileButtonSelected(bool b) {
    QTableWidgetItem *aLabel;

    aLabel = new QTableWidgetItem(tr("< ENTER the Folder Name >"));

    if (b){
        // and the line edit appears only when the button
        // is selected
        aLabel->setTextColor(Qt::red);
        aLabel->setBackgroundColor(Qt::cyan);

        buttonOptionsTable->setItem(FileNameRow,FileNameColumn, aLabel);      // row 3, col 5
        buttonOptionsTable->setColumnHidden(FileNameColumn,false);
        buttonOptionsTable->resizeColumnsToContents();
        if (FileNameColumn != 0){
           int aSize = 210;
            buttonOptionsTable->setColumnWidth(FileNameColumn,aSize);
        }
        if (projectType == "Linear"){
            int aSize = 150;
            buttonOptionsTable->setColumnWidth(1,aSize);
        }

    } else {
        // on unselect, remove the line edit
        aLabel->setTextColor(Qt::black);
        aLabel->setBackgroundColor(Qt::white);
    }
}

void  HPDVAResultsPage::setRunNumber() {
  //  QDir homeDir = QDir::homePath();
    QString aLine;
    QStringList theRunList;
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

         int aNum = theRunList.last().toInt();
         aNum++;  // the next number
         thePreviousRun = theCurrentRun;
         theCurrentRun = QString::number(aNum);
         aLine = aLine + " " + theCurrentRun;
         theCount = theRunList.count() + 1;
        }
    } else{
        aLine = "1" ;
        theCurrentRun = "1";
        thePreviousRun = "1";
        theCount = 1;
    // if the run file does not exist set the run number to 1 and write the file

    }
    writeSingleLineFile(theRunListFile, aLine, projectName);

    //  rewrite the file with the count of runs

    writeSingleLineFile(theRunFile, QString::number(theCount), projectName);
}

void HPDVAResultsPage::writeSingleLineFile( QString fileName, QString theData, QString project ) {
    bool opensOK;
    // write to the file in the project, storing theData in the file
    QDir dir( homeDir.absoluteFilePath( project ));
    QFile aFile( dir.absoluteFilePath( fileName ));
    opensOK = aFile.open( QIODevice::WriteOnly );
    if ( opensOK ) {
       QTextStream output( &aFile );
       output << theData;
     }
     aFile.close();
}

bool HPDVAResultsPage::testReportExists(){
    // check if folder for the report files in HPDReports
    // if directory exists, return false
    // if directory does not exist create it and return true
    QString myPath = QDir::homePath() + "/HPDReports/" + theSelectedFile;
    QString errorText = " Name exists already \n Must give another name.";
    QString userPath = "Home/HPDReports" ;
    QFile testFile(myPath);
    bool returnValue = false;
    if (testFile.exists()){
        // do not create folder, send message to user
        QMessageBox msgBox;

       msgBox.setText(errorText);
       msgBox.setStandardButtons( QMessageBox::Ok );

       msgBox.exec();
       returnValue = false;
    } else {
       // make a folder for the report files in HPDReports and generate the report
       returnValue = true;
       PrintToFileSelected();
    }
    return returnValue;
}

void HPDVAResultsPage::unixPrint(QString aPrinterName, QString aName){
// print the file named in aName to  printer named in aPrinterName

    QString aCommand;
    char command[256];

    QByteArray ba;
    const char * str;

    QString theName = homeDir.absoluteFilePath(projectName);
    QDir::setCurrent(theName);
    QString cdCmd = "cd " + theName;
    QString theScriptName = "tempscript.sh";

    QFile scriptFile(theScriptName);
    QString aLine;
    QString theCommand;

    if (scriptFile.open(QIODevice::WriteOnly)) {
      QTextStream output(&scriptFile);

      theCommand =  "#! /bin/tcsh ";
      aLine = theCommand + "\n";
      output<< aLine;

      aLine = cdCmd + "\n";

      output << aLine;

      aLine = "lp -o fit-to-page -d " +aPrinterName + " " + aName + "\n";
      output << aLine;

      scriptFile.close();
    }

    aCommand = "/bin/chmod 777 " + theScriptName;
    ba = aCommand.toLatin1();
    str = ba.data();

    sprintf(command, "%s", str);

    system(command);
    aCommand = theName +"/tempscript.sh";
    ba = aCommand.toLatin1();
    str = ba.data();

    sprintf(command, "%s", str);
    system(command);
}

// Deletes a project -- the directory and all files in the directory
void HPDVAResultsPage::deleteAllFiles() {
    if (projectName != nullptr){
        QDir dir(homeDir.absoluteFilePath(projectName));
        QDir DENdir(homeDir.absoluteFilePath("DEN"));
        QDir FCNdir(homeDir.absoluteFilePath("FCN"));

        // files in DEN directory with the currentProjectName.run or currentProjectNameHist.run
        // ending in .den or .DENA
        deleteCategory(DENdir, projectName +  ".run", ".den");
        deleteCategory(DENdir, projectName +  ".run", ".DENA");
        deleteCategory(DENdir, projectName +  "Hist.run", ".den");
       // files in FCN directory with the currentProjectName.run  at the start and
       // ending in .txt
       deleteCategory(FCNdir, projectName + ".run",".txt" );

        // Delete files in project, then project directory

        deleteCategory(dir,"","");

        dir.rmdir(dir.absolutePath());
    }
    // otherwise message to user that no project selected?
    // update the project display
}

// Deletes project files in specified directory with names beginning with
// the string in aStart and ending with the string in anEnd
void HPDVAResultsPage::deleteCategory(QDir aDir, QString aStart, QString anEnd) {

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
