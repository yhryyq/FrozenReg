// copyright 2019 Variability Associates

#include "VariabilityWizard.h"
#include "HPDVA/HPDVAOutputVariablesPage.h"
#include "HPDVA/HPDVAToolsPage.h"
#include "HPDVA/HPDVAOldProjectPage.h"
#include "HPDVA/HPDVAResultsPage.h"
#include "HPDVA/HPDVARandomVariablesPage.h"
#include "HPDVA/HPDVALinzFailureRate.h"

#include <QRegExp>
#include <QSyntaxHighlighter>
#include <QAbstractItemView>

extern HPDVAOutputVariablesPage *HPDVAOutputVariablesPagePtr;
extern HPDVAToolsPage *HPDVAToolsPagePtr;
extern HPDVAOldProjectPage *HPDVAOldProjectPagePtr;
extern HPDVARandomVariablesPage *HPDOptVariableDefinePtr;
extern HPDVALinzFailureRatePage* HPDVALinzFailureRatePtr;
extern HPDVAResultsPage *HPDVAResultsPagePtr;

HPDVALinzFailureRatePage::HPDVALinzFailureRatePage( QWidget *parent )
    : QWizardPage(parent)
{
    homeDir = QDir::homePath();
    theCompiledTools  = QCoreApplication::applicationDirPath() + "/HPDVA/Fortran/CompiledTools/Objects/";
    // input files to LinzFR.exe
    FailureOptionFile  = "R000.FRopt";  // a, b, c or d
    FailureLowFile     = "R000.FRlo";   // lower bound value
    FailureHighFile    = "R000.FRup";   // upperbound value
    FailureZStringFile = "LinFR.cstinfo";  // string for constraint
    theLinzAnsFile     = "LinFR.rst";
    // input files to LinCpk.exe
    theLinearCpkFile   = "LinCpk.dat";
    theLinearAnsFile   = "LinCpk.rst";
    FilesToCopy << FailureOptionFile << FailureLowFile << FailureHighFile << FailureZStringFile << theLinzAnsFile
                 << theLinearCpkFile << theLinearAnsFile;
}

void HPDVALinzFailureRatePage::defineLayout() {
    QVBoxLayout *layout = new QVBoxLayout;
    QScreen *screen = QGuiApplication::primaryScreen();
    QRect theDisplayRect = screen->availableGeometry();
    int theDisplayHeight = theDisplayRect.height();
    int theDisplayWidth = theDisplayRect.width();

    int aHeight;
    int aWidth;

    aHeight = ( 80*theDisplayHeight )/100; //int(0.80*theDisplayHeight);
    aWidth  = ( 85*theDisplayWidth )/100; //int(0.85*theDisplayWidth);
    QString theResults;
    layout->addWidget( projectInfoTable, 1 );
    layout->addWidget( constraintInfo, 4 );
    layout->addWidget( buttonsTable,4 );

    setLayout( layout );

    theResults  = tr( "<font color=red>DEFINE</font><font color=black> z Constraint </font>" );
    setTitle( theResults );

  //  setMinimumSize(1200, 600);
    setMinimumSize( aWidth, aHeight );
    resize( aWidth, aHeight );
}

void HPDVALinzFailureRatePage::initializePage() {

    theTypeNumber = 1;
    projectType  = HPDVAToolsPagePtr->getVAtoolsName() ;
    if (HPDVAToolsPagePtr->getProjectState() == HPDVAToolsPagePtr->testNewState() ||
        HPDVAToolsPagePtr->getProjectState() == HPDVAToolsPagePtr->testrerunState()){
        projectName = HPDVAToolsPagePtr->getVAprojectName();
    }
    if (HPDVAToolsPagePtr->getProjectState() == HPDVAToolsPagePtr->testOldState()  ||
         HPDVAToolsPagePtr->getSensitBeforeState()    ){
        projectName = HPDVAOldProjectPagePtr->getVAprojectName();
    }

    createProjectInfoTable();
    createInfo();
    createButtonsTable();
    fillProjectInfoTable();
    fillInfoTable();
    fillButtonsTable();
    defineLayout();

    QList<QWizard::WizardButton> buttonlayout;
    buttonlayout << QWizard::Stretch << QWizard::BackButton << QWizard::NextButton
           << QWizard::CancelButton ;
    wizard()->setButtonLayout( buttonlayout );
    setButtonText( QWizard::CancelButton, "Exit" );
}

bool HPDVALinzFailureRatePage::validatePage() {

    QString theOption;
    bool lowOK, highOK;
    switch ( theTypeNumber ) {
    case 1:
        theOption = "     a";
        lowText = buttonsTable->item(0,1)->text();
        highText = buttonsTable->item(0,1)->text();

        zString = "z < " + highText;

        break;
    case 2:
        theOption = "     b";
        highText = buttonsTable->item(1,1)->text();
        lowText = buttonsTable->item(1,1)->text();

        zString = "z > " + lowText;

        break;
    case 3 :
        theOption = "     c";
        lowText = buttonsTable->item(2,1)->text();
        highText = buttonsTable->item(2,3)->text();

        zString = lowText + " < z < " + highText;

        break;
    case 4:
        theOption = "     d";
        lowText = buttonsTable->item(3,1)->text();
        highText = buttonsTable->item(3,3)->text();

        zString = " z < " + highText + " AND z > " + lowText;

        break;
    default: break;
       //      return false;  // message?
   }

   lowText.toDouble( &lowOK );
   highText.toDouble( &highOK );

   if ( !( lowOK && highOK ) ){
       QMessageBox::warning( this, "", tr("Specified values for the Constraint are not valid. Please correct!" ) );

       return false;
   }

    writeSingleLineFile( FailureOptionFile, theOption, projectName );
    writeSingleLineFile( FailureLowFile , lowText, projectName );
    writeSingleLineFile( FailureHighFile, highText, projectName );
    writeSingleLineFile( FailureZStringFile, zString, projectName );
    runFailureAnalysis();

    // Display result in pop up
    displayResult();
    copyFiles( projectName );
    return true;
}

int HPDVALinzFailureRatePage::nextId() const {
    return VariabilityWizard::HPD_VA_Results_Page;
}

void HPDVALinzFailureRatePage::createProjectInfoTable() {
    projectInfoTable = new QTableWidget( 1, 5 );
    projectInfoTable->horizontalHeader()->hide();
    projectInfoTable->verticalHeader()->hide();
    projectInfoTable->setShowGrid( false );
    projectInfoTable->setMaximumHeight( 40 );
}

void HPDVALinzFailureRatePage::createInfo(){
    constraintInfo = new QTextEdit();
    constraintInfo->setMaximumHeight( 80 );
}

void HPDVALinzFailureRatePage::createButtonsTable() {
    buttonsTable = new QTableWidget( 4, 8 );
    buttonsTable->horizontalHeader()->setDefaultSectionSize( 90 );
    buttonsTable->horizontalHeader()->hide();

    buttonsTable->verticalHeader()->hide();
    buttonsTable->setShowGrid( false );

    // create the buttons
    LowerZBoundRadioButton = new QRadioButton(tr("z  < ")); // for z < value
    LowerZBoundRadioButton->setAutoFillBackground(true);
    LowerZBoundRadioButton->setStyleSheet("background-color: rgb(255, 255, 255); color: rgb(255,0, 0)");

    UpperZBoundRadioButton = new QRadioButton(tr("z  >  ")); // for z > value
    UpperZBoundRadioButton->setAutoFillBackground(true);
    UpperZBoundRadioButton->setStyleSheet("background-color: rgb(255, 255, 255); color: rgb(255,0, 0)");

    ZRangeRadioButton      = new QRadioButton(tr("c  <  z  <   d")); // for value < z < value
    ZRangeRadioButton->setAutoFillBackground(true);
    ZRangeRadioButton->setStyleSheet("background-color: rgb(255, 255, 255); color: rgb(255,0, 0)");

    ZAndRangeRadioButton  = new QRadioButton(tr("e  <  z  AND  z  >   f " ));  // for value < z and z > value
    ZAndRangeRadioButton->setAutoFillBackground(true);
    ZAndRangeRadioButton->setStyleSheet("background-color: rgb(255, 255, 255); color: rgb(255,0, 0)");

    connect(LowerZBoundRadioButton, SIGNAL(clicked(bool)), this, SLOT(ExecuteLowerZSelected(bool)));
    connect(UpperZBoundRadioButton, SIGNAL(clicked(bool)), this, SLOT(ExecuteUpperZSelected(bool)));
    connect(ZRangeRadioButton, SIGNAL(clicked(bool)), this, SLOT(ExecuteZRangeSelected(bool)));

    connect(ZAndRangeRadioButton, SIGNAL(clicked(bool)), this, SLOT(ExecuteZAndRangeSelected(bool)));
}

void HPDVALinzFailureRatePage::fillProjectInfoTable() {
    QTableWidgetItem *dummyWidgetItem;

    QTableWidgetItem *ToolSelected   = new QTableWidgetItem(tr("Tool You Selected: "));  // row 0, col 1
                      ToolSelected->setFlags(Qt::NoItemFlags);
                      ToolSelected->setTextColor(Qt::black);

    QTableWidgetItem *aToolItem      = new QTableWidgetItem(projectType);                // row 0, col 2
                      aToolItem->setFlags(Qt::NoItemFlags);
                      aToolItem->setTextColor(Qt::red);

    QTableWidgetItem *projectNameItem   = new QTableWidgetItem(tr("Project Name:  "));   // row 0, col 3
                      projectNameItem->setFlags(Qt::NoItemFlags);
                      projectNameItem->setTextColor(Qt::black);

    QTableWidgetItem *aProjectName      = new QTableWidgetItem(projectName);             // row 0, col 4
                      aProjectName->setFlags(Qt::NoItemFlags);
                      aProjectName->setTextColor(Qt::red);

    dummyWidgetItem  = new QTableWidgetItem("");
    dummyWidgetItem->setFlags(Qt::NoItemFlags);
    projectInfoTable->setItem(0, 0, dummyWidgetItem);

    projectInfoTable->setItem(0, 1, ToolSelected);
    projectInfoTable->setItem(0, 2, aToolItem);

    projectInfoTable->setItem(0, 3, projectNameItem);
    projectInfoTable->setItem(0, 4, aProjectName);

    projectInfoTable->resizeColumnsToContents();
}

void HPDVALinzFailureRatePage::fillInfoTable() {
    QString tableData;
    QString startData;
    QString optionData;
    QString endData;

    startData = tr(" <p>&nbsp; &nbsp; &nbsp; &nbsp; &nbsp; &nbsp;<font color = red>Define the specific failure criterion(a) for z from ONE of the following:  </font> &nbsp; &nbsp; &nbsp; &nbsp; &nbsp; &nbsp; ");
    endData = tr("<font color = red> If you choose NOT to, just click Back  </font> &nbsp; &nbsp; &nbsp; &nbsp; &nbsp; &nbsp; </p>");
    optionData = tr("<p>&nbsp; &nbsp; &nbsp; &nbsp; &nbsp; &nbsp; <font color = red> (E.g., &nbsp; &nbsp; &nbsp; z  &lt;  100.0)</font></p> ") ;

    tableData = startData  + endData + optionData;
    constraintInfo->setHtml(tableData);
    constraintInfo->setTextInteractionFlags(Qt::NoTextInteraction);
}

void HPDVALinzFailureRatePage::fillButtonsTable() {
    QTableWidgetItem *dummyWidgetItem;

    for (int i = 1; i < 8; i++){
         for (int j = 0; j < 4; j++){
           dummyWidgetItem = new QTableWidgetItem("");
           dummyWidgetItem->setFlags(Qt::NoItemFlags);
           buttonsTable->setItem(j, i, dummyWidgetItem);
         }
     }

     buttonsTable->resizeColumnsToContents();

     buttonsTable->setCellWidget(0,0, LowerZBoundRadioButton); // row 0, col 1
     buttonsTable->setCellWidget(1,0, UpperZBoundRadioButton); // row 1, col 1
     buttonsTable->setCellWidget(2,0, ZRangeRadioButton);      // row 2, col 1
     buttonsTable->setCellWidget(3,0, ZAndRangeRadioButton);   // row 3, col 1
     buttonsTable->resizeColumnsToContents();

     LowerZBoundRadioButton->click();
}

void HPDVALinzFailureRatePage::setCellsNoFlags() {
    QTableWidgetItem *dummyWidgetItem;

    for (int i = 1; i < 8; i++){
         for (int j = 0; j < 4; j++){
           dummyWidgetItem = new QTableWidgetItem("");
           dummyWidgetItem->setFlags(Qt::NoItemFlags);
           buttonsTable->setItem(j, i, dummyWidgetItem);
         }
     }
}

void HPDVALinzFailureRatePage::ExecuteLowerZSelected( bool ) {
    QTableWidgetItem *theValue;

    QColor color( Qt::cyan );

    theTypeNumber = 1;

    theValue = new QTableWidgetItem(QString (tr("< ENTER Value >")));
    theValue->setBackgroundColor( color );

    setCellsNoFlags();
    buttonsTable->setItem(0,1,theValue);
    // reset cell for user interaction
    buttonsTable->item( 0, 1 )->setFlags( Qt::ItemIsEnabled | Qt::ItemIsEditable | Qt::ItemIsSelectable );


    buttonsTable->resizeColumnsToContents();
}

void HPDVALinzFailureRatePage::ExecuteUpperZSelected( bool ) {
    QTableWidgetItem *theValue;

    QColor color( Qt::cyan );

    theTypeNumber = 2;

    theValue = new QTableWidgetItem(QString (tr("< ENTER Value >")));

    theValue->setBackgroundColor( color );
    setCellsNoFlags();
    buttonsTable->setItem(1,1,theValue);
    // reset cell for user interaction
    buttonsTable->item( 1, 1 )->setFlags( Qt::ItemIsEnabled | Qt::ItemIsEditable | Qt::ItemIsSelectable );

    buttonsTable->resizeColumnsToContents();
}

void HPDVALinzFailureRatePage::ExecuteZRangeSelected( bool ) {

    QTableWidgetItem *theValueLB;
    QTableWidgetItem *theValueUB;

    QColor color( Qt::cyan );

    theTypeNumber = 3;

    theValueLB = new QTableWidgetItem( QString( tr ( "< ENTER c >" ) ) );

    theValueLB->setBackgroundColor( color );
    setCellsNoFlags();

    theValueUB = new QTableWidgetItem( QString( tr( "< ENTER d >" ) ) );

    theValueUB->setBackgroundColor( color );

    buttonsTable->setItem( 2, 1, theValueLB );
    buttonsTable->setItem( 2, 3, theValueUB );
    // reset cells for user interaction
    buttonsTable->item( 2, 1 )->setFlags( Qt::ItemIsEnabled | Qt::ItemIsEditable | Qt::ItemIsSelectable );
    buttonsTable->item( 2, 3 )->setFlags( Qt::ItemIsEnabled | Qt::ItemIsEditable | Qt::ItemIsSelectable );

    buttonsTable->resizeColumnsToContents();
}

void HPDVALinzFailureRatePage::ExecuteZAndRangeSelected( bool ) {

    QTableWidgetItem *theValueLB;
    QTableWidgetItem *theValueUB;

    QColor color( Qt::cyan );
    theTypeNumber = 4;

    theValueLB = new QTableWidgetItem( QString( tr( "ENTER e " ) ) );
    theValueLB->setBackgroundColor( color );

    theValueUB = new QTableWidgetItem( QString( tr( "ENTER f " ) ) );
    theValueUB->setBackgroundColor( color );
    setCellsNoFlags();

    buttonsTable->setItem( 3, 1, theValueLB );
    buttonsTable->setItem( 3, 3, theValueUB );
    buttonsTable->item( 3, 1 )->setFlags( Qt::ItemIsEnabled | Qt::ItemIsEditable | Qt::ItemIsSelectable );
    buttonsTable->item( 3, 3 )->setFlags( Qt::ItemIsEnabled | Qt::ItemIsEditable | Qt::ItemIsSelectable );

    buttonsTable->resizeColumnsToContents();
}

void HPDVALinzFailureRatePage::writeSingleLineFile( QString fileName, QString theData, QString project ) {
    bool opensOK;
    QDir  homeDir = QDir::homePath();
    // write to the file in the project
    QDir dir( homeDir.absoluteFilePath( project ) );
    QFile aFile( dir.absoluteFilePath( fileName ) );

    opensOK = aFile.open( QIODevice::WriteOnly );
    if (opensOK){
       QTextStream output( &aFile );
       output << theData;
     }
     aFile.close();
}

void  HPDVALinzFailureRatePage::runFailureAnalysis() {
    QString aCommand;
    QString aName = homeDir.absoluteFilePath( projectName );
    int len;

    QString FailureName;
    QString CpkName;
    QDir::setCurrent( aName );

    if ( projectType == "Linz" ){
       //  LinzFR.exe
       FailureName = theCompiledTools +  "LinzFR.exe";
    }
    if ( projectType == "Linear" ){
       //  LinFR.exe
       FailureName = theCompiledTools +  "LinFR.exe";
        // LinCpk.exe
       CpkName = theCompiledTools +  "LinCpk.exe";
       aCommand = CpkName;
       len =  HPDVAOutputVariablesPagePtr->executeCommand( aCommand, projectName );
    }
    aCommand = FailureName;
    len = HPDVAOutputVariablesPagePtr->executeCommand( aCommand, projectName );
    len++; // need to add error checking, len should be zero
          // increment added to prevent compiler warning
}

 void  HPDVALinzFailureRatePage::displayResult() {

     QMessageBox msgBox;
     QDir dir( homeDir.absoluteFilePath( projectName ) );
     QFile ansFile( dir.absoluteFilePath( theLinzAnsFile) );
     QString oldZ = "z";
     int anIndex;
     QString aLine;
     QString  aLines;
     QString title;

     if ( ansFile.open( QIODevice::ReadOnly )  )
     {
        QTextStream input( &ansFile );
        aLines =  input.readAll();
        ansFile.close();
     }

     if ( projectType == "Linz" ) {
     anIndex = aLines.indexOf( oldZ );
     aLines.remove( anIndex, 1 );

     // remove leading blanks
     aLines =  aLines.simplified();
     aLines = " <p><font color = red>" + aLines + "</font></p>";
    }

     if (projectType == "Linear"){

      aLines = " <p><font color = red>" + aLines + "</font></p>";

      if (ansFile.open( QIODevice::ReadOnly )  ) {
         aLines = "";
         QTextStream input( &ansFile) ;
         while ( !input.atEnd() ) {
           aLine =  input.readLine();
           aLines = aLines + aLine + "\n";
       }
       ansFile.close();
     }

    }

    title = " <p><font color = red>Failure Rate Result: </font></p>";

    msgBox.setText( title );

    msgBox.setInformativeText( aLines );
    msgBox.setTextInteractionFlags( Qt::NoTextInteraction );
    msgBox.setStandardButtons( QMessageBox::Ok );
    msgBox.setDefaultButton( QMessageBox::Ok );
    msgBox.exec();
}

 void HPDVALinzFailureRatePage::copyFile( QString fileName, QString project ) {
     // copy file to one suffixed with the run number
     QString newName;
     QString theRunNumber;
     QDir dir( homeDir.absoluteFilePath( project ) );

     QFile aFile( dir.absoluteFilePath( fileName ) );

     theRunNumber = HPDVAResultsPagePtr->getCurrentToolRun();
     newName = fileName + ".run" + theRunNumber;

     if ( aFile.exists() ){
         QFile bFile( dir.absoluteFilePath( newName ));
         // remove the copy if it exists, because failure rate can
         // be recalulated in the same run
         if ( bFile.exists() ) bFile.remove();
         aFile.copy( fileName, newName );
     }
 }

 void HPDVALinzFailureRatePage::copyFiles( QString project ) {
     // copy files to ones suffixed with the run number
     for ( int i = 0 ; i < FilesToCopy.size(); i++ ) {
         copyFile( FilesToCopy[i], project );
      }
 }
