// copyright 2019 Variability Associates

#include "VariabilityWizard.h"
#include "HPDVA/HPDVAOldProjectPage.h"
#include "HPDVA/HPDVAOutputVariablesPage.h"
#include "HPDVA/HPDVAToolsPage.h"
#include "HPDVA/HPDVAResultsPage.h"
#include "HPDVA/HPDVARandomVariablesPage.h"
#include "HPDVA/HPDVALinzFailureRate.h"
#include "HPDVA/HPDVAEnterCpkPage.h"

#include <QRegExp>
#include <QSyntaxHighlighter>
#include <QAbstractItemView>

extern HPDVAOutputVariablesPage *HPDVAOutputVariablesPagePtr;
extern HPDVAToolsPage *HPDVAToolsPagePtr;
extern HPDVAOldProjectPage *HPDVAOldProjectPagePtr;
extern HPDVARandomVariablesPage *HPDOptVariableDefinePtr;
extern HPDVALinzFailureRatePage* HPDVALinzFailureRatePtr;
extern HPDVAResultsPage *HPDVAResultsPagePtr;
extern HPDVAEnterCpkPage * HPDVAEnterCpkPagePtr;

HPDVAEnterCpkPage::HPDVAEnterCpkPage(QWidget *parent)
    : QWizardPage(parent)
{
    homeDir = QDir::homePath();

    theCompiledTools  = QCoreApplication::applicationDirPath() + "/HPDVA/Fortran/CompiledTools/Objects/";

    theCpksFile       = "LinFR.dat";
    theCpksExeFile    = "LinCpk.exe";
    theCpksResultFile = "LinCpk.rst";
    MaxNumberCpks   = 10;
}

void HPDVAEnterCpkPage::defineLayout() {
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
    layout->addWidget( projectInfoTable, 75 );
    layout->addWidget( infoText, 300 );
    layout->addWidget( cpksTable, 400 );

    setLayout(layout);

    theResults  = tr( "<font color=red>Enter</font><font color=black> Cpk Values Page </font>" );

    setTitle( theResults );

 //   setMinimumSize(1200, 600);
    setMinimumSize( aWidth, aHeight );
    resize( aWidth, aHeight );
}

void HPDVAEnterCpkPage::initializePage() {

    projectType = HPDVAToolsPagePtr->getVAtoolsName() ;
    if ( HPDVAToolsPagePtr->getProjectState() == HPDVAToolsPagePtr->testNewState() ||
         HPDVAToolsPagePtr->getProjectState() == HPDVAToolsPagePtr->testrerunState() ){
         projectName = HPDVAToolsPagePtr->getVAprojectName();
     }
     if ( HPDVAToolsPagePtr->getProjectState() == HPDVAToolsPagePtr->testOldState() ){
         projectName = HPDVAOldProjectPagePtr->getVAprojectName();
     }

     theCpks.clear();
     theCpks << "  1.0  ";
     NumberCpks = 1;

     currentRun = HPDVAResultsPagePtr->getCurrentToolRun();

     createNumberCpksSpinBox();

     createProjectInfoTable();
     createInfoText();
     createCpksTable();

     fillProjectInfoTable();
     fillInfoText();
     fillCpksTable();

     defineLayout();

     QList<QWizard::WizardButton> buttonlayout;
     buttonlayout << QWizard::Stretch  << QWizard::NextButton
            << QWizard::CancelButton ;
     wizard()->setButtonLayout(buttonlayout);
     setButtonText(QWizard::CancelButton, "Exit");
}

bool HPDVAEnterCpkPage::validatePage() {

    if ( !outputCpksFile() ) {
        return false;
    }
    // compute Cpks results
    runAnalysis();
    return true;
}

int HPDVAEnterCpkPage::nextId() const {
    return VariabilityWizard::HPD_VA_Cpk_Results_Page;
}

void HPDVAEnterCpkPage::createProjectInfoTable() {
    projectInfoTable = new QTableWidget( 2, 7 );
    projectInfoTable->horizontalHeader()->setDefaultSectionSize( 90 );
    projectInfoTable->horizontalHeader()->hide();
    projectInfoTable->verticalHeader()->hide();
    projectInfoTable->setShowGrid(false);

    projectInfoTable->setMaximumHeight( 75 );
    projectInfoTable->setSizePolicy(QSizePolicy::Preferred,QSizePolicy::Maximum);
}

void HPDVAEnterCpkPage::createInfoText() {
    infoText = new QTextEdit();
}

void HPDVAEnterCpkPage::createCpksTable() {
    cpksTable = new QTableWidget( 2, 10 );
    cpksTable->horizontalHeader()->hide();
    cpksTable->verticalHeader()->hide();
    cpksTable->setShowGrid(false);
    for (int i = 0; i < MaxNumberCpks; i++){
        QTableWidgetItem * anItem;
        QTableWidgetItem * anotherItem;
        anItem = new QTableWidgetItem( " " );
        anotherItem = new QTableWidgetItem( " " );
        cpksTable->setItem( 0, i, anotherItem );
        cpksTable->setItem( 1, i, anItem );
        // make non selectable
        cpksTable->item( 0, i)->setFlags( Qt::NoItemFlags );
        cpksTable->item( 0, i)->setTextColor( Qt::black );

        cpksTable->item( 1, i)->setFlags( Qt::NoItemFlags );
        cpksTable->item( 1, i)->setTextColor( Qt::black );
    }
    cpksTable->setMaximumHeight( 400 );
    connect( cpksTable, SIGNAL( itemChanged(QTableWidgetItem* ) ),
         this, SLOT( changeCpk( QTableWidgetItem* ) ) );
}

void HPDVAEnterCpkPage::createNumberCpksSpinBox() {
    NumberCpksSpinBox = new QSpinBox();
    NumberCpksSpinBox->setRange( 1, MaxNumberCpks );
    NumberCpksSpinBox->setSingleStep(1);
    NumberCpksSpinBox->setValue(1);
    connect( NumberCpksSpinBox, SIGNAL( valueChanged( int )),
            this, SLOT( changeNumberCpks( int ) ) );
}

void HPDVAEnterCpkPage::changeNumberCpks( int ) {
    int oldNumber = NumberCpks;

    NumberCpks = NumberCpksSpinBox->text().toInt();
    if (oldNumber < NumberCpks )
    { addOneToCpksTable(); }
    if (oldNumber > NumberCpks )
    { deleteCpks( oldNumber-NumberCpks ); }
}

void HPDVAEnterCpkPage::fillProjectInfoTable() {
    QTableWidgetItem *ToolSelected   = new QTableWidgetItem( tr( "Tool You Selected: " ) );  // row 0, col 1
                      ToolSelected->setFlags( Qt::NoItemFlags );
                      ToolSelected->setTextColor( Qt::black );

    QTableWidgetItem *aToolItem      = new QTableWidgetItem( projectType );                // row 0, col 2
                      aToolItem->setFlags( Qt::NoItemFlags );
                      aToolItem->setTextColor( Qt::red );


   QTableWidgetItem *projectNameItem   = new QTableWidgetItem( tr( "Project Name:  " ) );   // row 0, col 3
                     projectNameItem->setFlags( Qt::NoItemFlags );
                     projectNameItem->setTextColor( Qt::black );

   QTableWidgetItem *aProjectName      = new QTableWidgetItem( projectName );             // row 0, col 4
                     aProjectName->setFlags( Qt::NoItemFlags );
                     aProjectName->setTextColor( Qt::red );

    QTableWidgetItem *projectInfoItem;
    QTableWidgetItem *projectRunItem = new QTableWidgetItem( tr( "Run Number:  " ) );    // row 1, col 1
                      projectRunItem->setFlags( Qt::NoItemFlags );
                      projectRunItem->setTextColor( Qt::black );

    QTableWidgetItem *aRunNumber      = new QTableWidgetItem( currentRun );             // row 0, col 4
                      aRunNumber->setFlags( Qt::NoItemFlags );
                      aRunNumber->setTextColor( Qt::red );

    QString projectInfoDescription;
    QTableWidgetItem *dummyWidgetItem;
    for ( int i = 0; i <= 6; i++ ) {
        for ( int j= 0; j <= 1; j++ ) {
          dummyWidgetItem = new QTableWidgetItem( "" );
          dummyWidgetItem->setFlags( Qt::NoItemFlags );
          projectInfoTable->setItem(j , i, dummyWidgetItem );
        }
    }

    projectInfoTable->setItem( 0, 1, ToolSelected) ;
    projectInfoTable->setItem( 0, 2, aToolItem );
    projectInfoTable->setItem( 0, 3, projectNameItem );
    projectInfoTable->setItem( 0, 4, aProjectName );
    projectInfoTable->setItem( 1, 1, projectRunItem );
    projectInfoTable->setItem( 1, 2, aRunNumber );

    projectInfoItem = new QTableWidgetItem();
    projectInfoItem->setFlags( Qt::NoItemFlags ); // non editable
    projectInfoItem->setTextColor( Qt::black );

    projectInfoDescription  = QString( tr( "          SELECT Number of Cpks:      " ) );
    projectInfoItem->setText( projectInfoDescription );
    projectInfoItem->setBackgroundColor( Qt::cyan );

    projectInfoTable->setItem( 0, 5, projectInfoItem );

    projectInfoTable->setCellWidget( 0, 6, NumberCpksSpinBox );

   projectInfoTable->resizeColumnsToContents();
}

void HPDVAEnterCpkPage::fillInfoText() {

    QString theNotes;
    QString theTitle;

    theTitle = QString( "<p><big><b>&nbsp; &nbsp; &nbsp; &nbsp; &nbsp; &nbsp; &nbsp; &nbsp; &nbsp; &nbsp; &nbsp; &nbsp; &nbsp; &nbsp; &nbsp; &nbsp; &nbsp; &nbsp; &nbsp; &nbsp; &nbsp;Notes on Computing Results for Specified Cpks</b></big></p>" );

    theNotes = QString( "<p></p><p><b>&nbsp; &nbsp; &nbsp; &nbsp; &nbsp;NOTE 1:</b>  The results you just obtained would be equivalent to those for Cpk = 1.0. I.e., the vendor" )
            + QString( " meets your design spec, and your design spec</p>")
            + QString( "<p>&nbsp; &nbsp; &nbsp; &nbsp; &nbsp;yields the Variability results on the previous page.</p>" )
            + QString( "<p></p><p><b>&nbsp; &nbsp; &nbsp; &nbsp; &nbsp;You may next choose to examine what the resulting Variabilities are for OTHER Cpk values.</b></p>" )
            + QString( "<p></p><p>&nbsp; &nbsp; &nbsp; &nbsp; &nbsp;(Comment:  The Cpk feature incorporated here was from a request of our practitioner-collaborator.)</p>" )
            + QString( "<p></p><p><b>&nbsp; &nbsp; &nbsp; &nbsp; &nbsp;NOTE 2:</b>  As currently implemented, one Cpk value applies to all Input RVs ; later, we will also allow each" )
            + QString( " RV to have its own Cpk as well.</p>")
            + QString( "<p></p><p><b>&nbsp; &nbsp; &nbsp; &nbsp; &nbsp;IMPORTANT:</b> The results here assume NO mean shifts.  For proper/full understanding, contact" )
            + QString( " Variability Institute.</p>" );

    infoText->setHtml( theTitle + theNotes);
    infoText->setTextInteractionFlags( Qt::NoTextInteraction );
}

void HPDVAEnterCpkPage::fillCpksTable(){

    QString theLabel = tr( "Cpk Values:   " );

    cpksTable->item(1,0)->setText( theLabel );
    cpksTable->item(1,0)->setFlags( Qt::NoItemFlags );
    cpksTable->item(1,0)->setTextColor( Qt::black );
    cpksTable->item(1,1)->setText( theCpks[0] );
    cpksTable->item(1,1)->setFlags( Qt::NoItemFlags );
    cpksTable->item(1,1)->setTextColor( Qt::black );

    cpksTable->resizeRowsToContents();
    cpksTable->resizeColumnsToContents();
}

void HPDVAEnterCpkPage::addOneToCpksTable() {

    QTableWidgetItem *theValue;

    QString tableValue = QString (tr(" ENTER Cpk Value here"));
    QColor color( Qt::cyan );

    theValue = cpksTable->item( 1, NumberCpks );
    theValue->setBackgroundColor( color );
    theValue->setText( tableValue );
    theValue->setBackgroundColor( color );
    // enable for editing
    cpksTable->item( 1, NumberCpks )->setFlags( Qt::ItemIsEnabled | Qt::ItemIsEditable | Qt::ItemIsSelectable );
    cpksTable->resizeColumnsToContents ();
}

void  HPDVAEnterCpkPage::deleteCpks( int ) {
  // signal for each delete so parameter unused
     cpksTable->item( 1, NumberCpks+1 )->setText(" ");
     cpksTable->item( 1, NumberCpks+1 )->setBackgroundColor( Qt::white );
     cpksTable->item( 1, NumberCpks+1 )->setFlags( Qt::NoItemFlags );
     cpksTable->item( 1, NumberCpks+1 )->setTextColor( Qt::black );

     cpksTable->resizeColumnsToContents ();
}

bool  HPDVAEnterCpkPage::outputCpksFile() {
    // write to the Cpk data file  in the project

    QString aText;
    bool Ok;
    QDir dir( homeDir.absoluteFilePath( projectName ) );
    QFile cpksFile( dir.absoluteFilePath( theCpksFile ) );
    if (cpksFile.open( QIODevice::WriteOnly ))
    {
      QTextStream output( &cpksFile );
      QString aLine;  // output line with newline

      for( int i = 0; i < NumberCpks; i++ ) {
          aText = cpksTable->item(1, i+1)->text();
          aText.toDouble(&Ok);
          if ( !Ok ) {
              QMessageBox::warning( this, "", tr( "Specified values for the Cpks are not valid. Please correct!" ) );
              return false;
          }
          aLine = aText + "\n";
          output << aLine;
      }
      cpksFile.close();
      copyFile( theCpksFile, projectName, currentRun );

    } // else to have an error, because unable to open?
    return true;
}

void HPDVAEnterCpkPage::copyFile( QString fileName, QString project, QString theRunNumber ) {
    // copy file to one suffixed with the run number

    QString newName;

    QDir dir(homeDir.absoluteFilePath( project ));

    QFile aFile(dir.absoluteFilePath( fileName ));

    newName = fileName + ".run" + theRunNumber;

    QFile bFile(dir.absoluteFilePath( newName ));
    if ( bFile.exists() ){
         bFile.remove();
    }
    if (aFile.exists()){
        aFile.copy( fileName, newName );
    }
}

void HPDVAEnterCpkPage::changeCpk( QTableWidgetItem* ) {
       cpksTable->resizeColumnsToContents();
}

void HPDVAEnterCpkPage::runAnalysis() {
    QString aCommand;
    QString aName = homeDir.absoluteFilePath( projectName );
    int len;

    QString CpkName;
    QDir::setCurrent( aName );

    // LinCpk.exe
    CpkName = theCompiledTools + theCpksExeFile;
    aCommand = CpkName;
    len =  HPDVAOutputVariablesPagePtr->executeCommand( aCommand, projectName );

    len++; // need to add error checking, len should be zero
          // increment added to prevent compiler warning
    // copy result to result with run number
    copyFile( theCpksResultFile, projectName, currentRun );
}
