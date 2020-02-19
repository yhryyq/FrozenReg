// copyright 2019 Variability Associates

#include "VariabilityWizard.h"
#include "HPDOpt/HPDOptOptionsPage.h"
#include "HPDOpt/HPDOptToolsPage.h"
#include "HPDOpt/HPDOptVariableDefine.h"
#include "HPDOpt/HPDOptVariableDistribution.h"
#include "HPDOpt/HPDOptPlotSetup.h"
#include "HPDOpt/HPDOptOldProject.h"
#include "HPDOpt/HPDOptCases.h"
#include <QRegExp>
#include <QSyntaxHighlighter>
#include <QAbstractItemView>

extern HPDOptOptionsPage *HPDOptOptionsPagePtr;
extern HPDOptToolsPage *HPDOptToolsPagePtr;
extern HPDOptVariableDefine *HPDOptVariableDefinePtr;
extern HPDOptVariableDistribution *HPDOptVariableDistributionPtr;
extern HPDOptOldProjectPage *HPDOptOldProjectPtr;
extern HPDOptCases *HPDOptCasesPtr;

HPDOptPlotSetup::HPDOptPlotSetup(QWidget *parent)
    : QWizardPage(parent)
{
    homeDir = QDir::homePath();

    theDesignBoundsFile   = "xlv3.dat";
    thePlotVarFile        = "pt2.dat";
    theFixedVarFile       = "v2.dat";
    theVarOrderFile       = "vs.dat";

    theXDesignVariableStates.clear();
    theYDesignVariableStates.clear();
    theZDesignVariableStates.clear();
}

// Layout for 3, 4, 5, 6 design variables
void HPDOptPlotSetup::defineLayout() {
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

    layout->addWidget(projectInfoTable, 1);

    layout->addWidget(directionsTable, 2);

    // No variable selection for 1, 2, or more than 5 design variables

    layout->addWidget(variableSelectionTable, 1);
    layout->addWidget(plotOrderSelectionTable, 1);

    setLayout(layout);

    theResults  = tr("<font color=red>PLOT SETUP      </font>");

    setTitle( theResults );

    setMinimumSize(aWidth,aHeight);
    resize(aWidth,aHeight);
}

void HPDOptPlotSetup::initializePage() {

    projectName = HPDOptToolsPagePtr->getOptProjectName();
    projectDir      = homeDir.absoluteFilePath(projectName);
    TAVAProjectName = HPDOptOptionsPagePtr->getTAVAProjectName();
    OptToolsName    = HPDOptToolsPagePtr->getOptToolsName();

    if (HPDOptToolsPagePtr->getProjectState() ==  HPDOptToolsPagePtr->newProject ){
       projectName = HPDOptToolsPagePtr->getOptProjectName();
       TAVAProjectName = HPDOptOptionsPagePtr->getTAVAProjectName();
       typeNumber = HPDOptToolsPagePtr->getTypeNumber();
       if (OptToolsName == "CC"&& (typeNumber== "2" || typeNumber == "3")){
           NumberVariables = HPDOptVariableDistributionPtr->getNumberVariables();
           theVariableNames = HPDOptVariableDistributionPtr->getVariableNames();
       } else {
           NumberVariables = HPDOptVariableDefinePtr->getNumberVariables();
           theVariableNames = HPDOptVariableDefinePtr->getDesignVariables();
       }
    } else {
       projectName = HPDOptOldProjectPtr->getOptProjectName();
       TAVAProjectName = HPDOptOldProjectPtr->getTAVAProjectName();
       typeNumber = HPDOptOldProjectPtr->getTypeNumber();
       getVariableInfo(); // names and number of variables
    }

    createProjectInfoTable();
    createDirectionsTable();
    createVariableSelectionTable();
    createPlotOrderSelectionTable();
    fillWizardButtons();
    defineLayout();

    fillProjectInfoTable();
    fillDirectionsTable();
    fillPlotOrderSelectionTable();
    fillVariableSelectionTable();
}

void HPDOptPlotSetup::fillWizardButtons() {

   QList<QWizard::WizardButton> buttonlayout;

   buttonlayout.clear();

   buttonlayout << QWizard::Stretch  << QWizard::BackButton << QWizard::NextButton
                << QWizard::CancelButton ;
   // Change text on Cancel button to "Exit"
   setButtonText(QWizard::CancelButton, "Exit");
   wizard()->setButtonLayout(buttonlayout);
}

int HPDOptPlotSetup::nextId() const {
    return VariabilityWizard::HPD_Opt_Plot_Data_Page;
}

void HPDOptPlotSetup::createProjectInfoTable() {
    projectInfoTable = new QTableWidget(1,6);
    projectInfoTable->horizontalHeader()->hide();
    projectInfoTable->verticalHeader()->hide();
    projectInfoTable->setShowGrid(false);
    projectInfoTable->setMaximumHeight(40);
}

void HPDOptPlotSetup::createDirectionsTable() {
    directionsTable = new QTableWidget(2,2);
    directionsTable->horizontalHeader()->hide();
    directionsTable->verticalHeader()->hide();
    directionsTable->setShowGrid(false);
    directionsTable->setMaximumHeight(120);
}

void HPDOptPlotSetup::createVariableSelectionTable() {
    QStringList labels;

    QTableWidgetItem *col1 = new QTableWidgetItem(tr("Plot Setup for Operating Window      "));
    col1->setForeground(Qt::red);
    labels << " " << " ";
    variableSelectionTable = new QTableWidget(3, 2);
    variableSelectionTable->horizontalHeader()->setDefaultSectionSize(90);
    variableSelectionTable->setHorizontalHeaderLabels(labels);
    variableSelectionTable->setHorizontalHeaderItem(1,col1);
    variableSelectionTable->horizontalHeader()->setDefaultAlignment(Qt::AlignLeft);
    variableSelectionTable->verticalHeader()->hide();
    variableSelectionTable->setShowGrid(false);
    variableSelectionTable->setMaximumHeight(150);
}

void HPDOptPlotSetup::createPlotOrderSelectionTable() {
    QStringList labels;
    plotOrderSelectionTable = new QTableWidget(3, 2);

    labels << " " << tr("Plot Setup for plotting z against a Design Variable     ");

    plotOrderSelectionTable->horizontalHeader()->setDefaultSectionSize(100);

    plotOrderSelectionTable->setHorizontalHeaderLabels(labels);
    plotOrderSelectionTable->horizontalHeaderItem(1)->setTextColor(Qt::red);
    plotOrderSelectionTable->horizontalHeader()->setDefaultAlignment(Qt::AlignLeft);

    plotOrderSelectionTable->verticalHeader()->hide();
    plotOrderSelectionTable->setShowGrid(false);
    plotOrderSelectionTable->resizeColumnsToContents ();
    plotOrderSelectionTable ->setMaximumHeight(300);
}

void HPDOptPlotSetup::fillDirectionsTable() {

    QFont aFont;
    aFont.setItalic(true);
    QTableWidgetItem *dummyWidgetItem;
    QTableWidgetItem *projectDirectionItem1;
    QTableWidgetItem *projectDirectionItem2;

    projectDirectionItem1 = new QTableWidgetItem;
    projectDirectionItem1->setFlags(nullptr);  // clear all flags
    projectDirectionItem1->setTextColor(Qt::red);
    projectDirectionItem1->setFont(aFont);
    projectDirectionItem1->setText(tr("Below you will CHOOSE to plot a 2-D operating window OW; the other Design Variables will take on a (combo of) FIXED level(s) for the OW. "));
    projectDirectionItem2 = new QTableWidgetItem;
    projectDirectionItem2->setFlags(nullptr);  // clear all flags
    projectDirectionItem2->setTextColor(Qt::red);
    projectDirectionItem2->setFont(aFont);
    projectDirectionItem2->setText(tr("Also, you will CHOOSE to plot z vs one of THOSE 2 Design Variables. "));

    // no select for col 0
    dummyWidgetItem = new QTableWidgetItem("");
    dummyWidgetItem->setFlags(Qt::NoItemFlags);
    directionsTable->setItem(0, 0, dummyWidgetItem);
    dummyWidgetItem = new QTableWidgetItem("");
    dummyWidgetItem->setFlags(Qt::NoItemFlags);
    directionsTable->setItem(1, 0, dummyWidgetItem);

    directionsTable->setItem(0, 1, projectDirectionItem1);
    directionsTable->setItem(1, 1, projectDirectionItem2);

    directionsTable->resizeColumnsToContents();
}

void HPDOptPlotSetup::fillVariableSelectionTable() {
   QTableWidgetItem *dummyWidgetItem;
   // display table direction
   QTableWidgetItem *tableDirection;
   QTableWidgetItem *coli2;
   int col1Width;

   // display the design variables with check boxes
   QTableWidgetItem *xDirection;
   QTableWidgetItem *yDirection;

   for (int i = 0; i <= 1; i++){
       for (int j= 0; j <= 2; j++){
         dummyWidgetItem = new QTableWidgetItem("");
         dummyWidgetItem->setFlags(Qt::NoItemFlags);
         variableSelectionTable->setItem(j, i, dummyWidgetItem);
       }
   }
   tableDirection = new QTableWidgetItem(" SELECT Design Variable");
   tableDirection->setFlags(Qt::NoItemFlags);
   tableDirection->setTextColor(Qt::black);
   xDirection = new QTableWidgetItem("   for x-axis: ");
   xDirection->setFlags(Qt::NoItemFlags);
   xDirection->setTextColor(Qt::black);
   yDirection = new QTableWidgetItem("   for y-axis: ");
   yDirection->setFlags(Qt::NoItemFlags);
   yDirection->setTextColor(Qt::black);

   variableSelectionTable->setItem(0, 1, tableDirection);
   variableSelectionTable->item(0,1)->setTextColor(Qt::red);
   variableSelectionTable->setItem(1, 1, xDirection);
   variableSelectionTable->setItem(2, 1, yDirection);

   for ( int i = 0; i <  NumberVariables; i++ ) {

       theXDesignVariableStates << 0;
       theYDesignVariableStates << 0;

       aCheckBox = new QCheckBox();
       checkBoxListA <<  aCheckBox;
       aCheckBox = new QCheckBox();
       checkBoxListB <<  aCheckBox;

       variableSelectionTable->insertColumn(i+2);
       coli2  = new QTableWidgetItem(" ");

       variableSelectionTable->setHorizontalHeaderItem(i+2,coli2);

       variableSelectionTable->setCellWidget(1, i+2, checkBoxListA[i]);
       checkBoxListA[i]->setText(theVariableNames[i]);

       variableSelectionTable->setCellWidget(2, i+2, checkBoxListB[i]);
       checkBoxListB[i]->setText(theVariableNames[i]);

       connect(checkBoxListA[i], SIGNAL(stateChanged(int)),
                    this, SLOT(xDesignVariable(int)));
       connect(checkBoxListB[i], SIGNAL(stateChanged(int)),
                    this, SLOT(yDesignVariable(int)));
   }
   variableSelectionTable->resizeColumnsToContents ();
   variableSelectionTable->resizeRowsToContents();
   col1Width = plotOrderSelectionTable->columnWidth(1);
   variableSelectionTable->setColumnWidth(1, col1Width);
}

void HPDOptPlotSetup::fillPlotOrderSelectionTable() {
   QTableWidgetItem *coli2;
   // display the design variables
   QTableWidgetItem *zDirection;
   QTableWidgetItem *dummyWidgetItem;

   for ( int i = 0; i <= 1; i++ ) {
       for ( int j= 0; j <= 2; j++ ) {
         dummyWidgetItem = new QTableWidgetItem( "" );
         dummyWidgetItem->setFlags(Qt::NoItemFlags);
         plotOrderSelectionTable->setItem( j, i, dummyWidgetItem );
       }
   }
   zDirection = new QTableWidgetItem( tr( "   SELECT ONE of THOSE Design Variables") );
   zDirection->setFlags( Qt::NoItemFlags );
   zDirection->setTextAlignment( Qt::AlignLeft );

   plotOrderSelectionTable->setItem(1, 1, zDirection);
   plotOrderSelectionTable->item(1,1)->setTextColor(Qt::red);
   for ( int i = 0; i <  NumberVariables; i++ ) {

       aCheckBox = new QCheckBox();
       checkBoxListC <<  aCheckBox;

       theZDesignVariableStates << 0;

       plotOrderSelectionTable->insertColumn(i+2);

       coli2  = new QTableWidgetItem(" ");

       plotOrderSelectionTable->setHorizontalHeaderItem(i+2,coli2);

       plotOrderSelectionTable->setCellWidget(1, i+2, checkBoxListC[i]);

       // Disable check boxes until variables are selected
       checkBoxListC[i]->setDisabled(true);
       checkBoxListC[i]->setText(theVariableNames[i]);

       connect(checkBoxListC[i], SIGNAL(stateChanged(int)),
                    this, SLOT(zDesignVariable(int)));
   }
   plotOrderSelectionTable->resizeColumnsToContents ();
   plotOrderSelectionTable->setRowHeight(0, 10);
}

void HPDOptPlotSetup::xDesignVariable( int ) {

    for ( int i = 0; i < NumberVariables; i++ ) { //2
        // is state changed ?
        if ( checkBoxListA[i]->isChecked() ){ //3
            if ( theXDesignVariableStates[i]  == 0 ){  //4
                // the state for variable i changed to checked
                theXDesignVariableStates[i] = 1;
                xAxisVariable = theVariableNames[i];
                checkBoxListC[i]->setEnabled(true);  // also z can check
                // uncheck any other variables
                for ( int j = 0; j < NumberVariables; j++ ) {
                    if ( j != i ) {
                        checkBoxListA[j]->blockSignals(true);
                        checkBoxListA[j]->setCheckState(Qt::Unchecked);
                        checkBoxListA[j]->blockSignals(false);

                        theXDesignVariableStates[j] = 0;
                        // and if the YDesignStates is also 0
                        // disable the z choice
                        if ( theYDesignVariableStates[j] == 0){
                            // do not let z be checked
                            checkBoxListC[j]->setDisabled(true);
                            // but enable the y choice
                            checkBoxListB[j]->setEnabled(true);
                       }
                   }
                }
                theYDesignVariableStates[i] = 0;
                checkBoxListB[i]->setDisabled(true);
            } else {  //4
                if ( theXDesignVariableStates[i]  == 1){  //5
                     // the state for variable i  changed from checked to unchecked
                     theXDesignVariableStates[i] = 0;
                     xAxisVariable = "";
                     checkBoxListC[i]->setDisabled(true);  // also z cannot be checked
                     // for any other variables
                     for (int j = 0; j < NumberVariables; j++){
                         if (j != i ){

                             //  if the YDesignStates is  0
                             // disable the z choice
                             if ( theYDesignVariableStates[j] == 0){
                                 // do not let z be checked
                                 checkBoxListC[j]->setDisabled(true);
                                 // but enable the y choice
                                 checkBoxListB[j]->setEnabled(true);
                             }
                        }
                     }
                     theYDesignVariableStates[i] = 0;
                     checkBoxListB[i]->setEnabled(true);

                } //5
            }   // 4 else side

    } else { //3
            // the box is unchecked , need to allow checking for y
            // can check this item in y axis
             checkBoxListB[i]->setEnabled(true);

             checkBoxListA[i]->blockSignals(true);
             checkBoxListA[i]->setCheckState(Qt::Unchecked);
             checkBoxListA[i]->blockSignals(false);

             theXDesignVariableStates[i] = 0;
                     // and if the YDesignStates is also 0
                     // disable the z choice
             if ( theYDesignVariableStates[i] == 0){
                         // do not let z be checked
                         checkBoxListC[i]->setDisabled(true);
               }

        } // end 3
    } //2
}

void HPDOptPlotSetup::yDesignVariable( int ) {
    for ( int i = 0; i < NumberVariables; i++ ) { //2

        // is state changed ?
        if ( checkBoxListB[i]->isChecked() ) { //3
            if ( theYDesignVariableStates[i]  == 0 ) {  //4
                // the state for variable i changed to checked
                theYDesignVariableStates[i] = 1;
                yAxisVariable = theVariableNames[i];
                checkBoxListC[i]->setEnabled(true);  // also z can check
                // uncheck any other variables
                for (int j = 0; j < NumberVariables; j++ ) {
                    if ( j != i ) {
                        checkBoxListB[j]->blockSignals(true);
                        checkBoxListB[j]->setCheckState(Qt::Unchecked);
                        checkBoxListB[j]->blockSignals(false);
                        theYDesignVariableStates[j] = 0;
                        // and if the XDesignStates is also 0
                        // disable the z choice
                        if ( theXDesignVariableStates[j] == 0){
                            // do not let z be checked
                            checkBoxListC[j]->setDisabled(true);
                            // but enable the x
                            checkBoxListA[j]->setEnabled(true);
                        }
                    }
                }
                theXDesignVariableStates[i] = 0;
                checkBoxListA[i]->setDisabled(true);

            } else {  //4

                if ( theYDesignVariableStates[i]  == 1){  //5
                     // the state for variable i  changed from checked to unchecked
                     theYDesignVariableStates[i] = 0;
                     yAxisVariable = "";
                     checkBoxListC[i]->setDisabled(true);  // also z cannot be checked
                     // for any other variables
                     for (int j = 0; j < NumberVariables; j++){
                         if (j != i ){
                             //  if theXDesignStates is  0
                             // disable the z choice
                             if ( theXDesignVariableStates[j] == 0){
                                 // do not let z be checked
                                 checkBoxListC[j]->setDisabled(true);
                                 // but enable the x choice
                                 checkBoxListA[j]->setEnabled(true);
                             }
                         }
                     }
                     theXDesignVariableStates[i] = 0;
                     checkBoxListA[i]->setEnabled(true);

                } //5

            }  // 4 else side

    } else { //3
            // the box is unchecked , need to allow checking for x
            // can check this item in x axis
             checkBoxListA[i]->setEnabled(true);
             checkBoxListB[i]->blockSignals(true);
             checkBoxListB[i]->setCheckState(Qt::Unchecked);
             checkBoxListB[i]->blockSignals(false);

             theYDesignVariableStates[i] = 0;

             // do not let this variable for z plot be checked
             if ( theXDesignVariableStates[i] == 0 ) {
                // do not let z be checked
                checkBoxListC[i]->setDisabled( true );
             }
        }  // end 3
    } //2
}

void HPDOptPlotSetup::zDesignVariable( int ) {

    for ( int i = 0; i < NumberVariables; i++ ) {
        // is state changed ?
        if ( checkBoxListC[i]->isChecked() ){
           if ( theZDesignVariableStates[i]  == 0){
                theZDesignVariableStates[i] = 1;

                zAxisVariable = theVariableNames[i];
                // uncheck any other variables
                for ( int j = 0; j < NumberVariables; j++ ) {
                    if ( j != i ) {
                        checkBoxListC[j]->blockSignals(true);
                        checkBoxListC[j]->setCheckState(Qt::Unchecked);
                        checkBoxListC[j]->blockSignals(false);
                        theZDesignVariableStates[j] = 0;
                    }
                }
            } else {
               // the box was checked but the variable was already set so
               // need to uncheck the box
               checkBoxListC[i]->blockSignals(true);
               checkBoxListC[i]->setChecked(false);
               checkBoxListC[i]->blockSignals(false);
               // and set the state to false

               theZDesignVariableStates[i] = 0;
           }
        } else {
            // the box is unchecked
            // need to uncheck the box
            checkBoxListC[i]->blockSignals(true);
            checkBoxListC[i]->setChecked(false);
            checkBoxListC[i]->blockSignals(false);
            // and set the state to false
            theZDesignVariableStates[i] = 0;
        }
    }
}

bool HPDOptPlotSetup::validatePage() {
    // create file with the design variables to plot
    QString     theTwoVariables;
    QString     visual = "1";
    theRunNumber = HPDOptCasesPtr->getCurrentToolRun();
    if (!checkVariables()){

        QMessageBox::warning(this, "", "Please select variables to plot !");

        return false;
    }
    thePlotVariables.clear();

    for ( int i = 0; i < NumberVariables; i++ ) {
        if ( theXDesignVariableStates[i] ) {
            thePlotVariables << QString::number(i+1);
        }

        if ( theYDesignVariableStates[i]){
            thePlotVariables << QString::number(i+1);  
        }
        if ( theZDesignVariableStates[i]){
            // only one is allowed
            theZPlotVariable = QString::number(i+1);
        }
    }

    // when the second is chosen for the plot versus z
    if ( theZPlotVariable == thePlotVariables[1] ) {
        visual = "2";
    }

    theTwoVariables = thePlotVariables[0] + " " + thePlotVariables[1];

    HPDOptToolsPagePtr->writeSingleLineFile( thePlotVarFile , theTwoVariables, projectName);

    HPDOptToolsPagePtr->writeSingleLineFile( theVarOrderFile , visual, projectName);

    // write file with unselected design variables
    // that will take on fixed levels
    // first line is the total number of design variables
//    HPDOptToolsPagePtr->writeSingleLineFile( theFixedVarFile , QString::number(NumberVariables), projectName);

    writeUnselected();

    copyOutputs(projectName, theRunNumber);

    return true;
}

void HPDOptPlotSetup::fillProjectInfoTable() {
    QLabel *toolInfo;
    QLabel *projectInfo;
    QLabel *TAVAProjectInfo;

    QTableWidgetItem *blankInfo1;
    QTableWidgetItem *blankInfo2;
    QString toolInfoDescription;
    QString projectInfoDescription;
    QString TAVAProjectInfoDescription;
    QString blanks;

    QString Spaces = QString(QChar::Nbsp) +
                QString(QChar::Nbsp) +
                QString(QChar::Nbsp) +
                QString(QChar::Nbsp);

    QTableWidgetItem *dummyWidgetItem;

    for ( int i = 0; i <= 5; i++ ) {
         dummyWidgetItem = new QTableWidgetItem("");
         dummyWidgetItem->setFlags(Qt::NoItemFlags);
         projectInfoTable->setItem(0, i, dummyWidgetItem);
    }
    if ( HPDOptToolsPagePtr->getProjectState() ==  HPDOptToolsPagePtr->newProject ) {
        twoNames = HPDOptOptionsPagePtr->getDisplayNames();

    } else {
        // an old project
        twoNames = HPDOptOldProjectPtr->getDisplayNames();
    }
        toolInfoDescription = QString(tr("Path Selected:   ")) + Spaces + "<font color=red>" +
                OptToolsName + "</font>";

        projectInfoDescription = QString(tr("Project Name:")) + Spaces +
                                 " <font color=red>" + projectName + "</font>";

        if ( OptToolsName == "CC" && typeNumber == "2" ) {
            TAVAProjectInfoDescription = QString(tr("Datafile Names:  <font color=red>")) + Spaces + twoNames + "</font>";
        }

        if ( OptToolsName == "CC" && typeNumber == "3" ) {
            TAVAProjectInfoDescription = QString(tr("Datafile Name:  <font color=red>")) + Spaces + twoNames + "</font>";
        }

        if ( OptToolsName == "FF" || typeNumber == "1" ) {
            TAVAProjectInfoDescription = QString(tr("TAVA Project Name:  <font color=red>")) + Spaces + twoNames + "</font>";
        }

    blanks = QString("    ");
    toolInfo= new QLabel( toolInfoDescription );
    toolInfo->setTextInteractionFlags( Qt::NoTextInteraction );

    projectInfo = new QLabel(projectInfoDescription);
    projectInfo->setTextInteractionFlags(Qt::NoTextInteraction);

    TAVAProjectInfo = new QLabel(TAVAProjectInfoDescription);
    TAVAProjectInfo->setTextInteractionFlags(Qt::NoTextInteraction);

    blankInfo1 = new QTableWidgetItem(blanks);
    blankInfo1->setFlags(Qt::NoItemFlags);

    blankInfo2 = new QTableWidgetItem(blanks);
    blankInfo2->setFlags(Qt::NoItemFlags);

    projectInfoTable->setCellWidget(0,1,toolInfo);
    projectInfoTable->setItem(0,2,blankInfo1);
    projectInfoTable->setCellWidget(0, 3, projectInfo);
    projectInfoTable->setItem(0, 4, blankInfo2);
    projectInfoTable->setCellWidget(0, 5, TAVAProjectInfo);

    projectInfoTable->resizeColumnsToContents();
}

void HPDOptPlotSetup::writeUnselected() {
    QString aLine;
 //   QDir  homeDir = QDir::homePath();
    // write to the file in the project
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile aFile(dir.absoluteFilePath(theFixedVarFile));

    theUnselected.clear();
    for ( int i = 0; i < NumberVariables; i++ ) {
        if ( !theXDesignVariableStates[i]  &&
             !theYDesignVariableStates[i] ) {

            theUnselected << QString::number(i+1);
        }
    }

    if ( aFile.open( QIODevice::WriteOnly )) {
        // first line is the number of design variables
               QTextStream output( &aFile );
               aLine = QString::number( NumberVariables ) + "\n";
               output << aLine;
               // followed by the unselected variable numbers
                if ( theUnselected.length() > 0 ) {
                    for (int j = 0; j < theUnselected.length(); j++){
                      aLine = theUnselected[j] + "\n";
                      output << aLine;
                    }
                }
                aFile.close();
    }
}

void HPDOptPlotSetup::getVariableInfo() {
    // read the design variables from the file in the project
    QDir dir( homeDir.absoluteFilePath( projectName ) );
    QFile varFile( dir.absoluteFilePath( theDesignBoundsFile ) ); // no run number because only names

    if ( varFile.open( QIODevice::ReadOnly) ) {
      QTextStream input(&varFile);
      QString aLine;
      QStringList firstSplit;

      theVariableNames.clear();

      NumberVariables = 0;
      while ( !input.atEnd() ) {
         aLine = input.readLine();
         firstSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
         theVariableNames << firstSplit[3];
         NumberVariables++;
      }
      varFile.close();
    }
}

void  HPDOptPlotSetup::copyOutputs( QString project, QString aRunNumber ) {
    // copy files to ones suffixed with the run number

    QStringList theFilesToCopy;

    theFilesToCopy << "v2.dat" << "vs.dat" << "pt2.dat";

    for ( int i = 0 ; i < theFilesToCopy.size(); i++ ) {
        copyFile( theFilesToCopy[i], project, aRunNumber );
     }
}

void HPDOptPlotSetup::copyFile( QString fileName, QString project, QString aRunNumber ){
    // copy file to one suffixed with the run number
    QString newName;
    QDir  homeDir = QDir::homePath();
    QString t;
    QDir dir( homeDir.absoluteFilePath( project ) );

    QFile aFile( dir.absoluteFilePath( fileName ) );
    int len = 0;
    newName = fileName + ".run" + aRunNumber;

    QFile bFile( dir.absoluteFilePath( newName ) );
    t = bFile.fileName();
    if (aFile.exists()){
        if ( bFile.exists() ) bFile.remove();
        len = aFile.copy( bFile.fileName() );
        len++; // should add error checking
    }
}

bool HPDOptPlotSetup::checkVariables(){
    return !(xAxisVariable == "" || yAxisVariable =="" || zAxisVariable == "");
}
