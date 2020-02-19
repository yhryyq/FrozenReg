// copyright 2019 Variability Associates
#include "VariabilityWizard.h"
#include <QCoreApplication>
#include "IntroPage.h"
#include "HPDVA/HPDVAToolsPage.h"
#include "HPDVA/HPDVARandomVariablesPage.h"
#include "HPDVA/HPDVAFRateDialog.h"

#include <QRegExp>
#include <QSyntaxHighlighter>
#include <QAbstractItemView>

extern IntroPage *IntroPagePtr;
extern HPDVAToolsPage * HPDVAToolsPagePtr;
extern HPDVARandomVariablesPage *HPDVARandomVariablesPagePtr;

HPDVAToolsPage::HPDVAToolsPage(QWidget *parent)
    : QWizardPage(parent)
{
    homeDir = QDir::homePath();
    toolNames << "FRate" << "Sensit" << "TAVA" <<  "MMT" << "Linz" << "dRSS" << "Linear" << "FRate-2";

    toolDescriptions << tr("for Failure Rate (uses SMB technique)")
                     << tr("for sensitivity/contribution analysis first (also outputs simple Linz approximation) with OPTION to automatically run TAVA next (uses SMB technique)")
                     << tr("for resulting tolerances/variability bounds, sensitivity/contibution analysis, and resulting density & cumulative distributions (uses SMB technique)")
                     << tr("same as TAVA; can also input discontinuous logic (uses Monte Carlo simulation and FULL Pearson System fit)")
                     << tr("same as TAVA and for (optional) failure rates (uses linearization)")
                     << tr("for resulting tolerances (for designers only)")
                     << tr("for simple variability analysis and (optional) failure rates of LINEAR functions")
                     << tr("for Advanced Failure Rate (...)");

    toolSummary  = tr("All above allow for ANY type of input distributions");

    theMMTOptionFile    = "MMT.opt";
    theSensitOptionfile = "R000.sense";
    theOptionFile       = "UMDFL.opt";  // option for expression, subroutine,
                                        // or data for output variable
    titleTable       = nullptr;
    toolsTable       = nullptr;
    nameTable        = nullptr;
    projectsTable    = nullptr;
    layout           = nullptr;
}

void HPDVAToolsPage::initializePage(){
    // set default state to new project state
    theProjectState      = newProject;
    VAtoolsName          = " ";
    VAprojectName        = " ";
    VASensitProjectName  = "";

    // set default spread to "1"
    theSpread = "1";
    // set default sense to "0"
    theSense = "0";

    sensitBeforeState = false;
    if (titleTable != nullptr) {
        titleTable->clearSelection();
    } else {
        createTitleTable();
    }
    if ( nameTable != nullptr ) {
         nameTable->item(0,2)->setText(tr("< ENTER the New Project Name here >"));
    } else {
         createProjectNameTable();
    }
    if( projectsTable != nullptr){
        removeSensitProjectName();
        if(projectsTable->cellWidget(0,1)!=nullptr)
            projectsTable->removeCellWidget(0,1);
        firstGroup=createFirstGroup();
        if(projectsTable->cellWidget(0,3)!=nullptr)
            projectsTable->removeCellWidget(0,3);
    } else {
        createProjectsTable();
    }
    if (toolsTable != nullptr){
        toolsTable->clearSelection();
    } else {
        createToolsTable();
    }

    fillTitleTable();
    fillProjectsTable();
    fillProjectNameTable();
    setTitle(tr("HPD_VA Tools"));

    fillToolsTable();

    // no back button, and use  Cancel to Exit without creating project
    QList<QWizard::WizardButton> buttonlayout;
    buttonlayout << QWizard::Stretch  << QWizard::NextButton
                 << QWizard::CancelButton ;
    wizard()->setButtonLayout(buttonlayout);
        defineLayout();
}

void HPDVAToolsPage::defineLayout(){
    QScreen *screen = QGuiApplication::primaryScreen();
    QRect theDisplayRect = screen->availableGeometry();
    int theDisplayHeight = theDisplayRect.height();
    int theDisplayWidth = theDisplayRect.width();

    int aHeight;
    int aWidth;

    aHeight = (80*theDisplayHeight)/100; //int(0.80*theDisplayHeight);
    aWidth  = (85*theDisplayWidth)/100; //int(0.85*theDisplayWidth);


    if (layout == nullptr){
        layout = new QVBoxLayout;
    layout->addWidget(titleTable, 1);
    layout->addWidget(toolsTable,5);
    layout->addWidget(projectsTable,2);
    layout->addWidget(nameTable,1);

    setLayout(layout);

    setMinimumSize(aWidth,aHeight);
    resize(aWidth,aHeight);

 //   setMinimumSize(1200, 600);
    }
}

int HPDVAToolsPage::nextId() const
{
    toolsTable->activateWindow();
    toolsTable->setFocus();

    if (NewProjectRadioButton->isChecked()){

        if (VAtoolsName == "TAVA" && SensitBeforeRadioButton->isChecked())
        {
            // to allow selection of the sensit project
            return VariabilityWizard::HPD_VA_OldProject_Page;
        }

        if (VAtoolsName == "Linear")
            return VariabilityWizard::HPD_VA_RandomVariables_Page;  // skip options page when Linear
        else {
            return VariabilityWizard::HPD_VA_Options_Page;   // normal page for a new project
        }
    }
    else if (OldProjectRadioButton->isChecked()){

        return VariabilityWizard::HPD_VA_OldProject_Page;
    }
    // otherwise stay on the same page
     return VariabilityWizard::HPD_VA_Page;
}

bool HPDVAToolsPage::validatePage ()
{
    QString LinearTypeNumber = "1";  // set into the UMDFL.opt file because Linear
                                     // only has the ability to process an expression
    theToolNumber ="6";  // for Sensit and TAVA

    if (VAtoolsName == " "){
        // need to choose a tool
        QMessageBox::warning(this, "", "Please choose a Tool !");

        return false;
     }

    if (NewProjectRadioButton->isChecked())
    {    theProjectState = newProject;
         VAprojectName =  nameTable->item(0,2)->text();
         if (!createProjectDirectory()) return false;
    }

    theSpread = "1";
    theKopt   = "1";
    if (VAtoolsName == "FRate"){

        theToolNumber = "1";
    }
    if (VAtoolsName == "FRate-2"){

        theToolNumber = "8"; // might need to change this to 1 for
                             // some of the Fortran
    }
    if (VAtoolsName == "MMT")
    {
        theToolNumber = "3";
        writeMMTOption();
    }
    theSense = "0";

    if (VAtoolsName == "Sensit"){
        theSense = "1";
        writeSensitOption();
        VASensitProjectName = VAprojectName;
    }
    if (VAtoolsName == "Linz"){
        theToolNumber = "4";
    }
    if (VAtoolsName == "dRSS"){
        theToolNumber = "5";
        // not implemented
        QMessageBox::warning(this, "", "Not implemented.  Please choose another Tool !");
        return false;
    }

    if (VAtoolsName == "Linear"){
        theToolNumber = "7";
        writeSingleLineFile(theOptionFile, LinearTypeNumber, VAprojectName);
    }

    if (OldProjectRadioButton->isChecked()){
        theProjectState = oldProject;
        return true;
    }
    theSense = "0";

    if (VAtoolsName == "TAVA" && SensitBeforeRadioButton->isChecked()){
        theSense = "2";
        sensitBeforeState = true;
        return true;
    }

    if (VAtoolsName == "Sensit"){
        theSense = "1";
        writeSensitOption();
    }

    if (OldProjectRadioButton->isChecked()){
        theProjectState = oldProject;
    }
    return true;  // go to next page
}

void HPDVAToolsPage::createTitleTable(){
    titleTable = new QTableWidget(1,2);  // Table with 1 row and 2 columns
    titleTable->horizontalHeader()->hide();
    titleTable->verticalHeader()->hide();
    titleTable->setShowGrid(false);
}

void HPDVAToolsPage::fillTitleTable(){
    QFont aFont;
    aFont.setItalic(true);
    QTableWidgetItem *dummyWidgetItem; // for no select
    dummyWidgetItem = new QTableWidgetItem("");
    dummyWidgetItem->setFlags(Qt::NoItemFlags);

    QTableWidgetItem *titleDescriptionItem;

    titleDescriptionItem = new QTableWidgetItem;
    titleDescriptionItem->setFlags(nullptr);  // clear all flags
    titleDescriptionItem->setTextColor(Qt::red);
    titleDescriptionItem->setFont(aFont);
    titleDescriptionItem->setText(
          tr("CHOOSE a Tool.  Then CHOOSE Old or New Project.     If a New Project, also ENTER Project Name."));
    titleTable->setItem(0,0,dummyWidgetItem);

    titleTable->setItem(0,1, titleDescriptionItem );

    titleTable->resizeColumnToContents(1);
}

void HPDVAToolsPage::createToolsTable(){
    int toolNumber = toolNames.size() + 1;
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

void HPDVAToolsPage::fillToolsTable(){
    int row;
    row = toolsTable->rowCount() - 1;
    QToolButton *button = new QToolButton;
    button->setIcon(QIcon(":/images/circle.png"));
    QIcon aCircle(":/images/circle.png");
    QIcon aSquare(":/images/square.png");
    QIcon aTriangle(":/images/triangle.png");
    QTableWidgetItem *toolIcon;

     // add the description of the list
     QTableWidgetItem *toolSummaryItem = new QTableWidgetItem(toolSummary);

     toolSummaryItem->setTextColor(Qt::red);
     toolsTable->setItem(row, 2, toolSummaryItem);

    for (int i = toolNames.size()-1; i  >= 0; i--){

       QTableWidgetItem *toolNamesItem = new QTableWidgetItem(toolNames[i]);

       QTableWidgetItem *toolDescriptionItem = new QTableWidgetItem(toolDescriptions[i]);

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
    }
    // used to make the Sensit tool the default tool, now no default
    toolsTable->setFocus();
    toolsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    toolsTable->setSelectionMode(QAbstractItemView::SingleSelection);
    toolsTable->clearSelection();
    QModelIndex rowFirstItemIndex = toolsTable->model()->index(1, 0);
    toolsTable->selectRow(1);
    toolsTable->setFocusPolicy(Qt::StrongFocus);
    toolsTable->selectionModel()->setCurrentIndex(rowFirstItemIndex, QItemSelectionModel::ClearAndSelect | QItemSelectionModel::Rows);
    toolsTable->selectRow(1);
    QTableWidgetItem *anItem = toolsTable->item(1,0);
    anItem->setFlags(Qt::ItemIsEnabled | Qt::ItemIsSelectable);
    toolsTable->setCurrentItem(anItem, QItemSelectionModel::ClearAndSelect | QItemSelectionModel::Rows);
    toolsTable->setFocus();
    toolsTable->resizeColumnToContents(2);
////    rowSelected(rowFirstItemIndex);  // for default
    // make the dRSS tool non-selectable
    int i = 5; // dRSS is 5th item
    anItem = toolsTable->item(i,0); // dRSS is 5th item
    toolsTable->selectRow(i);
    for (int j = 0; j < 3; j++){
        anItem = toolsTable->item(i,j);

        toolsTable->setCurrentItem(anItem, QItemSelectionModel::Clear | QItemSelectionModel::Rows);
        anItem->setFlags(Qt::NoItemFlags);
        toolsTable->setCurrentItem(anItem, QItemSelectionModel::NoUpdate | QItemSelectionModel::Rows);
    }
}

void HPDVAToolsPage::fillProjectsTable(){
    QTableWidgetItem *dummyWidgetItem; // for no select

    for (int i = 0; i <= 3; i++){
        for (int j= 0; j <= 1; j++){
          dummyWidgetItem = new QTableWidgetItem("");
          dummyWidgetItem->setFlags(Qt::NoItemFlags);
          projectsTable->setItem(j, i, dummyWidgetItem);
        }
    }

    projectsTable->setCellWidget(0,1,firstGroup );
    projectsTable->resizeColumnToContents(1);
    projectsTable->resizeRowToContents(0);
}

void HPDVAToolsPage::createProjectsTable(){
     projectsTable = new QTableWidget(2,4);  // projectsTable has 2 rows and 4 columns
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

     connect(OldProjectRadioButton, SIGNAL(clicked(bool)), this, SLOT(oldProjectSelected(bool)));
     connect(NewProjectRadioButton, SIGNAL(clicked(bool)), this, SLOT(newProjectSelected(bool)));

     firstGroup = createFirstGroup();
}

void HPDVAToolsPage::createProjectNameTable(){
    nameTable  = new QTableWidget(1,3);  // nameTable has 1 row and 3 columns
    nameTable->horizontalHeader()->hide();
    nameTable->verticalHeader()->hide();
    nameTable->setShowGrid(false);
}

void HPDVAToolsPage::fillProjectNameTable(){

    QTableWidgetItem *aLabel;
    QTableWidgetItem *theName;
    QTableWidgetItem *dummyWidgetItem; // for no select
    dummyWidgetItem = new QTableWidgetItem("");
    dummyWidgetItem->setFlags(Qt::NoItemFlags);
    QColor color( Qt::cyan );

    aLabel = new QTableWidgetItem(QString(tr("Project Name:  ")));
    aLabel->setFlags(Qt::NoItemFlags);
    aLabel->setTextColor(Qt::black);

    theName = new QTableWidgetItem(QString (tr("< ENTER the New Project Name here >")));
    theName->setBackgroundColor( color );

    nameTable->setItem(0, 0, dummyWidgetItem);
    nameTable->setItem(0, 1, aLabel);
    nameTable->setItem(0, 2, theName);
    nameTable->resizeColumnsToContents();
    nameTable->setMaximumHeight(80);  // need to make relative
    connect(nameTable, SIGNAL(itemChanged(QTableWidgetItem*)), this, SLOT(projectNameSlot(QTableWidgetItem*)));
}

QString  HPDVAToolsPage::getVAtoolsName(){
    return VAtoolsName;
}

QString  HPDVAToolsPage::getVAprojectName(){
    return VAprojectName;
}

void  HPDVAToolsPage::rowSelected(const QModelIndex &theIndex){
    int theItem = theIndex.row();
    int tableSize = toolsTable->rowCount();
    if (theItem < (tableSize - 1)){ // extra row at end in table
    QString aValue = toolsTable->item ( theItem, 1 )->text();
    VAtoolsName = aValue;
    // For a new Project
    if( NewProjectRadioButton->isChecked() ){
      if ( VAtoolsName == "MMT" )  // add radio buttons for MMT
      {
        removeSensitProjectName();
        clearTAVARadioButtons();
        setMMTRadioButtons();
      }
      if ( VAtoolsName == "TAVA" )  // add radio buttons for TAVA
      {
        removeSensitProjectName();
        clearMMTRadioButtons();
        setTAVARadioButtons();
      }
      if ( VAtoolsName != "MMT" && VAtoolsName != "TAVA" )
      {
        removeSensitProjectName();
        clearMMTRadioButtons();
        clearTAVARadioButtons();
      }
      if ( VAtoolsName == "FRate" || VAtoolsName == "FRate-2" )
      {
          FRateSelected();
      }
    }
   }
}

void  HPDVAToolsPage::FRateSelected(){
   HPDVAFRateDialog infoDialog(this);
   infoDialog.exec();
 }

void HPDVAToolsPage::projectNameSlot(QTableWidgetItem* theItem){

    int theRow, theCol;
    QString aValue;
    theRow = theItem->row();  theCol = theItem->column();
    if ( theRow == 0 && theCol == 2 ){
      aValue = theItem->text();
      VAprojectName = aValue;
    }
}

void HPDVAToolsPage::setMMTRadioButtons(){
    MMTContinousRadioButton  = new QRadioButton(tr("Continuous dependency on contributors"));
    MMTSimulationRadioButton = new QRadioButton(tr("Simulation logic only"));

    secondGroup = createMMTGroup();

    projectsTable->setCellWidget(0, 3, secondGroup);
    projectsTable->resizeColumnToContents(3);
    projectsTable->resizeRowToContents(0);
}

void HPDVAToolsPage::clearMMTRadioButtons(){
    projectsTable->removeCellWidget(0,3);
}

void HPDVAToolsPage::setTAVARadioButtons(){
    NoSensitBeforeRadioButton  = new QRadioButton(tr("No previous Sensit run for this project"));
    SensitBeforeRadioButton = new QRadioButton(tr("Previously ran Sensit for this project"));

    thirdGroup = createTAVAGroup();

    connect(SensitBeforeRadioButton, SIGNAL(toggled(bool)), this, SLOT(buttonSelected(bool)));

    projectsTable->setCellWidget(0, 3, thirdGroup);
    projectsTable->resizeColumnToContents(3);
    projectsTable->resizeRowToContents(0);
}

void HPDVAToolsPage::clearTAVARadioButtons(){
    projectsTable->removeCellWidget(0,3);
}

QGroupBox *HPDVAToolsPage::createFirstGroup(){
    QPalette* palette = new QPalette();
    palette->setColor(QPalette::Foreground,Qt::blue);
    NewProjectRadioButton->setPalette(*palette);
    OldProjectRadioButton->setPalette(*palette);
    QGroupBox *groupBox = new QGroupBox();

    NewProjectRadioButton->setChecked(true);

    QVBoxLayout *vbox = new QVBoxLayout(this);
    vbox->addWidget(OldProjectRadioButton);
    vbox->addWidget(NewProjectRadioButton);
    vbox->addStretch(1);
    groupBox->setLayout(vbox);
    return groupBox;
}

QGroupBox *HPDVAToolsPage::createMMTGroup(){
    QPalette* palette = new QPalette();
    palette->setColor(QPalette::Foreground,Qt::blue);

    MMTContinousRadioButton->setPalette(*palette);
    MMTSimulationRadioButton->setPalette(*palette);
    QGroupBox *groupBox = new QGroupBox();

    MMTContinousRadioButton->setChecked(true);

    QVBoxLayout *vbox = new QVBoxLayout(this);
    vbox->addWidget(MMTContinousRadioButton);
    vbox->addWidget(MMTSimulationRadioButton);

    vbox->addStretch(1);
    groupBox->setLayout(vbox);

    return groupBox;
}

QGroupBox *HPDVAToolsPage::createTAVAGroup(){
    QPalette* palette = new QPalette();
    palette->setColor(QPalette::Foreground,Qt::blue);

    SensitBeforeRadioButton->setPalette(*palette);
    NoSensitBeforeRadioButton->setPalette(*palette);
    QGroupBox *groupBox = new QGroupBox();

    NoSensitBeforeRadioButton->setChecked(true);

    QVBoxLayout *vbox = new QVBoxLayout(this);
    vbox->addWidget(NoSensitBeforeRadioButton);
    vbox->addWidget(SensitBeforeRadioButton);

    vbox->addStretch(1);
    groupBox->setLayout(vbox);

    return groupBox;
}

void HPDVAToolsPage::buttonSelected(bool x){
    if (x){ // sensit was run previously
      // so add a line edit to enter the file name
  ///     fillSensitProjectName();
    }else{
       // not run previously
        // get rid of the line edit
       removeSensitProjectName();
    }
}

void HPDVAToolsPage::removeSensitProjectName() {
    // use search for old sensit project
    QTableWidgetItem *aLabel = new QTableWidgetItem(" ");
    projectsTable->setItem(1,3, aLabel);
}

QString HPDVAToolsPage::getSensitProjectName(){
    return VASensitProjectName;
 }

int HPDVAToolsPage::getVAtoolRuns(){
    return numberSensitRuns;
}

void HPDVAToolsPage::setNumberSensitRuns(){
    // obtain number of runs from the file R000.run in the Sensit project
    // first get the name of the project

    // then read the number from the file in the project
    QDir dir(homeDir.absoluteFilePath(VASensitProjectName));
    QFile runFile(dir.absoluteFilePath("R000.run"));
    runFile.open(QIODevice::ReadOnly);
    QTextStream input(&runFile);
    QString runs = input.readAll();
    runFile.close();
    // convert to an integer
    numberSensitRuns = runs.toInt();
}

// Respond to the button click that selects and "old project"
void HPDVAToolsPage::oldProjectSelected(bool b){
    // delete the request for a new project name
    if (b){
       theProjectState = oldProject;
       nameTable->clearContents();
       removeSensitProjectName();
       clearTAVARadioButtons();
       clearMMTRadioButtons();
    }
}

// Respond to the button  click that selects a "new project"
void HPDVAToolsPage::newProjectSelected(bool b){
    // request a new project name
    if (b){
        theProjectState = newProject;
        fillProjectNameTable();
    }
}

// Use the input project name to create a project directory
bool HPDVAToolsPage::createProjectDirectory(){

    QString projectDirName;
    if (VAprojectName == tr("< ENTER the New Project Name here >")){
        // need to enter a project name
        QMessageBox::warning(this, "", "Please ENTER a project name !");
        return false;
    }
    QDir dir(homeDir.absoluteFilePath(VAprojectName));

    if (dir.exists()){
        // project name already exists, choose another name
        QMessageBox::warning(this, "", "The project name already exists, choose another name !");
        return false;
    }
    // do not create a new directory if a sensit project is to be selected
    // the creation is done after the sensit run has been selected
    // treat as an old project
    if (NewProjectRadioButton->isChecked()){
        if (VAtoolsName == "TAVA" && SensitBeforeRadioButton->isChecked()){

          return true;
        }
    }
    //otherwise, create a new directory with the project name
    projectDirName = homeDir.absoluteFilePath(VAprojectName);
    dir.mkdir(projectDirName);

    QString aCommand = "/bin/chmod 777 " + projectDirName;

    char command[256];
    int len;
    QByteArray ba;
    const char * str;
    ba = aCommand.toLatin1();
    str = ba.data();
 //   len = strlen(str);
    sprintf(command, "%s", str);
    len = system(command);
    len++;

    dir.cd(projectDirName);
    QDir::setCurrent(projectDirName);

    return true;
}

void  HPDVAToolsPage::writeMMTOption(){
    // write to the Option file  in the project
      QString typeNumber;
    // only written for a new project
    if ( theProjectState != newProject ){
        return;  // without writing
    }
    if (MMTContinousRadioButton->isChecked() )
          typeNumber = "1";

    if (MMTSimulationRadioButton->isChecked())
          typeNumber = "2";
    writeSingleLineFile(theMMTOptionFile, typeNumber, VAprojectName);
}

void  HPDVAToolsPage::writeSensitOption(){
    // only written for a new project
    if ( theProjectState != newProject ) {
        return;  // without writing
    }
    // write to the Option file  in the project
    writeSingleLineFile(theSensitOptionfile, theSense, VAprojectName);
}

void HPDVAToolsPage::writeSingleLineFile(QString fileName, QString theData, QString project){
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
