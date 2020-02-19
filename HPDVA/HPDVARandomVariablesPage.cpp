// copyright 2019 Variability Associates

#include <QtGui>
#include "VariabilityWizard.h"
#include "HPDVA/HPDVAToolsPage.h"
#include "HPDVA/HPDVARandomVariablesPage.h"
#include "HPDVA/HPDVAOldProjectPage.h"
#include "HPDVA/HPDVAConstraintVariablesPage.h"
#include "HPDVA/HPDVAResultsPage.h"
#include "HPDVA/HPDVADensityDialog.h"
#include "HPDVA/FilesDialog.h"

extern HPDVAToolsPage * HPDVAToolsPagePtr;
extern HPDVARandomVariablesPage *HPDVARandomVariablesPagePtr;
extern HPDVAOldProjectPage *HPDVAOldProjectPagePtr;
extern HPDVAConstraintVariablesPage *HPDVAConstraintVariablesPagePtr;
extern HPDVAResultsPage *HPDVAResultsPagePtr;

HPDVARandomVariablesPage::HPDVARandomVariablesPage(QWidget *parent)
    : QWizardPage(parent)
{
    homeDir = QDir::homePath();
    MaxNumberVariables = 50;
    TavaMaxNumber = 9;
    MMTMaxNumber = 30;
    SensitMaxNumber = 30;
    FRateMaxNumber = 9;
    LinzMaxNumber = 50;
    dRssMaxNumber = 30;
    LinearMaxNumber = 50;
    NumberVariables = 2;
    editMode = false;
    typeNames << tr(" Normal")    << tr(" Uniform") << tr(" Exponential ")
              <<  tr("*Datafile") << tr("*Any other function");
    typesNoSpace  << tr("Normal") << tr("Uniform") << tr("Exponential")
                  <<  tr("Data")  << tr("Function");
    typeDescriptions << tr("     Mean & Sigma")
                     << tr("     Minimum & Maximum")
                     << tr("     Mean & Sigma (i.e. we allow mean shift)")
                     << tr("     Datafile name (the file must be in your DEN directory)")
                     << tr("     Minimum & Maximum...  Several choices are offered; if \"Custom Design Function\" is chosen, your will enter it after clicking Next.");

    parameter1Labels << tr("Mean =")  << tr("Minimum =") << tr("Mean =") << tr("File =") << tr("Minimum =  ");
    parameter2Labels << tr("Sigma =") << tr("Maximum =") << tr("Sigma =") << tr("     ") << tr("Maximum =  ");
    // the defaults
    parameter1Defaults << tr("1.0") << tr("0.0") << tr("1.0") << tr("<ENTER the filename>") << tr("0.0");
    parameter2Defaults << tr("0.1") << tr("1.0") << tr("0.1") << tr(" " )         << tr("1.0");
    theRunFile             = "R000.run";   // has the number of runs
    theRunListFile         = "R000.runs";  // has the list of runs

    theVariableFile        =  "R000.top";     // file for random variable data
    anotherVariableFile    = "R000.ntop";  // same as theVariableFile except when there
                                        // are type 5 density distributions
    yetAnotherVariableFile = "R000.ntp"; // same as theVariableFile except for spaces
                                     // instead of commas
    theDataFile            = "R000.dat";   // file for random variables, reorganized
                                     // for Fortran programs
    theDensityNameFile     = "R000.rvn"; // file with names of random variables
                                     // that have a function definition
                                     // for their density
    theExternalNameFile    = "R000.var"; // file with a list of the random variables
                                      // using the external names, one name per line
    theInternalVariableNames << "x01" << "x02" << "x03" << "x04" << "x05" << "x06" << "x07" << "x08" << "x09" << "x10"
                             << "x11" << "x12" << "x13" << "x14" << "x15" << "x16" << "x17" << "x18" << "x19" << "x20"
                             << "x21" << "x22" << "x23" << "x24" << "x25" << "x26" << "x27" << "x28" << "x29" << "x30"
                             << "x31" << "x32" << "x33" << "x34" << "x35" << "x36" << "x37" << "x38" << "x39" << "x40"
                             << "x41" << "x42" << "x43" << "x44" << "x45" << "x46" << "x47" << "x48" << "x49" << "x50"
                             ;

    // Number of integrations specified for up to 9 Random Variables
    // Need to segment for more

    IntegrationNumbers << "29" <<  "29" <<  "29" << "29" << "25" << "23" <<  "17" <<  "13" <<  "9" ;

    FRateIntegrationNumbers << "29" <<  "29" <<  "29" << "29" << "25" << "23" <<  "17" <<  "13" <<  "11" ;
    for ( int i = 0; i < MaxNumberVariables; i++ ){
        theVariableTypes << typeNames[0];
        theVariableNames << " ";
        theVariableParameter1 << " ";
        theVariableParameter2 << " ";
        theVariableTypeInts << 0;
        theDataFileNames << " ";
    }

    densityPageNext     = false;
    constraintsPageNext = false;
    outputsPageNext     = false;
    theMasterFileName   = "";
    SegmentationLevels  = "1";
}

void HPDVARandomVariablesPage::initializePage() {
    createNumberVariablesSpinBox();
    createSegmentationLevelsSpinBox();
    createProjectInfoTable();
    createVariablesTable();
    createWindowTitleArea();
    createTypesTable();
    defineLayout();

    projectType = HPDVAToolsPagePtr->getVAtoolsName() ;
    if (HPDVAToolsPagePtr->getProjectState() == HPDVAToolsPagePtr->testNewState() ||
        HPDVAToolsPagePtr->getProjectState() == HPDVAToolsPagePtr->testrerunState()){
        projectName = HPDVAToolsPagePtr->getVAprojectName();
        // set the run number in a file
        setRunNumber();  // set the run number in a file
     }
     if (HPDVAToolsPagePtr->getProjectState() == HPDVAToolsPagePtr->testOldState() ){
        projectName = HPDVAOldProjectPagePtr->getVAprojectName();
        setOldRunNumber(); //set the run number
     }

     initProjectInfoTable();

     if ( HPDVAToolsPagePtr->getProjectState() == HPDVAToolsPagePtr->testNewState())
      { fillVariablesTable(); }

     if ( HPDVAToolsPagePtr->getProjectState() == HPDVAToolsPagePtr->testrerunState())
      { importAndDisplayOldProject(); }

     if ( HPDVAToolsPagePtr->getProjectState() == HPDVAToolsPagePtr->testOldState())
      { importAndDisplayOldProject(); }

     fillWindowTitleArea(); //static
     fillTypesTable();      //static
}

void HPDVARandomVariablesPage::refillVariablesTable() {

    QString tableValue = QString (tr("< ENTER an RV Name here >"));
    QColor color( Qt::cyan );

    // initially set to normal type with a mean of 1.0 and a sigma of 0.1
    for (int i = 0; i < NumberVariables ; i++){

        variablesTable->item(i, 0)->setText(tableValue);
        variablesTable->item(i, 0)->setTextColor(Qt::red);
        variablesTable->item(i, 0)->setBackgroundColor( color );

        boxList[i]->blockSignals(true);
        boxList[i]->setCurrentIndex(theVariableTypeInts[0]);
        boxList[i]->blockSignals(false);

        variablesTable->item(i, 2)->setFlags(Qt::NoItemFlags); // no user interaction
        variablesTable->item(i, 2)->setTextColor(Qt::black);
        variablesTable->item(i, 2)->setText(parameter1Labels[0] );
        variablesTable->item(i, 2)->setTextColor(Qt::black);
        variablesTable->item(i, 3)->setText(parameter1Defaults[0] );
        variablesTable->item(i, 4)->setFlags(Qt::NoItemFlags); // no user interaction
        variablesTable->item(i, 4)->setTextColor(Qt::black);
        variablesTable->item(i, 4)->setText(parameter2Labels[0] );
        variablesTable->item(i, 5)->setText(parameter2Defaults[0] );
    }

    variablesTable->resizeColumnsToContents ();
    variablesTable->setColumnWidth(5, 100);
}

void HPDVARandomVariablesPage::refillProjectInfoTable() {
    NumberVariablesSpinBox->blockSignals(true);
    NumberVariablesSpinBox->setValue(2);

    if (projectInfoTable->cellWidget(0,4)) {
        projectInfoTable->removeCellWidget (0,4);
    }  else  { // remove spin box if exists?
       projectInfoTable->setCellWidget(0,4,NumberVariablesSpinBox);
    }

     NumberVariablesSpinBox->blockSignals(false);
}

int HPDVARandomVariablesPage::nextId() const {
    HPDVARandomVariablesPagePtr->resetButtons();
    if (projectType  == "FRate" || projectType == "FRate-2"){
           if ( HPDVARandomVariablesPagePtr->densityPageNext )
               return VariabilityWizard::HPD_VA_DensityVariable_Page;
           if ( HPDVARandomVariablesPagePtr->constraintsPageNext )
               return VariabilityWizard::HPD_VA_ConstraintVariables_Page;
           if ( HPDVARandomVariablesPagePtr->outputsPageNext )
              return VariabilityWizard::HPD_VA_OutputVariables_Page;
    }
    if (projectType == "Sensit" || projectType == "MMT" || projectType == "TAVA" || projectType == "Linz" || projectType == "Linear"){
        if(HPDVARandomVariablesPagePtr->densityPageNext )
            return VariabilityWizard::HPD_VA_DensityVariable_Page;
        if(HPDVARandomVariablesPagePtr->outputsPageNext )
            return VariabilityWizard::HPD_VA_OutputVariables_Page;
    }
     return VariabilityWizard::HPD_VA_OutputVariables_Page;
}

void HPDVARandomVariablesPage::createVariablesTable() {
    QStringList labels;
    labels << tr("RV") << tr("Type") << "     " <<  tr("RV's Characteristic(s)")  << "     " << "     " ;

    variablesTable = new QTableWidget;
    variablesTable->horizontalHeader()->setDefaultSectionSize(90);
    variablesTable->setColumnCount(6);
    variablesTable->setHorizontalHeaderLabels(labels);
    variablesTable->verticalHeader()->hide();
    variablesTable->setShowGrid(false);

    connect(variablesTable, SIGNAL(itemChanged(QTableWidgetItem*)),
         this, SLOT(changeVariable(QTableWidgetItem*)));
}

void HPDVARandomVariablesPage::createTypesTable() {
    int numberTypes = typeNames.size();
    typesTable  = new QTableWidget(numberTypes,3);

    QStringList titles;

    titles <<  "" << "" << tr("Info to be entered for distributions (Defaults appear in the Input cells below):") ;
    typesTable->horizontalHeader()->setDefaultSectionSize(80);
    typesTable->setHorizontalHeaderLabels(titles);
    typesTable->horizontalHeaderItem(2)->setTextColor(Qt::red);
    typesTable->verticalHeader()->hide();
    typesTable->setShowGrid(false);
}

// Page is composed of 4 tables.  Title is set to Random Variables Page
// Size should be relative to display size
// The table size numbers are relative, but the resize and minimum size are not
void HPDVARandomVariablesPage::defineLayout(){

    QVBoxLayout *layout = new QVBoxLayout;
    QScreen *screen = QGuiApplication::primaryScreen();
    QRect theDisplayRect = screen->availableGeometry();
    int theDisplayHeight = theDisplayRect.height();
    int theDisplayWidth = theDisplayRect.width();

    int aHeight;
    int aWidth;

    aHeight = (80*theDisplayHeight)/100; //int(0.80*theDisplayHeight);
    aWidth  = (85*theDisplayWidth)/100; //int(0.85*theDisplayWidth);

    layout->addWidget( projectInfoTable, 75 );
    layout->addWidget( typesTable, 550 );
    layout->addWidget( windowTitleArea, 40 );
    layout->addWidget( variablesTable,800 );
    setLayout(layout);
    setTitle(tr( "Random Variables Page" ));
//    setMinimumSize( 100, 200 );
//    resize( 1000, 1000 );
    setMinimumSize(aWidth,aHeight);
    resize(aWidth,aHeight);
}

void HPDVARandomVariablesPage::createProjectInfoTable() {
    projectInfoTable = new QTableWidget(2,8);
    projectInfoTable->horizontalHeader()->setDefaultSectionSize(90);
    projectInfoTable->horizontalHeader()->hide();
    projectInfoTable->verticalHeader()->hide();
    projectInfoTable->setShowGrid(false);
    projectInfoTable->setCellWidget(0,4, NumberVariablesSpinBox);
}

void HPDVARandomVariablesPage::fillProjectInfoTable() {
    QTableWidgetItem *projectInfoItem;
    QString projectInfoDescription;
    QString projectVariableNumberString;

    QTableWidgetItem *projectVariableNumberItem;
    QTableWidgetItem *blank;
    projectInfoItem = new QTableWidgetItem();
    projectInfoItem->setFlags(Qt::NoItemFlags); // no user interaction

    if ( HPDVAToolsPagePtr->getProjectState() == HPDVAToolsPagePtr->testNewState()){
       projectInfoDescription  = QString(tr("     SELECT Number of RVs: "));
       projectInfoItem->setText(projectInfoDescription);
       projectInfoItem->setBackgroundColor(Qt::cyan);

    } else {
       projectInfoDescription  = QString(tr("Number of RVs Selected: "));
       projectInfoItem->setText(projectInfoDescription);
       projectInfoItem->setTextColor(Qt::black);

       if (projectInfoTable->cellWidget(0,4))
           projectInfoTable->removeCellWidget (0,4);  // remove spin box if exists?
    }
    if (HPDVAToolsPagePtr->getProjectState() == HPDVAToolsPagePtr->testrerunState())
    {
        importAndDisplayOldProject();
        projectVariableNumberString = projectVariableNumberString.number(NumberVariables);
        projectVariableNumberItem = new QTableWidgetItem(projectVariableNumberString);
        projectVariableNumberItem->setTextColor(Qt::red);
        projectVariableNumberItem->setFlags(Qt::NoItemFlags); // no user interaction
        projectInfoTable->setItem(0,4, projectVariableNumberItem);
    }

    projectInfoItem->setFlags(Qt::NoItemFlags); // no user interaction

    projectInfoTable->setItem(0, 3, projectInfoItem);

    if ( HPDVAToolsPagePtr->getProjectState() == HPDVAToolsPagePtr->testrerunState()||
         HPDVAToolsPagePtr->getProjectState() == HPDVAToolsPagePtr->testOldState()){

       blank   = new QTableWidgetItem(tr(" "));
       projectInfoTable->blockSignals(true);
       projectInfoTable->setItem(0,5,blank);
       blank = new QTableWidgetItem(tr(" "));
       projectInfoTable->setItem(0,6,blank);
       blank = new QTableWidgetItem(tr(" "));
       projectInfoTable->setItem(0,7,blank);
       blank = new QTableWidgetItem(tr(" "));
       projectInfoTable->setItem(1,7,blank);
       blank = new QTableWidgetItem(tr(" "));
       projectInfoTable->setItem(0,8, blank);
       projectInfoTable->blockSignals(false);
    }

    projectInfoItem->setTextColor(Qt::red);

    projectInfoTable->resizeColumnsToContents();
    projectInfoTable->setMaximumHeight(75);
    projectInfoTable->setSizePolicy(QSizePolicy::Preferred,QSizePolicy::Maximum);

    projectInfoItem->setFlags(Qt::NoItemFlags); // no user interaction
}

void HPDVARandomVariablesPage::createWindowTitleArea(){
    windowTitleArea = new QTextEdit(this);
    windowTitleArea->setTextColor(Qt::red);
}

void HPDVARandomVariablesPage::fillWindowTitleArea(){
    QFont aFont;
    aFont.setItalic(true);

    windowTitleArea->setTextColor(Qt::red);
    windowTitleArea->setFont(aFont);
    windowTitleArea->setText(tr("               *These 2 types of Input RVs account for an Infinitude of distribution TYPES"));
    windowTitleArea->setTextInteractionFlags(Qt::NoTextInteraction);

    windowTitleArea->setMaximumHeight(40);
    windowTitleArea->setSizePolicy(QSizePolicy::Preferred,QSizePolicy::Maximum);
}

void HPDVARandomVariablesPage::fillTypesTable(){
    QIcon aCircle("circle.png");
    QIcon aSquare("square.png");
    QIcon aTriangle("triangle.png");
    QTableWidgetItem *toolIcon;

    typesTable->horizontalHeader()->setDefaultAlignment(Qt::AlignLeft);

    for (int i = 0; i < typeNames.size()-2; i++) {  // to treat the last two items differently
       QTableWidgetItem *typesNamesItem = new QTableWidgetItem(typeNames[i]);
       QTableWidgetItem *typeDescriptionItem = new QTableWidgetItem(typeDescriptions[i]);
       toolIcon = nullptr;
       if (i == 0  || i == 3  || i == 6)
          toolIcon = new QTableWidgetItem ( aCircle, "" );
       if (i == 1  || i == 4)
           toolIcon = new QTableWidgetItem ( aSquare, "" );
       if (i == 2  || i == 5)
           toolIcon = new QTableWidgetItem ( aTriangle, "" );
       toolIcon->setFlags(Qt::NoItemFlags); // no user interaction
       typesTable->setItem(i, 0, toolIcon);

       typesNamesItem->setFlags(Qt::NoItemFlags); // no user interaction
       typesNamesItem->setTextColor(Qt::black);
       typesTable->setItem(i, 1, typesNamesItem);

       typeDescriptionItem->setFlags(Qt::NoItemFlags); // no user interaction
       typeDescriptionItem->setTextColor(Qt::black);
       typesTable->setItem(i, 2, typeDescriptionItem );

    }
    // treating last two types differently in order to
    // provide red asterisk

    QTableWidgetItem *typeDescriptionItemA = new QTableWidgetItem(typeDescriptions[3]);
    QTextEdit *typesTextAreaA = new QTextEdit(this);
    QTextEdit *typesTextAreaB = new QTextEdit(this);
    typesTextAreaA->setFrameStyle(QFrame::NoFrame);
    typesTextAreaB->setFrameStyle(QFrame::NoFrame);

    toolIcon = new QTableWidgetItem ( aTriangle, "" );
    typesTable->setItem(3, 0, toolIcon);

    typesTextAreaA->setHtml(tr(
          "<font color=red>*</font><font color=black>DataFile</font>"));
    typesTextAreaA->setTextInteractionFlags(Qt::NoTextInteraction);
    typesTable->setItem(3, 2, typeDescriptionItemA );
    typeDescriptionItemA->setFlags(Qt::NoItemFlags); // no user interaction
    typeDescriptionItemA->setTextColor(Qt::black);

    typesTable->setCellWidget(3,1,typesTextAreaA);
    typesTextAreaA->setReadOnly(true);

    QTableWidgetItem *typeDescriptionItemB = new QTableWidgetItem(typeDescriptions[4]);

    toolIcon = new QTableWidgetItem ( aCircle, "" );
    typesTable->setItem(4, 0, toolIcon);
    typesTextAreaB->setHtml(tr(
          "<font color=red>*</font><font color=black>Any other function</font>"));
    typeDescriptionItemB->setFlags(Qt::NoItemFlags); // no user interaction
    typeDescriptionItemB->setTextColor(Qt::black);

    typesTable->setCellWidget(4,1,typesTextAreaB);
    typesTextAreaB->setReadOnly(true);

    typesTable->setItem(4, 2, typeDescriptionItemB );
    typeDescriptionItemB->setFlags(Qt::NoItemFlags); // no user interaction
    typeDescriptionItemB->setTextColor(Qt::black);
    typesTable->setColumnWidth(0,50);
    typesTable->setColumnWidth(1,160);
    typesTable->resizeColumnToContents(2);

    typesTable->setSelectionMode(QAbstractItemView::NoSelection);
    typesTable->setMaximumHeight(550);
    typesTable->setSizePolicy(QSizePolicy::Preferred,QSizePolicy::Maximum);

    typesTable->setSelectionMode(QAbstractItemView::NoSelection);
}

void HPDVARandomVariablesPage::fillVariablesTable(){

    int row;

    QTableWidgetItem *theName;

    NumberVariables =   NumberVariablesSpinBox->text().toInt();

    row = variablesTable->rowCount();
    if (row == 0){  // initialize table if no rows set
    QString tableValue = QString (tr("< ENTER an RV Name here >"));
    QColor color( Qt::cyan );
    theName = new QTableWidgetItem(tableValue);

    QTableWidgetItem *theFirstParameterName;
    QTableWidgetItem *theSecondParameterName;

    QTableWidgetItem *theSecondParameterValue;
    QTableWidgetItem *theFirstParameterValue;

    theName->setBackgroundColor( color );

    // initially set to normal type with a mean of 1.0 and a sigma of 0.1

    for (int i = 0; i < NumberVariables ; i++){

        variablesTable->insertRow(i);

        theFirstParameterName = new QTableWidgetItem(parameter1Labels[0]);

        theFirstParameterValue = new QTableWidgetItem(parameter1Defaults[0]);
        theSecondParameterName = new QTableWidgetItem(parameter2Labels[0]);
        theSecondParameterValue = new QTableWidgetItem(parameter2Defaults[0]);

        theName = new QTableWidgetItem(tableValue);
        theName->setTextColor(Qt::red);
        theName->setBackgroundColor(Qt::cyan);

        variablesTable->setItem(i, 0, theName);

        createComboBox();

        boxList<<VariableTypesComboBox;

        variablesTable->setCellWidget(i, 1, boxList[i]);
        variablesTable->setItem(i, 2, theFirstParameterName );
        variablesTable->item(i, 2)->setFlags(Qt::NoItemFlags); // no user interaction
        variablesTable->item(i, 2)->setTextColor(Qt::black);

        variablesTable->setItem(i, 3, theFirstParameterValue );

        variablesTable->setItem(i, 4, theSecondParameterName );
        variablesTable->item(i, 4)->setFlags(Qt::NoItemFlags); // no user interaction
        variablesTable->item(i, 4)->setTextColor(Qt::black);

        variablesTable->setItem(i, 5, theSecondParameterValue );
    }
    variablesTable->resizeColumnsToContents ();
    variablesTable->setColumnWidth(5,100);
    }
}

void HPDVARandomVariablesPage::createNumberVariablesSpinBox() {
    NumberVariablesSpinBox = new QSpinBox();
    NumberVariablesSpinBox->setRange(1, MaxNumberVariables);
    NumberVariablesSpinBox->setSingleStep(1);
    NumberVariablesSpinBox->setValue(2);
    connect(NumberVariablesSpinBox, SIGNAL(valueChanged(int)),
            this, SLOT(changeNumberVariables(int)));
}

void HPDVARandomVariablesPage::createSegmentationLevelsSpinBox() {
    SegmentationLevelsSpinBox = new QSpinBox();
    // set to allow only one segmentation
     SegmentationLevelsSpinBox->setRange(1, 1);
    SegmentationLevelsSpinBox->setSingleStep(1);
    SegmentationLevelsSpinBox->setValue(1);
    SegmentationLevelsSpinBox->setWrapping(true);
    connect(SegmentationLevelsSpinBox, SIGNAL(valueChanged(int)),
            this, SLOT(changeSegmentationLevel(int)));
}

void HPDVARandomVariablesPage::createComboBox(){
    VariableTypesComboBox = new QComboBox();
    VariableTypesComboBox->insertItems( 0, typeNames );
    VariableTypesComboBox->setEditable ( false );
    connect(VariableTypesComboBox, SIGNAL(currentIndexChanged ( const QString & )),
            this, SLOT(changeVariableType( const QString & )));
}

void HPDVARandomVariablesPage::createImportComboBox(int index) {
    VariableTypesComboBox = new QComboBox();
    VariableTypesComboBox->insertItems( 0, typeNames );
    VariableTypesComboBox->setEditable ( false );
    VariableTypesComboBox->setCurrentIndex(index);
    connect(VariableTypesComboBox, SIGNAL(currentIndexChanged ( const QString & )),
            this, SLOT(changeVariableType( const QString & )));
}

void HPDVARandomVariablesPage::changeNumberVariables(int) {
    int oldNumber = NumberVariables;

    QString projectSegmentationDescription;
    QString projectSegmentationInstruction1;
    QString projectSegmentationInstruction2;
    QTableWidgetItem *projectSegmentationDescriptionItem;
    QTableWidgetItem *projectSegmentationInstructionItem1;
    QTableWidgetItem *projectSegmentationInstructionItem2;
    NumberVariables = NumberVariablesSpinBox->text().toInt();
    if (oldNumber < NumberVariables)
    {addOneToVariablesTable();}
    if (oldNumber > NumberVariables)
    {deleteVariables(oldNumber-NumberVariables);}
    // if Tava and new number > 2, display info to select segmentation level
    // if Tava and new number < 3, do not display info to select segmentaion level
    if ((projectType == "TAVA") && (NumberVariables > 2)){
        projectSegmentationDescription  = tr("SELECT the Number of Segmentation Levels:");
        projectSegmentationInstruction1 = tr("USE one segmentation level unless instructed");
        projectSegmentationInstruction2 = tr("how to choose multiple levels.");
        if (projectInfoTable->cellWidget(1,4)){
          projectInfoTable->removeCellWidget(1,4);  // remove spin box if exists?
          createSegmentationLevelsSpinBox();
          projectInfoTable->setCellWidget(1,4,SegmentationLevelsSpinBox);
          // to dim
          projectInfoTable->cellWidget(1,4)->setEnabled(false);
        } else {
          createSegmentationLevelsSpinBox();
          projectInfoTable->setCellWidget(1,4,SegmentationLevelsSpinBox);
          // to dim
          projectInfoTable->cellWidget(1,4)->setEnabled(false);
        }
    }else {
        projectSegmentationDescription  = " ";
        projectSegmentationInstruction1 = " ";
        projectSegmentationInstruction2 = " ";

        // remove cell widget if it exists
        if (projectInfoTable->cellWidget(1,4))
          projectInfoTable->removeCellWidget(1,4);  // remove spin box if exists?
   }
    projectSegmentationDescriptionItem = new QTableWidgetItem(projectSegmentationDescription);
    projectSegmentationDescriptionItem->setFlags(Qt::NoItemFlags);
    projectInfoTable->setItem(1, 3, projectSegmentationDescriptionItem);

    projectSegmentationInstructionItem1 = new QTableWidgetItem(projectSegmentationInstruction1);
    projectSegmentationInstructionItem1->setFlags(Qt::NoItemFlags);
//    if (projectSegmentationInstructionItem1->text() != " "){
        projectSegmentationInstructionItem1->setBackgroundColor(Qt::white);
 //   } else {   // change to white for dim was cyan
 //        projectSegmentationInstructionItem1->setBackgroundColor(Qt::white);
//    }

    projectSegmentationInstructionItem2 = new QTableWidgetItem(projectSegmentationInstruction2);
    projectSegmentationInstructionItem2->setFlags(Qt::NoItemFlags);
    projectSegmentationInstructionItem2->setTextColor(Qt::red);

    projectInfoTable->setItem(1, 3, projectSegmentationInstructionItem1);

    projectInfoTable->setItem(2, 3, projectSegmentationInstructionItem2);

    projectInfoTable->resizeColumnsToContents();
}

void HPDVARandomVariablesPage::changeSegmentationLevel(int) {
    SegmentationLevels = SegmentationLevelsSpinBox->text();
}

void HPDVARandomVariablesPage::changeVariableType( const QString & text ) {
    QComboBox *boxThatSentSignal = qobject_cast<QComboBox*>(sender());
    int row = 0;

    if(boxThatSentSignal != nullptr) {
        // need to find the box in the boxList
        for (int i = 0; i < NumberVariables ; i++)
        {
             QComboBox * thisBox = boxList[i];
             if (thisBox == boxThatSentSignal)
             {
                 row = i;
                 theVariableTypes[row] = text;
                 theVariableTypeInts[row] = boxList[i]->currentIndex();
                 setVariableTypeParameters(row, text);
                 if(text == "*Any other function"){
                     CurrentVariableName = theVariableNames[row];
                     HPDVADensityDialog varDialog(this);
                     varDialog.exec();
                }
             }
          }
    }
    else
        QMessageBox::warning(this, "", "The sender is not a QComboBox !");
}

void  HPDVARandomVariablesPage::deleteVariables(int numberToDelete) {
    int lastRow = variablesTable->rowCount();
    for (int i = 0; i < numberToDelete; i++)
    {   lastRow = variablesTable->rowCount();
        if (lastRow>0)
           variablesTable->removeRow(lastRow - 1);
        if (boxList.count() > 0)
           boxList.removeLast();
    }
    for (int i = NumberVariables; i < theVariableNames.count(); i++){
        theVariableNames[i] = " ";
    }
}

void  HPDVARandomVariablesPage::setVariableTypeParameters(int row, const QString &text) {
    QTableWidgetItem *theFirstParameterName;
    QTableWidgetItem *theSecondParameterName;
    QTableWidgetItem *theFirstParameterValue;
    QTableWidgetItem *theSecondParameterValue;

    for (int i = 0; i < typeNames.size(); i++)
    if (text == typeNames[i])
    {  // set defaults for the type in the row
        theFirstParameterName = new QTableWidgetItem(parameter1Labels[i]);
        theFirstParameterValue = new QTableWidgetItem(parameter1Defaults[i]);

        theSecondParameterName = new QTableWidgetItem(parameter2Labels[i]);
        theSecondParameterValue = new QTableWidgetItem(parameter2Defaults[i]);

        variablesTable->setItem(row, 2, theFirstParameterName );
        variablesTable->item(row, 2)->setFlags(Qt::NoItemFlags); // no user interaction
        variablesTable->item(row, 2)->setTextColor(Qt::black);

        if (i == 3) {// the data file entry
            theFirstParameterValue->setTextColor(Qt::red);
            theFirstParameterValue->setBackgroundColor(Qt::cyan);
        } else {
            theFirstParameterValue->setTextColor(Qt::black);
            theFirstParameterValue->setBackgroundColor( Qt::white);

        }

        variablesTable->setItem(row, 3, theFirstParameterValue );

        variablesTable->setItem(row, 4, theSecondParameterName );
        variablesTable->item(row, 4)->setFlags(Qt::NoItemFlags); // no user interaction
        variablesTable->item(row, 4)->setTextColor(Qt::black);

        variablesTable->setItem(row, 5, theSecondParameterValue );
    }
    variablesTable->resizeColumnsToContents ();\
    variablesTable->setColumnWidth(5,100);
}

void  HPDVARandomVariablesPage::changeVariable(QTableWidgetItem* theItem) {
   int row;  int col;
   col = theItem->column();
   row = theItem->row();
   if (col == 0 )  // the variable name
   {
       theVariableNames[row] = theItem->text();
   }
   if (col == 3)  // the variable's first parameter
   {
       theVariableParameter1[row] = theItem->text();
   }
   if (col == 5)  // the variable's first parameter
   {
       theVariableParameter2[row] = theItem->text();
   }
}

void HPDVARandomVariablesPage::setCurrentVariable(const QString aCurrentVariableName) {
    // set the name to be retrieved by other pages
    CurrentVariableName = aCurrentVariableName;
}

bool HPDVARandomVariablesPage::validatePage () {
     densityPageNext = false;
     constraintsPageNext = false;
     outputsPageNext = false;
     QString aName;
     QString denFileName;

     QDir dir(homeDir.absoluteFilePath(projectName));

     for (int i = 0; i < NumberVariables; i++){
         if( theVariableNames[i]== tr("< ENTER an RV Name here >") ) {
             //user needs to enter a name
             QMessageBox::warning(this, "", "Please choose an RV Name for each RV !");
             return false;
         }
         // check that the variable names start with a letter
         aName = theVariableNames[i];
         if ( !aName[0].isLetter()){
             //user needs to enter a variable name that starts with a letter
             QMessageBox::warning(this, "", "Please choose an RV Name that begins with a letter !");
             return false;
         }
     }
     // determine if Linz-1 or Linz-2
     if( projectType == "Linz"){
         LinzAllNormal = true;

         for (int i = 0; i < NumberVariables; i++)
         {
             LinzAllNormal = LinzAllNormal && theVariableTypes[i].contains("Normal");
         }
         if (LinzAllNormal){
             LinzSubName = "Linz-1";
         }else{
             LinzSubName = "Linz-2";
         }
     }
 ////    if (true){  //not sure about this test
 ////    if ( HPDVAToolsPagePtr->getProjectState() == HPDVAToolsPagePtr->testNewState() ||
 ////         HPDVAToolsPagePtr->getProjectState() == HPDVAToolsPagePtr->testOldState() ){
        if (projectType  == "FRate" || projectType == "FRate-2" || projectType == "Sensit"  ||
                projectType == "MMT"  || projectType == "TAVA"  ||
                projectType == "Linz"  || projectType == "Linear") {
            CurrentVariableName = QString(" ");
            for (int i = 0; i < NumberVariables; i++){
                if  (((theVariableTypes[i] ==  typeNames[4])||
                     (theVariableTypes[i] == "Function")))
                     //&& // Looking for an "Any Other.."
                    //    (VariableComplete[i] == " ") )   // Checking that it is not complete
                {
                    CurrentVariableName = theVariableNames[i];
                    CurrentVariableIndex = i;
                    // check to see if a predefined density was generated
                    denFileName = CurrentVariableName + "k.f";
                    QFile denFile(dir.absoluteFilePath(denFileName));
                    // if the file does not exist, set the densityPageNext
                    if (!denFile.exists()){
                        densityPageNext = true;
                    } else {
                        // a density was generated
                        // need to generate a header file
                        generateFdenHeading();
                    }
                }
            }
            if (projectType  == "FRate" || projectType == "FRate-2") {
                if (NumberVariables < 10){
                    numberIntegrations = FRateIntegrationNumbers[NumberVariables - 1];
                // Failure Rate selects the next page as the constraints page
                    if(!densityPageNext){
                      constraintsPageNext = true;
                      if (outputVariables()){
                          refillEdit();
                          return true;
                      } else {
                          return false;
                      }
                    }
                }else{
                 // need to do segmentation or something, failure rate has max no variables as 9
                    QMessageBox::warning(this, "", "Failure Rate is currently limited to 9 variables !");
                    return false;
               }
            }
            if(projectType  == "Sensit" ){
               numberIntegrations = "29";  // not used in sensit, but must exist in tmp.dat
               if(!densityPageNext){
                   outputsPageNext = true;
               // Output the data for the Random Variables
                   if (outputVariables()){
                       refillEdit();
                       return true;
                    } else {
                        return false;
                    }
               }
            }
            if(projectType  == "MMT" ){
               numberIntegrations = IntegrationNumbers[0];  // no max number variables?
               if(!densityPageNext){
                  outputsPageNext = true;
                // Output the data for the Random Variables
                  if (outputVariables()){
                      refillEdit();
                      return true;
                   } else {
                      return false;
                   }
                }
             }

            if (projectType  == "TAVA"   ){
                if (NumberVariables < 10){
                    numberIntegrations = IntegrationNumbers[NumberVariables - 1];
                    if(!densityPageNext){
                       outputsPageNext = true;
                   // Output the data for the Random Variables
                    if (outputVariables()){
                        refillEdit();
                        return true;
                    } else {
                        QMessageBox::warning(this, "",  " Problem outputting variables !");
                        return false;
                    }
                 }
              } else {
                // need to do segmentation
                   QMessageBox::warning(this, "", projectType + " is currently limited to 9 variables !");
                   return false;
               }
          }
            if (projectType == "Linear" || projectType == "Linz"){
               QString str;
               str.number(LinearMaxNumber); // treating Linear and Linz the same
               if (NumberVariables < LinearMaxNumber){
                   numberIntegrations = "29";  // not used in linear, but must exist in tmp.dat

                  if(!densityPageNext){
                     outputsPageNext = true;
                 // Output the data for the Random Variables
                  if (outputVariables()){
                      refillEdit();
                      return true;
                  } else {
                      QMessageBox::warning(this, "",  " Problem outputting variables !");
                      return false;
                  }
               }
            } else{
              // need to do segmentation
                 QMessageBox::warning(this, "", projectType + " is currently limited to " +
                                     str + " variables !");
                 return false;
             }
          }

           // Output the data for the Random Variables
            if (outputVariables()){
                refillEdit();
                return true;
            } else {
                QMessageBox::warning(this, "",  " Problem outputting variables !");

                return false;
            }


}  else {
         if ((projectType  == "TAVA") || (projectType == "MMT" )|| (projectType == "Sensit" ) ||
                 (projectType  == "Linz")  || (projectType == "Linear") ){
         outputsPageNext=true;
         // Output the data for the Random Variables
         if (outputVariables()){
             refillEdit();
          return true;
         } else {
             QMessageBox::warning(this, "",  " Problem outputting variables !");
             return false;
         }
         }
         if (projectType == "FRate" || projectType == "FRate-2") {
             constraintsPageNext=true;
           // return outputVariables();
             if (outputVariables()){
                 refillEdit();
              return true;
             } else {
                 QMessageBox::warning(this, "",  " Problem outputting variables !");

                 return false;
             }
         }
     }

     refillEdit();

     return true;  // use wizard to go to next page
}

void HPDVARandomVariablesPage::addOneToVariablesTable(){

    int row;
    QTableWidgetItem *theName;

    QString tableValue = QString (tr("< ENTER an RV Name here >"));
    QColor color( Qt::cyan );
    theName = new QTableWidgetItem(tableValue);

    QTableWidgetItem *theFirstParameterName;
    QTableWidgetItem *theSecondParameterName;
    QTableWidgetItem *theFirstParameterValue;
    QTableWidgetItem *theSecondParameterValue;

    theName->setBackgroundColor( color );
    row = variablesTable->rowCount();
    variablesTable->setCurrentCell(row-1,0);
    row = variablesTable->currentRow()+1;
    variablesTable->insertRow(row);

    theFirstParameterName = new QTableWidgetItem(parameter1Labels[0]);
//    theFirstParameterName->setFlags(Qt::NoItemFlags);
 //   theFirstParameterName->setTextColor(Qt::black);
    theFirstParameterValue = new QTableWidgetItem(parameter1Defaults[0]);
    theSecondParameterName = new QTableWidgetItem(parameter2Labels[0]);
 //   theSecondParameterName->setFlags(Qt::NoItemFlags);
 //   theSecondParameterName->setTextColor(Qt::black);
    theSecondParameterValue = new QTableWidgetItem(parameter2Defaults[0]);

    theName = new QTableWidgetItem(tableValue);
    theName->setBackgroundColor( color );

    variablesTable->setItem(row, 0, theName);
    createComboBox();

    boxList<<VariableTypesComboBox;
    variablesTable->setCellWidget(row, 1, boxList[row]);

//    createAngleComboBox();
//    angleList<<AngleTypesComboBox;
//    variablesTable->setCellWidget(row,7, angleList[row]);

    variablesTable->setItem(row, 2, theFirstParameterName );
    variablesTable->item(row, 2)->setFlags(Qt::NoItemFlags); // no user interaction
    variablesTable->item(row, 2)->setTextColor(Qt::black);

    variablesTable->setItem(row, 3, theFirstParameterValue );

    variablesTable->setItem(row, 4, theSecondParameterName );
    variablesTable->item(row, 4)->setFlags(Qt::NoItemFlags); // no user interaction
    variablesTable->item(row, 4)->setTextColor(Qt::black);

    variablesTable->setItem(row, 5, theSecondParameterValue );

    variablesTable->resizeColumnsToContents ();
    variablesTable->setColumnWidth(5, 100);
}

bool HPDVARandomVariablesPage::outputVariables(){

 //   QStringList densityNames;
    // write to the Variable file  in the project
    // and to the "anotherVariable file"
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile varFile(dir.absoluteFilePath(theVariableFile));
    QFile anotherVarFile(dir.absoluteFilePath(anotherVariableFile));
    QFile yetAnotherVarFile(dir.absoluteFilePath(yetAnotherVariableFile));
    QFile dataFile(dir.absoluteFilePath(theDataFile));
    int a,b,c,d;
    QString Kopt;
    a = varFile.open(QIODevice::WriteOnly);
    b = anotherVarFile.open(QIODevice::WriteOnly);
    c = yetAnotherVarFile.open(QIODevice::WriteOnly);
    d = dataFile.open(QIODevice::WriteOnly);
    if (a && b && c && d)  {

      QTextStream output(&varFile);
      QTextStream anotherOutput(&anotherVarFile);
      QTextStream yetAnotherOutput(&yetAnotherVarFile);
      QTextStream dataOutput(&dataFile);
      QString aLine;  // output line with commas
      QString bLine;  // output line without commas
      QString dLine;  // output line for spread plus top  info
      QString typeNumber;
      QString newFileName;  // for type 4,datafile type variable
      bool testParameters;
      bool  okParameter1;
      bool  okParameter2;
      if (projectType  == "FRate" || projectType == "FRate-2"){
          Kopt = "1";
          dLine = Kopt + "\n";
      } else {
         dLine = HPDVAToolsPagePtr->getToolSpread() + "\n";
      }

      dataOutput << dLine;
      QString angleParm;
      testParameters = true;  // take the and of the test of each parameter
                              // give error message if one is bad and stay on page
      for (int i = 0; i < NumberVariables; i++){
           theVariableParameter1[i].toDouble(&okParameter1);
           theVariableParameter2[i].toDouble(&okParameter2);
           if (!(theVariableTypes[i] == typeNames[3]  || theVariableTypes[i] == typesNoSpace[3] )){
             testParameters = okParameter1  && okParameter2 && testParameters;
           }
          for (int j = 0; j < typeNames.size(); j++){
              if (theVariableTypes[i] == typeNames[j])
                     typeNumber = QString::number(j+1, 10);
              if (theVariableTypes[i] == typesNoSpace[j])
                     typeNumber = QString::number(j+1, 10);
          }
          if (!testParameters ){
              QMessageBox::warning(this, "", tr("Specified values for the Random Variable ") +
                                   theVariableNames[i] + " are not valid. Please correct!");
              return false;
          }

          aLine = " " + theInternalVariableNames[i] + " = " +
                  theVariableNames[i] + " , " +
                  typeNumber + " , " +
                  theVariableParameter1[i] + " , " +
                  theVariableParameter2[i];
          // add angle parameter if Linz
          if (angleParm != ""){
              aLine = aLine + ", " + angleParm + "\n";
          }else{
              aLine = aLine + "\n";
          }

          bLine = " " + theInternalVariableNames[i] + " = " +
                  theVariableNames[i] + " " +
                  typeNumber + " " +
                  theVariableParameter1[i] + " " +
                  theVariableParameter2[i];
          // add angle parameter if Linz
          if (angleParm != ""){
              bLine = bLine + " " + angleParm + "\n";
          }else{
              bLine = bLine + "\n";
          }
          dLine = typeNumber + " " +
                  theVariableParameter1[i] + " " +
                  theVariableParameter2[i] + " " +
                  theInternalVariableNames[i] + "\n";

          output << aLine;
          yetAnotherOutput << bLine;
          // If a density type variable, add the name to the
          // list of such variables to output to the
          // density names file  and alter the output to
          // the other variable file
          if ( typeNumber == "5" ){ // signifies a density function
              densityNames << theVariableNames[i];
              fdenMins << theVariableParameter1[i];
              fdenMaxs << theVariableParameter2[i];
              // the other variable file contains a line with
              // the name of the density
              aLine = " " + theInternalVariableNames[i] + " = " +
                      theVariableNames[i] + " , " +
                      typeNumber + " , " +
                      theVariableNames[i] + ".den ";
              // add angle parameter if Linz
              if (angleParm != ""){
                  aLine = aLine + ", " + angleParm + "\n";
              }else{
                  aLine = aLine + "\n";
              }

              dLine = typeNumber + " " +
                      theVariableParameter1[i] + " " +
                      theVariableParameter2[i] + " " +
                      theInternalVariableNames[i] +  " " +
                      "expr" + QString::number(i + 1) + "\n";

              anotherOutput << aLine;
              dataOutput<< dLine;

          } else {
              if (typeNumber == "4"){ // signifies density data file
                  QTableWidgetItem* theItem;
                  theItem = variablesTable->item(i,3);
                  theVariableParameter1[i] =  theItem->text();
                  newFileName = theVariableParameter1[i];
                  aLine = " " + theInternalVariableNames[i] + " = " +
                          theVariableNames[i] + " , " +
                          typeNumber + " , " +
                          theVariableParameter1[i] ;
                  // add angle parameter if Linz
                  if (angleParm != ""){
                      aLine = aLine + ", " + angleParm + "\n";
                  }else{
                      aLine = aLine + "\n";
                  }
                  // copy the specified file from the DEN
                  // directory to the project directory
                  QString denFileName = QDir::homePath() + "/DEN/" + newFileName;
                  QFile aDenFile(homeDir.absoluteFilePath(denFileName));
                  if (!aDenFile.exists()){
                      QMessageBox::warning(this, "", tr("The specified file does not exist !"));

                      return false;
                  }else {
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
                              theVariableParameter1[i] = firstSplit[1];
                              theVariableParameter2[i] = firstSplit[2];
                          } else {
                              // file format problem
                              QMessageBox::warning(this, "", "The Density File has a bad format !");
                              aDenFile.close();
                              return false;
                          }

                         aDenFile.close();
                  } // end density file

                  dLine = typeNumber + " " +
                          theVariableParameter1[i] + " " +
                          theVariableParameter2[i] + " " +
                          theInternalVariableNames[i] +  " " +
                          "expr" + QString::number(i + 1 )+ "\n";

                  anotherOutput << aLine;
                  dataOutput<< dLine;
          } else {

              anotherOutput << aLine;
              dataOutput << dLine;
              }
          }
          }  // end for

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

        for (int i = 0; i < NumberVariables; i++){

            aLine = " " + theVariableNames[i] + "\n";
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
    } // end if test on files able to open
    return true;  // need to add message on failure of open
}

void HPDVARandomVariablesPage:: fillOldVariablesTable() {

   QTableWidgetItem *theName;
   QTableWidgetItem *theFirstParameterName;
   QTableWidgetItem *theSecondParameterName;
   QTableWidgetItem *theFirstParameterValue;
   QTableWidgetItem *theSecondParameterValue;

   for (int i = 0; i < NumberVariables ; i++){

       theName = new QTableWidgetItem(theVariableNames[i]);

       // set labels for the type in the row
       theFirstParameterName = new QTableWidgetItem(parameter1Labels[theVariableTypeInts[i]]);
       theSecondParameterName = new QTableWidgetItem(parameter2Labels[theVariableTypeInts[i]]);

       if (theVariableTypes[i] == "*Datafile"){   // signifies data file for density
           theFirstParameterValue = new QTableWidgetItem(theDataFileNames[i]);
           theSecondParameterValue = new QTableWidgetItem(parameter2Defaults[theVariableTypeInts[i]]);
       } else {
           theFirstParameterValue = new QTableWidgetItem(theVariableParameter1[i]);
           theSecondParameterValue = new QTableWidgetItem(theVariableParameter2[i]);
       }
       variablesTable->setItem(i, 0, theName);

       boxList[i]->blockSignals(true);
       boxList[i]->setCurrentIndex(theVariableTypeInts[i]);
       boxList[i]->blockSignals(false);

       variablesTable->setItem(i, 2, theFirstParameterName );
       variablesTable->item(i, 2)->setFlags(Qt::NoItemFlags); // no user interaction
       variablesTable->item(i, 2)->setTextColor(Qt::black);

       variablesTable->setItem(i, 3, theFirstParameterValue );

       variablesTable->setItem(i, 4, theSecondParameterName );
       variablesTable->item(i, 4)->setFlags(Qt::NoItemFlags); // no user interaction
       variablesTable->item(i, 4)->setTextColor(Qt::black);

       variablesTable->setItem(i, 5, theSecondParameterValue );
   }

    variablesTable->resizeColumnsToContents ();
    variablesTable->setColumnWidth(5, 100);
}

void HPDVARandomVariablesPage::importAndDisplayMaster() {
    // Reads and displays the random variables
    // from a master file, currently in the directory ~/MF/MasterFiles
    // HOME/MF
    bool done = false;
    int aNum = 0;
    NumberVariables = 0;

    QString masterFile =  QDir::homePath() +"/MF/MasterFiles/" + theMasterFileName;
    QFile varFile(homeDir.absoluteFilePath(masterFile));
    if (varFile.open(QIODevice::ReadOnly))
    {
      QTextStream input(&varFile);
      QString aLine;
      QStringList firstSplit;

      theVariableNames.clear();
      theVariableTypes.clear();
      theVariableParameter1.clear();
      theVariableParameter2.clear();
      theVariableTypeInts.clear();

      while (!input.atEnd() && !done){
         aLine = input.readLine();
         firstSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);

         QTableWidgetItem *theName;

         QColor color( Qt::cyan );

         theName = new QTableWidgetItem(QString (tr("< ENTER the Project Name here >")));

         theName->setBackgroundColor( color );
          if (firstSplit.size() ==4 ){
            for( int i=0; i < typesNoSpace.size(); i++){
              if (firstSplit[1]== typesNoSpace[i]){
                       theVariableNames << firstSplit[0];
                       aNum = i;
                       theVariableTypeInts << aNum;
                       theVariableTypes << firstSplit[1];
                       theVariableParameter1  << firstSplit[2];
                       theVariableParameter2 << firstSplit[3];
                       NumberVariables++;
                   }
            }
         }
         if (firstSplit.size() == 3 ){

            for( int i=0; i < typesNoSpace.size(); i++){
              if (firstSplit[1]== typesNoSpace[i]){
                       theVariableNames << firstSplit[0];
                       aNum = i;
                       theVariableTypeInts << aNum;
                       theVariableTypes << firstSplit[1];
                       theVariableParameter1  << firstSplit[2];
                       theVariableParameter2 << " ";
         //              VariableComplete[NumberVariables] = " ";  // indicating incomplete
                       NumberVariables++;
              } // end if
            } // end for
         }  //end if on firstSplit.size

         if (firstSplit.size() != 3 && firstSplit.size() != 4){
               if (NumberVariables > 0){
                 done = true;
               }
         }
     }  // end while

     varFile.close();
     if (NumberVariables == 0)
         QMessageBox::warning(this, "", "The Master File has a bad format !");

     // display the random variables
    int row = variablesTable->rowCount();
    int j;
    int numberToDelete = row;
    if (row > 0) deleteVariables(numberToDelete);

    QTableWidgetItem *theName;
    QTableWidgetItem *theFirstParameterName;
    QTableWidgetItem *theSecondParameterName;
    QTableWidgetItem *theFirstParameterValue;
    QTableWidgetItem *theSecondParameterValue;

    for (int i = 0; i < NumberVariables ; i++){

        variablesTable->insertRow(i);
        theName = new QTableWidgetItem(theVariableNames[i]);

        // set labels for the type in the row
        theFirstParameterName = new QTableWidgetItem(parameter1Labels[theVariableTypeInts[i]]);
        theSecondParameterName = new QTableWidgetItem(parameter2Labels[theVariableTypeInts[i]]);

        theFirstParameterValue = new QTableWidgetItem(theVariableParameter1[i]);
        theSecondParameterValue = new QTableWidgetItem(theVariableParameter2[i]);

        variablesTable->setItem(i, 0, theName);
        j = theVariableTypeInts[i];
        createImportComboBox(j);

        variablesTable->setItem(i, 2, theFirstParameterName );
        variablesTable->item(i, 2)->setFlags(Qt::NoItemFlags); // no user interaction
        variablesTable->item(i, 2)->setTextColor(Qt::black);

        variablesTable->setItem(i, 3, theFirstParameterValue );

        variablesTable->setItem(i, 4, theSecondParameterName );
        variablesTable->item(i, 4)->setFlags(Qt::NoItemFlags); // no user interaction
        variablesTable->item(i, 4)->setTextColor(Qt::black);


        variablesTable->setItem(i, 5, theSecondParameterValue );

        boxList<<VariableTypesComboBox;
        variablesTable->setCellWidget(i, 1, boxList[i]);
    }  // end for
    NumberVariablesSpinBox->blockSignals(true);
    NumberVariablesSpinBox->setValue(NumberVariables);
    NumberVariablesSpinBox->blockSignals(false);
    importDone = true;

    variablesTable->resizeColumnsToContents ();
    variablesTable->setColumnWidth(5, 100);

    } else {
        QMessageBox::warning(this, "", "The Master File is not available for import!");
    } // end if
 }

void HPDVARandomVariablesPage::importAndDisplayOldProject() {

    bool done = false;

    NumberVariables = 0;

    QDir dir(homeDir.absoluteFilePath(projectName));

    QString theRunFileName;
    readRunList();
    theRunNumber = theRunList.last();
    theRunFileName = theVariableFile + ".run" + theRunNumber;
    // because theRunNumber may have increased by one for Edit

        {
           QFile varFile(dir.absoluteFilePath(theRunFileName));
           if (!varFile.exists()){
             //  readPreviousVarFile
               int nextToLast;
               nextToLast = theRunList.length() - 2;
               if (nextToLast >= 0){
                   theRunNumber = theRunList[nextToLast];
               } else {
                   theRunNumber = "1";
               }
               theRunFileName = theVariableFile + ".run" + theRunNumber;

           }
    }
    QFile varFile(dir.absoluteFilePath(theRunFileName));

    if (!varFile.exists()) {
    QMessageBox::warning(this, "", "The variable File is not available for import!");
         exit(1);
    }
    if (varFile.open(QIODevice::ReadOnly))
    {
      QTextStream input(&varFile);
      QString aLine;
      QStringList firstSplit;

      theVariableNames.clear();
      theVariableTypes.clear();
      theVariableParameter1.clear();
      theVariableParameter2.clear();
      theVariableTypeInts.clear();

      while (!input.atEnd() && !done){
         aLine = input.readLine();
         firstSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
         if (firstSplit.size() ==9 ){

             theVariableNames << firstSplit[2];

             theVariableTypeInts << firstSplit[4].toInt();
             theVariableTypes << typeNames[theVariableTypeInts.last() - 1];
             theVariableParameter1  << firstSplit[6];
             theVariableParameter2 << firstSplit[8];
      //       VariableComplete[NumberVariables] = " ";  // indicating incomplete
             NumberVariables++;
         }
         if (firstSplit.size() == 8 ){

             theVariableNames << firstSplit[2];

             theVariableTypeInts << firstSplit[4].toInt();
             theVariableTypes << typeNames[theVariableTypeInts.last() - 1];
             theVariableParameter1  << firstSplit[6];
             theVariableParameter2 << "";
      //       VariableComplete[NumberVariables] = " ";  // indicating incomplete
             NumberVariables++;
         }
     //    }else {
        //     if (NumberVariables > 0){
       //          done = true;
         //    }
     // }
     }
     varFile.close();
    }
     if (NumberVariables == 0)
         QMessageBox::warning(this, "", "The Old Project File has a bad format !");

     // display the random variables
    int row = variablesTable->rowCount();
    int j;
    int numberToDelete = row;
    if (row > 0) deleteVariables(numberToDelete);

    QTableWidgetItem *theName;
    QTableWidgetItem *theFirstParameterName;
    QTableWidgetItem *theSecondParameterName;
    QTableWidgetItem *theFirstParameterValue;
    QTableWidgetItem *theSecondParameterValue;

    for (int i = 0; i < NumberVariables ; i++){

        variablesTable->insertRow(i);
        theName = new QTableWidgetItem(theVariableNames[i]);

        // set labels for the type in the row
        j = theVariableTypeInts[i] - 1;
        theFirstParameterName = new QTableWidgetItem(parameter1Labels[j]);
        theSecondParameterName = new QTableWidgetItem(parameter2Labels[j]);

        theFirstParameterValue = new QTableWidgetItem(theVariableParameter1[i]);
        theSecondParameterValue = new QTableWidgetItem(theVariableParameter2[i]);

        variablesTable->setItem(i, 0, theName);
      //  j = theVariableTypeInts[i];
        createImportComboBox(j);

        variablesTable->setItem(i, 2, theFirstParameterName );
        variablesTable->item(i, 2)->setFlags(Qt::NoItemFlags); // no user interaction
        variablesTable->item(i, 2)->setTextColor(Qt::black);

        variablesTable->setItem(i, 3, theFirstParameterValue );

        variablesTable->setItem(i, 4, theSecondParameterName );
        variablesTable->item(i, 4)->setFlags(Qt::NoItemFlags); // no user interaction
        variablesTable->item(i, 4)->setTextColor(Qt::black);

        variablesTable->setItem(i, 5, theSecondParameterValue );

        boxList<<VariableTypesComboBox;
        variablesTable->setCellWidget(i, 1, boxList[i]);
    }

    // fix up project info table
    projectInfoTable->item(0,3)->setTextColor(Qt::black);
    QString projectVariableNumberString = projectVariableNumberString.number(NumberVariables);
    QTableWidgetItem *oldProjectVariableNumber;
    oldProjectVariableNumber = new QTableWidgetItem(projectVariableNumberString );
    oldProjectVariableNumber->setTextColor(Qt::red);
    oldProjectVariableNumber->setFlags(Qt::NoItemFlags); // no user interaction


    projectInfoTable->setItem(0,4, oldProjectVariableNumber);

    importDone = true;

    variablesTable->resizeColumnsToContents ();
    variablesTable->setColumnWidth(5, 100);
 }

// if in Edit mode, set the window with a fixed number of variables
void HPDVARandomVariablesPage::refillEdit() {

    QString projectInfoDescription;
    QString projectVariableNumberString;
    QTableWidgetItem *projectInfoItem;
    QTableWidgetItem *projectVariableNumberItem;
    QTableWidgetItem *blank;

    projectInfoDescription  = QString(tr("Number of RVs Selected: "));
    projectInfoItem = new QTableWidgetItem();
    projectInfoItem->setText(projectInfoDescription);
    projectInfoItem->setFlags(Qt::NoItemFlags); // no user interaction
    projectInfoItem->setTextColor(Qt::black);
    projectInfoTable->setItem(0,3, projectInfoItem);


    if (projectInfoTable->cellWidget(0,4))
        projectInfoTable->removeCellWidget (0,4);  // remove spin box if exists?

    projectVariableNumberString = projectVariableNumberString.number(NumberVariables);
    projectVariableNumberItem = new QTableWidgetItem(projectVariableNumberString);
    projectVariableNumberItem->setFlags(Qt::NoItemFlags); // no user interaction
    projectVariableNumberItem->setTextColor(Qt::red);
    projectInfoTable->setItem(0,4, projectVariableNumberItem);

    projectInfoTable->blockSignals(true);
 ////   projectInfoDescription  = QString(tr("You may EDIT the RV Type and Characteristics"));
    if (projectType == "TAVA"){
    projectInfoDescription  = QString(tr("Number Segments:"));
    projectInfoItem = new QTableWidgetItem();
    projectInfoItem->setFlags(Qt::NoItemFlags);
    projectInfoItem->setTextColor(Qt::black);
    projectInfoItem->setText(projectInfoDescription);
    projectInfoTable->setItem(1,3, projectInfoItem);

    projectInfoItem = new QTableWidgetItem();
    projectInfoItem->setText(SegmentationLevels);
    projectInfoItem->setFlags(Qt::NoItemFlags);
    projectInfoItem->setTextColor(Qt::red);
    projectInfoTable->setItem(1,4, projectInfoItem);

}
    blank = new QTableWidgetItem(tr(" "));
    blank->setBackgroundColor(Qt::white);
    blank->setFlags(Qt::NoItemFlags);
    projectInfoTable->setItem(0,6,blank);
    blank = new QTableWidgetItem(tr(" "));
    blank->setBackgroundColor(Qt::white);
    blank->setFlags(Qt::NoItemFlags);
    projectInfoTable->setItem(0,7,blank);
    blank = new QTableWidgetItem(tr(" "));
    blank->setBackgroundColor(Qt::white);
    blank->setFlags(Qt::NoItemFlags);
    projectInfoTable->setItem(1,7,blank);
    blank = new QTableWidgetItem(tr(" "));
    blank->setBackgroundColor(Qt::white);
        blank->setFlags(Qt::NoItemFlags);
    projectInfoTable->setItem(0,8, blank);
    projectInfoTable->resizeColumnsToContents ();
    projectInfoTable->blockSignals(false);
    projectInfoItem = new QTableWidgetItem();

    projectInfoDescription  = QString(tr("You may EDIT the RV Type and Characteristics"));

    projectInfoItem->setText(projectInfoDescription);
    projectInfoItem->setFlags(Qt::NoItemFlags);
    projectInfoItem->setTextColor(Qt::red);
    projectInfoItem->setBackgroundColor(Qt::cyan);
    projectInfoTable->setItem(0,5, projectInfoItem);

    projectInfoTable->setColumnCount(6);
    projectInfoTable->resizeColumnsToContents();
    variablesTable->blockSignals(true);
    for (int i = 0; i < NumberVariables; i++){
      variablesTable->item(i,0)->setTextColor(Qt::red);
      variablesTable->item(i,0)->setBackgroundColor(Qt::white);
      variablesTable->item(i,0)->setFlags(Qt::NoItemFlags);
    }
    variablesTable->blockSignals(false);
}

void HPDVARandomVariablesPage::initProjectInfoTable() {
    QFont aFont;
    QColor color( Qt::cyan );
    aFont.setBold(true);
    aFont.setPointSize(14);
    QTableWidgetItem *dummyWidgetItem;
    QTableWidgetItem *projectInfoItem;
    QTableWidgetItem *aProjectName;
    QTableWidgetItem *ToolSelected   = new QTableWidgetItem(tr("Tool You Selected: "));
    QTableWidgetItem *aToolItem      = new QTableWidgetItem(projectType);
    QTableWidgetItem *ProjectName    = new QTableWidgetItem(tr("Project Name: "));

    MasterFilePushButton = new QPushButton(tr("Click to Import from Master File"));
    MasterFilePushButton->setStyleSheet("background-color: rgb(0, 255, 255); color: rgb(255,0, 0)");
    aProjectName   = new QTableWidgetItem(projectName);

    QTableWidgetItem *ProjectOr      = new QTableWidgetItem(tr("   OR"));

    aToolItem->setTextColor(Qt::red);
    aProjectName->setTextColor(Qt::red);
    ProjectOr->setTextColor(Qt::blue);
    ProjectOr->setFont(aFont);

    QString projectInfoDescription;

    QString projectVariableNumberString;

    QTableWidgetItem *projectVariableNumberItem;
    QTableWidgetItem *blank;

    // making column 0 not selectable
    dummyWidgetItem = new QTableWidgetItem("");
    dummyWidgetItem->setFlags(Qt::NoItemFlags);
    projectInfoTable->setItem(0, 0, dummyWidgetItem);
    dummyWidgetItem = new QTableWidgetItem("");
    dummyWidgetItem->setFlags(Qt::NoItemFlags);
    projectInfoTable->setItem(1, 0, dummyWidgetItem);
    // making row 1, columns 3 to 6 not selectable
    for (int i = 3; i <= 6; i++) {

        dummyWidgetItem = new QTableWidgetItem("");
        dummyWidgetItem->setFlags(Qt::NoItemFlags);
        projectInfoTable->setItem(1, i, dummyWidgetItem);
    }

    projectInfoItem = new QTableWidgetItem();

    if ( HPDVAToolsPagePtr->getProjectState() == HPDVAToolsPagePtr->testNewState()){
       projectInfoDescription  = QString(tr("     SELECT Number of RVs: "));
       projectInfoItem->setText(projectInfoDescription);
       projectInfoItem->setBackgroundColor(Qt::cyan);

    } else {
       projectInfoDescription  = QString(tr("Number of RVs Selected: "));
       projectInfoItem->setText(projectInfoDescription);
       projectInfoItem->setTextColor(Qt::black);

       if (projectInfoTable->cellWidget(0,4))
           projectInfoTable->removeCellWidget (0,4);  // remove spin box if exists?
    }
    if (HPDVAToolsPagePtr->getProjectState() == HPDVAToolsPagePtr->testrerunState())
    {
        importAndDisplayOldProject();
        projectVariableNumberString = projectVariableNumberString.number(NumberVariables);
        projectVariableNumberItem = new QTableWidgetItem(projectVariableNumberString);
        projectVariableNumberItem->setTextColor(Qt::red);
        projectVariableNumberItem->setFlags(Qt::NoItemFlags); // no user interaction

        projectInfoTable->setItem(0,4, projectVariableNumberItem);
    }

    projectInfoItem->setFlags(Qt::NoItemFlags); // no user interaction
    projectInfoTable->setItem(0, 3, projectInfoItem);



    if ( HPDVAToolsPagePtr->getProjectState() == HPDVAToolsPagePtr->testNewState()){
       projectInfoTable->setItem(0,5,ProjectOr);
       ProjectOr->setFlags(Qt::NoItemFlags); // no user interaction

       projectInfoTable->setCellWidget(0,6, MasterFilePushButton );
    }

    if ( HPDVAToolsPagePtr->getProjectState() == HPDVAToolsPagePtr->testrerunState()||
         HPDVAToolsPagePtr->getProjectState() == HPDVAToolsPagePtr->testOldState()){

       blank   = new QTableWidgetItem(tr(" "));
       projectInfoTable->blockSignals(true);
       projectInfoTable->setItem(0,5,blank);
       blank = new QTableWidgetItem(tr(" "));
       projectInfoTable->setItem(0,6,blank);
       blank = new QTableWidgetItem(tr(" "));
       projectInfoTable->setItem(0,7,blank);
       blank = new QTableWidgetItem(tr(" "));
       projectInfoTable->setItem(1,7,blank);
       blank = new QTableWidgetItem(tr(" "));
       projectInfoTable->setItem(0,8, blank);
       projectInfoTable->blockSignals(false);
    }

    projectInfoTable->setItem(0,1, ToolSelected);
    projectInfoTable->item(0,1)->setFlags(Qt::NoItemFlags); // no user interaction
    projectInfoTable->item(0,1)->setTextColor(Qt::black);

    projectInfoTable->setItem(0,2, aToolItem);
    projectInfoTable->item(0,2)->setFlags(Qt::NoItemFlags); // no user interaction

    projectInfoTable->setItem(1, 1, ProjectName);
    projectInfoTable->item(1,1)->setFlags(Qt::NoItemFlags); // no user interaction
    projectInfoTable->item(1,1)->setTextColor(Qt::black);

    projectInfoTable->setItem(1, 2, aProjectName);
    projectInfoTable->item(1,2)->setFlags(Qt::NoItemFlags); // no user interaction

    projectInfoItem->setTextColor(Qt::red);

    projectInfoTable->resizeColumnsToContents();

    projectInfoTable->setMaximumHeight(75);
    projectInfoTable->setSizePolicy(QSizePolicy::Preferred,QSizePolicy::Maximum);

   connect (MasterFilePushButton, SIGNAL(clicked(bool)), this, SLOT (MasterFileButtonSelected(bool)));
}

void HPDVARandomVariablesPage::MasterFileButtonSelected(bool){
  // prepare execute dialog, filesDialog
    int ret;

    FilesDialog fileDialog(this, "/MF/MasterFiles/", "HPD_VA Master Files", "all");

    ret = fileDialog.exec();

    if (ret) {
        theMasterFileName = fileDialog.getFileName();
        importAndDisplayMaster();
    }
}

void HPDVARandomVariablesPage::resetButtons(){
    QList<QWizard::WizardButton> buttonlayout;
    buttonlayout << QWizard::Stretch
           << QWizard::NextButton << QWizard::CancelButton ;
    wizard()->setButtonLayout(buttonlayout);
 //   setButtonText(QWizard::CancelButton, "Exit");
}

//  need to complete the file in the output variables page because two possible block files
// one for z is an expression or subroutine and the other for datafile
// on successful compile of fden
// generate the initial fden to create the density file for the variable
void HPDVARandomVariablesPage::generateFdenHeading(){
 // first create the Fortran code using the source file for the density and
 // header information

 // only written for a new project

    QString aLine;
    QString theFileName    = CurrentVariableName + ".f";
    QString theDensityFile = CurrentVariableName + ".den";

    // write to the density function file  in the project
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile denFile(dir.absoluteFilePath(theFileName));

    if (denFile.open(QIODevice::WriteOnly)){
      QTextStream output(&denFile);

      aLine =   "      character*20 denfile ";
      output << aLine + "\n";

      aLine =  "      denfile='" + theDensityFile + "' ";
      output << aLine + "\n";

      aLine =  "      xmin=" + theVariableParameter1[CurrentVariableIndex];
      output << aLine + "\n";

      aLine =  "      xmax=" + theVariableParameter2[CurrentVariableIndex];
      output << aLine+ "\n";

      denFile.close();
    }
}

void  HPDVARandomVariablesPage::setRunNumber(){

    QString aLine;
    int theCount;

    // when starting
    aLine = "1" ;
    theRunNumber = "1";
    theCount = 1;

    HPDVAToolsPagePtr->writeSingleLineFile(theRunListFile, aLine, projectName);
    //  rewrite the file with the count of runs
    HPDVAToolsPagePtr->writeSingleLineFile(theRunFile, QString::number(theCount), projectName);
}

void  HPDVARandomVariablesPage::setOldRunNumber(){

    QString aLine;
    QStringList theRunList;
    int theCount;

    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile aFile(dir.absoluteFilePath(theRunFile));
    QFile aListFile(dir.absoluteFilePath(theRunListFile));

    theCount = 1;

    // if the run list file exists, take the last run number
    // from the file list
    if (aListFile.exists()){
        if (aListFile.open(QIODevice::ReadOnly))
        {
         QTextStream input(&aListFile);

         aLine = input.readLine();

         theRunList = aLine.split(" "); // = aLine + " " + theRunNumber;

         aFile.close();

         int aNum = theRunList.last().toInt();

         theRunNumber = QString::number(aNum);
       }
     } else {
        aLine = "1" ;
        theRunNumber = "1";
        theCount = 1;
    // if the run file does not exist set the run number to 1 and write the file
        HPDVAToolsPagePtr->writeSingleLineFile(theRunListFile, aLine, projectName);
        //  rewrite the file with the count of runs
        HPDVAToolsPagePtr->writeSingleLineFile(theRunFile, QString::number(theCount), projectName);
     //   haveNewRunNumber = true;

    }
}

void  HPDVARandomVariablesPage::readRunList() {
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
