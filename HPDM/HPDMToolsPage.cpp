// copyright 2019 Variability Associates
#include "VariabilityWizard.h"
#include <QCoreApplication>
#include "IntroPage.h"
#include "HPDM/HPDMToolsPage.h"
#include "HPDM/HPDMStatisticsDialog.h"

#include <QRegExp>
#include <QSyntaxHighlighter>
#include <QAbstractItemView>

extern IntroPage *IntroPagePtr;
extern HPDMToolsPage * HPDMToolsPagePtr;

HPDMToolsPage::HPDMToolsPage(QWidget *parent)
    : QWizardPage(parent)
{
    homeDir = QDir::homePath();

    toolNames << "FDist_B5_hazR" << "PS" << "zDataSub" <<  "zsDataSub" << "DataToFunc" << "DeltaDataToFunc" << "DensityAdj"
              << "FullDataSub";
    toolDescriptions << tr("for Failure Distribution/B5-life from Service Data")
                     << tr("for Pearson System Fit from Data or Statistics")
                     << tr("for z datafile generation from subprogram (for SINGLE z)")
                     << tr("for z datafile generation from subprogram (for MULTIPLE z's')")
                     << tr("for z function generation from SIMPLE datafile (for Format 2 data")
                     << tr("for z function generation from subprogram with SMALL delta x's")
                     << tr("for Density Distribution adjustment")
                     << tr("for z function subprogram generation from FULL datafile (for Format 2 data)") ;

    toolImplemented << false << true << true << false << false << true << false << false ;
    theOptionFile    = "tool.opt";  // stores the tool option
    titleTable = nullptr;
    toolsTable = nullptr;
    nameTable = nullptr;
    projectsTable = nullptr;
    layout = nullptr;
    homeDir = QDir::homePath();
    theChoice = 2;
    masterFiles  = "MF";
    dataFiles    = "DAT";
    statisticsDataFiles = "MF/Pearson_Files/Statistics";
    simulDataFiles = "MF/Pearson_Files/Data_List";
    histDataFiles = "MF/Pearson_Files/Histograms";
    densityFiles = "DEN";

    theCompiledTools  = QCoreApplication::applicationDirPath() + "/HPDM/Fortran/CompiledTools/Objects/";
    thePearsonFitTool = "pearsonfit_new.exe";
    theSimulGenTool   = "hist.exe";
    theHistGenTool    = "rdhist5.exe";
    PearsonParmFile   = "pearson.par";    // parameters for Pearson fit plot
    PearsonDataFile   = "ff.dat";         // fit data
    theCumParmFile    = "cum.par";        // parameter file for cumulative plot
    theChoiceFile     = "choice.dat";     // PS choice
    fZFileName        = "f1.den";         // density file
    theSubprogramFile = "zSubName";       // file for zDataSub
    statisticNames << tr("mean") << tr("sigma") << tr("skewness") << tr("kurtosis") <<
                      tr("zmin") << tr("zmax");

    thePlotParameters = QCoreApplication::applicationDirPath() + "/PlotParms/";
    theOptDataFile    = "opt.dat";
    theLifeFile       = "life.plt";
    theHistInputName  = "hist3.dat";  // name required by hist.exe which generates simul.dat
    theSimuInputName  = "simul.dat";  // name required by rdhist5.exe which generates hist.den and life.plt
    toolNumberFile    = "toolNumber.dat";
    datNameFile       = "datName.dat";
}

void HPDMToolsPage::initializePage(){
    // set default state to new project state
    theProjectState = newProject;
    toolName = " ";
    projectName = " ";

    createTitleTable();
    createProjectNameTable();
    createProjectsTable();
    createToolsTable();

    fillTitleTable();
    fillProjectsTable();
    fillProjectNameTable();

    if (IntroPagePtr->getToolCategory()==IntroPage::VATools)
            setTitle(tr("HPD_VA Tools"));
    if (IntroPagePtr->getToolCategory()==IntroPage::OptTools)
            setTitle(tr("HPD_Opt Tools"));
    if (IntroPagePtr->getToolCategory()==IntroPage::OptTools)
            setTitle(tr("HPD_OW Tool"));
    if (IntroPagePtr->getToolCategory()==IntroPage::MTools)
            setTitle(tr("HPD_M Tools"));
  //  fillToolsTable();

    // no back button, and use  Cancel
    QList<QWizard::WizardButton> buttonlayout;
    buttonlayout << QWizard::Stretch  << QWizard::NextButton
                 << QWizard::CancelButton ;
    wizard()->setButtonLayout(buttonlayout);
    defineLayout();
    fillToolsTable();
//int y = toolsTable->rowViewportPosition( 1 );
//int x = toolsTable->columnViewportPosition(1);
 //   QMouseEvent event(QEvent::MouseButtonPress,  QPoint(x,y),
 //                     Qt::LeftButton,
  //                    Qt::LeftButton,
 //                     Qt::NoModifier);
 //   QApplication::sendEvent(toolsTable, &event);
}

void HPDMToolsPage::defineLayout(){
    QScreen *screen = QGuiApplication::primaryScreen();
    QRect theDisplayRect = screen->availableGeometry();
    int theDisplayHeight = theDisplayRect.height();
    int theDisplayWidth = theDisplayRect.width();

    int aHeight;
    int aWidth;

    aHeight = (80*theDisplayHeight)/100; //int(0.80*theDisplayHeight);
    aWidth  = (85*theDisplayWidth)/100; //int(0.85*theDisplayWidth);

    if (layout == nullptr){
        layout = new QGridLayout;
        layout->addWidget ( titleTable, 0, 0, 1, 2 );
        layout->addWidget ( toolsTable, 1, 0, 1, 2 );
        layout->addWidget ( projectsTable, 2, 0, 1, 1 );
        layout->addWidget( nameTable,3,0,1,2 );

        layout->setRowStretch (0, 1 );
        layout->setRowStretch (1, 7 );
        layout->setRowStretch (3, 2 );
        setLayout(layout);
      //  setMinimumSize(1200, 600);
        setMinimumSize(aWidth,aHeight);
        resize(aWidth,aHeight);
    }
}

int HPDMToolsPage::nextId() const
{
    toolsTable->activateWindow();
    toolsTable->setFocus();

   if ( NewProjectRadioButton->isChecked() ){

       if ( toolName == "zDataSub" ){
           return VariabilityWizard::HPD_M_zData_Sub_Page ;
       }
       if ( toolName == "PS" ){
           return VariabilityWizard::HPD_M_Plots_Page;
       }
       if ( toolName == "DeltaDataToFunc" ){
            return VariabilityWizard::HPD_M_OldProject_Page;
       }
   }
    else if (OldProjectRadioButton->isChecked()){
        return VariabilityWizard::HPD_M_OldProject_Page;
    }
    // otherwise stay on the same page
     return VariabilityWizard::HPD_M_Tools_Page;
}

bool HPDMToolsPage::validatePage ()
{
    if (NewProjectRadioButton->isChecked())
    {    theProjectState = newProject;
         projectName =  nameTable->item(0,2)->text();
         if (!createProjectDirectory()) return false;
    }
//    if (OldProjectRadioButton->isChecked()){
//        theProjectState = oldProject;
//        return true;
//    }

    if (toolName == " " || toolName == ""){
        // need to choose a tool
        QMessageBox::warning(this, "", "Please choose a tool !");
        return false;
    }
    writeSingleLineFile(toolNumberFile, theToolNumber, projectName);

    theToolNumber = "";
    if (toolName == "FDist_B5_hazR")
    {
        theToolNumber = "1";
    }
    if (toolName == "PS")
    {
        theToolNumber = "2";
    }
    if (toolName == "zDataSub")
    {
       theToolNumber = "3";
    }
    if (toolName == "zsDataSub")
    {
        theToolNumber = "4";
    }
    if (toolName == "DataToFunc")
    {
        theToolNumber = "5";
    }
    if (toolName == "DeltaDataToFunc")
    {  QMessageBox msgBox;
       theToolNumber = "6";
       // currently do not allow old project
       if (OldProjectRadioButton->isChecked()){
           msgBox.setIcon(QMessageBox::Critical);

           msgBox.setText("Old Project not Allowed for this tool!");
           msgBox.setStandardButtons(QMessageBox::Ok);
           msgBox.setDefaultButton(QMessageBox::Ok);
           msgBox.exec();
           return false;
       }
    }
    if (toolName == "DensityAdj")
    {
        theToolNumber = "7";
    }
    if (toolName == "FullDataSub")
    {
        theToolNumber = "8";

    }
    if (theToolNumber == ""){
        // not implemented
        QMessageBox::warning(this, "", "Not implemented.  Please choose another tool !");
        return false;
    }

    if (OldProjectRadioButton->isChecked()){
        theProjectState = oldProject;
        return true;
    }

    if (toolName == "PS")
    {
        return PSValidation();
    }
    if (toolName == "zDataSub")
    {
        return zDataSubValidation();
    }


    if (toolName == "DeltaDataToFunc")
    {
        return DeltaDataValidation();
    }



       return true;  // go to next page
}

void HPDMToolsPage::createTitleTable()
{
    titleTable = new QTableWidget(2,2);  // Table with 2 rows and 2 columns
    titleTable->horizontalHeader()->hide();
    titleTable->verticalHeader()->hide();
    titleTable->setShowGrid(false);
    titleTable->setMaximumHeight(60);
}

void HPDMToolsPage::fillTitleTable()
{
    QFont aFont;
    aFont.setItalic(true);

    QTableWidgetItem *titleDescriptionItem;
    QTableWidgetItem *addedDescriptionItem;
    titleDescriptionItem = new QTableWidgetItem;
    titleDescriptionItem->setFlags(Qt::NoItemFlags);
    titleTable->setItem(0,0, titleDescriptionItem );
    addedDescriptionItem = new QTableWidgetItem;
    addedDescriptionItem->setFlags(Qt::NoItemFlags);
    titleTable->setItem(1,0, addedDescriptionItem);
    titleDescriptionItem = new QTableWidgetItem;
    addedDescriptionItem = new QTableWidgetItem;
    titleDescriptionItem->setFlags(Qt::NoItemFlags);
    titleDescriptionItem->setTextColor(Qt::red);
    titleDescriptionItem->setFont(aFont);
    titleDescriptionItem->setText(
          tr("CHOOSE a Tool.  Then CHOOSE Old or New Project.     If a New Project, also ENTER Project Name."));
    addedDescriptionItem->setFlags(Qt::NoItemFlags);
    addedDescriptionItem->setTextColor(Qt::blue);
    addedDescriptionItem->setFont(aFont);
    addedDescriptionItem->setText(
          tr("\t\t\t\t\t                Then SELECT Type of Input  AND   ENTER the Input Info."));

    titleTable->setItem(0,1, titleDescriptionItem );
    titleTable->setItem(1,1, addedDescriptionItem);
    titleTable->resizeColumnsToContents();
}

void HPDMToolsPage::createToolsTable()
{
    int toolNumber = toolNames.size();
    QStringList labels;

    labels << tr(" ") << tr("Tool") << tr("Description:  Capabilities  (Computational Technique)");

    toolsTable = new QTableWidget(toolNumber,3);  // one row per tool

    toolsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    toolsTable->horizontalHeader()->setDefaultSectionSize(90);
    toolsTable->setHorizontalHeaderLabels(labels);
#if QT_VERSION >= 0x050000
    toolsTable->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);
#else
    toolsTable->horizontalHeader()->setResizeMode(2, QHeaderView::Stretch);
#endif

    toolsTable->horizontalHeader()->setDefaultAlignment(Qt::AlignLeft);
    toolsTable->verticalHeader()->hide();
    toolsTable->setShowGrid(false);

    connect(toolsTable, SIGNAL(pressed (const QModelIndex &)), this, SLOT(rowSelected(const QModelIndex &)));
}

void HPDMToolsPage::fillToolsTable()
{
    int row;
    row = toolsTable->rowCount() - 1;
    QToolButton *button = new QToolButton;
    button->setIcon(QIcon(":/images/circle.png"));
    QIcon aCircle(":/images/circle.png");
    QIcon aSquare(":/images/square.png");
    QIcon aTriangle(":/images/triangle.png");
    QTableWidgetItem *toolIcon;

    QPalette* palette = new QPalette();
    palette->setColor(QPalette::Highlight,Qt::darkYellow);

     // add the description of the list
     QTableWidgetItem *toolSummaryItem = new QTableWidgetItem(toolSummary);

     toolSummaryItem->setTextColor(Qt::red);
     toolsTable->setItem(row, 2, toolSummaryItem);

    for (int i = toolNames.size()-1; i  >= 0; i--){

       QTableWidgetItem *toolNamesItem = new QTableWidgetItem(toolNames[i]);
       QTableWidgetItem *toolDescriptionItem = new QTableWidgetItem(toolDescriptions[i]);
       QTableWidgetItem *anItem;
       toolIcon = new QTableWidgetItem ( aCircle, "" );  //default
       if (i == 0  || i == 3  || i == 6)
          toolIcon = new QTableWidgetItem ( aCircle, "" );
       if (i== 1   || i == 4)
           toolIcon = new QTableWidgetItem ( aSquare, "" );
       if (i== 2   || i == 5)
           toolIcon = new QTableWidgetItem ( aTriangle, "" );
       toolIcon->setFlags(toolIcon->flags() & ~Qt::ItemIsEditable);
       toolsTable->setItem(i, 0, toolIcon);
       toolNamesItem->setFlags(toolNamesItem->flags() & ~Qt::ItemIsEditable);
       toolsTable->setItem(i, 1, toolNamesItem);
       toolDescriptionItem->setFlags(toolDescriptionItem->flags() & ~Qt::ItemIsEditable);
       toolsTable->setItem(i, 2, toolDescriptionItem);
       if (!toolImplemented[i]){
           toolsTable->selectRow(i);
           for (int j = 0; j < 3; j++){
             anItem = toolsTable->item(i,j);
             toolsTable->setCurrentItem(anItem, QItemSelectionModel::Clear | QItemSelectionModel::Rows);
             anItem->setFlags(Qt::NoItemFlags);
             toolsTable->setCurrentItem(anItem, QItemSelectionModel::NoUpdate | QItemSelectionModel::Rows);
           } // end for j
       }
    }
      toolsTable->setFocus();
      toolsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
      toolsTable->setSelectionMode(QAbstractItemView::SingleSelection);
      toolsTable->clearSelection();  // no default
 //     QModelIndex rowFirstItemIndex = toolsTable->model()->index(1, 0) ;
 //     toolsTable->setFocusPolicy(Qt::StrongFocus);
 //     toolsTable->selectionModel()->setCurrentIndex(rowFirstItemIndex, QItemSelectionModel::ClearAndSelect | QItemSelectionModel::Current | QItemSelectionModel::Rows);
      toolsTable->resizeColumnsToContents();
}

void HPDMToolsPage::fillProjectsTable()
{
    projectsTable->setCellWidget( 0, 1, firstGroup );
    projectsTable->resizeColumnToContents( 1 );
    projectsTable->resizeRowToContents( 0 );
}

void HPDMToolsPage::refillProjectsTable()
{
    projectsTable->setCellWidget( 0, 1, firstGroup );
    projectsTable->resizeColumnToContents( 1 );
    projectsTable->resizeRowToContents( 0 );
}


void HPDMToolsPage::createProjectsTable(){
     QTableWidgetItem *dummyWidgetItem; // for no select
     projectsTable = new QTableWidget(1,6);  // projectsTable has 1 row and 6 columns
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

  //   connect(OldProjectRadioButton, SIGNAL(clicked(bool)), this, SLOT(oldProjectSelected(bool)));
  //   connect(NewProjectRadioButton, SIGNAL(clicked(bool)), this, SLOT(newProjectSelected(bool)));


     for (int i = 0; i < 6 ; i++){
         dummyWidgetItem = new QTableWidgetItem("");
         dummyWidgetItem->setFlags(Qt::NoItemFlags);
         projectsTable->setItem(0, i, dummyWidgetItem);

     }

     connect(OldProjectRadioButton, SIGNAL(clicked(bool)), this, SLOT(oldProjectSelected(bool)));
     connect(NewProjectRadioButton, SIGNAL(clicked(bool)), this, SLOT(newProjectSelected(bool)));

     firstGroup = createFirstGroup();
}

void HPDMToolsPage::createProjectNameTable(){
    QTableWidgetItem *dummyWidgetItem; // for no select


    nameTable  = new QTableWidget(2,3);  // nameTable has 2 rows and 3 columns

    for (int i = 0; i < 2 ; i++){
        for (int j = 0; j < 3 ; j++) {

        dummyWidgetItem = new QTableWidgetItem("");
        dummyWidgetItem->setFlags(Qt::NoItemFlags);
        nameTable->setItem(i, j, dummyWidgetItem);
         }
    }

    nameTable->horizontalHeader()->hide();
    nameTable->verticalHeader()->hide();
    nameTable->setShowGrid(false);

    nameTable->item(0,1)->setTextColor(Qt::black);

    nameTable->item(0,2)->setTextColor(Qt::black);
    nameTable->item(0,2)->setFlags(Qt::ItemIsEnabled | Qt::ItemIsSelectable | Qt::ItemIsEditable );
    connect(nameTable, SIGNAL(itemChanged(QTableWidgetItem*)), this, SLOT(projectNameSlot(QTableWidgetItem*)));
}

void HPDMToolsPage::refillProjectNameTable(){




    nameTable->item(0,1)->setText(tr("Project Name:  "));
    nameTable->item(0,2)->setText(tr("< ENTER the New Project Name here >"));

     QColor color( Qt::cyan );

      nameTable->item(0,2)->setBackgroundColor( color );


     nameTable->resizeColumnsToContents();

}

void HPDMToolsPage::fillProjectNameTable(){


    nameTable->item(0,1)->setText(tr("Project Name:  "));
    nameTable->item(0,1)->setTextColor(Qt::black);

    nameTable->item(0,2)->setText(tr("< ENTER the New Project Name here >"));
    nameTable->item(0,2)->setTextColor(Qt::black);

    QColor color( Qt::cyan );
    nameTable->item(0,2)->setBackgroundColor( color );



     nameTable->resizeColumnsToContents();
}

void  HPDMToolsPage::rowSelected(const QModelIndex &theIndex){
    int theItem = theIndex.row();

    QCursor cursor;

    int tableSize = toolsTable->rowCount();
    if (theItem < tableSize ){ // extra row at end in table
    QString aValue = toolsTable->item ( theItem, 1 )->text();
    toolName = aValue;
    // For a new Project
    cursor.setPos(180,31);

    if(NewProjectRadioButton->isChecked()){
      if (toolName == "zDataSub")  // add radio buttons for zDataSub
      {
        theToolNumber="3";
        clearPSRadioButtons();
        clearPSDataFile();

        setzDataSubRadioButtons();
        fillSubprogramName();
      }
      if (toolName == "DeltaDataToFunc"){
          theToolNumber="6";
          clearPSRadioButtons();
          clearPSDataFile();
      }

      if (toolName == "PS")  // add radio buttons for PS
      {
        theToolNumber="2";
        clearzDataSubRadioButtons();
        setPSRadioButtons();
        setPSDataFile();
      }
      if (toolName != "PS" && toolName != "zDataSub" && toolName != "DeltaDataToFunc" )
      {   
        clearPSRadioButtons();
        clearPSDataFile();
        clearzDataSubRadioButtons();
      }
   }

   }
}

void HPDMToolsPage::projectNameSlot(QTableWidgetItem* theItem){

    int theRow, theCol;
    QString aValue;
    theRow = theItem->row();  theCol = theItem->column();
    if ( theRow == 0 && theCol == 2 ){
         aValue = theItem->text();
         projectName = aValue;
    }
}

void HPDMToolsPage::setzDataSubRadioButtons()
{
    FullFormatRadioButton  = new QRadioButton(tr("Format 1 (Full Factorial)"));
    SimpleFormatRadioButton = new QRadioButton(tr("Format 2 (Central Composite)"));

    secondGroup = createzDataSubGroup();

    projectsTable->setCellWidget(0, 3, secondGroup);

    projectsTable->resizeColumnToContents(3);
    projectsTable->resizeRowToContents(0);
}

void HPDMToolsPage::clearzDataSubRadioButtons()
{
    projectsTable->removeCellWidget(0,3);
}

void HPDMToolsPage::setPSRadioButtons()
{
    createPSRadioButtons();

    thirdGroup = createPsGroup();

    projectsTable->setCellWidget(0, 3, thirdGroup);

    fourthGroup = createStatisticsGroup();
    projectsTable->setCellWidget(0, 4, fourthGroup);

    fifthGroup  = createHistogramGroup();
    projectsTable->setCellWidget(0, 5, fifthGroup);

    projectsTable->resizeColumnsToContents();
    projectsTable->setColumnWidth(4,0);
    projectsTable->setColumnWidth(5,0);
    projectsTable->resizeRowToContents(0);
}

void HPDMToolsPage::createPSRadioButtons()
{
    SimulationLabDataButton  = new QRadioButton(tr("Simulation/Lab Datafile"));
    SimulationLabHistogramButton =new QRadioButton(tr(" Simulation/Lab Histogram"));
    StatisticsButton = new QRadioButton(tr("Statistics (Moments +) only"));
    ByDataFile = new QRadioButton(tr("By Datafile Name"));
    ByValues   = new QRadioButton(tr("By Entering Values"));
    UnevenlySpacedButton = new QRadioButton(tr("Unevenly Spaced Intervals"));
    EvenlySpacedButton   = new QRadioButton(tr("Evenly Spaced Intervals"));

    PsGroup = createPsGroup();

    connect(SimulationLabDataButton, SIGNAL(clicked ( bool )), this, SLOT(buttonSelected( bool )));
    connect(SimulationLabHistogramButton, SIGNAL(clicked ( bool )), this, SLOT(buttonSelected( bool )));
    connect(StatisticsButton, SIGNAL(clicked ( bool )), this, SLOT(buttonSelected( bool )));

    connect(ByValues, SIGNAL(clicked ( bool )), this, SLOT(ValuesSelected( bool )));
    connect(ByDataFile, SIGNAL(clicked ( bool )), this, SLOT(DataFileSelected( bool )));

    connect(EvenlySpacedButton, SIGNAL(clicked ( bool )), this, SLOT(buttonSelected(bool)));
    connect(UnevenlySpacedButton, SIGNAL(clicked ( bool )), this, SLOT(buttonSelected( bool )));
}

void HPDMToolsPage::clearPSRadioButtons()
{
    projectsTable->removeCellWidget(0,3);
    projectsTable->removeCellWidget(0,4);
}

QGroupBox *HPDMToolsPage::createFirstGroup()
{
    QPalette* palette = new QPalette();
    palette->setColor(QPalette::Foreground,Qt::blue);
    NewProjectRadioButton->setPalette(*palette);
    OldProjectRadioButton->setPalette(*palette);
    QGroupBox *groupBox = new QGroupBox();

    NewProjectRadioButton->setChecked(true);

    QVBoxLayout *vbox = new QVBoxLayout(nullptr);
    vbox->addWidget(OldProjectRadioButton);
    vbox->addWidget(NewProjectRadioButton);

    vbox->addStretch(1);
    groupBox->setLayout(vbox);

    return groupBox;
}

QGroupBox *HPDMToolsPage::createzDataSubGroup()
{
    QPalette* palette = new QPalette();
    palette->setColor(QPalette::Foreground,Qt::blue);

    FullFormatRadioButton->setPalette(*palette);
    SimpleFormatRadioButton->setPalette(*palette);

    QGroupBox *groupBox = new QGroupBox(tr ("SELECT Type of Input"));
    groupBox->setAlignment(Qt::AlignHCenter); // title alignment only

    FullFormatRadioButton->setChecked(true);

    QVBoxLayout *vbox = new QVBoxLayout(nullptr);
    vbox->addWidget(FullFormatRadioButton);
    vbox->addWidget(SimpleFormatRadioButton);

    vbox->addStretch(1);
    groupBox->setLayout(vbox);

    return groupBox;
}

QGroupBox *HPDMToolsPage::createPsGroup()
{
    QPalette* palette = new QPalette();
    palette->setColor(QPalette::Foreground,Qt::blue);

    SimulationLabDataButton->setPalette(*palette);
    SimulationLabHistogramButton->setPalette(*palette);
    StatisticsButton->setPalette(*palette);

    QGroupBox *groupBox = new QGroupBox(tr ("SELECT Type of Input"));
    groupBox->setAlignment(Qt::AlignHCenter); // title alignment only

    SimulationLabDataButton->setChecked(true);

    QVBoxLayout *vbox1 = new QVBoxLayout(0);
    vbox1->addWidget(SimulationLabDataButton);
    vbox1->addWidget(SimulationLabHistogramButton);
    vbox1->addWidget(StatisticsButton);

    vbox1->addStretch(1);
    groupBox->setLayout(vbox1);

    return groupBox;
}

QGroupBox *HPDMToolsPage::createStatisticsGroup()
{
    QPalette* palette = new QPalette();
    palette->setColor(QPalette::Foreground,Qt::blue);

    ByDataFile->setPalette(*palette);
    ByValues->setPalette(*palette);

    QGroupBox *groupBox = new QGroupBox(tr ("SELECT Statistics Input"));
    groupBox->setAlignment(Qt::AlignHCenter); // title alignment only

    ByDataFile->setChecked(true);

    QVBoxLayout *vbox1 = new QVBoxLayout(nullptr);
    vbox1->addWidget(ByDataFile);
    vbox1->addWidget(ByValues);

    vbox1->addStretch(1);
    groupBox->setLayout(vbox1);

    return groupBox;
}

QGroupBox *HPDMToolsPage::createHistogramGroup()
{
    QPalette* palette = new QPalette();
    palette->setColor(QPalette::Foreground,Qt::blue);

    EvenlySpacedButton->setPalette(*palette);
    UnevenlySpacedButton->setPalette(*palette);

    QGroupBox *groupBox = new QGroupBox(tr ("SELECT Histogram Type"));
    groupBox->setAlignment(Qt::AlignHCenter); // title alignment only

    EvenlySpacedButton->setChecked(true);

    QVBoxLayout *vbox1 = new QVBoxLayout(nullptr);
    vbox1->addWidget(EvenlySpacedButton);
    vbox1->addWidget(UnevenlySpacedButton);

    vbox1->addStretch(1);
    groupBox->setLayout(vbox1);

    return groupBox;
}

// Respond to the button click that selects "old project"
void HPDMToolsPage::oldProjectSelected(bool b){
    // delete the request for a new project name
    if (b){
       theProjectState = oldProject;
       nameTable->item(0,1)->setText("");
       nameTable->item(0,2)->setText("");
       nameTable->item(0,2)->setBackgroundColor(Qt::white);
       nameTable->item(1,1)->setText("");
       nameTable->item(1,2)->setText("");
       nameTable->item(1,2)->setBackgroundColor(Qt::white);

       clearPSRadioButtons();
       clearzDataSubRadioButtons();
    }
}

// Respond to the button  click that selects a "new project"
void HPDMToolsPage::newProjectSelected(bool b){
    // request a new project name
    if (b){
        theProjectState = newProject;
    //    createProjectNameTable();
        refillProjectNameTable();  // table was cleared
    }
}

// Use the input project name to create a project directory
bool HPDMToolsPage::createProjectDirectory(){

    QString projectDirName;
    int len;

    if (projectName == tr("< ENTER the New Project Name here >")){
        // need to enter a project name
        QMessageBox::warning(this, "", "Please ENTER a project name !");
        return false;
    }
    QDir dir(homeDir.absoluteFilePath(projectName));
    len = 0;
    if (dir.exists()){
        // project name already exists, choose another name
        QMessageBox::warning(this, "", "The project name already exists, choose another name !");
        return false;
    }

    // Create a new directory with the project name
    projectDirName = homeDir.absoluteFilePath(projectName);
    dir.mkdir(projectDirName);

    QString aCommand = "/bin/chmod 777 " + projectDirName;

    char command[256];
 //   int len;
    QByteArray ba;
    const char * str;
    ba = aCommand.toLatin1();
    str = ba.data();
    // len = strlen(str);
    sprintf(command, "%s", str);
    len = system(command);
    len++;

    dir.cd(projectDirName);
    QDir::setCurrent(projectDirName);

    return true;
}

void HPDMToolsPage::writeSingleLineFile(QString fileName, QString theData, QString project){
    bool opensOK;
    QDir  homeDir = QDir::homePath();
    // write to the file in the project
    QDir dir(homeDir.absoluteFilePath(project));
    QFile aFile(dir.absoluteFilePath(fileName));

    if (aFile.exists()) aFile.remove();
    opensOK = aFile.open(QIODevice::WriteOnly);
    if (opensOK){
       QTextStream output(&aFile);
       output << theData;
     }
     aFile.close();
}

void HPDMToolsPage::buttonSelected( bool ){

    QColor color( Qt::cyan );

    if (SimulationLabDataButton->isChecked()){
        nameTable->item(1,1)->setText(tr("Simulation/Lab Datafile Name:"));
        nameTable->item(1,2)->setText(tr("< ENTER the Datafile Name that contains the Simulation/Lab Data (Must Exist in your MF/Pearson_Files/Data_Lists directory) >"));
        nameTable->item(1,2)->setBackgroundColor( color );
        nameTable->item(1,2)->setTextColor(Qt::black);
        nameTable->item(1,2)->setFlags(Qt::ItemIsEnabled | Qt::ItemIsSelectable | Qt::ItemIsEditable );

        theOptString = "1 2 5";
        theChoice = 1;
        projectsTable->setColumnWidth(4,0);
        projectsTable->setColumnWidth(5,0);
        nameTable->resizeColumnsToContents();
    }

    if (SimulationLabHistogramButton->isChecked()){
        nameTable->item(1,1)->setText(tr("Histogram Datafile Name:"));
        nameTable->item(1,2)->setText(tr("< ENTER the Datafile Name that contains the Histogram Data (Must Exist in your MF/Pearson_Files/Histograms directory) >"));
        nameTable->item(1,2)->setBackgroundColor( color );
        nameTable->item(1,2)->setTextColor(Qt::black);
        nameTable->item(1,2)->setFlags(Qt::ItemIsEnabled | Qt::ItemIsSelectable | Qt::ItemIsEditable );

        theOptString = "1 2 5";
        theChoice = 3;
        projectsTable->resizeColumnsToContents();
        projectsTable->setColumnWidth(4,0);
        projectsTable->resizeColumnToContents(5);

        if (UnevenlySpacedButton->isChecked()){
            theChoice  = 3;
        }
         if (EvenlySpacedButton->isChecked()){
            theChoice = 2;
        }
        nameTable->resizeColumnsToContents();
    }

    if (StatisticsButton->isChecked()  ){
       nameTable->item(1,1)->setText(tr("Datafile Name:"));
       nameTable->item(1,2)->setText(tr("< ENTER Datafile Name that contains the Statistics (Must Exist in your MF/Pearson_Files/Statistics directory)>"));
       nameTable->item(1,2)->setBackgroundColor( color );
       nameTable->item(1,2)->setTextColor(Qt::black);
       nameTable->item(1,2)->setFlags(Qt::ItemIsEnabled | Qt::ItemIsSelectable | Qt::ItemIsEditable );

       theOptString = "2 2 5";
       theChoice = 4;

       ByDataFile->click();

       projectsTable->resizeColumnsToContents();
       projectsTable->setColumnWidth(5,0);
       projectsTable->resizeColumnToContents(4);
       nameTable->resizeColumnsToContents();
    }
}

void HPDMToolsPage::refillTitleTable()
{
    if (theChoice ==1 ){
        titleTable->item(0,1)->setText(tr("CHOOSE a Tool.     Then SELECT Type of Input." ));

        titleTable->resizeColumnToContents(1);
        titleTable->setFixedHeight(40);
        titleTable->setColumnWidth(0,60);
    } else {
        titleTable->item(0,1)->setText(tr("CHOOSE a Tool.     Then SELECT Type of Input    AND    ENTER the Input Datafile Name." ));
        titleTable->resizeColumnToContents(1);
        titleTable->setFixedHeight(40);
        titleTable->setColumnWidth(0,60);
    }
}
/*
void HPDMToolsPage::setFullDataFile()
{
    QColor color( Qt::cyan );

        aLabel->setText(tr("Lab Datafile Name:"));
        theName->setText(tr("< ENTER the Datafile Name that contains the Lab Data (Must Exist in your DAT directory) >"));
        theName->setBackgroundColor( color );
        theOptString = "1 2 5";
        theChoice = 1;



    projectsTable->setColumnWidth(0,90);
    nameTable->resizeColumnsToContents();
}

void HPDMToolsPage::clearFullDataFile(){
    nameTable->item(1,1)->setText("");
    nameTable->item(1,2)->setText("");
}
*/
void HPDMToolsPage::setDeltaDataFile()
{
    QColor color( Qt::cyan );

        nameTable->item(1,1)->setText(tr("Formula Fileame:"));
        nameTable->item(1,2)->setText(tr("< ENTER the Filename that will contain the generated Formula (Will be placed in your MF/zSubprograms directory) >"));

        nameTable->item(1,2)->setBackgroundColor( color );
        nameTable->item(1,2)->setTextColor(Qt::black);
        nameTable->item(1,2)->setFlags(Qt::ItemIsEnabled | Qt::ItemIsSelectable | Qt::ItemIsEditable );

        theOptString = "1 2 5";
        theChoice = 1;

    projectsTable->setColumnWidth(0,90);
    nameTable->resizeColumnsToContents();

    projectsTable->setColumnWidth(0,90);
    nameTable->resizeColumnsToContents();
}

void HPDMToolsPage::clearDeltaDataFile(){
    nameTable->item(1,1)->setText("");
    nameTable->item(1,2)->setText("");
}

 void HPDMToolsPage::setPSDataFile()
 {
     QColor color( Qt::cyan );
     if (SimulationLabDataButton->isChecked()){
         nameTable->item(1,1)->setText(tr("Simulation/Lab Datafile Name:"));
         nameTable->item(1,1)->setTextColor(Qt::black);
         nameTable->item(1,2)->setText(tr("< ENTER the Datafile Name that contains the Simulation/Lab Data (Must Exist in your MF/Pearson_Files/Data_Lists directory) >"));
         nameTable->item(1,2)->setBackgroundColor( color );
         nameTable->item(1,2)->setTextColor(Qt::black);
         nameTable->item(1,2)->setFlags(Qt::ItemIsEnabled | Qt::ItemIsSelectable | Qt::ItemIsEditable );


         theOptString = "1 2 5";
         theChoice = 1;

         projectsTable->setColumnWidth(0,90);
         nameTable->resizeColumnsToContents();
     }
     if (StatisticsButton->isChecked()  ){
        nameTable->item(1,1)->setText(tr("Datafile Name:"));
        nameTable->item(1,2)->setText(tr("< ENTER Datafile Name that contains the Statistics (Must Exist in your MF/Pearson_Files/Statistics directory)>"));
        nameTable->item(1,2)->setBackgroundColor( color );
        nameTable->item(1,2)->setTextColor(Qt::black);
        nameTable->item(1,2)->setFlags(Qt::ItemIsEnabled | Qt::ItemIsSelectable | Qt::ItemIsEditable );

        theOptString = "2 2 5";
        theChoice = 4;

        ByDataFile->click();

     }

     projectsTable->setColumnWidth(0,90);
     nameTable->resizeColumnsToContents();
 }

 void HPDMToolsPage::clearPSDataFile(){
     if (nameTable->item(1,1) != nullptr){
     nameTable->item(1,1)->setText("");
     nameTable->item(1,2)->setText("");
     nameTable->item(1,2)->setBackgroundColor(Qt::white);
     }
 }


 void HPDMToolsPage::ValuesSelected( bool b){
     if (b){

         nameTable->item(1,1)->setText("");
         nameTable->item(1,2)->setText("");
         nameTable->item(1,1)->setBackgroundColor(Qt::white);
         nameTable->item(1,2)->setBackgroundColor(Qt::white);
         nameTable->resizeColumnsToContents();
         nameTable->resizeRowsToContents();
         HPDMStatisticsDialog statisticsDialog(this, projectName);
         statisticsDialog.exec();
     }
 }

 void HPDMToolsPage::DataFileSelected( bool b){
     QColor color( Qt::cyan );
     if (b){

      nameTable->item(1,1)->setText(tr("Datafile Name:"));
      nameTable->item(1,2)->setText(tr("< ENTER Datafile Name that contains the Statistics (Must Exist in your MF/Pearson_Files/Statistics directory)>"));
      nameTable->item(1,2)->setBackgroundColor( color );
      nameTable->item(1,2)->setTextColor(Qt::black);
      nameTable->item(1,2)->setFlags(Qt::ItemIsEnabled | Qt::ItemIsSelectable | Qt::ItemIsEditable );

      nameTable->resizeColumnsToContents();
      nameTable->resizeRowsToContents();
     }
 }

 void HPDMToolsPage::fillSubprogramName(){

      QColor color( Qt::cyan );

      nameTable->item(1,1)->setText(tr(" Subprogram File Name:   "));
      nameTable->item(1,1)->setTextColor(Qt::black);
      nameTable->item(1,2)->setText(tr("< ENTER the Subprogram Filename (Must Exist in your MF/zSubprograms directory) >"));
      nameTable->item(1,2)->setBackgroundColor( color );
      nameTable->item(1,2)->setTextColor(Qt::black);
      nameTable->item(1,2)->setFlags(Qt::ItemIsEnabled | Qt::ItemIsSelectable | Qt::ItemIsEditable );

      nameTable->resizeColumnsToContents();
      nameTable->resizeRowsToContents();
 }

 QString HPDMToolsPage::getSubprogramName(){
         return SubprogramName;
  }

 bool HPDMToolsPage::setSubprogramName()
 {
     QString SubprogramDir = masterFiles + "/zSubprograms";
     SubprogramName = nameTable->item(1,2)->text();
     //check for existance
    if (!checkExistance(SubprogramDir,SubprogramName))
    {
        QMessageBox::warning(this, "", "Please ENTER a valid Subprogram Filename !");
        return false;
    }

    // if exists, copy to project
    return copyToProject(SubprogramDir, SubprogramName);
 }

 // just check for existance

 bool  HPDMToolsPage::checkExistance( QString aDir, QString aName)
 {
     QDir dir(homeDir.absoluteFilePath(aDir));  //file must be in the directory
     QFile inputFile(dir.absoluteFilePath(aName));

     if ( inputFile.exists()) return true;
     return false;
 }

 // Check that the subprogram compiles into an object file that will be linked on the next page
 int  HPDMToolsPage::compileSub() {

     int len;

     QString theFileName = SubprogramName;

 //    QString prog = "ifort -mcmodel=medium -diag-file=errorfile.txt  -c  "
        //        + theFileName;
     // compile the subprogram function file into the project directory
     QString prog = "gfortran -c " + theFileName  + " > errorfile.txt ";
     len = executeProg(prog);

     QFile theErrors("errorfile.txt");
     len = len + int(theErrors.size());
     if (len != 1){
         // display error, and return to page
     }
     return len;
 }

 bool HPDMToolsPage::zDataSubValidation(){
     int len;
     if (setSubprogramName()){
         theChoice = 0;
         if (FullFormatRadioButton->isChecked())
             FormatNumber = 1;
         if (SimpleFormatRadioButton->isChecked())
             FormatNumber = 2;
         theOptString = QString::number(FormatNumber);
         writeSingleLineFile(theOptDataFile, theOptString, projectName);  // for old project
         writeSingleLineFile(theChoiceFile, QString::number(theChoice), projectName);
         writeSingleLineFile(theSubprogramFile, SubprogramName, projectName);
         len = compileSub();
         if (len != 1){
              // display error, and return to page
                    QMessageBox msgBox;
                    QString theErrors;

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
                    return false;
         }
     }  else {
         return false;
     }
     return true;
 }

  bool HPDMToolsPage::PSValidation(){
      QString MsgChoice1 = tr("Your data must be in the format of <font color=\"red\">1</font> number per line &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;");

    //   QString MsgChoice1 = tr("Your data must be in the format of &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;<br>&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;one line per event.");
       QString MsgChoice2 = tr("Your data must be in the format of <font color=\"red\">2</font> numbers per line: &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;<br>&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp; Mid-point of bin &nbsp;&nbsp;&nbsp;&nbsp; # of events in bin");
       QString MsgChoice3 = tr("Your data must be in the format of <font color=\"red\">3</font> numbers per line: &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;<br>&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp; For each bin:<br>&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp; Left endpt &nbsp;&nbsp;&nbsp;&nbsp; Right endpt &nbsp;&nbsp;&nbsp;&nbsp; # of events");
       QString MsgChoice4 = tr("Your data must be in the format as shown below: &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;<br>");
       QString l1 = "<br>&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp; mean &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp; = &nbsp;&nbsp;9.0";
       QString l2 = "<br>&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp; sigma &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp; = &nbsp;&nbsp;2.067";
       QString l3 = "<br>&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp; skewness&nbsp;&nbsp;&nbsp;= &nbsp;&nbsp;0.0";
       QString l4 = "<br>&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp; kurtosis&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;= &nbsp;&nbsp;3.03";
       QString l5 = "<br>&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp; zmin &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp; = &nbsp;&nbsp;1.0";
       QString l6=  "<br>&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp; zmax &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp; = &nbsp;&nbsp;17.0";
       MsgChoice4 = MsgChoice4 + l1 + l2 + l3 +l4 + l5 + l6;
       QMessageBox msgBox;

      writeSingleLineFile(theOptDataFile, theOptString, projectName);
      writeSingleLineFile(theChoiceFile, QString::number(theChoice), projectName);

      if (!setDatafileName())
          return false;
      msgBox.setWindowTitle(tr("Just Checking"));
      if (theChoice == 1)
      {    msgBox.setText(MsgChoice1);

           msgBox.exec();
      }
      if (theChoice == 2)
      {    msgBox.setText(MsgChoice2);
           msgBox.exec();
      }
      if (theChoice == 3)
      {    msgBox.setText(MsgChoice3);
           msgBox.exec();
      }

      if (theChoice == 4 && ByDataFile->isChecked())
      {    msgBox.setText(MsgChoice4);
           msgBox.exec();
      }
      if (theChoice == 1){
              // use the .dat file to generate hist.den and life.plt
              generateHist();
      }
      if (theChoice == 3){
              // use the .dat file to generate simul.dat
              generateSimul();
      }
      if (theChoice == 2  ){
              // execute pearson fit
              executePearson();
      }
      if (theChoice == 4  ){
              if (ByDataFile->isChecked()){
                  prepareMoments();
                  // write out the moments and zmin and zmax

              }
              if (ByValues->isChecked()){

                  if (!ckMoments){
                      return false;
                  }
                  writeSingleLineFile(theLifeFile, momentString , projectName);
              }

              // execute pearson fit
              executePearsonMoment();
          }
      createPearsonParameters(projectName);
      createCumParameters( projectName );
      correctParmsForScale( projectName );  // xaxis and y axis format and precision
      generateCumPlot();
      generateDenPlot();
      return true;
  }

  // validate the data file and copy it to the project
  bool HPDMToolsPage::setDatafileName()
  {
      QString DirDataFile = QDir::homePath() + "/" + masterFiles;

      DatafileName = nameTable->item(1,2)->text();
      //check for existance
      if (theChoice == 4  && ByDataFile->isChecked()){
          DirDataFile = DirDataFile + "/Pearson_Files/Statistics";
          if (!checkExistance(DirDataFile, DatafileName))
          {
              QMessageBox::warning(this, "", tr("Please ENTER a valid Datafile Name  !"));
              return false;
          } else {
              // copy the moments datafile to the project directory
              copyToProject(DirDataFile, DatafileName);
          }
      }
      if (theChoice == 1){
           DirDataFile = DirDataFile + "/Pearson_Files/Data_Lists";
           if (!checkExistance(DirDataFile, DatafileName))
           {
               QMessageBox::warning(this, "", tr("Please ENTER a valid Datafile Name  !"));
               return false;
           } else {
               // copy the datafile to the project directory
               copyToProject(DirDataFile, DatafileName);
           }

       }
      if (theChoice == 2  || theChoice == 3){
           DirDataFile = DirDataFile + "/Pearson_Files/Histograms";
           if (!checkExistance(DirDataFile, DatafileName))
           {
               QMessageBox::warning(this, "", tr("Please ENTER a valid Datafile Name  !"));
               return false;
           } else {
               // copy the datafile to the project directory
               copyToProject(DirDataFile, DatafileName);
           }

       }

/*
       if (theChoice >=1 && theChoice <= 3){
             if (!checkExistance(dataFiles, DatafileName))
             {
              QMessageBox::warning(this, "", tr("Please ENTER a valid Datafile Name  !"));
              return false;
             }  else {
                 // copy the datafile to the project directory
                 copyToProject(dataFiles, DatafileName);

             }
      }
*/
     // copy the datafile to the project directory
          writeSingleLineFile(datNameFile, DatafileName, projectName);
     return true;
  }

  void   HPDMToolsPage::executePearson(){
      // copy the chosen data file to life.plt
      // the pearson fit uses opt.dat and life.plt
      // to generate the fit
      int len;

      QString prog;
      QDir dir(homeDir.absoluteFilePath(projectName));
      QString thePath = QDir::homePath() + "/" + projectName + "/";
      QFile lifeFile(dir.absoluteFilePath(theLifeFile));
      QFile dataFile(dir.absoluteFilePath(DatafileName));
      len = QDir::setCurrent(thePath);

      if (lifeFile.exists())
          lifeFile.remove();

      if (dataFile.exists()){
        len = dataFile.copy(DatafileName, theLifeFile);
      }

      prog = theCompiledTools + thePearsonFitTool;
      len = executeProg(prog);

      len++;  // should do error check
      // now execute the generation of the plot
      // parameters
  }

  void   HPDMToolsPage::executePearsonMoment(){

      // the pearson fit uses opt.dat and life.plt
      // to generate the fit
 
      int len;

      QString prog;

      prog = theCompiledTools + thePearsonFitTool;
      len = executeProg(prog);
  
      // now execute the generation of the plot
      // parameters
            len++;
 }

  void   HPDMToolsPage::generateSimul(){
      // use the data file to generate simul.dat
      int len;

      QString prog;
      QDir dir(homeDir.absoluteFilePath(projectName));
      QString thePath = QDir::homePath() + "/" + projectName + "/";

      QFile dataFile(dir.absoluteFilePath(DatafileName));
      QFile theDataInputFile(dir.absoluteFilePath(theHistInputName));
      len = QDir::setCurrent(thePath);
      // if the data file name is hist3.dat, it is already copied
      if (DatafileName != theHistInputName){
      if (theDataInputFile.exists())
          theDataInputFile.remove();

      if (dataFile.exists()){
        len = dataFile.copy(DatafileName, theHistInputName);
      }
      }
      prog = theCompiledTools + theSimulGenTool;
      len = executeProg(prog);


      prog = theCompiledTools + theHistGenTool;
      len = executeProg(prog);


      prog = theCompiledTools + thePearsonFitTool;
      len = executeProg(prog);


      len++;  // should do error check
      // now execute the generation of the plot
      // parameters
  }

  void   HPDMToolsPage::generateHist(){
      // use the data file to generate hist.den and life.plt
      int len;

      QString prog;
      QDir dir(homeDir.absoluteFilePath(projectName));
      QString thePath = QDir::homePath() + "/" + projectName + "/";

      QFile dataFile(dir.absoluteFilePath(DatafileName));
      QFile theDataInputFile(dir.absoluteFilePath(theSimuInputName));
      len = QDir::setCurrent(thePath);

      // if the same name is used for the input to the tool
      // the name was already copied
      if ( DatafileName != theSimuInputName){
      if (theDataInputFile.exists())
          theDataInputFile.remove();

      if (dataFile.exists()){
        len = dataFile.copy(DatafileName, theSimuInputName);
        }
      }

      prog = theCompiledTools + theHistGenTool;
      len = executeProg(prog);

      prog = theCompiledTools + thePearsonFitTool;
      len = executeProg(prog);

      len++;  // should do error check
      // now execute the generation of the plot
      // parameters
  }

  void HPDMToolsPage::createPearsonParameters(QString project){

      QString theHome = QDir::homePath() + "/" + project + "/";

      QDir dir(homeDir.absoluteFilePath(project));
      QFile varFile(dir.absoluteFilePath(PearsonDataFile));

      QString PearsonParmFileName = theHome + PearsonParmFile;
      QString PearsonParmDirName =  thePlotParameters;
      QString aLine;
      QString yLine;

      // create title
      aLine = tr("   title ") + '"' + projectName   + tr("  Density Distribution") +  '"';

      QString plotHeadParamFile = PearsonParmDirName + "p1.par";
      QString plotTailParamFile = PearsonParmDirName + "p2.par";
      QString plotSub3ParmFile  = PearsonParmDirName + "p3.par";
      QString plotSub3MParmFile = PearsonParmDirName + "p3M.par";
      QString plotSub4ParmFile  = PearsonParmDirName + "p4.par";
      QString plotSub5ParmFile  = PearsonParmDirName + "p5.par";
      QString plotSub5MParmFile = PearsonParmDirName + "p5M.par";

      QString aLines;

      QFile headFile(plotHeadParamFile);       // p1.par
      QFile tailFile(plotTailParamFile);       // p2.par
      QFile sub3ParamFile(plotSub3ParmFile);   // p3.par
      QFile sub3MParamFile(plotSub3MParmFile); // p3M.par
      QFile sub4ParamFile(plotSub4ParmFile);   // p4.par
      QFile sub5ParamFile(plotSub5ParmFile);   // p5.par
      QFile sub5MParamFile(plotSub5MParmFile); // p5M.par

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

           }  //end if open

          if ( denParmFile.open(QIODevice::Append) && sub3ParamFile.open(QIODevice::ReadOnly) &&
               sub3MParamFile.open(QIODevice::ReadOnly) && sub5MParamFile.open(QIODevice::ReadOnly) &&
               sub4ParamFile.open(QIODevice::ReadOnly) && sub5ParamFile.open(QIODevice::ReadOnly)){
               QTextStream output(&denParmFile);
               QTextStream inputTail3(&sub3ParamFile);
               QTextStream inputTail3M(&sub3MParamFile);
               QTextStream inputTail4(&sub4ParamFile);
               QTextStream inputTail5(&sub5ParamFile);
               QTextStream inputTail5M(&sub5MParamFile);
               output << aLine + "\n";  // write out the subtitle
               if (theChoice == 4){
                    aLines = inputTail3M.readAll();  //read p3M
               }else {
                    aLines = inputTail3.readAll();  //read p3
               }
               output << aLines + "\n";  // adding the  parameter set for the xaxis

                 // fprintf(fp,"   xaxis  label \"Z      ( %s, Zmean = %s )\" \n",ndata1,ndata2);
               aLine = tr("   xaxis  label ") + '"' + tr("Z      ( ")  + theType + ",  " + tr("Zmean = ") +
                        numbers[1] + " )" + '"' ;

               output << aLine + "\n";

               aLines = inputTail4.readAll();  // read p4

               output << aLines;

               output << yLine + "\n";
               if (theChoice == 4){
                aLines = inputTail5M.readAll();  // read p5M
               }else {
                aLines = inputTail5.readAll();  // read p5
               }
               output << aLines;

               denParmFile.close();
               sub3ParamFile.close();
               sub3MParamFile.close();
               sub4ParamFile.close();
               sub5ParamFile.close();
               sub5MParamFile.close();
          }
  }

  // xaxis and y axis format and precision for density plot
  void HPDMToolsPage::correctParmsForScale(QString project){

      QString theHome = QDir::homePath() + "/" + project + "/";

      QString PearsonParmFileName = theHome + PearsonParmFile;

      QFile denParmFile(PearsonParmFileName);  // pearson.par

      QString theCumParmFileName = theHome + theCumParmFile;

      QFile cumParmFile(theCumParmFileName);  //cum.par

      QString newXFormat, newXPrecision;
      QString newYFormat, newYPrecision;

      double theZMean, fZMean;

      denParmFile.open(QIODevice::Append);
      QTextStream output(&denParmFile);

      cumParmFile.open(QIODevice::Append);
      QTextStream output2(&cumParmFile);

      // test the mean for E format
      theZMean = numbers[1].toDouble();
      if (theZMean <= 0.1  || theZMean >= 100000.0){
          newXFormat = "    xaxis  ticklabel format exponential";
          output << newXFormat + "\n";  //adding the new Format to the parameter file
          output2 << newXFormat + "\n";  //adding the new Format to the parameter file
      }
      newXPrecision = "";
         // test the mean for precision

      if (theZMean  >   1000.0) {
          newXPrecision = "    xaxis  ticklabel prec 1";
      }
      if (theZMean >= 10000.0) {
         newXPrecision = "    xaxis  ticklabel prec 0";
      }
      if (newXPrecision != ""){
          output << newXPrecision + "\n";  //adding the new precision to the parameter file
          output2 << newXPrecision + "\n";
      }
      fZMean = getFZMax();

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

 double HPDMToolsPage::getFZMax(){
     // read from f1.den to determine the max
     QDir dir(homeDir.absoluteFilePath(projectName));
     QFile fZFile(dir.absoluteFilePath(fZFileName));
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
 void HPDMToolsPage::createCumParameters( QString project ){
      QString theHome = QDir::homePath() + "/" + project + "/";
      QString theCumParmFileName = theHome + theCumParmFile;
      // create subtitle
      QDateTime today = QDateTime::currentDateTime();
      QString aLine;
      QString plotHeadParamFile =  thePlotParameters + "cumhead.par";
      QString plotTailParamFile =  thePlotParameters + "cumtail.par";
      QString aLines;

      QFile headFile(plotHeadParamFile);
      QFile tailFile(plotTailParamFile);
      QFile cumParmFile(theCumParmFileName);  //cum.par

      aLine = tr("   subtitle ") + '"' + tr("Project Name: ")  +  projectName + today.toString("  (MM/dd/yy)")  + '"';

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

 // use xmgrace to generate a jpeg  and a ps file of the cumulative density plot
 void  HPDMToolsPage::generateCumPlot(){
     int len;
     len = 0;
     len = system("xmgrace -hardcopy -hdevice JPEG -autoscale xy -printfile outcum.jpeg -p cum.par cum.dat");
     len = system("xmgrace -hardcopy -hdevice PostScript -autoscale xy -printfile outcum.ps -p cum.par cum.dat");
     len++;
 }

 // use xmgrace to generate a jpeg file  and a ps file of the density plot
 void  HPDMToolsPage::generateDenPlot(){
     int len;
     len = 0;
     len = system("xmgrace -hardcopy -hdevice JPEG -autoscale xy -printfile outden.jpeg -p pearson.par f1.den");
     len = system("xmgrace -hardcopy -hdevice PostScript -autoscale xy -printfile outden.ps -p pearson.par f1.den");
     len++;
  }

 bool  HPDMToolsPage::copyToProject(QString DirName, QString FileName){

     QDir dir(homeDir.absoluteFilePath(projectName));
     QFile tmpFile(dir.absoluteFilePath(FileName));

     QDir fromDir(homeDir.absoluteFilePath(DirName)); //file must be in the directory
     QString thePath = QDir::homePath() + "/" + projectName + "/";
     int len;
     QFile inputFile(fromDir.absoluteFilePath(FileName));

     if ( !inputFile.exists()) return false;  // add error check

     len = QDir::setCurrent(thePath);

     if (tmpFile.exists())
         tmpFile.remove();  // remove file in project if it exists

     len = inputFile.copy(FileName);

     return len;
 }

 void HPDMToolsPage:: prepareMoments(){

     QDir dir(homeDir.absoluteFilePath(projectName));

     QFile aFile(dir.absoluteFilePath(DatafileName));

     QString aLine;
     QString bLine;
     QStringList values;

     bLine = "";
     if (aFile.exists()){  // The file with the moments information

          if (aFile.open(QIODevice::ReadOnly)){
              QTextStream input(&aFile);

              while ( !input.atEnd() ){
                aLine = input.readLine();
                values = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
                for (int i = 0; i < statisticNames.count(); i++){
                    if (values[0] == statisticNames[i])
                        bLine = bLine + values[2] + "\n";
                }
           }
           writeSingleLineFile(theLifeFile, bLine, projectName);
           aFile.close();

        }
     }
 }

 bool HPDMToolsPage:: DeltaDataValidation(){
     QMessageBox msgBox;

     QString theInfo1, theInfo2, theInfo3, theInfo4, theInfo5;

     theInfo1 =
    tr(" Current tool uses Sensit as a prepping step.  \n \n");

     theInfo2 =
    tr("    Click \"Yes\" If you had made a Sensit run  \n ");

     theInfo3 =
    tr("           (Then choose that run when a list appears)  \n \n ");

     theInfo4 =
    tr("    Click \"No\" If you had not made a previous Sensit run  \n ");

     theInfo5 =
    tr("           (This will exit so you can make a Sensit run)");

     msgBox.setIcon(QMessageBox::Information);

     msgBox.setText(theInfo1 + theInfo2 + theInfo3 + theInfo4 + theInfo5);
     msgBox.setStandardButtons(QMessageBox::Yes | QMessageBox::No  );
     msgBox.setDefaultButton(QMessageBox::Yes);
     int ret = msgBox.exec();
     switch (ret) {
       case QMessageBox::Yes:
                // Yes was clicked
          break;
       case QMessageBox::No:
          exit(0);

       default:
           // should never be reached
           break;
          }

     DatafileName = nameTable->item(1,2)->text();

     return true;
 }

/*
 bool HPDMToolsPage::FullDataSubValidation(){
     int len;
     if (setSubprogramName()){
         theChoice = 0;
         if (FullFormatRadioButton->isChecked())
             FormatNumber = 1;
         if (SimpleFormatRadioButton->isChecked())
             FormatNumber = 2;
         theOptString = QString::number(FormatNumber);
         writeSingleLineFile(theOptDataFile, theOptString, projectName);  // for old project
         writeSingleLineFile(theChoiceFile, QString::number(theChoice), projectName);
         writeSingleLineFile(theSubprogramFile, SubprogramName, projectName);
         len = compileSub();
         if (len != 0){
              // display error, and return to page
                    QMessageBox msgBox;
                    QString theErrors;
          ////          QStringList theErrorsList;

                    QFile inputFile("errorfile.txt");

                    inputFile.open(QIODevice::ReadOnly);

                    QTextStream in(&inputFile);

                  //  theErrors = in.readAll();
                    theErrors = tr(" The following syntax error was found: \n") +
                            in.readAll();
               //     theErrorsList = theErrors.split("\n");

             //       theErrorsList[0] = tr(" The following syntax error was found: \n");
             ////       if (theErrorsList.size() > 2)
             ////       {
             ////           theErrors = theErrorsList[0] + theErrorsList[1] + "\n" + theErrorsList[2];
             ////       }
              ////      else { theErrors = tr("  An unknown syntax error was found \n" );}
                    msgBox.setIcon(QMessageBox::Critical);

                    msgBox.setText(theErrors);
                    msgBox.setStandardButtons(QMessageBox::Ok);
                    msgBox.setDefaultButton(QMessageBox::Ok);
                    msgBox.exec();
                    return false;
         }
     }  else {
         return false;
     }
     return true;
 }
*/

 int   HPDMToolsPage::executeProg(QString theProg) {  // to execute a Fortran program
     QString aCommand;
     int len;

     QByteArray ba;
     const char * str;
     char command[256];

     QString thePath = QDir::homePath() + "/" + projectName + "/";
     len = QDir::setCurrent(thePath);

     QString aName = homeDir.absoluteFilePath(projectName);

     QString cdCmd = "cd " + aName;
     QFile scriptFile("tempscript.sh");
     QString aLine;

     if (scriptFile.open(QIODevice::WriteOnly))
     {
       QTextStream output(&scriptFile);

       aCommand =  "#! /bin/bash ";
       aLine = aCommand + "\n";
       output<< aLine;

       aLine = cdCmd + "\n";
       output << aLine;

       aLine = "source /opt/intel/bin/compilervars.sh intel64 \n";
       output << aLine;
       aLine = theProg + "\n";
       output << aLine;

       scriptFile.close();
     }
     aCommand = "/bin/chmod 777 tempscript.sh";
     ba = aCommand.toLatin1();
     str = ba.data();
  //   len = strlen(str);
     sprintf(command, "%s", str);
     len = system(command); // for chmod

     aCommand = aName +"/tempscript.sh";
     ba = aCommand.toLatin1();
     str = ba.data();
 //    len = strlen(str);
     sprintf(command, "%s", str);
     len = system(command); //for execution
     len++;  // should do error check

     return len;
 }
