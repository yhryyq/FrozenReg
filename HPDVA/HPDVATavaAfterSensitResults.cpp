// copyright 2019 Variability Associates

#include "VariabilityWizard.h"
#include "HPDVA/HPDVAToolsPage.h"
#include "HPDVA/HPDVAOldProjectPage.h"
#include "HPDVA/HPDVATavaAfterSensitResults.h"
#include "HPDVA/HPDVAResultsPage.h"
#include "HPDVA/HPDVAPrinterDialog.h"

#include <QRegExp>
#include <QSyntaxHighlighter>
#include <QAbstractItemView>
#include <QDialog>
#include <QPrinter> //Paint device that paints on a printer
#include <QPrinterInfo> //Gives access to information about existing printers

extern HPDVATAVAResultsPage *HPDVATAVAResultsPagePtr;
extern HPDVAResultsPage *HPDVAResultsPagePtr;
extern HPDVAOldProjectPage *HPDVAOldProjectPagePtr;
extern HPDVAToolsPage *HPDVAToolsPagePtr;

HPDVATAVAResultsPage::HPDVATAVAResultsPage(QWidget *parent)
    : QWizardPage(parent)
{
    createProjectInfoTable();
    homeDir = QDir::homePath();
    theDenFile           = "R000.den";
    theOutFile           = "R000.out";
    theAnsFile           = "R000.ans";
    theStatementFile     = "R000.tmp";
    theZNamesFile        = "R000.zfile";
    theConstraintsFile   = "R000.tp3";
    theFortranFile       = "R000.f";     // has the user statement plus subprogram and terminators
    theRunFile           = "R000.run";   // has the number of runs
    theVariablesFile     = "R000.var";   // names of random variables
    theSelectedContribFile = "R000.CNTRB";
    theOptionFile        = "UMDFL.opt";  // option for expression, subroutine,
    theAdustedDenFile    = "R000.DENA";
    theHighContribFile   = "highContrib.txt";
    theSavedFile         = "SavedName.txt"; // name of file saved in the DEN directory
    theCAFile            = "printCA.pdf";  // name of print for contribution
                                         // analysis of angles
    aCAFile              = "CAAns.txt";    // contribution of variables including angular analysis
    aSpreadFile          = "Spreads.txt";
    theSimpleSpreadsFile = "CrossSimple.txt"; // CrossTerms without extra html
                                              // and with variable names
    theSimpleAnsFile     = "CASimple.txt";  // Answer File without the extra html for spacing
    theSensitRunFile     = "R000.srun";
}

void HPDVATAVAResultsPage::defineLayout() {
    QVBoxLayout *layout = new QVBoxLayout;
    QScreen *screen = QGuiApplication::primaryScreen();
    QRect theDisplayRect = screen->availableGeometry();
    int theDisplayHeight = theDisplayRect.height();
    int theDisplayWidth = theDisplayRect.width();

    int aHeight;
    int aWidth;

    aHeight = (80*theDisplayHeight)/100; //int(0.80*theDisplayHeight);
    aWidth  = (85*theDisplayWidth)/100; //int(0.85*theDisplayWidth);

    QString theAnalysis;
    QString theResults;
    QString theScroll;
    QString theChoice;

    AnalysisResults->setFont(getMonospaceFont());
    AnalysisResults->setFontPointSize(9);
    layout->addWidget(projectInfoTable, 1);
    layout->addWidget(AnalysisResults, 12);
    layout->addWidget(buttonOptionsTable, 4);
    setLayout(layout);

    QList<QWizard::WizardButton> buttonlayout;
    buttonlayout << QWizard::Stretch  << QWizard::NextButton
           << QWizard::CancelButton ;
    wizard()->setButtonLayout(buttonlayout);

    theResults  = tr("<font color=red>Results      </font>");
    theScroll   = QString(QChar::Nbsp) + QString(QChar::Nbsp)  + QString(QChar::Nbsp) + QString(QChar::Nbsp) +tr ("<font color=black font-weight = bold>   ( </font><font color=red font-weight = bold>   BE SURE </font><font color = black size = 1 font-weight = normal > <nbsp/>  </font><font color=black size = 1 font-weight = normal>   to </font><font color=red size = 1 font-weight = normal>   SCROLL </font><font color=black size = 1 font-weight = normal >to see complete results </font><font color=black font-weight = bold>   ) </font>");

    theChoice   = QString(QChar::Nbsp) + QString(QChar::Nbsp)  + QString(QChar::Nbsp) + QString(QChar::Nbsp) +tr ("<font color = black size = 1 >    (  </font><font color=red size = 1 >CHOOSE View Plots </font><font color=black size = 1 >to see density plots  ) </font>");

    setTitle(theAnalysis + theResults + theScroll + theChoice);

    setMinimumSize(aWidth,aHeight);
    resize(aWidth,aHeight);
}

void HPDVATAVAResultsPage::initializePage() {
    QTableWidgetItem *dummyWidgetItem;

    QString inputProjectType = HPDVAToolsPagePtr->getVAtoolsName();
    projectType  = "TAVA";
    if (HPDVAToolsPagePtr->getProjectState() == HPDVAToolsPagePtr->testNewState() ||
        HPDVAToolsPagePtr->getProjectState() == HPDVAToolsPagePtr->testrerunState()){
        projectName =  HPDVAResultsPagePtr->getTAVAProjectName();
     }
     if (HPDVAToolsPagePtr->getProjectState() == HPDVAToolsPagePtr->testOldState()) {
         // if the Tava project came from an old TAVA project
         if (inputProjectType == "Sensit") {
             projectName =  HPDVAResultsPagePtr->getTAVAProjectName();
         } else {
             projectName = HPDVAOldProjectPagePtr->getVAprojectName();
         }
     }
     TAVAProjectName = projectName;
     FileNameColumn = 0;
     FileNameRow    = 0;

    // set the printers to the default printer
    QPrinterInfo myPrinterInfo = QPrinterInfo::defaultPrinter();
    thePrinter = new QPrinter(myPrinterInfo);
    theOtherPrinter = new QPrinter(myPrinterInfo);
    createResultsArea();
    createButtonOptions();
    defineLayout();
    fillButtonOptions();
    readSensitProjectName();  //sets sensitProjectName, numberSensitRun

    doubleName = sensitProjectName + "/" + projectName;

    readOptionFile();

    for (int i = 0; i <= 4; i++){
        for (int j= 0; j <= 1; j++){
          dummyWidgetItem = new QTableWidgetItem("");
          dummyWidgetItem->setFlags(Qt::NoItemFlags);
          projectInfoTable->setItem(j, i, dummyWidgetItem);
        }
    }

    QString  projectRunNumber = "1";
    QString theVariableNames = getVariableNames();
    QTableWidgetItem *ToolSelected   = new QTableWidgetItem(tr("Tool You Selected: "));  // row 0, col 1
                      ToolSelected->setFlags(Qt::NoItemFlags);
                      ToolSelected->setTextColor(Qt::black);
    QTableWidgetItem *aToolItem      = new QTableWidgetItem(projectType);                // row 0, col 2
                      aToolItem->setFlags(Qt::NoItemFlags);
                      aToolItem->setTextColor(Qt::red);
    QTableWidgetItem *projectRunItem = new QTableWidgetItem( tr("Run Number:  "));       // row 1, col 1
                      projectRunItem->setFlags(Qt::NoItemFlags);
                      projectRunItem->setTextColor(Qt::black);

    QTableWidgetItem *aProjectRun    = new QTableWidgetItem( projectRunNumber );         // row 1, col 2
                      aProjectRun->setFlags(Qt::NoItemFlags);
                      aProjectRun->setTextColor(Qt::red);

    QTableWidgetItem *projectNameItem   = new QTableWidgetItem(tr("Project Name:  "));   // row 0, col 3
                      projectNameItem->setFlags(Qt::NoItemFlags);
                      projectNameItem->setTextColor(Qt::black);

    QTableWidgetItem *aProjectName      = new QTableWidgetItem(doubleName);             // row 0, col 4
                      aProjectName->setFlags(Qt::NoItemFlags);
                      aProjectName->setTextColor(Qt::red);

    QTableWidgetItem *variablesNameItem = new QTableWidgetItem(tr("RV Names: "));        // row 1, col 3
                      variablesNameItem->setFlags(Qt::NoItemFlags);
                      variablesNameItem->setTextColor(Qt::black);

    QTableWidgetItem *aVariablesList    = new QTableWidgetItem(theVariableNames);       // row 1, col 4
                      aVariablesList->setFlags(Qt::NoItemFlags);
                      aVariablesList->setTextColor(Qt::red);

    projectInfoTable->setItem(0, 1, ToolSelected);
    projectInfoTable->setItem(0, 2, aToolItem);

    projectInfoTable->setItem(1, 1, projectRunItem);
    projectInfoTable->setItem(1, 2, aProjectRun);

    projectInfoTable->setItem(0, 3, projectNameItem);
    projectInfoTable->setItem(0, 4, aProjectName);

    projectInfoTable->setItem(1, 3, variablesNameItem);
    projectInfoTable->setItem(1, 4, aVariablesList);

    projectInfoTable->resizeColumnsToContents();

    theCurrentRun = projectRunNumber;
    readNumberVariables();

    displayResults();

    setButtonText(QWizard::CancelButton, "Exit");
}

int HPDVATAVAResultsPage::nextId() const {
     HPDVATAVAResultsPagePtr->displayResults();
       // go to view plots

  if ( ViewPlotsRadioButton->isChecked() ){
       ViewPlotsRadioButton->setAutoExclusive(false);
       ViewPlotsRadioButton->setChecked(false);
       ViewPlotsRadioButton->setAutoExclusive(true);

       return VariabilityWizard::HPD_VA_Plots_Page;
  }
  return VariabilityWizard::HPD_VA_TAVAResults_Page;
}

void HPDVATAVAResultsPage::createProjectInfoTable() {
     projectInfoTable = new QTableWidget(2,5);
     projectInfoTable->horizontalHeader()->setDefaultSectionSize(90);
     projectInfoTable->horizontalHeader()->hide();
     projectInfoTable->verticalHeader()->hide();
     projectInfoTable->setShowGrid(false);
}

void HPDVATAVAResultsPage::createResultsArea() {
    AnalysisResults = new QTextEdit(this);
}

void HPDVATAVAResultsPage::createButtonOptions() {
    buttonOptionsTable = new QTableWidget(4,9);
    buttonOptionsTable->horizontalHeader()->setDefaultSectionSize(90);
    buttonOptionsTable->horizontalHeader()->hide();
    buttonOptionsTable->verticalHeader()->hide();
    buttonOptionsTable->setShowGrid(false);
}

void HPDVATAVAResultsPage::fillButtonOptions() {
   QTableWidgetItem *dummyWidgetItem;
   QTableWidgetItem *InfoItem         = new QTableWidgetItem (tr("No editing option offered   "));
   QTableWidgetItem *MoreInfoItem     = new QTableWidgetItem (tr("since this TAVA run used"));
   QTableWidgetItem *AndMoreInfoItem  = new QTableWidgetItem (tr("a PREVIOUS Sensit run."));
   FileName         = new QLineEdit();
   FileName->setText("ENTER the Folder Name here");  // requires user entry

   FileName->setStyleSheet("background-color: rgb(0, 255, 255); color: rgb(255,0, 0)");

 //  DeleteRadioButton      = new QRadioButton(tr("Delete Run    "));
 //  DeleteRadioButton->setAutoFillBackground(true);
 //  DeleteRadioButton->setStyleSheet("background-color: rgb(255, 255, 255); color: rgb(255,0, 0)");

   DeleteAllRadioButton      = new QRadioButton(tr("Delete All Runs "));
   DeleteAllRadioButton->setAutoFillBackground(true);
   DeleteAllRadioButton->setStyleSheet("background-color: rgb(255, 255, 255); color: rgb(255,0, 0)");

   ViewPlotsRadioButton   = new QRadioButton(tr("View Plots"));
   ViewPlotsRadioButton->setAutoFillBackground(true);
   ViewPlotsRadioButton->setStyleSheet("background-color: rgb(255, 255, 255); color: rgb(255,0, 0)");

   PrintToFileRadioButton   = new QRadioButton(tr("   Print to Folder"));
   PrintToFileRadioButton->setAutoFillBackground(true);
   PrintToFileRadioButton->setStyleSheet("background-color: rgb(255, 255, 255); color: rgb(255,0, 0)");

   SendToDefaultPrinterRadioButton  = new QRadioButton(tr("   Send to Default Printer"));
   SendToDefaultPrinterRadioButton->setAutoFillBackground(true);
   SendToDefaultPrinterRadioButton->setStyleSheet("background-color: rgb(255, 255, 255); color: rgb(255,0, 0)");

   SendToOtherPrinterRadioButton = new QRadioButton(tr("   Send to Other Printer"));
   SendToOtherPrinterRadioButton->setAutoFillBackground(true);
   SendToOtherPrinterRadioButton->setStyleSheet("background-color: rgb(255, 255, 255); color: rgb(255,0, 0)");

   // if a TAVA run using Sensit results, there will be
   // a CONTRIB file.  In this case do not allow an edit button.
   InfoItem->setFlags(Qt::NoItemFlags);
   InfoItem->setTextColor(Qt::red);
   MoreInfoItem->setFlags(Qt::NoItemFlags);
   MoreInfoItem->setTextColor(Qt::red);
   AndMoreInfoItem->setFlags(Qt::NoItemFlags);
   AndMoreInfoItem->setTextColor(Qt::red);

   for (int i = 0; i <= 8; i++){
       for (int j= 0; j <= 3; j++){
         dummyWidgetItem = new QTableWidgetItem("");
         dummyWidgetItem->setFlags(Qt::NoItemFlags);
         buttonOptionsTable->setItem(j, i, dummyWidgetItem);
       }
   }

   // setting column 0 with the comment about unable to edit
   buttonOptionsTable->setItem(0,0, InfoItem);
   buttonOptionsTable->setItem(1,0, MoreInfoItem);
   buttonOptionsTable->setItem(2,0, AndMoreInfoItem);
 //  buttonOptionsTable->setItem(3,7, FileNameItem);

   QTableWidgetItem *aLabel = new QTableWidgetItem(tr("Print Report"));
   aLabel->setFlags(Qt::NoItemFlags);
   aLabel->setTextColor(Qt::red);

   QTableWidgetItem *blanks = new QTableWidgetItem("     ");
    blanks->setFlags(Qt::NoItemFlags);
   buttonOptionsTable->setItem(0,1, blanks); // insert blank column

   aLabel->setFlags(Qt::NoItemFlags);
   buttonOptionsTable->setItem(0,6, aLabel);  // row 0, col 5

 //  buttonOptionsTable->setCellWidget(0,2, DeleteRadioButton); // row 0, col 1
   buttonOptionsTable->setCellWidget(0,2, DeleteAllRadioButton); // row 0, col 1
   buttonOptionsTable->setCellWidget(0,4, ViewPlotsRadioButton);  // row 0, col 3

   buttonOptionsTable->setCellWidget(3,6, PrintToFileRadioButton);     // row 1, col 5
   buttonOptionsTable->setCellWidget(1,6, SendToDefaultPrinterRadioButton);   // row 2, col 5
   buttonOptionsTable->setCellWidget(2,6, SendToOtherPrinterRadioButton);   // row 2, col 5

   FileNameRow = 3;
   FileNameColumn = 7;
   buttonOptionsTable->resizeColumnsToContents();
   if (FileNameColumn != 0){
      int aSize = 210;
      buttonOptionsTable->setColumnWidth(FileNameColumn,aSize);
   }

   connect(SendToOtherPrinterRadioButton, SIGNAL(clicked()),
           this, SLOT(otherPrinter()));
   connect(PrintToFileRadioButton, SIGNAL(clicked(bool)), this, SLOT(PrintToFileButtonSelected(bool)));
}

void HPDVATAVAResultsPage::displayResults() {
    QString projectRunNumber = "1";
    QString theZDataFiles = tr("\n Input z Data Files \n");
    QString statementSeparator = tr("\n ");

    // results are in output file and answer file

    QString results = "";
    QString aLine = "";
    QString bLine = "";
    QStringList aSplit;
    QFont font("Monospace");
    font.setStyleHint(QFont::TypeWriter);

    QStringList densities;
    QString aDensityFunction;
    QString codeNameFile;
    QString theCode;
    QDir dir(homeDir.absoluteFilePath(projectName));

    QFile aFile(dir.absoluteFilePath(theOutFile + ".run" + projectRunNumber));
    QFile bFile( dir.absoluteFilePath(theAnsFile + ".run" + projectRunNumber));
    QFile zNames( dir.absoluteFilePath(theZNamesFile + ".run" + projectRunNumber));

    QString theNames = getVariableNames();
    // display names of random variables

    projectInfoTable->item(1,4)->setText(theNames);
    projectInfoTable->item(1,4)->setFlags(Qt::NoItemFlags);
    projectInfoTable->item(1,4)->setTextColor(Qt::black);

    QTableWidgetItem *aProjectRun  = new QTableWidgetItem( projectRunNumber );         // row 1, col 2
    projectInfoTable->setItem(1, 2, aProjectRun);
                      aProjectRun->setFlags(Qt::NoItemFlags);
                      aProjectRun->setTextColor(Qt::red);
    projectInfoTable->resizeColumnsToContents();
    if (aFile.exists()){  // The file with the random variables information

         if (aFile.open(QIODevice::ReadOnly)){
             QTextStream input(&aFile);

             while ( !input.atEnd() ){
               aLine = input.readLine();
               results = results + aLine + "\n";
               // test for density function
               if (aLine.contains("Func") ){
                 // there is a density function
                 // find the name in the line
                   aSplit = aLine.split(QRegExp("\\W+"), QString::SkipEmptyParts);

                   // form code name
                   codeNameFile = aSplit[1] + "k.f";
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
        results = results + densities[i] + "\n";
    }
    // display the statements  or the z data file
    if (zNames.exists()){
         // output the names of the z data files
         results = results + theZDataFiles;
         if (zNames.open(QIODevice::ReadOnly)){
             QTextStream input(&zNames);

             results = results + input.readAll();
             zNames.close();
         }
         results = results + statementSeparator;
         results = results + statementSeparator;
    }

    if ( bFile.exists() ){  // The file with the results

          if ( bFile.open(QIODevice::ReadOnly ))
          {
              QTextStream input( &bFile );
               results = results + input.readAll();
               bFile.close();
           }
     }
     AnalysisResults->setReadOnly(false);
     AnalysisResults->setPlainText(results);
     AnalysisResults->setTextInteractionFlags(Qt::NoTextInteraction);
     AnalysisResults->setTextColor(Qt::black);
     AnalysisResults->setReadOnly(true);
}

bool HPDVATAVAResultsPage::validatePage() {

    QDir dir(homeDir.absoluteFilePath(projectName));
    QString aName = homeDir.absoluteFilePath(projectName);
    QDir::setCurrent(aName);

    theSelectedFile = theSelectedFile = buttonOptionsTable->item(FileNameRow,FileNameColumn)->text();

    QDir::setCurrent(aName);

       if (DeleteAllRadioButton->isChecked()){

            deleteAllFiles();
                   exit(1000);
            //       return true;  // start new project
       }

       if ( SendToDefaultPrinterRadioButton->isChecked() ) {
           fileSelected = false;
           // set the printer to the default printer
           QPrinterInfo myPrinterInfo = QPrinterInfo::defaultPrinter();
           thePrinter = new QPrinter(myPrinterInfo);

           printSensitHC();
           SendToDefaultPrinterRadioButton->setAutoExclusive(false);
           SendToDefaultPrinterRadioButton->setChecked(false);
           SendToDefaultPrinterRadioButton->setAutoExclusive(true);
       }
       if ( SendToOtherPrinterRadioButton ->isChecked()) {
           fileSelected = false;
           thePrinter = theOtherPrinter;
            printSensitHC();

           SendToOtherPrinterRadioButton->setAutoExclusive(false);
           SendToOtherPrinterRadioButton->setChecked(false);
           SendToOtherPrinterRadioButton->setAutoExclusive(true);
       }
       if ( PrintToFileRadioButton->isChecked() ) {

           // print full report for Sensit or Failure Rate to specified file
              fileSelected = true;
              theSelectedFile = buttonOptionsTable->item(FileNameRow,FileNameColumn)->text();
              if (theSelectedFile != "< ENTER the Folder Name >"){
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

       if (ViewPlotsRadioButton->isChecked()) {

           return true;
       }
       return true;
}

bool HPDVATAVAResultsPage::deleteOneRun() {
    QString  projectRunNumber = "1";

    QDir dir(homeDir.absoluteFilePath(projectName));
    QFileInfoList theFileList = dir.entryInfoList();
    QFileInfo fileInfo;
    QString fileName;

        // test the number of runs for the selected project
        // if only one run or no runs, delete everything
        // delete the project directory
        // and all the files in the directory
        // then go back to the tools page to allow a new project
    if ( projectRunNumber == nullptr || projectRunNumber == "1" ) {

       int ret = QMessageBox::warning(this, tr("Delete Project?"),
                                            tr("This project has only one run.\n"
                                               "Do you want to delete the entire project?"),
                                            QMessageBox::Yes | QMessageBox::No);                                 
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
            int       aRun;

            nameFilter = ".run" + projectRunNumber;
            for (int i=0; i< theFileList.size(); i++){
                fileInfo = theFileList.at(i);
                fileName = fileInfo.fileName();
                if (fileName.contains(nameFilter)){
                     QFile::remove(fileInfo.filePath());
                }
            }
            // decrement run count
            QFile aFile(dir.absoluteFilePath(theRunFile));

            aRun = projectRunNumber.toInt();
            aRun--;
            projectRunNumber = QString::number(aRun);

            aFile.open(QIODevice::WriteOnly);
            QTextStream output(&aFile);

            output << projectRunNumber;
            aFile.close();

 //           return true;

    }  // end else
    return true;
}

bool HPDVATAVAResultsPage::isFixedPitch(const QFont & font) {
    const QFontInfo fi(font);
    qDebug() << fi.family() << fi.fixedPitch();
    return fi.fixedPitch();
}

QFont HPDVATAVAResultsPage::getMonospaceFont() {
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

void  HPDVATAVAResultsPage::readOptionFile(){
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

QString HPDVATAVAResultsPage::nameOfSavedFile() {
    QDir dir(homeDir.absoluteFilePath( projectName ));
    QFile aFile(dir.absoluteFilePath( theSavedFile  + ".run1" ));

    QString theName = "";
    if (aFile.open(QIODevice::ReadOnly))
    {
     QTextStream input(&aFile);

      theName = input.readLine();

      aFile.close();
    }
    return theName;
}

QString HPDVATAVAResultsPage::getRVs(QString aProject, QString aRun) {
    QDir dir(homeDir.absoluteFilePath(aProject));
    QFile RVs(dir.absoluteFilePath(theOutFile + ".run" + aRun)) ;
    QString aLine;
    QString results;

    results = "";
    if (RVs.exists()){  // The file with the random variables information

         if (RVs.open(QIODevice::ReadOnly)){
             QTextStream input(&RVs);

             while ( !input.atEnd() ){
               aLine = input.readLine();

               results = results + aLine + "\n";
             }
         }
    }
    return results;
}

QString HPDVATAVAResultsPage::getStatements(QString aProject, QString aRun) {
    QDir dirSensit(homeDir.absoluteFilePath(aProject));
    QFile SensitStatements(dirSensit.absoluteFilePath(theStatementFile + ".run" + aRun)) ;
    QFile zNames( dirSensit.absoluteFilePath(theZNamesFile + ".run" + aRun));
    QString aAll;
    QString aLine;
    QString results;
    QString theStatements = tr("\nInput Fortran Statements \n \n");

    if ( zType == "1"){
        theStatements =  tr("\nInput Fortran Statements \n \n");
    }
    if ( zType == "2"){
        theStatements =  tr("\nInput Fortran Statements \n \n");
    }

    if ( zType == "3"){
        theStatements = tr("\nInput z Data File \n \n");
    }

    results = theStatements;

    if (zNames.exists()){
        // output the names of the z data files

         if (zNames.open(QIODevice::ReadOnly))
         {
             QTextStream input(&zNames);
             aAll = input.readAll();
             results = results+ aAll;

             zNames.close();
         }
         results = results + "\n\n";
    } else {

       if (SensitStatements.exists()){  // The file with the fortran statements

         if (SensitStatements.open(QIODevice::ReadOnly)){
             QTextStream input(&SensitStatements);

             while ( !input.atEnd() ){
               aLine = input.readLine();
               results = results + aLine + "\n";
             }
         }
      }
    }
    return results;
}

QString HPDVATAVAResultsPage::getResults(QString aProject, QString aRun) {
    QDir dir(homeDir.absoluteFilePath(aProject));
    QFile Ans(dir.absoluteFilePath(theAnsFile + ".run" + aRun)) ;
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

QString HPDVATAVAResultsPage::getResults3(QString aProject, QString aRun) {
    QDir dir(homeDir.absoluteFilePath(aProject));
    QFile Ans(dir.absoluteFilePath(theAnsFile + ".run" + aRun)) ;
    QString aLine;
    QString results;

    results = "";
    if (Ans.exists()){  // The file with the result
         if (Ans.open(QIODevice::ReadOnly)){
             QTextStream input(&Ans);

             while ( !input.atEnd() ){
               aLine = input.readLine();

               results = results + "<p align=\"left\" style=\" font-family:'Mono';font-size:9pt;\">"+ aLine + "</p>";
             }
         }
    }
    return results;
}

bool HPDVATAVAResultsPage::myPrintDialog() {
    int ret;
    QPrintDialog *dialog = new QPrintDialog(theOtherPrinter, HPDVATAVAResultsPagePtr);
    dialog->setWindowTitle(tr("Print Analysis Results"));

    ret = dialog->exec();
    theOtherPrinter = dialog->printer();
    return (ret == QDialog::Accepted);
}

void HPDVATAVAResultsPage::otherPrinter() {
    fileSelected = false;
    ExecuteHighContribUnSelected();
    myPrintDialog();

       // printer problem if myPrintDialog returns false
}

void HPDVATAVAResultsPage::myDefaultPrinter() {
 //   bool aResult = false;
    QPrinterInfo myPrinterInfo = QPrinterInfo::defaultPrinter();
    ExecuteHighContribUnSelected();
    thePrinter = new QPrinter(myPrinterInfo);

    fileSelected = false;
    if (defaultPrintDialog()){
        // ok, go display choice dialog

 //       aResult = true;

    } else {
        // printer problem
    }
}

bool HPDVATAVAResultsPage::defaultPrintDialog() {
    bool result;
    ExecuteHighContribUnSelected();
    HPDVAPrinterDialog printerDialog(this,"High",fileSelected);
    printerDialog.setWindowTitle(tr("Print Options"));
    result = printerDialog.exec();

    return result;
}

void HPDVATAVAResultsPage::PrintToFileSelected() {
    fileSelected = true;
    theSelectedFile = buttonOptionsTable->item(FileNameRow,FileNameColumn)->text();
    int len;
    len = 0;
    len++;
    QPrinterInfo myPrinterInfo = QPrinterInfo::defaultPrinter();
    thePrinter = new QPrinter(myPrinterInfo);
    // make a folder for the report files in HPDReports
    // if directory does not exist, it will be created
    QString myPath = QDir::homePath() + "/HPDReports/" + theSelectedFile;
    QString userPath = "Home/HPDReports" ;
    // make a folder for the report files in HPDReports
    QString aPath = "HPDReports/" + theSelectedFile;
    QDir myDir = homeDir;
    myDir.QDir::mkdir(aPath);
    // sends Results.pdf to HPDReports
    thePrinter->setOutputFormat(QPrinter::PdfFormat);
    thePrinter->setOutputFileName(myPath + "/5_Results.pdf");

    printSensitHC();
    QMessageBox::information(this, tr("Print to Folder"),
                                      tr("Your report is located in  %1.").arg(userPath));
    // remove highlight from file name

    ExecuteHighContribUnSelected();
}

void HPDVATAVAResultsPage::printSensitHC() {
     HPDVAPrinterDialog *myPrinterDialog;
     myPrinterDialog = new HPDVAPrinterDialog(this,"High",fileSelected,thePrinter);
     if (fileSelected){
         myPrinterDialog->printCoverReport();
         myPrinterDialog->printCAReport();
         myPrinterDialog->printSensitResultsReport();
         myPrinterDialog->printTavaInputs(projectName);  // selected RV's and modified z
         myPrinterDialog->printResultWithPlotsReport();
     } else {
         myPrinterDialog->exec(); // to choose pages
     }
}

void HPDVATAVAResultsPage::PrintToFileButtonSelected(bool b) {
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
    } else {
        // on unselect, remove the line edit
        aLabel->setTextColor(Qt::black);
        aLabel->setBackgroundColor(Qt::white);
    }
}

void HPDVATAVAResultsPage::ExecuteHighContribUnSelected() {
    QString theText;
    QBrush *theBrush;
    theBrush = new QBrush(Qt::white);

    // the print to file gets cleared if there was no entry
    //, but if it has a file name, still cleared
    if (buttonOptionsTable->item(FileNameRow,FileNameColumn)){
        theText = buttonOptionsTable->item(FileNameRow,FileNameColumn)->text();
        if (theText == tr("< ENTER the Folder Name >")){
        buttonOptionsTable->item(FileNameRow,FileNameColumn)->setText("");
        buttonOptionsTable->item(FileNameRow,FileNameColumn)->setBackgroundColor(Qt::white);
        buttonOptionsTable->item(FileNameRow,FileNameColumn)->setForeground(*theBrush);
      //  buttonOptionsTable->setColumnHidden(FileNameColumn,true);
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

void HPDVATAVAResultsPage::readSensitProjectName() {
    QDir dir(homeDir.absoluteFilePath(projectName));

    QFile sensitFile(dir.absoluteFilePath(theSensitRunFile));
    QString aLine;
    QStringList aSplit;
    if ( sensitFile.exists() ){
        if ( sensitFile.open(QIODevice::ReadOnly) )
        {
            QTextStream input(&sensitFile);
            aLine = input.readLine();
        }
        sensitFile.close();

        aSplit = aLine.split(QRegExp("\\s+"), QString::SkipEmptyParts);

        sensitProjectName = aSplit[0];
        numberSensitRun   = aSplit[2];
    }
}

QString HPDVATAVAResultsPage::getVariableNames() {

    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile variables(dir.absoluteFilePath(theVariablesFile));
    QString aLine;
    QString theNames = "";
    // read to display names of random variables
    if ( variables.exists() ){
        if ( variables.open(QIODevice::ReadOnly) )
        {
            QTextStream input(&variables);
            while ( !input.atEnd() )
            {
               aLine = input.readLine();
               theNames = theNames + aLine;
            }
        variables.close();
        }
    }
    return theNames;
}

void HPDVATAVAResultsPage::readNumberVariables() {
   int numberRead = 0;
   NumberVariables = 0;
   QString theVariableFile = "R000.var";
    // read the number from the file R000.var in the project
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile varFile(dir.absoluteFilePath(theVariableFile));

    if (varFile.open(QIODevice::ReadOnly)) {
      QTextStream input(&varFile);
      QString aLine;

      while (!input.atEnd()){

          aLine = input.readLine();
          numberRead = aLine.size();
          if( numberRead > 0 ) {
             NumberVariables++;
          }
      }
      varFile.close();
   }
}

bool HPDVATAVAResultsPage::testReportExists(){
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

// Deletes a project -- the directory and all files in the directory
void  HPDVATAVAResultsPage::deleteAllFiles() {
    if (projectName != nullptr){
        QDir dir(homeDir.absoluteFilePath(projectName));
        QDir DENdir(homeDir.absoluteFilePath("DEN"));
        QDir FCNdir(homeDir.absoluteFilePath("FCN"));

        // files in DEN directory with the currentProjectName.run or currentProjectNameHist.run
        // ending in .den or .DENA
        deleteCategory(DENdir, projectName +  ".run", ".den");
        deleteCategory(DENdir, projectName +  ".run", ".DENA");

        // Delete files in project, then project directory

        deleteCategory(dir,"","");

        dir.rmdir(dir.absolutePath());
    }
    // otherwise message to user that no project selected?
    // update the project display
}

// Deletes project files in specified directory with names beginning with
// the string in aStart and ending with the string in anEnd
void  HPDVATAVAResultsPage::deleteCategory(QDir aDir, QString aStart, QString anEnd) {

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
