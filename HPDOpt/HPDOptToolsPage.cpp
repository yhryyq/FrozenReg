// copyright 2019 Variability Associates

#include "VariabilityWizard.h"
#include <QCoreApplication>
#include "IntroPage.h"
#include "HPDOpt/HPDOptToolsPage.h"

#include <QRegExp>
#include <QSyntaxHighlighter>
#include <QAbstractItemView>

extern IntroPage *IntroPagePtr;
extern HPDOptToolsPage * HPDOptToolsPagePtr;

HPDOptToolsPage::HPDOptToolsPage(QWidget *parent)
    : QWizardPage(parent)
{
    optToolNames << "FF" << "CC" << "Mixed";
    toolImplemented << true << true << false ;

    optToolDescriptions << tr("Full Factorial Quasi-Discretized Optimization")
                        << tr("Central Composite Quasi-Discretized Optimization")
                        << tr("Mixed CC & FF Quasi-Discretized Optimization");

    theTypeDatFile  = "type.dat";
    theLevelDatFile = "level.dat";
    typeNumber      = "1";
    theLevel        = "3";  // level 3 or level 5
    noiseNumber     = "1";  //default noise
    titleTable      = nullptr;
    toolsTable      = nullptr;
    projectsTable   = nullptr;
    layout          = nullptr;
}

void HPDOptToolsPage::initializePage(){
    HPDOptToolsPagePtr = this;
    // set default state to new project state
    theProjectState = newProject;
    OptToolsName = "FF";
    OptProjectName = " ";
    // set default computation method to "2" meaning direct
    // computation of sigma
    theComputationMethod = "2";

    if (titleTable != nullptr){
        titleTable->clearSelection();
    }else{
        createTitleTable();
    }
    setStartState(true);
    createProjectsTable();
    createToolsTable();
    fillTitleTable();
    fillProjectNameTable();
    if (IntroPagePtr->getToolCategory()==IntroPage::VATools)
            setTitle(tr("<font color=red>HPD_VA Paths</font>"));
    if (IntroPagePtr->getToolCategory()==IntroPage::OptTools)
            setTitle(tr("<font color=red>HPD_Opt Paths</font>"));
    if (IntroPagePtr->getToolCategory()==IntroPage::OWTools)
            setTitle(tr("<font color=red>HPD_OW Paths</font>"));
    if (IntroPagePtr->getToolCategory()==IntroPage::MTools)
            setTitle(tr("<font color=red>HPD_M Paths</font>"));
    fillToolsTable();
    defineLayout();
}

void  HPDOptToolsPage::resetButtons() {
    // no back button has cancel button
    QList<QWizard::WizardButton> buttonlayout;
    buttonlayout << QWizard::Stretch  << QWizard::NextButton
                 << QWizard::CancelButton ;
    wizard()->setButtonLayout( buttonlayout );
}

void HPDOptToolsPage::defineLayout() {
    QScreen *screen = QGuiApplication::primaryScreen();
    QRect theDisplayRect = screen->availableGeometry();
    int theDisplayHeight = theDisplayRect.height();
    int theDisplayWidth = theDisplayRect.width();

    int aHeight;
    int aWidth;

    aHeight = (80*theDisplayHeight)/100; //int(0.80*theDisplayHeight);
    aWidth  = (85*theDisplayWidth)/100; //int(0.85*theDisplayWidth);

    if ( layout == nullptr ) {
        layout = new QVBoxLayout;
        layout->addWidget( titleTable, 10 );
        layout->addWidget( toolsTable,25 );
        layout->addWidget( projectsTable,50 );

        setLayout( layout );
        setMinimumSize( aWidth, aHeight );
        resize( aWidth, aHeight );
    }
}

int HPDOptToolsPage::nextId() const
{
    HPDOptToolsPagePtr->resetButtons();  //no back button
    toolsTable->activateWindow();
    toolsTable->setFocus();

    if (NewProjectRadioButton->isChecked()){

        return VariabilityWizard::HPD_Opt_Options_Page  ;
    }
    else if (OldProjectRadioButton->isChecked()){

        return VariabilityWizard::HPD_Opt_OldProject_Page;
    }
    // otherwise stay on the same page

     return VariabilityWizard::HPD_Opt_Tools_Page;
}

bool HPDOptToolsPage::validatePage ()
{

    if (OldProjectRadioButton->isChecked())
        return true;  // no validation
    if (OptToolsName == " "){
        // need to choose a tool
        QMessageBox::warning(this, "", "Please choose a Path !");

        return false;
    }
    if (OptToolsName == "FF"  && ComputeSpreadRadioButton->isChecked()) {
        theComputationMethod = "1";
        theLevel = "3";
    } else {
        theComputationMethod = "2";
        theLevel = "5";
    }
  // taking back out to allow spread
    // add that for lab2, theComputationMethod is "2" meaning sigma for lab2
    // spread is allowed for lab 1
  ////  if (LabMeanSigmaButton->isChecked()){
  ////      theComputationMethod = "2";
  ////      theLevel = "5";
  ////  }
    if (DirectComputeRadioButton->isChecked()){
        theComputationMethod = "2";
        theLevel = "5";
    }
    if (OptToolsName == "CC"){
        theComputationMethod = "2";
        theLevel = "5";
    }
    if (NewProjectRadioButton->isChecked())  theProjectState = newProject;
    if (OldProjectRadioButton->isChecked()){
        theProjectState = oldProject;
        return true;
    }
    OptProjectName = projectsTable->item(2,4)->text();

    if (!createProjectDirectory()) return false;

    //writeTypeRun();
    writeTypeDat();
    if (OptToolsName != "FF")
        writeLevelDatFile();
    writeOptionFile();
    return true;  // go to next page
}

void HPDOptToolsPage::createTitleTable()
{
    titleTable = new QTableWidget(1,2);  // Table with 1 row and 2 columns
    titleTable->horizontalHeader()->hide();
    titleTable->verticalHeader()->hide();
    titleTable->setShowGrid(false);
}

void HPDOptToolsPage::fillTitleTable()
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
          tr("CHOOSE a Path.  Then CHOOSE Old or New Project.     If a New Project, also ENTER Project Name."));
    titleSpaceItem->setText(" ");
    titleTable->setItem(0,0, titleSpaceItem);
    titleTable->setItem(0,1, titleDescriptionItem );

    titleTable->resizeColumnsToContents();
    titleTable->setColumnWidth(0, 80);
    titleTable->setMaximumHeight(40);
}

void HPDOptToolsPage::createToolsTable()
{
    int toolNumber = optToolNames.size() ;
    QStringList labels;
    labels << tr(" ") << tr("Path") << tr("Description");

    toolsTable = new QTableWidget(toolNumber,3);  // one row per tool

    toolsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    toolsTable->horizontalHeader()->setDefaultSectionSize(80);
    toolsTable->setHorizontalHeaderLabels(labels);

#if QT_VERSION >= 0x050000
    toolsTable->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);
#else
    toolsTable->horizontalHeader()->setResizeMode(2, QHeaderView::Stretch);
#endif

    toolsTable->horizontalHeader()->setDefaultAlignment(Qt::AlignLeft);
    toolsTable->verticalHeader()->hide();
    toolsTable->setShowGrid(false);
}

void HPDOptToolsPage::fillToolsTable()
{
    QToolButton *button = new QToolButton;
    button->setIcon(QIcon(":/images/circle.png"));
    QIcon aCircle(":/images/circle.png");
    QIcon aSquare(":/images/square.png");
    QIcon aTriangle(":/images/triangle.png");
    QTableWidgetItem *toolIcon;
    QTableWidgetItem *anItem;

    for (int i = optToolNames.size()-1; i  >= 0; i--){

       QTableWidgetItem *toolNamesItem = new QTableWidgetItem(optToolNames[i]);

       QTableWidgetItem *toolDescriptionItem = new QTableWidgetItem(optToolDescriptions[i]);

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
    toolsTable->clearSelection();
    QModelIndex rowFirstItemIndex = toolsTable->model()->index(0, 0);

    toolsTable->setFocusPolicy(Qt::StrongFocus);
    toolsTable->selectionModel()->setCurrentIndex(rowFirstItemIndex, QItemSelectionModel::ClearAndSelect | QItemSelectionModel::Rows);
    //  make other rows unselectable

    toolsTable->selectRow(0);
    anItem = toolsTable->item(0,0);
    anItem->setFlags(Qt::ItemIsEnabled | Qt::ItemIsSelectable);
    toolsTable->setCurrentItem(anItem, QItemSelectionModel::ClearAndSelect | QItemSelectionModel::Rows);

    toolsTable->setFocus();
    toolsTable->resizeColumnToContents(2);
    toolsTable->setFocus();
    toolsTable->selectRow(0);
    toolsTable->setCurrentItem(anItem, QItemSelectionModel::ClearAndSelect | QItemSelectionModel::Rows);
    toolsTable->setMaximumHeight(120);
    toolsTable->activateWindow();
    connect(toolsTable, SIGNAL(pressed (const QModelIndex &)), this, SLOT(rowSelected(const QModelIndex &)));
}

void HPDOptToolsPage::fillProjectsTable()
{
    projectsTable->resizeColumnToContents(1);
    projectsTable->resizeRowToContents(0);
}

void HPDOptToolsPage::createProjectsTable(){
     projectsTable = new QTableWidget( 9, 5 );  // projectsTable has 9 rows and 5 columns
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
     setMethodRadioButtons();

     connect(OldProjectRadioButton, SIGNAL(clicked(bool)), this, SLOT(oldProjectSelected(bool)));
     connect(NewProjectRadioButton, SIGNAL(clicked(bool)), this, SLOT(newProjectSelected(bool)));

}

// to return project name to wizard when cancel on tools page
// for delete of the directory
QString HPDOptToolsPage::getNameField(){
    QString aString;
    aString = projectsTable->item(2, 4)->text();
    if (aString.contains("ENTER")) aString = "";
    return aString;
}

void HPDOptToolsPage::fillProjectNameTable(){
     QTableWidgetItem *dummyWidgetItem;
     QTableWidgetItem *aLabel;
     QTableWidgetItem *theName;

     QColor color( Qt::cyan );
     for ( int i = 0; i <= 4; i++ ){
         for ( int j= 0; j <= 8; j++ ){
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

void HPDOptToolsPage::setMethodRadioButtons()
{
    ComputeSpreadRadioButton  = new QRadioButton(tr("includes computing spread (where applicable) (more cpu time)"));
    DirectComputeRadioButton  = new QRadioButton(tr("via direct computation of sigma (less cpu time)"));

    createSecondGroup();

    AnalyticalZButton = new QRadioButton(tr("have analytical representation for z"));
    LabMeanSigmaButton = new QRadioButton(tr("have Lab data for zmean && zsigma"));
    LabMeanButton = new QRadioButton(tr("have Lab data for zmean only"));

    createThirdGroup();

    zTargetRadioButton  = new QRadioButton(tr("no zTarget first, then OPTION of 4 TYPES of Target constraints "));
    zTargetRangeRadioButton  = new QRadioButton(tr("for specified zTarget range ( zmean ONLY ) "));

    createFourthGroup();

    projectsTable->setCellWidget(8, 1, secondGroup);  // Direct / TAVA  only for FF
    projectsTable->setCellWidget(4, 1, thirdGroup);   // analytical / lab
    projectsTable->setCellWidget(6, 1, fourthGroup);  // with/ without target

    projectsTable->resizeColumnsToContents();
    projectsTable->resizeRowsToContents();
    // absolute heights for now
    projectsTable->setRowHeight(5, 10);
    projectsTable->setRowHeight(7, 10);
    connect(AnalyticalZButton, SIGNAL(clicked(bool)), this, SLOT(analyticalSelected(bool)));
    connect(LabMeanButton, SIGNAL(clicked(bool)), this, SLOT(labMeanSelected(bool)));
    connect(LabMeanSigmaButton, SIGNAL(clicked(bool)), this, SLOT(labMeanSigmaSelected(bool)));
}

void HPDOptToolsPage::createFirstGroup()
{
    QPalette* palette = new QPalette();
    palette->setColor(QPalette::Foreground,Qt::blue);
    NewProjectRadioButton->setPalette(*palette);
    OldProjectRadioButton->setPalette(*palette);

    NewProjectRadioButton->setChecked(true);

    projectsTable->setCellWidget(1,1, OldProjectRadioButton);
    projectsTable->setCellWidget(2,1, NewProjectRadioButton);
}

void HPDOptToolsPage::createSecondGroup()
{
    secondGroup = new QGroupBox(tr("    CHOOSE the Computation Method"));
    secondGroup->setStyleSheet("QGroupBox{color:red; font:italic;}");

    DirectComputeRadioButton->setChecked(true);
    QVBoxLayout *vbox = new QVBoxLayout(this);
    vbox->addWidget(ComputeSpreadRadioButton);
    vbox->addWidget(DirectComputeRadioButton);

    vbox->addStretch(1);
    secondGroup->setLayout(vbox);
}

void HPDOptToolsPage::modifySecondGroup(){
    if (OptToolsName == "FF"){
      secondGroup->setTitle (tr("    CHOOSE the Computation Method"));
      ComputeSpreadRadioButton->setText(tr("includes computing spread (where applicable) (more cpu time)"));
      DirectComputeRadioButton->setText(tr("via direct computation of sigma (less cpu time)"));
      if (projectsTable->cellWidget(8,1)){
          projectsTable->cellWidget(8,1)->show();
      } else {
        projectsTable->setCellWidget(8,1,secondGroup);
      }

    }
    if (OptToolsName == "CC"  || OptToolsName == "Mixed"){
       secondGroup->setTitle (tr(" "));
       ComputeSpreadRadioButton->setText(tr(" "));
       DirectComputeRadioButton->setText(tr(" "));
       if (projectsTable->cellWidget(8,1)){
           projectsTable->cellWidget(8,1)->hide();
       }
    }
}

void HPDOptToolsPage::createThirdGroup()
{
    thirdGroup = new QGroupBox(tr("   CHOOSE Z Representation Type"));
    thirdGroup->setStyleSheet("QGroupBox{color:red; font:italic;}");

    AnalyticalZButton->setChecked(true);

    QVBoxLayout *vbox = new QVBoxLayout(this);
    vbox->addWidget(AnalyticalZButton);
    vbox->addWidget(LabMeanSigmaButton);
    vbox->addWidget(LabMeanButton);
    vbox->addStretch(1);
    thirdGroup->setLayout(vbox);
}

void HPDOptToolsPage::createFourthGroup()
{
    fourthGroup = new QGroupBox(tr("   CHOOSE Z Optimization Type"));
    fourthGroup->setStyleSheet("QGroupBox{color:red; font:italic;}");

    zTargetRadioButton->setChecked(true);  // default

    QVBoxLayout *vbox = new QVBoxLayout(this);
    vbox->addWidget(zTargetRadioButton);
    vbox->addWidget(zTargetRangeRadioButton);
    vbox->addStretch(1);
    fourthGroup->setLayout(vbox);
}

// Respond to the button click that selects and "old project"
void HPDOptToolsPage::oldProjectSelected(bool b){
    // delete the request for a new project name
    if (b){
        QTableWidgetItem *ablank = new QTableWidgetItem(" ");
        QTableWidgetItem *bblank = new QTableWidgetItem(" ");

        theProjectState = oldProject;

       projectsTable->setItem(2,3,ablank);
       projectsTable->setItem(2,4,bblank);

       if (projectsTable->cellWidget(4,1)){
           projectsTable->removeCellWidget(4,1);
       }

       if (projectsTable->cellWidget(6,1)){
           projectsTable->removeCellWidget(6,1);
       }

       if (projectsTable->cellWidget(8,1)){
           projectsTable->removeCellWidget(8,1);
       }
    }
}

// when lab selected, choose only sigma to execute
void HPDOptToolsPage::analyticalSelected(bool b){

     if (b){
             projectsTable->cellWidget(8,1)->show();

           }
     if (OptToolsName == "CC"){
         if (projectsTable->cellWidget(8,1)){
             projectsTable->cellWidget(8,1)->hide();
         }

     }

}
// when lab selected, choose only sigma to execute
void HPDOptToolsPage::labMeanSelected(bool b){

     if (b){

             projectsTable->cellWidget(8,1)->show();
           }
     if (OptToolsName == "CC"){
         if (projectsTable->cellWidget(8,1)){
             projectsTable->cellWidget(8,1)->hide();
         }

     }
}

// when lab selected, choose only sigma to execute
void HPDOptToolsPage::labMeanSigmaSelected(bool b){
     if (b){
         // spread not allowed for mean sigma,
         // but is allowed for mean only and analytical
   ////       projectsTable->cellWidget(8,1)->hide();
           } else {
         projectsTable->cellWidget(8,1)->show();
     }
     if (OptToolsName == "CC"){
         if (projectsTable->cellWidget(8,1)){
             projectsTable->cellWidget(8,1)->hide();
         }

     }
}

// Respond to the button  click that selects a "new project"
void HPDOptToolsPage::newProjectSelected(bool b){
    // request a new project name
    if (b){
        theProjectState = newProject;
        fillProjectNameTable();
        setMethodRadioButtons();
    }
}

// Use the input project name to create a project directory
bool HPDOptToolsPage::createProjectDirectory(){
    QDir  homeDir = QDir::homePath();
    QString projectDirName;
    QMessageBox myMessageBox;
    if (OptProjectName == tr("< ENTER the New Project Name here >")){
        // need to enter a project name
        QMessageBox::warning(this, "", "Please ENTER a project name !");
        return false;
    }
    QDir dir(homeDir.absoluteFilePath(OptProjectName));

    if (dir.exists()){
        // project name already exists, choose another name
        QMessageBox::warning(this, "", "The project name already exists, choose another name !");
        return false;
    }

    // Warn the user to select correctly
    myMessageBox.setIcon(QMessageBox::Warning);
    myMessageBox.setText( "Are sure you have correctly selected the options?");

    myMessageBox.setStandardButtons(QMessageBox::No | QMessageBox::Yes );
    myMessageBox.setDefaultButton(QMessageBox::Yes);
    int ret = myMessageBox.exec();
    if(ret == QMessageBox::No){
        return false;
    }
 //  QMessageBox::warning(this, "", "Make sure you have correctly selected the options.");


    //otherwise, create a new directory with the project name
    projectDirName = homeDir.absoluteFilePath(OptProjectName);
    dir.mkdir(projectDirName);

    QString aCommand = "/bin/chmod 777 " + projectDirName;

    char command[256];
    int len;
    QByteArray ba;
    const char * str;
    ba = aCommand.toLatin1();
    str = ba.data();
    len = strlen(str);
    sprintf(command, "%s", str);
    len = system(command);
    len++;

    dir.cd(projectDirName);
    QDir::setCurrent(projectDirName);

    return true;
}

void  HPDOptToolsPage::writeTypeDat(){
    // only written for a new project
    if ( theProjectState != newProject ){
        return;  // without writing
    }
    typeNumber = "1";

    if (AnalyticalZButton->isChecked())
        typeNumber = "1";
    if (LabMeanSigmaButton->isChecked())
        typeNumber = "2";
    if (LabMeanButton->isChecked())
        typeNumber = "3";
    writeSingleLineFile(theTypeDatFile, typeNumber, OptProjectName);
}

void  HPDOptToolsPage::writeLevelDatFile(){
    // only written for a new project
    if ( theProjectState != newProject ){
        return;  // without writing
    }
    writeSingleLineFile(theLevelDatFile, theLevel, OptProjectName);
}

void  HPDOptToolsPage::writeOptionFile(){

   QString typeNumbers;
   QString chkkNumber;
   if (zTargetRadioButton->isChecked() )
       zTargetNumber = "1";

   if (zTargetRangeRadioButton->isChecked())
       zTargetNumber = "2";

   if (typeNumber == "1"  && OptToolsName == "FF"){
   typeNumbers = "1 1 1 1 1"; // set a default
     // first element is always "1" for Quasi
     // second element is the z category "1" for analytical

   typeNumbers[2]=typeNumber[0];

     // fourth element is "1" for no z target to start
     //                   "2" for z target range
   typeNumbers[6] = zTargetNumber[0];
     // fifth element is "1" for more computation, "2" for less
   typeNumbers[8] = theComputationMethod[0];

   theOptionFile    = "option_a.dat";  // option file for analytical z
  }

   if (typeNumber != "1" && OptToolsName == "FF"){
       // lab data uses different file
       // and different format
    typeNumbers = "1 1 1 1 1 1"; // set a default
    // first element is always "1" for Quasi, the first element is
    // typeNumbers[0]
    // second element is the z category "1" for analytical
    typeNumbers[2] = typeNumber[0];
    // third element for FF is "1" for no z target to start
    //                  "2" for z target range

    typeNumbers[4] = zTargetNumber[0];

   // fourth element is "0" if there is a z sigma
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                //                   "1" if no z sigma
    if (typeNumber == "2"){
        typeNumbers[6] = '0';
    }

    // fifth element is "1" for FF

    typeNumbers[8] = '1';

    // sixth element is the computation type

    typeNumbers[10] = theComputationMethod[0];

    theOptionFile    = "option_l.dat";  // option file for lab data
   }

   if ( OptToolsName == "CC"  || OptToolsName == "Mixed"){

    // CC and Mixed uses different file
     // and different format
    typeNumbers = "1 1 1 1 1 1"; // set a default
    // first element is always "1" for Quasi, the first element is
    // typeNumbers[0]
    // second element is the z category "1" for analytical
    typeNumbers[2] = typeNumber[0];

    // third element for CC or Mixed is "1" for inner noise
    //                  "2" for no inner noise
    noiseNumber = "1";  //default noise

    // third element is  "1" for with inner noise
    //                   "2" for no inner noise

    typeNumbers[4] = noiseNumber[0];  // always inner noise

    if ( LabMeanSigmaButton->isChecked()){
        chkkNumber = "0";
    }   else {
        chkkNumber = "1";  // not sure meaning
    }
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                              //                   "1" if no z sigma
   typeNumbers[6] = chkkNumber[0];

    // fifth element "2" for CC or Mixed

    typeNumbers[8] = '2';

    // sixth element is the ztarget type

    typeNumbers[10] = zTargetNumber[0];

    theOptionFile    = "option_l.dat";  // option file for lab data

   }
   writeSingleLineFile(theOptionFile, typeNumbers, OptProjectName);
}

void  HPDOptToolsPage::writeSingleLineFile(QString fileName, QString theData, QString project){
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

void  HPDOptToolsPage::rowSelected(const QModelIndex &theIndex){
    int theItem = theIndex.row();

    QString aValue = toolsTable->item ( theItem, 1 )->text();
    OptToolsName = aValue;
    // For a new Project
    if(NewProjectRadioButton->isChecked()){
        modifySecondGroup();
        //modifyFifthGroup();
    }
}
