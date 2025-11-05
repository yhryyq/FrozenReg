// copyright 2020 Variability Associates

#include "VariabilityWizard.h"
#include "HPDVA/HPDVAPrinterDialog.h"
#include "HPDVA/HPDVATavaAfterSensitResults.h"
#include "HPDVA/HPDVAResultsPage.h"
#include "HPDVA/HPDVASensitCheckPage.h"
#include "HPDVA/HPDVAToolsPage.h"

#include <QDialog>
#include <QScrollBar>
#include <QPrinter>     //Paint device that paints on a printer
#include <QPrinterInfo> //Gives access to information about existing printers

extern HPDVATAVAResultsPage *HPDVATAVAResultsPagePtr;
extern HPDVAResultsPage     *HPDVAResultsPagePtr;
extern HPDVAToolsPage       *HPDVAToolsPagePtr;

HPDVAPrinterDialog::HPDVAPrinterDialog( QWidget *,QString mode,bool fileSelected, QPrinter* aPrinter ) {
    myMode = mode;
    homeDir = QDir::homePath();
    mySelect = fileSelected;
    thePrinter = aPrinter;
    QString apath;
    apath = QDir::homePath() + "/HPDReports/";
    QDir aDir (apath);
    fileDir  = "";
    savedPrinter = aPrinter;
    aprintName = thePrinter->printerName();
    if ( myMode == "High" ){
       projectName   = HPDVATAVAResultsPagePtr->getTAVAProjectName();
       projectType   = "TAVA";
       theCurrentRun = "1";
       if (mySelect){
           fileDir = HPDVATAVAResultsPagePtr->getDirName();
           aDir.mkdir(fileDir);
           // if directory does not exist, it will be created
       }
    } else {
        projectName = HPDVAResultsPagePtr->getProjectName();
        projectType = HPDVAResultsPagePtr->getProjectType();

        theCurrentRun = HPDVAResultsPagePtr->getCurrentToolRun();
        if (mySelect){
            fileDir = HPDVAResultsPagePtr->getDirName();
            // if directory does not exist, it will be created
            aDir.mkdir(fileDir);
        }
    }
    QString theName = homeDir.absoluteFilePath(projectName);
    QDir::setCurrent(theName);

    QLabel *moreDirections = new QLabel(tr("\n(After clicking \"OK,\" the Report will be printed.)"));

    FullReportButton  = new QRadioButton("Full Report");
    CoverReportButton = new QRadioButton("Cover/Input Only");
    CAButton          = new QRadioButton("Contribution Analysis Only");
    ResultsLabel      = new QLabel("      Results Only");

    OnePageButton     = new QRadioButton("   on 1 page");
    TwoPagesButton    = new QRadioButton("   on 2 pages");
    ThreePagesButton  = new QRadioButton("   on 3 pages");
 //   SensitResultsButton = new QRadioButton("Sensit Results Only");

    QGridLayout *layout = new QGridLayout;
    QString mmtOption ;
    buttonBox = new QDialogButtonBox(QDialogButtonBox::Cancel | QDialogButtonBox::Ok);
    connect(buttonBox, SIGNAL(accepted()), this, SLOT(accept()));
    connect(buttonBox, SIGNAL(rejected()), this, SLOT(reject()));

    // always have FullReportButton
    // MMT-2 and Linz and Sensit always print the full report -- no choices
  //  layout->addWidget(FullReportButton,0,0, Qt::AlignLeft);
    if (projectType == "MMT"){
        mmtOption = HPDVAResultsPagePtr->getMMTOption();
    }
    if ( !mySelect && ( !(projectType == "MMT" && mmtOption == "2") && projectType != "Sensit" && projectType != "Linz"  && projectType != "Linear" &&
                        projectType != "FRate" && projectType != "FRate-2" )){
       layout->addWidget(FullReportButton,0,0, Qt::AlignLeft);
       layout->addWidget(CoverReportButton,1,0, Qt::AlignLeft);
       layout->addWidget(CAButton,2,0, Qt::AlignLeft);
       if (projectType != "Sensit"){

       layout->addWidget(ResultsLabel,3,0, Qt::AlignLeft);
       layout->addWidget(OnePageButton,4,0, Qt::AlignCenter);
       layout->addWidget(TwoPagesButton,5,0, Qt::AlignCenter);
       layout->addWidget(ThreePagesButton,6,0, Qt::AlignCenter);
       }
    } else {
        if (projectType == "MMT"){
        QString mmtOption = HPDVAResultsPagePtr->getMMTOption();
        if (!mySelect && mmtOption != "2"){ //only full report for mmt-2 and Linz and Sensit
            layout->addWidget(CoverReportButton,1,0, Qt::AlignLeft);
            layout->addWidget(CAButton,2,0, Qt::AlignLeft);
            layout->addWidget(ResultsLabel,3,0, Qt::AlignLeft);
            layout->addWidget(OnePageButton,4,0, Qt::AlignCenter);
            layout->addWidget(TwoPagesButton,5,0, Qt::AlignCenter);
            layout->addWidget(ThreePagesButton,6,0, Qt::AlignCenter);
        }
     //   if (!mySelect && projectType == "Sensit"){
     //       layout->addWidget(CoverReportButton,1,0, Qt::AlignLeft);
     //       layout->addWidget(CAButton,2,0, Qt::AlignLeft);
         //   layout->addWidget(SensitResultsButton,3,0, Qt::AlignLeft);
     //   }
      }
    }
    FullReportButton->setChecked(true); // default so something printed
    layout->addWidget(moreDirections,7,0,1,4,Qt::AlignCenter);
    layout->addWidget(buttonBox,8,3,1,1,Qt::AlignLeft);  // ok in row 8
    setLayout(layout);
}

void HPDVAPrinterDialog::accept(){

    done(QDialog::Accepted);
}

void HPDVAPrinterDialog::reject(){

  QDialog::done(QDialog::Rejected);
  //  QDialog::reject();
 //   QDialog::accept();
}

void HPDVAPrinterDialog::done(int r)
 {
    QString theProject;
    QString mmtOption;
    QString command;
    if(QDialog::Accepted == r) // ok was pressed
    {
        if(dataIsValid()) // validate the data
        {
           if (myMode == "High"){
               thePrinter = HPDVATAVAResultsPagePtr->getThePrinter();
               theProject = HPDVATAVAResultsPagePtr->getTAVAProjectName();
           } else {
               thePrinter = HPDVAResultsPagePtr->getThePrinter();
               theProject = HPDVAResultsPagePtr->getProjectName();
           }
           if (mySelect){
               QPrinterInfo myPrinterInfo = QPrinterInfo::defaultPrinter();
               thePrinter = new QPrinter(myPrinterInfo);
           }
           thePrinterName = thePrinter->printerName();

           thePrinter->setOrientation(QPrinter::Landscape);
           thePrinter->setFullPage(true);
           thePrinter->setPageMargins(QMarginsF(0,0.5,0,0));
           if (CoverReportButton->isChecked()){
                printCoverReport();
           }
           if (OnePageButton->isChecked()){
               thePrinter->setOrientation(QPrinter::Landscape);
               if (myMode == "High"){
                   printHCResultsReport();
               } else {
                   printResultsReport();
               }
               // slight delay
               QPrinterInfo myPrinterInfo = QPrinterInfo::defaultPrinter();

               myPrinterInfo.QPrinterInfo::state();
               command = "qpdf 5_Results.pdf 5_Rot_Results.pdf --rotate=180";
               executeCommand(projectName, command);
               unixPrint(thePrinterName, "5_Rot_Results.pdf");

           }
            if (TwoPagesButton->isChecked()){
                thePrinter->setOrientation(QPrinter::Landscape);
                printResultWithDensityReport();
            }
            if (ThreePagesButton->isChecked()){
                thePrinter->setOrientation(QPrinter::Landscape);
                printResultWithPlotsReport();
            }
     //       if (SensitResultsButton->isChecked()){
     //           thePrinter->setOrientation(QPrinter::Portrait);
     //           printSensitResultsReport();
     //       }
            if (projectType == "MMT"){
                mmtOption = HPDVAResultsPagePtr->getMMTOption();
            }

            if ( CAButton->isChecked()) {
                thePrinter->setOrientation(QPrinter::Portrait);
               // printCA(); // no other result
                printCAReport();
                if(projectType == "Sensit" || projectType == "TAVA" || (projectType == "MMT" && mmtOption != "2")){
                    printSensitResultsReport();
                }
            }
            if ( FullReportButton->isChecked() ){
                if (myMode == "High"){
                  thePrinter = HPDVATAVAResultsPagePtr->getThePrinter();
                } else {
                  thePrinter = HPDVAResultsPagePtr->getThePrinter();
                }
                if (!mySelect){
                    thePrinterName = thePrinter->printerName();
                }

                printCoverReport();
                // no CAReport for MMT-2
                if (!(projectType == "MMT" && mmtOption == "2")) {
                printCAReport();
            }
                if(projectType == "Sensit" || projectType == "TAVA" || (projectType == "MMT" && mmtOption == "1")){
                    printSensitResultsReport();
                }
                if (myMode == "High"){
                    printTavaInputs(theProject);  // selected RV's and modified z
                }
                if (projectType == "Linz"){
                    printLinzResultsReport();
                }else{
                    if (projectType == "Linear"){
                        printLinearResultsReport();
                    } else {
                        printResultWithPlotsReport();
                    }
                }
            }
          /////  accept();
           QDialog::done(QDialog::Accepted);
           return;
        }
        else
        {
           QMessageBox msgBox;
           msgBox.setText("Please select the Report to Print or select Cancel.");
           msgBox.setStandardButtons(QMessageBox::Ok );
           msgBox.mapToGlobal(msgBox.pos());

           int ret = msgBox.exec();
           ret++;  // for compiler warning
           QDialog::done(QDialog::Rejected);
           return;
         }
    }
    else // cancel, close or exc was pressed
    {
   //   QDialog::reject();
  //    QDialog::done(QDialog::Rejected);
      return;  //reject handled by connect
    }
 }

bool HPDVAPrinterDialog::dataIsValid(){
  return true;
}

void HPDVAPrinterDialog::printCoverReport(){
    QString aName = homeDir.absoluteFilePath(projectName);
    QDir::setCurrent(aName);
    QString vars = readVariables();  // for allNormal

    if (myMode == "High"){
        printHighCover();
    } else {
        projectType = HPDVAResultsPagePtr->getProjectType();
        printHPDVACover();
    }
}

void HPDVAPrinterDialog::printHCResultsReport(){

    QString command;
    thePrinter->setOrientation(QPrinter::Landscape);

    thePrinter->setPageMargins(QMarginsF(0,0.0,0,0));
    thePrinter->setOrientation(QPrinter::Landscape);
    thePrinter->setFullPage(true);

    if (mySelect){
        QString aPath;
        aPath = QDir::homePath() + "/HPDReports/" + fileDir;
        // sends Results.pdf to HPDReports
        thePrinter->setOutputFormat(QPrinter::PdfFormat);
        thePrinter->setOutputFileName(aPath + "/5_Results.pdf");
     } else {
        QString aPath;
        aPath = QDir::homePath() + "/" + projectName;
        // sends Results.pdf to project
        thePrinter->setOutputFormat(QPrinter::PdfFormat);
        thePrinter->setOutputFileName(aPath + "/5_Results.pdf");
    }
    QPainter painter(thePrinter);
    projectName   = HPDVATAVAResultsPagePtr->getTAVAProjectName();

    QString aName = homeDir.absoluteFilePath(projectName);

    QString denLocation = "outden.jpeg";
    QString cumLocation = "outcum.jpeg";

    inputResults(projectName);
    denLocation = aName + "/" + denLocation;
    cumLocation = aName + "/" +  cumLocation;

    createParentTable();
    createTAVATitleTable();
    createPrintTable();
    createHCInfoTable();

    createImageTable();
    createDensityPlotArea();
    createCumPlotArea();
    displayDensity(denLocation);
    displayCum(cumLocation);

    fillTAVATitleTable();
    fillPrintTable();
    fillImageTable();
    fillHCInfoTable();
    fillParentTable();

  //  painter.end();
    parentTable->render(&painter);
    if (!mySelect){
        thePrinterName=aprintName;
   //     unixPrint(thePrinterName, "5_Results.pdf");
    }
}

void HPDVAPrinterDialog::printSensitResultsReport(){
    const qreal PT_MM = 25.4/72.0;

    QTextDocument *someResultsSensit;

    QString pageSensit;
    QFont myFont;

    myFont = getMonospaceFont();
    myFont.setPointSize(9);

    if (myMode == "High"){
        projectName   = HPDVATAVAResultsPagePtr->getTAVAProjectName();

     //  projectName = HPDVASensitCheckPagePtr->getProjectName();
       projectType = "TAVA";
       theCurrentRun = "1";
    } else {
       projectName = HPDVAResultsPagePtr->getProjectName();
       projectType = HPDVAResultsPagePtr->getProjectType();
       theCurrentRun = HPDVAResultsPagePtr->getCurrentToolRun();
    }

    QString theName = homeDir.absoluteFilePath(projectName);
    QDir::setCurrent(theName);

    thePrinter->setPageMargins(0.0,0.0,0.0,0.0,QPrinter::Inch);

    pageSensit = printSensit();
    myFont.setPointSize(7);
    //
 if (pageSensit != ""){

     someResultsSensit =  new QTextDocument();
     someResultsSensit->setDefaultFont(myFont);
     thePrinter->setPageMargins(1.0,0.0,0.0,0.0,QPrinter::Inch);
     someResultsSensit->setPageSize(QSizeF(thePrinter->pageRect().size()));
  // 8-30 change to 30 for indent of sensit results
     someResultsSensit->setDocumentMargin(30.0/PT_MM);
     someResultsSensit->setPlainText(pageSensit);

     someResultsSensit->setDefaultFont(myFont);

   //  someResultsSensit->setHtml(pageSensit);
     thePrinter->setOrientation(QPrinter::Portrait);


     thePrinter->setPageMargins(QMarginsF(0,0.5,0,0));
     if (mySelect){
         QString aPath;
         aPath = QDir::homePath() + "/HPDReports/" + fileDir;
         // sends OriginalCA.pdf to HPDReports
         thePrinter->setOutputFormat(QPrinter::PdfFormat);
         thePrinter->setOutputFileName(aPath + "/3_OriginalCA.pdf");
         someResultsSensit->print(thePrinter);
     } else {
         QString aPath;
         aPath = QDir::homePath() + "/" + projectName;
         // sends OriginalCA.pdf to project
         thePrinter->setOutputFormat(QPrinter::PdfFormat);
         thePrinter->setOutputFileName(aPath + "/OriginalCA.pdf");
          someResultsSensit->print(thePrinter);
         //now send to printer
         thePrinterName=aprintName;
         unixPrint(thePrinterName, "OriginalCA.pdf");
     }
  }
 }

void HPDVAPrinterDialog::printLinzResultsReport(){
    QString aName = homeDir.absoluteFilePath(projectName);
    QDir::setCurrent(aName);
    QString vars = readVariables();  // for allNormal

    QString separator =  " ***************************************************************************** \n" ;
    QString LinzConstraint = "";
    QString LinzFailure = "";

    // for the inputs
     QFont myFont;
     QString pageResults;
     QTextDocument *someResults2;
     myFont = getMonospaceFont();
     myFont.setPointSize(7);
     const qreal PT_MM = 25.4/72.0;
     thePrinter->setOrientation(QPrinter::Portrait);
     thePrinter->setPageMargins(QMarginsF(1.0,1.0,0,0));

     pageResults = "\n";
     pageResults = pageResults + getLinzResultLines();
     pageResults = pageResults + separator;

     LinzConstraint = getLinzConstraint();
     if (LinzConstraint != ""){
         pageResults = pageResults + LinzConstraint;
         pageResults = pageResults + separator;
     }
     LinzFailure    = getLinzFailure();
     if (LinzFailure != ""){
         pageResults = pageResults + LinzFailure;
     }

     someResults2 = new QTextDocument ();
     someResults2->setDefaultFont(myFont);
     someResults2->setPageSize(QSizeF(thePrinter->pageRect().size()));
     // 8/30  to 30.0 for 1 inch
     someResults2->setDocumentMargin(30.0/PT_MM);

     someResults2->setPlainText(pageResults);

     someResults2->setDefaultFont(myFont);
     thePrinter->setPageMargins(QMarginsF(1.0,1.0,0,0));

     if (mySelect){
         QString aPath;
         aPath = QDir::homePath() + "/HPDReports/" + fileDir;
         // sends Results.pdf to HPDReports
         thePrinter->setOutputFormat(QPrinter::PdfFormat);
         thePrinter->setOutputFileName(aPath + "/2_Results.pdf");
         someResults2->print(thePrinter);
     } else {
         QString aPath;
         aPath = QDir::homePath() + "/" + projectName;
         // sends Cover.pdf to project
         thePrinter->setOutputFormat(QPrinter::PdfFormat);
         thePrinter->setOutputFileName(aPath + "/2_Results.pdf");
         someResults2->print(thePrinter);
         //now send to printer
         thePrinterName=aprintName;
         unixPrint(thePrinterName, "2_Results.pdf");
     }

     if (allNormal){
         printCum();
     } else {
         printBoth();
     }
}

void HPDVAPrinterDialog::printLinearResultsReport(){
 //   QDir  homeDir = QDir::homePath();
    QString aName = homeDir.absoluteFilePath(projectName);
    QDir::setCurrent(aName);
    QString separator =  " ***************************************************************************** \n" ;
    QString LinearConstraint = "";
    QString LinearFailure = "";

    // for the inputs
     QFont myFont;
     QString pageResults;
     QTextDocument *someResults2;
     myFont = getMonospaceFont();
     myFont.setPointSize(7);
     const qreal PT_MM = 25.4/72.0;
     thePrinter->setOrientation(QPrinter::Portrait);
     thePrinter->setPageMargins(QMarginsF(1.0,1.0,0,0));

     pageResults = "\n";
     pageResults = pageResults + getLinearResultLines();
     pageResults = pageResults + separator;

     LinearConstraint = getLinearConstraint();
     if (LinearConstraint != ""){
         pageResults = pageResults + LinearConstraint;
         pageResults = pageResults + separator;
     }
     LinearFailure    = getLinearFailure();
     if (LinearFailure != ""){
         pageResults = pageResults + LinearFailure;
     }

     someResults2 = new QTextDocument ();
     someResults2->setDefaultFont(myFont);
     someResults2->setPageSize(QSizeF(thePrinter->pageRect().size()));
     // 8/30  to 30.0 for 1 inch
     someResults2->setDocumentMargin(30.0/PT_MM);

     someResults2->setPlainText(pageResults);

     someResults2->setDefaultFont(myFont);
     thePrinter->setPageMargins(QMarginsF(1.0,1.0,0,0));
     if (mySelect){
         QString aPath;
         aPath = QDir::homePath() + "/HPDReports/" + fileDir;
         // sends Results.pdf to HPDReports
         thePrinter->setOutputFormat(QPrinter::PdfFormat);
         thePrinter->setOutputFileName(aPath + "/2_Results.pdf");
         someResults2->print(thePrinter);
     }else{
         QString aPath;
         aPath = QDir::homePath() + "/" + projectName;
         // sends Cover.pdf to project
         thePrinter->setOutputFormat(QPrinter::PdfFormat);
         thePrinter->setOutputFileName(aPath + "/2_Results.pdf");
         someResults2->print(thePrinter);
         //now send to printer
         thePrinterName=aprintName;
         unixPrint(thePrinterName, "2_Results.pdf");
     }
}

void HPDVAPrinterDialog::printResultsReport(){
    projectName = HPDVAResultsPagePtr->getProjectName();
    QString aName = homeDir.absoluteFilePath(projectName);

    projectType = HPDVAResultsPagePtr->getProjectType();
    if (projectType == "Sensit"){
        return;
    }
    theCurrentRun = HPDVAResultsPagePtr->getCurrentToolRun();
    QDir::setCurrent(aName);

    thePrinter->setOrientation(QPrinter::Landscape);
    thePrinter->setPageMargins(QMarginsF(0,0.0,0,0));
    thePrinter->setOrientation(QPrinter::Landscape);

    if (mySelect){
        QString aPath;
        aPath = QDir::homePath() + "/HPDReports/" + fileDir;
        // sends Results.pdf to HPDReports
        thePrinter->setOutputFormat(QPrinter::PdfFormat);
        thePrinter->setOutputFileName(aPath + "/5_Results.pdf");
     } else {
        QString aPath;
        aPath = QDir::homePath() + "/" + projectName;
        // sends Results.pdf to project
        thePrinter->setOutputFormat(QPrinter::PdfFormat);
        thePrinter->setOutputFileName(aPath + "/5_Results.pdf");
    }

    QPainter painter(thePrinter);

    QString denLocation = "outden.jpeg";
    QString cumLocation = "outcum.jpeg";

    inputResults(projectName);
    denLocation = aName + "/" + denLocation;
    cumLocation = aName + "/" +  cumLocation;

    createParentTable();
    createTitleTable();
    createInfoTable();
    createPrintTable();
    createImageTable();
    createDensityPlotArea();
    createCumPlotArea();
    displayDensity(denLocation);
    displayCum(cumLocation);

    fillPrintTable();
    fillImageTable();
    fillTitleTable();
    fillInfoTable();
    fillParentTable();

    parentTable->render(&painter);
   // painter.rotate(180.0);

   if (!mySelect) {
       thePrinterName=aprintName;
   }
}

QString HPDVAPrinterDialog::nameOfSavedFile(QString projectName){
    QDir dir(homeDir.absoluteFilePath( projectName ));
    QFile aFile(dir.absoluteFilePath( "SavedName.txt.run" + theCurrentRun ));

    QString theName = "";
    if (aFile.open(QIODevice::ReadOnly))
    {
     QTextStream input(&aFile);

      theName = input.readLine();

      aFile.close();
    }
    return theName;
}

QString HPDVAPrinterDialog::getStatements(QString aProject, QString aRun)
{
    QDir dirSensit(homeDir.absoluteFilePath(aProject));
    QFile SensitStatements(dirSensit.absoluteFilePath("R000.tmp.run" + aRun)) ;
    QFile zNames( dirSensit.absoluteFilePath("R000.zfile.run" + aRun));
    QString aAll;
    QString aLine;
    QString results;
    QString theStatements = tr("\n Input Fortran Statements \n \n");

    if ( zType == "1" ) {
        theStatements =  tr("\n Input Fortran Statements \n \n");
    }
    if ( zType == "2" ) {
        theStatements =  tr("\nInput Fortran Statements \n \n");
    }
    if ( zType == "3" ) {
        theStatements = tr("\n Input z Data File \n \n");
    }

    results = theStatements;

    if ( zNames.exists() ){
        // output the names of the z data files

         if ( zNames.open( QIODevice::ReadOnly ) ) {
             QTextStream input( &zNames );
             aAll = input.readAll();
             results = results+ aAll;
             zNames.close();
         }
         results = results + "\n\n";
    } else {

    if ( SensitStatements.exists() ) {  // The file with the fortran statements

         if ( SensitStatements.open( QIODevice::ReadOnly ) ) {
             QTextStream input(&SensitStatements);

             while ( !input.atEnd() ){
               aLine = " " + input.readLine();
               results = results + " " + aLine + "\n";
             }
         }
    }
    }
    return results;
}

QString HPDVAPrinterDialog::getRVs(QString aProject, QString aRun)
{
    QDir dir(homeDir.absoluteFilePath(aProject));
    QFile RVs(dir.absoluteFilePath("R000.out.run" + aRun)) ;
    QString aLine;
    QString results;
    QString spaces = "           ";
    results = "";
    if (RVs.exists()){  // The file with the random variables information

         if (RVs.open(QIODevice::ReadOnly)){
             QTextStream input(&RVs);

             while ( !input.atEnd() ){
               aLine = input.readLine();
               if (aLine.indexOf("=") > 0){
                   aLine = aLine.replace(0,8,spaces);  // blank out x01 =
                   aLine = aLine.replace(0,8,"    ");
               }
               if (aLine.indexOf("RV   ") > 0) {
                   aLine = aLine.replace("RV   ", "RV ");
               }

               results = results + aLine + "\n";
             }
         }
    }
    return results;
}

QString HPDVAPrinterDialog::getFuncs(QString aProject, QString aRun){ //type 5 definitions
       QString codeNameFile, theCode;
       QString aDensityFunction;
       QString aLine, bLine;
       QStringList aSplit;
       QStringList densities;
       QString spaces = "           ";

       QDir dir(homeDir.absoluteFilePath(aProject));

       QFile aFile( dir.absoluteFilePath("R000.out.run" + aRun));

       if (aFile.exists()){  // The file with the random variables information

            if (aFile.open(QIODevice::ReadOnly)){
                QTextStream input(&aFile);

                while ( !input.atEnd() ){
                  aLine = input.readLine();
                  // eliminate x0=
                  if (aLine.indexOf("=") > 0){
                      aLine = aLine.replace(0,8,spaces);  // blank out x01 =
                      aLine = aLine.replace(0,8,"    ");
                  }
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
       // now create the total string from densities
       aDensityFunction = "";
       for (int i = 0; i < densities.size(); i++){
           aDensityFunction = aDensityFunction + densities[i] + "\n";
       }
       return aDensityFunction;
}

void HPDVAPrinterDialog::inputResults(QString aProject){
    QDir dir(homeDir.absoluteFilePath(aProject));
    bool done1;
    int NumberVariables;
    QString aLine;
    QStringList aSplit1, aSplit2, aSplit3;
 //   theRunFileName = theAnswerFile;
    QString theSpreadsArea;

    QFile answerFile(dir.absoluteFilePath("R000.ans"));

    if (!answerFile.exists()) {
    QMessageBox::warning(this, "", "The answer is not available for display!");
         exit(1);
    }
    if (myMode == "High"){
        NumberVariables = HPDVATAVAResultsPagePtr->getNumberVariables();
    } else {
        NumberVariables = numberVariables;
    }
    if (answerFile.open(QIODevice::ReadOnly))
    {
      QTextStream input(&answerFile);

      done1 = false;
      RV.clear();
      PerCentContribution.clear();
      Sensitivity.clear();
      while (!done1 && !input.atEnd()){
      aLine = input.readLine();
      aLine = aLine.replace(',',' ');
      if (aLine.contains("THE LOWER")){
          // zMin and zMax
          aSplit1 = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
      }
      if (aLine.contains("THE TOTAL")){
              // zMin and zMax
         aSplit2 = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
      }
      if (aLine.contains("-------")){
          done1=true;
      }
      }
      aLine = input.readLine();
      while ( aLine.size() < 10 ) {
          aLine = input.readLine();
      }
      aLine = aLine.replace(',',' ');
      aSplit3 = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);

      zMin = QString::number(aSplit1[9].toDouble(),'g',3);
      if (NumberVariables >1){
          if (aSplit1.size() > 12){
              zMax = QString::number(aSplit1[12].toDouble(),'g',3);
          } else {
              zMax = QString::number(aSplit1[11].toDouble(),'g',3);

          }
      } else {
          zMax = QString::number(aSplit1[11].toDouble(),'g',3);
      }
      zSpread = QString::number(aSplit2[6].toDouble(),'g',3);
      zMean   = QString::number(aSplit3[0].toDouble(),'g',3);
      zSigma  = QString::number(aSplit3[1].toDouble(),'g',3);
      z3rdMom = QString::number(aSplit3[2].toDouble(),'g',3);
      z4thMom = QString::number(aSplit3[3].toDouble(),'g',3);

      answerFile.close();
    }
}

void HPDVAPrinterDialog::createParentTable(){
 // Used to contain 4 tables:
 //   1.  Title Table
 //   2.  Print Table
 //   3.  Info Table
 //   4.  Image Table
    parentTable = new QTableWidget(4,1);
    parentTable->horizontalHeader()->setDefaultSectionSize(1000);
    parentTable->horizontalHeader()->hide();
    parentTable->verticalHeader()->hide();
    parentTable->setShowGrid(true);
    parentTable->setMinimumWidth(1200);
    parentTable->setMinimumHeight(900);
}

void HPDVAPrinterDialog::createImageTable() {
    QStringList labels;
    labels << "Density Distribution" << "Cumulative Distribution";
    imageTable = new QTableWidget(1,2);
    imageTable->horizontalHeader()->setDefaultSectionSize(500);
    imageTable->setHorizontalHeaderLabels(labels);
    imageTable->verticalHeader()->hide();
    imageTable->setShowGrid(false);
    imageTable->setMinimumWidth(1000);
    imageTable->setMinimumHeight(600);
    imageTable->horizontalScrollBar()->setStyleSheet("QScrollBar {height:0px;}");
 }

void HPDVAPrinterDialog::createPrintTable() {
    QStringList labels;
    labels <<  " " << "zMin" << "zMax" << "Spread" << "Mean"
           << "Sigma" << "3rdMoment" << "4thMoment";
    printTable = new QTableWidget(1,8);
    printTable->horizontalHeader()->setDefaultSectionSize(120);
    printTable->setHorizontalHeaderLabels(labels);
    printTable->verticalHeader()->hide();
    printTable->setShowGrid(false);

    printTable->setMinimumWidth(1000);
}

void HPDVAPrinterDialog::fillPrintTable() {
    QTableWidgetItem *aBlank;
    QTableWidgetItem *zMinDataItem;
    QTableWidgetItem *zMaxDataItem;
    QTableWidgetItem *zSpreadDataItem;
    QTableWidgetItem *zMeanDataItem;
    QTableWidgetItem *zSigmaDataItem;
    QTableWidgetItem *z3rdMomentDataItem;
    QTableWidgetItem *z4thMomentDataItem;

    aBlank = new QTableWidgetItem(" ");
    printTable->setItem(0,0,aBlank);

    zMinDataItem = new QTableWidgetItem(zMin);
    printTable->setItem(0,1,zMinDataItem);

    zMaxDataItem = new QTableWidgetItem(zMax);
    printTable->setItem(0,2,zMaxDataItem);

    zSpreadDataItem = new QTableWidgetItem(zSpread);
    printTable->setItem(0,3,zSpreadDataItem);

    zMeanDataItem = new QTableWidgetItem(zMean);
    printTable->setItem(0,4,zMeanDataItem);

    zSigmaDataItem = new QTableWidgetItem(zSigma);
    printTable->setItem(0,5,zSigmaDataItem);

    z3rdMomentDataItem = new QTableWidgetItem(z3rdMom );
    printTable->setItem(0,6,z3rdMomentDataItem);

    z4thMomentDataItem = new QTableWidgetItem(z4thMom);
    printTable->setItem(0,7,z4thMomentDataItem);

    for (int i=0; i<printTable->columnCount(); i++){
        printTable->item(0,i)->setTextAlignment(Qt::AlignCenter);
    }
    printTable->setFrameShape(QFrame::NoFrame);
}

void HPDVAPrinterDialog::fillImageTable() {
    imageTable->setCellWidget(0,0,denImage);
    imageTable->setCellWidget(0,1,cumImage);
    imageTable->setRowHeight(0,600);
}
void HPDVAPrinterDialog::fillParentTable() {

   parentTable->setCellWidget(0,0,titleTable);
   parentTable->setCellWidget(1,0,printTable);
   parentTable->setCellWidget(2,0,infoTable);
   parentTable->setCellWidget(3,0,imageTable);
   parentTable->setRowHeight(0,100);
   parentTable->setRowHeight(1,100);
   if (myMode == "High") {
       parentTable->setRowHeight(0,100);
       parentTable->setRowHeight(1,50);
       parentTable->setRowHeight(2,105);

   }else {
       if (projectType == "TAVA"){
           parentTable->setRowHeight(0,100);
           parentTable->setRowHeight(1,60);
           parentTable->setRowHeight(2,40);
       }
       if (projectType == "MMT"){
           parentTable->setRowHeight(0,100);
           parentTable->setRowHeight(1,60);
           parentTable->setRowHeight(2,70); // info for 3 lines in
       }
   }

   parentTable->setRowHeight(3,600);
   parentTable->setMinimumHeight(900);
}

void HPDVAPrinterDialog::createDensityPlotArea() {
    denImage = new QLabel("");
    denImage->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);
    denImage->setScaledContents(true);
    denImage->setFixedSize(600,600);
}

void HPDVAPrinterDialog::createCumPlotArea(){
    cumImage = new QLabel("");
    cumImage->setScaledContents(true);
    cumImage->setFixedSize(600,600);
}

void HPDVAPrinterDialog::displayDensity(QString denPlotLocation) {

    QFile aFile(denPlotLocation);
    double scaleFactor;
    if (aFile.exists()){  // display the density plot
     // set the information to save the file

     QString fileName = denPlotLocation;
     QImage image(fileName);
     if (image.isNull()) {
          QMessageBox::information(this, tr("Image Viewer"),
                                         tr("Cannot load %1.").arg(fileName));
          return;
     }
     scaleFactor = 1.0; // 0.25;

     denImage->setPixmap(QPixmap::fromImage(image));

     denImage->adjustSize();
     denImage->resize(scaleFactor * denImage->pixmap()->size());

   }
}

void HPDVAPrinterDialog::displayCum( QString cumPlotLocation ) {

    QFile aFile(cumPlotLocation);
    double scaleFactor;
    if (aFile.exists()){  // display the cum plot
     // set the information to save the file

     QString fileName = cumPlotLocation;
     QImage image(fileName);
     if (image.isNull()) {
          QMessageBox::information(this, tr("Image Viewer"),
                                         tr("Cannot load %1.").arg(fileName));
          return;
     }
     cumImage->setPixmap(QPixmap::fromImage(image));
     scaleFactor = 1.0; // 0.25;

     cumImage->adjustSize();
     cumImage->resize(scaleFactor * cumImage->pixmap()->size());
   }
}

void HPDVAPrinterDialog::createTAVATitleTable() {
    titleTable = new QTableWidget(2,1);
    titleTable->horizontalHeader()->setDefaultSectionSize(1000);
    titleTable->horizontalHeader()->hide();
    titleTable->verticalHeader()->hide();
    titleTable->setShowGrid(false);
    titleTable->setMinimumWidth(1200);
    titleTable->setMinimumHeight(70);
    titleTable->setRowHeight(0,60);
    titleTable->setRowHeight(1,40);
    titleTable->setFrameShape(QFrame::NoFrame);
}

void HPDVAPrinterDialog::createMMTTitleTable(){
    titleTable = new QTableWidget(3,4);
    titleTable->horizontalHeader()->setDefaultSectionSize(90);
    titleTable->horizontalHeader()->hide();
    titleTable->verticalHeader()->hide();
    titleTable->setShowGrid(false);
    titleTable->setColumnWidth(0,90);
    titleTable->setColumnWidth(1,300);
    titleTable->setColumnWidth(2,500);
    titleTable->setMinimumWidth(1200);
    titleTable->setMinimumHeight(70);
    titleTable->setRowHeight(0,60);
    titleTable->setRowHeight(1,35);
    titleTable->setRowHeight(2,35);
    titleTable->setFrameShape(QFrame::NoFrame);
}

void HPDVAPrinterDialog::createHCTitleTable(){
    titleTable = new QTableWidget(7,1);
    titleTable->horizontalHeader()->setDefaultSectionSize(1000);
    titleTable->horizontalHeader()->hide();
    titleTable->verticalHeader()->hide();
    titleTable->setShowGrid(false);
    titleTable->setMinimumWidth(1200);
    titleTable->setMinimumHeight(200);
}

void HPDVAPrinterDialog::createMMTInfoTable(){
    infoTable = new QTableWidget(3,2);
    infoTable->horizontalHeader()->setDefaultSectionSize(90);
    infoTable->horizontalHeader()->hide();
    infoTable->verticalHeader()->hide();
    infoTable->setShowGrid(false);
    infoTable->setMinimumWidth(1200);
    infoTable->setMinimumHeight(60);
    infoTable->setColumnWidth(0,90);
    infoTable->setColumnWidth(1,900);
    infoTable->setRowHeight(0,20);
    infoTable->setRowHeight(1,40);
    infoTable->setRowHeight(2,10); // just for space
    infoTable->setFrameShape(QFrame::NoFrame);
}

void HPDVAPrinterDialog::createTAVAInfoTable(){
    infoTable = new QTableWidget(1,1);
    infoTable->horizontalHeader()->setDefaultSectionSize(1000);
    infoTable->horizontalHeader()->hide();
    infoTable->verticalHeader()->hide();
    infoTable->setShowGrid(false);
    infoTable->setMinimumWidth(1200);
    infoTable->setRowHeight(0,40);
    infoTable->setFrameShape(QFrame::NoFrame);
}

void HPDVAPrinterDialog::createHCInfoTable(){
    infoTable = new QTableWidget(3,1);
    infoTable->horizontalHeader()->setDefaultSectionSize(1000);
    infoTable->horizontalHeader()->hide();
    infoTable->verticalHeader()->hide();
    infoTable->setShowGrid(false);
    infoTable->setMinimumWidth(1200);
    infoTable->setMinimumHeight(120);
    infoTable->setRowHeight(0,40);
    infoTable->setFrameShape(QFrame::NoFrame);
}

void HPDVAPrinterDialog::fillTAVAInfoTable(){
    QTableWidgetItem *line1;

    QString firstLine =
            "zMin and zMax are the truncation points where  F(zMin) = 0.00135  &  F(zMax) = 0.99865";
    line1 = new QTableWidgetItem(firstLine);

    infoTable->setItem(0,0,line1);
    infoTable->item(0,0)->setTextAlignment(Qt::AlignHCenter | Qt::AlignTop );
    infoTable->setFrameShape(QFrame::NoFrame);
}

void HPDVAPrinterDialog::fillMMTInfoTable(){
    QTableWidgetItem *line1;
    QTableWidgetItem *line2;
    QTableWidgetItem *line3;
    QString results;
    int j1;
    QStringList aSplit;
    QString firstLine =
            "zMin and zMax are the truncation points where  F(zMin) = 0.00135  &  F(zMax) = 0.99865";
    line1 = new QTableWidgetItem( firstLine );
    results = getResults( projectName, theCurrentRun );
    j1 = results.indexOf( "Histogram", 0 );
    j1 = results.indexOf( ": ", j1 );
    results = results.remove( 0,j1 );
    j1 = results.indexOf( "****" );
    results.chop(results.size() - j1); // extract zmin to spread
    results.remove(',');
    aSplit = results.split(QRegExp("\\s+"),QString::SkipEmptyParts);
    QString secondLine =
            "From the HISTOGRAM:           zMin =   " + aSplit[3] + "         zMax =   " +
                                  aSplit[6] + "         Spread =   " + aSplit[12] ;
    line2 =  new QTableWidgetItem(secondLine);
    line3 =  new QTableWidgetItem(" ");
    infoTable->setItem(0,1,line1);
    infoTable->setItem(1,1,line2);
    infoTable->setItem(2,1,line3);
    infoTable->item(0,1)->setTextAlignment(Qt::AlignHCenter | Qt::AlignTop );
    infoTable->item(1,1)->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter );
    infoTable->setFrameShape(QFrame::NoFrame);
}

void HPDVAPrinterDialog::fillHCInfoTable() {
    QTableWidgetItem *line1;
    QTableWidgetItem *line3;
    QTableWidgetItem *line5;
    projectName   = HPDVATAVAResultsPagePtr->getTAVAProjectName();

    QString results = getResults(projectName, "1");

    QString firstLine =
            "zMin and zMax are the truncation points where  F(zMin) = 0.00135  &  F(zMax) = 0.99865";
    line1 = new QTableWidgetItem(firstLine);

    QString thirdLine = getThirdLine(results);
    QString fifthLine = getFifthLine(results);

    line1 = new QTableWidgetItem(firstLine);
    line3 = new QTableWidgetItem(fifthLine);
    line5 = new QTableWidgetItem(thirdLine);

    infoTable->setItem(0,0,line1);
    infoTable->setItem(1,0,line3);
    infoTable->setItem(2,0,line5);

    infoTable->item(0,0)->setTextAlignment( Qt::AlignHCenter | Qt::AlignTop );
    infoTable->item(1,0)->setTextAlignment( Qt::AlignCenter );
    infoTable->item(2,0)->setTextAlignment( Qt::AlignCenter );
}

void HPDVAPrinterDialog::createTitleTable(){
    if (projectType == "TAVA"){
        createTAVATitleTable();
    }
    if (projectType == "MMT") {
        createMMTTitleTable();
    }
}

void HPDVAPrinterDialog::createInfoTable(){

    if (projectType == "TAVA"){
        createTAVAInfoTable();
    }
    if (projectType == "MMT") {
        createMMTInfoTable();
    }
}

void HPDVAPrinterDialog::fillTitleTable(){
    if (projectType == "TAVA"){
        fillTAVATitleTable();
    }
    if (projectType == "MMT") {
        fillMMTTitleTable();
    }
}

void HPDVAPrinterDialog::fillInfoTable(){

    if (projectType == "TAVA"){
        fillTAVAInfoTable();
    }
    if (projectType == "MMT") {
        fillMMTInfoTable();
    }
}

void HPDVAPrinterDialog::fillTAVATitleTable(){
    QTableWidgetItem *line0;
    QTableWidgetItem *line1;

    QString firstLine =
            "              Distribution Info for Z";

    line0 = new QTableWidgetItem(" ");
    line1 = new QTableWidgetItem(firstLine);

    titleTable->setItem(0,0,line0);
    titleTable->setItem(1,0,line1);

    titleTable->item(1,0)->setTextAlignment( Qt::AlignCenter | Qt::AlignBottom );
}

void HPDVAPrinterDialog::fillMMTTitleTable(){
    QTableWidgetItem *line0;
    QTableWidgetItem *line1;
    QTableWidgetItem *line2;
    QString firstLine =
            "              Distribution Info for Z";
    QString secondLine =
            "From the Pearson System FIT";
    line0 = new QTableWidgetItem(" ");
    line1 = new QTableWidgetItem(firstLine);
    line2 = new QTableWidgetItem(secondLine);

    titleTable->setItem(0,0,line0);
    titleTable->setItem(0,2,line1);
    titleTable->setItem(1,1,line2);
    titleTable->item(0,2)->setTextAlignment( Qt::AlignLeft | Qt::AlignBottom );
    titleTable->item(1,1)->setTextAlignment( Qt::AlignLeft | Qt::AlignVCenter );
}

QString HPDVAPrinterDialog::printCA(){
    QString thePage;
    QString aLines,bLines;
    QString cLines;

    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile aFile(dir.absoluteFilePath("CASimple.txt"));
    QFile bFile(dir.absoluteFilePath("CrossSimple.txt"));

    thePage = "";
    QString aLine;
    QStringList aSplit;
    QString aName, aContrib, aSpread, aRow;
    QString aFactor, anotherSpread, aCount;
    aLines = "";

    aLines =  "<p  align=\"center\" > <table  style=\"width:100%\">";
    aLines = aLines +   "<tr>";
    aLines = aLines +   "<th width=\"100\"><u>RV</u></th>";
    aLines = aLines +   "<th width=\"100\"><u>% Contrib</u></th>";
    aLines = aLines +   "<th width=\"100\"><u>Spread</u></th>";
    aLines = aLines +  "</tr>";
    aLines = aLines +  "<tr>";
    if ( aFile.open(QIODevice::ReadOnly)  ) {
       QTextStream input(&aFile);
       while ( !input.atEnd() ){

           aLine = input.readLine();
           aSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
           // the name
           aName = aSplit[0];
           aContrib = aSplit[1];
           if (aContrib.size()==3){
               aContrib = " " + aContrib;
           }
           aSpread  = aSplit[2];
           // make into a row

          aRow ="<tr height=\"10\"><td>" + aName + "</td>" +
                     "<td>" + aContrib + "</td>" +
                     "<td>" + aSpread + "</td></tr>";
           aLines = aLines + aRow;
        }
       aFile.close();
    }

   aLines = aLines + "</table></p>";
   bLines = "";

   bLines =  "<p  align=\"center\" > <table  style=\"width:100%\">";
   bLines = bLines +   "<tr>";
   bLines = bLines +   "<th width=\"100\"><u>Factors</u></th>";
   bLines = bLines +   "<th width=\"100\"><u>Spread</u></th>";
   bLines = bLines +   "<th width=\"100\"><u>Count</u></th>";
   bLines = bLines +  "</tr>";
   bLines = bLines +  "<tr>";
   if (bFile.open(QIODevice::ReadOnly)  )
   {
      QTextStream input(&bFile);
      while ( !input.atEnd() ){

          aLine = input.readLine();
          if (aLine.size() > 0){
          aSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
          // the name
          aFactor = aSplit[0];
          anotherSpread = aSplit[1];
          aCount  = aSplit[2];
          // make into a row

         aRow ="<tr height=\"10\"><td>" + aFactor + "</td>" +
                    "<td>" + anotherSpread + "</td>" +
                    "<td>" + aCount + "</td></tr>";
          bLines = bLines + aRow;
          }
       }

      bFile.close();
   }
   bLines = bLines + "</table></p>";

    thePage = "<p align=\"center\" style=\" font-size:10pt;\">  Note:  The following results take into account that some RV(s) can be represented \"Non-Uniquely\": <br><br> </p>";
    thePage = thePage + "<p align=\"center\" style=\" font-size:10pt;\">  Corrected Contrib. Analysis and Spreads <br> </p>";

    if (bLines.contains("None")){
        cLines.fill('-',40);
        thePage = thePage + "";

        thePage = thePage + aLines;

        thePage = thePage + "<br><br> <br><br><p align=\"center\" style=\" font-size:10pt;\"> " + cLines + "</p> ";

        thePage = thePage + tr("<br><p align=\"center\" style=\" font-size:10pt;\">Spreads due to CROSSED TERMS of Factors: </p> ");

        thePage = thePage + tr("<p align=\"center\" style=\" font-size:10pt;\">None that are significant<br></p>");

        thePage = thePage + "<p align=\"center\" style=\" font-size:10pt;\"> " + cLines + "<br></p> ";

    }else{

    thePage = thePage + "<p align=\"left\" style=\" font-size:10pt; \">" + aLines + "</p>";

    thePage = thePage + tr("<br><p align=\"center\" style=\" font-size:10pt;\">Spreads due to CROSSED TERMS of Factors <br> ");

    thePage = thePage + tr("(Showing only significant terms)<br></p>");

    thePage = thePage + "<p align=\"left\" style=\" font-size:10pt; \">" + bLines + "</p>";
    }

    if ( projectType == "Sensit" ){
      thePage = thePage + tr("<p align=\"left\" style=\" font-size:9pt; \"><br> <br><br>The next page shows Results for the Sensit Run with Inputs <u>AS you ENTERED them</u>.</p>");
    }
    if ( projectType == "TAVA" ){
      thePage = thePage + tr("<p align=\"left\" style=\" font-size:9pt; \"><br> <br><br>The next page shows Results for the Contribution Analysis part of TAVA with Inputs <u>AS you ENTERED them</u>.</p>");
    }
    if ( projectType == "MMT" ){
      thePage = thePage + tr("<p align=\"left\" style=\" font-size:9pt; \"><br> <br><br>The next page shows Results for the Contribution Analysis part of MMT with Inputs <u>AS you ENTERED them</u>.</p>");
    }
    if ( projectType == "Linz"){
        thePage = thePage + tr("<p align=\"left\" style=\" font-size:9pt; \"><br> <br><br>The bottom part of the next page shows the Contribution Analysis part of Linz with Inputs <u>AS you ENTERED them</u>.</p>");
    }

      return thePage;
}

void HPDVAPrinterDialog::printCAReport(){

    const qreal PT_MM = 25.4/72.0;

    QTextDocument *someResultsCA;

    QString pageCA;
    QFont myFont;

    myFont = getMonospaceFont();
    myFont.setPointSize(9);

    if (myMode == "High"){
       projectName   = HPDVATAVAResultsPagePtr->getTAVAProjectName();
       projectType = "TAVA";
       theCurrentRun = "1";
    } else {
       projectName = HPDVAResultsPagePtr->getProjectName();
       projectType = HPDVAResultsPagePtr->getProjectType();
       theCurrentRun = HPDVAResultsPagePtr->getCurrentToolRun();
    }

    QString theName = homeDir.absoluteFilePath(projectName);
    QDir::setCurrent(theName);

    // for Tava without angles do not  printCA
    QDir dir(homeDir.absoluteFilePath(projectName));

    QFile aFile(dir.absoluteFilePath("CASimple.txt"));

    if (aFile.exists()){
        pageCA = printCA();
        if (pageCA != ""){
            someResultsCA =  new QTextDocument();
            someResultsCA->setDefaultFont(myFont);
      thePrinter->setPageMargins(0.0,0.0,0.0,0.0,QPrinter::Inch);

      QString p1 =
        "<!DOCTYPE HTML PUBLIC \"-//W3C//DTD HTML 4.0//EN\" \"http://www.w3.org/TR/REC-html40/strict.dtd\">";
      QString p3 ="<html><head> <style>th {padding: 3px; text-align: center; font-size:11px; }";

      QString p4 =  "td {padding: 3px; text-align: center; font-size:11px; }</style></head>";
      QString p5 = "<body align=\"center\" style=\" font-family:'Sans'; font-size:11pt; font-weight:400; font-style:normal;  margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;  \"> ";
      QString pend =
          "</body></html>";
   //   QString Total = p1+p2+pageCA+pend;
      QString Total = p1+p3+p4+p5+pageCA+pend;
      someResultsCA->setPageSize(QSizeF(thePrinter->pageRect().size()));
      someResultsCA->setDocumentMargin(15.0/PT_MM);
      someResultsCA->setDefaultFont(myFont);

      someResultsCA->setHtml(Total);
   ////   someResultsCA->setDefaultFont(myFont);
      thePrinter->setOrientation(QPrinter::Portrait);

     thePrinter->setPageMargins(QMarginsF(0.0,0.0,0.0,0.0));
     if (mySelect){
         QString aPath;
         aPath = QDir::homePath() + "/HPDReports/" + fileDir;
         // sends CorrectedCA.pdf to HPDReports
         thePrinter->setOutputFormat(QPrinter::PdfFormat);
         thePrinter->setOutputFileName(aPath + "/2_CorrectedCA.pdf");
         someResultsCA->print(thePrinter);
     }else{
         QString aPath;
         aPath = QDir::homePath() + "/" + projectName;
         // sends Cover.pdf to project
         thePrinter->setOutputFormat(QPrinter::PdfFormat);
         thePrinter->setOutputFileName(aPath + "/2_CorrectedCA.pdf");
         someResultsCA->print(thePrinter);
         //now send to printer
         thePrinterName=aprintName;
         unixPrint(thePrinterName, "2_CorrectedCA.pdf");

     }

     } // no page if the string from printCA is empty
    }  // no page if the file used in printCA does not exist
}

QString HPDVAPrinterDialog::printSensit(){
    QString sensitLines;
    QString numberSensitRun;
    QString sensitProjectName;
    int j1;
    if ( projectType == "TAVA" || projectType == "Sensit" ){
        if (myMode == "High"){
            sensitProjectName   = HPDVATAVAResultsPagePtr->getSensitProjectName();
            numberSensitRun = HPDVATAVAResultsPagePtr->getSensitProjectRun();
        }else{
            sensitProjectName = HPDVAResultsPagePtr->getSensitProjectName();
            numberSensitRun = HPDVAResultsPagePtr->getCurrentToolRun();
        }
        sensitLines = getResults(sensitProjectName, numberSensitRun);

       if (myMode != "High"){
           j1 = sensitLines.indexOf("   RV   ", 0);
           sensitLines = sensitLines.remove(0, j1);
       }
    }
     if ( projectType == "MMT" || projectType == "Linz"){
        sensitLines = getResults(projectName, theCurrentRun);

        j1 = sensitLines.indexOf("   RV   ", 0);
        sensitLines = sensitLines.remove(0, j1);
   }
    return sensitLines;
}

QString HPDVAPrinterDialog::getLinearResultLines(){
    // results from R000.ans if no CPK's
    QString resultLines = getResults(projectName, theCurrentRun);
    QString cpkLines = getCpkResults(projectName, theCurrentRun);

    if (cpkLines == ""){
     return resultLines;
    } else {
     return cpkLines;
    }

}
QString HPDVAPrinterDialog::getLinzResultLines(){
    QString resultLines = getResults(projectName, theCurrentRun);
    QString scrLines = getScrFile(projectName, theCurrentRun);

    resultLines = scrLines + resultLines;

    return resultLines;
}

bool HPDVAPrinterDialog::isFixedPitch(const QFont & font) {
    const QFontInfo fi(font);
    qDebug() << fi.family() << fi.fixedPitch();
    return fi.fixedPitch();
}

QFont HPDVAPrinterDialog::getMonospaceFont(){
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

QString HPDVAPrinterDialog::getConstraints(QString aProject, QString aRun)
{
    QDir dir(homeDir.absoluteFilePath(aProject));
    QFile ConstraintFile(dir.absoluteFilePath("R000.tp3.run" + aRun)) ;
    QString aAll;
    QString results;
    QString theConstraints = tr(" Constraint Conditions ");
    results = "\n" + theConstraints + "\n \n";
    if (ConstraintFile.exists()){  // The file with the result
         if (ConstraintFile.open(QIODevice::ReadOnly)){
             QTextStream input(&ConstraintFile);

             aAll = input.readAll();
             if (aAll.contains ("<") ){
                 aAll.replace ("<", "&lt;");
             }
             if (aAll.contains (">") ){
                 aAll.replace (">", "&gt;");
             }

             results = results + aAll;

             ConstraintFile.close();
         }
    }
    return results;
}


QString HPDVAPrinterDialog::getResults(QString aProject, QString aRun)
{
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

QString HPDVAPrinterDialog::getCpkResults(QString aProject, QString aRun)
{
    QDir dir(homeDir.absoluteFilePath(aProject));
    QFile Ans(dir.absoluteFilePath("LinCpk.rst.run" + aRun)) ;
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

void  HPDVAPrinterDialog::printResultWithDensityReport(){
    QString command;
    if (myMode == "High"){
        printHCResultsReport();
    } else {
        printResultsReport();
    }
    printDensity();
    command = "qpdf 5_Results.pdf 5_Rot_Results.pdf --rotate=180";
    executeCommand(projectName, command);
    unixPrint(thePrinterName, "5_Rot_Results.pdf");

//    unixPrint(thePrinterName, "5_Results.pdf");
}

void  HPDVAPrinterDialog::printResultWithPlotsReport(){
       QString command;
    if (myMode == "High"){
        printHCResultsReport();
    } else {
        printResultsReport();
    }
    if (projectType == "MMT"){
    QString mmtOption = HPDVAResultsPagePtr->getMMTOption();

    if (mmtOption != "2"){  // no print of plots for MMT-2
       printBoth();    // print cum and den for MMT-1
    }

    }
    if (projectType == "TAVA"){
       printBoth();
    }
    command = "qpdf 5_Results.pdf 5_Rot_Results.pdf --rotate=180";
    executeCommand(projectName, command);
    unixPrint(thePrinterName, "5_Rot_Results.pdf");

//    unixPrint(thePrinterName, "5_Results.pdf");
}

void HPDVAPrinterDialog::printBoth(){
    printDensity();
    printCum();
}

void HPDVAPrinterDialog::printDensity(){
     QString savedFileName, aFileName, thickSavedFileName, bFileName;
     if(mySelect){
         // copy the jpeg file to HPDReports
         QString aPath, oldPath;
         oldPath = QDir::homePath() + "/" + projectName;
         aPath = QDir::homePath() + "/HPDReports/" + fileDir;
         aFileName = oldPath + "/outden.jpeg.run" + theCurrentRun;
         bFileName = oldPath + "/outthickden.jpeg.run" + theCurrentRun;
         savedFileName = aPath + "/6_Den.jpeg"; //new name
         thickSavedFileName = aPath + "/8_ThickDen.jpeg"; //new name
         QFile savedJpeg(savedFileName);
         QFile thickSavedJpeg(thickSavedFileName);
         if (savedJpeg.exists()){
             savedJpeg.remove();
         }
         QFile::copy(aFileName,savedFileName);
         if (thickSavedJpeg.exists()){
             thickSavedJpeg.remove();
         }
         QFile::copy(bFileName, thickSavedFileName);

       } else {
     thePrinterName = aprintName;
     unixPrint(thePrinterName, "outden.ps");
     }
}

void HPDVAPrinterDialog::printCum(){
     QString savedFileName, aFileName;
     if(mySelect){
         // copy the jpeg file to HPDReports
         QString aPath, oldPath;
         oldPath = QDir::homePath() + "/" + projectName;
         aPath = QDir::homePath() + "/HPDReports/" + fileDir;
         aFileName = oldPath + "/outcum.jpeg.run" + theCurrentRun;
         savedFileName = aPath + "/7_Cum.jpeg"; //new name

         QFile savedJpeg(savedFileName);
         if (savedJpeg.exists()){
             savedJpeg.remove();
         }
         QFile::copy(aFileName,savedFileName);
       } else {
          thePrinterName = aprintName;
          unixPrint(thePrinterName, "outcum.ps");
     }
}

void HPDVAPrinterDialog::printTavaInputs(QString aProject){
    QString theCurrentRun = "1";
    const qreal PT_MM = 25.4/72.0;

    QFont myFont = getMonospaceFont();
    myFont.setPointSize(8);

    QString aPage;
    QTextDocument *someResults;
    aPage = getRVs(projectName, theCurrentRun);
    aPage = aPage + "\n \n \n \n " + getFuncs(aProject, theCurrentRun);

    aPage = aPage + "\n \n \n \n " + getStatements(aProject, theCurrentRun);

    aPage = aPage + "\n \n \n \n \n \n" + getSensitComment();
    someResults = new QTextDocument ();
    someResults->setPageSize(QSizeF(thePrinter->pageRect().size()));
    someResults->setDocumentMargin(30.0/PT_MM);
    someResults->setPlainText(aPage);
    someResults->setDefaultFont(myFont);
    if (mySelect){
        QString aPath;
        aPath = QDir::homePath() + "/HPDReports/" + fileDir;
        // sends HCInput.pdf to HPDReports
        thePrinter->setOutputFormat(QPrinter::PdfFormat);
        thePrinter->setOutputFileName(aPath + "/4_HCInput.pdf");
        someResults->print(thePrinter);
    }else{
        QString aPath;
        aPath = QDir::homePath() + "/" + projectName;
        // sends Cover.pdf to project
        thePrinter->setOutputFormat(QPrinter::PdfFormat);
        thePrinter->setOutputFileName(aPath + "/4_HCInput.pdf");
        someResults->print(thePrinter);
        //now send to printer
        thePrinterName=aprintName;
        unixPrint(thePrinterName, "4_HCInput.pdf");
    }
 //   someResults->print(thePrinter);
}

int  HPDVAPrinterDialog::executeCommand (QString project, QString aCommand) {

    QString theScriptName = "tempscript.sh";

    char command[512];
    int len;
    QByteArray ba;
    const char * str;

   QString aName = homeDir.absoluteFilePath(project);
   QDir::setCurrent(aName);
   QFile scriptFile(theScriptName);
   QString aLine;
   QString theCommand;

   // create a script file to execute the command
   if (scriptFile.open(QIODevice::WriteOnly))
   {
       QTextStream output(&scriptFile);

       theCommand =  "#!/bin/bash ";
       aLine = theCommand + "\n";
       output<< aLine;
       theCommand = "source /opt/intel/bin/compilervars.sh intel64";
       aLine = theCommand + "\n";
       output<< aLine;
       theCommand = "cd  ~/" + project;
       aLine = theCommand + "\n";
       output<< aLine;

       aLine = aCommand + "\n";
       output << aLine;
       scriptFile.close();
   }

   // make the file executeable
   theCommand = "/bin/chmod 777 " + theScriptName;

   ba = theCommand.toLatin1();
   str = ba.data();

   sprintf(command, "%s", str);

   len = system(command);

   theCommand = aName +"/tempscript.sh";

   ba = theCommand.toLatin1();
   str = ba.data();

   sprintf(command, "%s", str);
   len = system(command);

   // does the compilation contain syntax errors?
  // check that errorfile.txt is empty, if not, there was a syntax error

  QFile theErrors("errorfile.txt");
  len = len + int(theErrors.size());

  return len;
}

void HPDVAPrinterDialog::unixPrint(QString aPrinterName, QString aName){
// print the file named in aName to a printer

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

/*
      if ( aName == "outden.ps" ){ //landscape
            aLine = "lp -o fit-to-page -o orientation-requested=4 -d " + aPrinterName +" " + aName + "\n";
        }
      if ( aName == "outcum.ps" ){ //landscape
            aLine = "lp -o fit-to-page -o orientation-requested=4 -d " + aPrinterName +" " + aName + "\n";
        }

      if ( aName == "1_Cover_Input.pdf" ){ //portrait, no rotation
            aLine = "lp -o fit-to-page -o orientation-requested=3 -d " + aPrinterName +" " + aName + "\n";
        }

        if ( aName == "2_CorrectedCA.pdf"  ||  aName == "2_Results.pdf" ){ //portrait, no rotation
                    aLine = "lp -o fit-to-page -o orientation-requested=3 -d " + aPrinterName +" " + aName + "\n";
         }


       if ( aName == "3_OriginalCA.pdf" ){ //portrait, no rotation
                            aLine = "lp -o fit-to-page -o orientation-requested=3 -d " + aPrinterName +" " + aName + "\n";
                 }

       if ( aName == "4_HCInput.pdf" ){ //portrait, no rotation
            aLine = "lp -o fit-to-page -o orientation-requested=3 -d " + aPrinterName +" " + aName + "\n";
      }

       if ( aName == "5_Results.pdf" ){
            aLine = "lp -o fit-to-page -o orientation-requested=4 -d " + aPrinterName +" " + aName + "\n";
       }

    //     aLine = "lp -o fit-to-page -d " + aPrinterName +" " + aName + "\n";
 //    }
 //     } else {
 ////         aLine = "lpr -P " + aPrinterName +" " + aName + "\n";

   //   }
*/
      aLine = "lp -o fit-to-page -d " + aPrinterName + " " + aName + "\n";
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
   // for compile time warning
}

QString HPDVAPrinterDialog::getThirdLine(QString results){
 //   QString lineStart = "                From the High Contributors (HC) run    zMin =  ";
    QString lineStart = "                                                             zMin =  ";

    QString zMin = getzMin(results);
    QString lineContinue1 = "              zMax =  ";
    QString zMax = getzMax(results);
    QString lineContinue2 = "                Spread =  ";
    QString lineEnd = getzSpread(results);
    return lineStart + zMin + lineContinue1 + zMax + lineContinue2 + lineEnd;
 }

QString HPDVAPrinterDialog::getFifthLine(QString results){

    QString lineStart = "                HOWEVER, the above only accounted for ";

    QString contribution = getContribution(results);
    QString lineEnd   = " of the contrib.; the (ADJUSTED) TOTAL effect of all the RVs would yield approx.: ";
    return lineStart + contribution + lineEnd;
 }

QString HPDVAPrinterDialog::getContribution(QString results){
    int anIndex = results.indexOf('%');
    return results.mid(anIndex-5,6);
}

QString HPDVAPrinterDialog::getzMin(QString results){
    int anIndex = results.indexOf('%');
    anIndex = results.indexOf('=', anIndex); // first = after %
    int secondIndex = results.indexOf(',',anIndex);
    QString aValue = results.mid(anIndex+1, secondIndex - anIndex -1);
    // eliminate blanks
    aValue.replace(" ","");
    return aValue;
}

QString HPDVAPrinterDialog::getzMax(QString results){
    bool done;
    int anIndex = results.indexOf('%');
    anIndex = results.indexOf('=', anIndex); // first = after %
    int secondIndex = results.indexOf(',', anIndex);
    int thirdIndex =  results.indexOf('=', secondIndex);
    int i = thirdIndex+1;
    done = false;
    while (!done && i < results.length()){
        if (results[i] != ' ') {
            done = true;
        } else
            i++;
    }
    done = false;
    int j = i;
    while (!done && j < results.length()){
        if (results[j] == ' ') {
            done = true;
        } else
            j++;
    }

     QString aValue = results.mid(i, j-i-1);
    // eliminate blanks
    aValue.replace(" ","");
    return aValue;
}

QString HPDVAPrinterDialog::getzSpread(QString results){
    int anIndex = results.indexOf('%');
    anIndex = results.indexOf('=', anIndex); // first = after %
    anIndex = results.indexOf('=', anIndex);  // after second =
    anIndex = results.indexOf(':', anIndex);
    int secondIndex = results.indexOf('.',anIndex);
    int thirdIndex = results.indexOf(' ',secondIndex);
    QString aValue = results.mid(anIndex+1, thirdIndex - anIndex - 1);
    // eliminate blanks
    aValue.replace(" ","");
    return aValue;
}

void HPDVAPrinterDialog::printHighCover(){
    projectName = HPDVAResultsPagePtr->getTAVAProjectName();
    QDir dir(homeDir.absoluteFilePath(projectName));
    QString homeString = "/Home/";
    QString aFileName = dir.absoluteFilePath("R000.ans.run1");
    QString bFileName = dir.absoluteFilePath("R000.den.run1");
    QString cFileName = dir.absoluteFilePath("R000.DENA.run1");
    QDir dir2(homeString+"DEN/");
    QString dFileName = dir2.absoluteFilePath(projectName+".run1.den");
    zType = HPDVATAVAResultsPagePtr->getzType();
    QString toolName  = "Sensit, <i><font style=\" font-size:9pt; \">then</font></i> TAVA <font style=\" font-size:9pt; \">with High Contributors next</font>";
    QString projectSlash = "/" + projectName;
    QString sensitProjectName = HPDVAResultsPagePtr->getSensitProjectName();

    QFileInfo theAnsInfo = QFileInfo(aFileName);
    QDateTime theDateInfo = theAnsInfo.lastModified();
    QString lines;
    QString page0, page0h;
    QString savedDenFileName;
    projectSlash = sensitProjectName + projectSlash;

    QFont myFont;

    myFont = getMonospaceFont();
    myFont.setPointSize(9);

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

    QString p2 = "\n<html><head><meta name=\"qrichtext\" content=\"1\" /></head><body align=\"center\" style=\" font-family:'Sans'; font-size:14pt; font-weight:400; font-style:normal;  margin-top:0px; margin-bottom:0px; margin-left:60px; margin-right:0px; -qt-block-indent:0; text-indent:0px;  \"> ";

    QString p4 = "<br>HPD_VA Report";
    QString p5 = "<p align=\"center\" style=\" font-size:9pt; font-family:'Sans'; \">";

    QString p6 = tr("Project Name: ") + projectSlash;
    QString p7 =  "</p>";

    QString p11 = "<p align=\"center\" style=\" font-size:9pt;\">" + tr("Tool: ") + toolName + "</p>";

    QString p12 = tr("<p align=\"center\" style=\" font-size:9pt; \">Date: ") + theDateInfo.toString("ddd MMMM d, yyyy hh:mm:ss</p>");
    QString p13 = "<p align=\"left\" style=\" font-size:9pt;  \">" + lines + "</p>";

    QString pend =
        "</body></html>";

    QTextDocument *theHeader;

  //  QString note          = tr("NOTE: Your density distribution with High Contributors is stored in");
    QString noteContinued = tr("   (You may wish to copy this file to your DEN directory with a new name<BR>        for later usage.)");
    QString adjustNote    = tr("NOTE: Your ADJUSTED density distribution is stored in");
    QString anglesNote    = tr("Some input RVs are angles with Non-Unique Distributions");
    QFile contribAns(dir.absoluteFilePath("CAAns.txt"));
    QString numberSensitRun = HPDVAResultsPagePtr->getCurrentToolRun();

    // display the note about saving the density
    QString adjustDenLocation, denLocation, formulaLocation,savedDenLocation;
    denLocation  = homeString +  + "DEN/" ;
    formulaLocation = homeString + projectName + "/pearsonformula.txt";
    adjustDenLocation =  homeString + projectName + "/R000.DENA.run1";
    savedDenLocation  = homeString + projectName + "/R000.den.run1";

//    p13 = p13 + "<p align=\"left\" style=\" font-size:8pt;\">" + note ;
      savedDenFileName = nameOfSavedFile(projectName);
    // copy the .DENA.run1 file to .den.run1, removing the .den.run1 file

    QFile savedDenFile(bFileName);
    if (savedDenFile.exists()){
        savedDenFile.remove();
    }

    QFile::copy(cFileName,bFileName);

    if (savedDenFileName == ""){

        // Also copy the .DENA.run1 file to /DEN/projectName.run1.den, removing the /DEN/projectName.run1.den before.

      QFile savedInDenFile( dFileName );
      if ( savedInDenFile.exists() ) {
          savedInDenFile.remove();
      }
      QFile::copy(cFileName,dFileName);

    p13 = p13 + "<p align=\"left\" style=\" font-size:8pt;\">" + adjustNote ;

    p13 = p13 + "<br>           " + homeString + "DEN/" + projectName + ".run1.den</p>";
    } else {
        p13 = p13 + "<p align=\"left\" style=\" font-size:8pt;\">" + adjustNote ;

        p13 = p13 + "<br>           " + homeString + "DEN/" + savedDenFileName + ".den</p>";

}
        if (contribAns.exists()){
            p13 = p13 + "<p align=\"left\" style=\" font-size:8pt;\"> <br><br>" + anglesNote  ;
            p13 = p13 +  "</p>";
        } else {
            p13 = p13 + "<br><br>";
        }

        // the rv info
        // from the Sensit project

        page0 = getRVs(sensitProjectName, numberSensitRun);
        // type 5 funcs
        page0 = page0  + getFuncs(sensitProjectName, numberSensitRun);

        // the Fortran statements
        // from the Sensit project
        page0 = page0  + getStatements(sensitProjectName, numberSensitRun);

        page0h = page0.replace("\n", "<br>");

        page0 = "<p align=\"left\" style=\" font-size:8pt; font-family:'Mono'; \">" + page0h + "</p>";

    QString Total = p1+p2+p4+p5+p6+p7+p11+p12 + p13 +
            page0 +
            pend;

    thePrinter->setFullPage(true);
    const qreal PT_MM = 25.4/72.0;
    thePrinter->setOrientation(QPrinter::Portrait);
    // 8-30 left margin to 1.0
    thePrinter->setPageMargins(QMarginsF(1.0,1.0,0,0));

    theHeader = new QTextDocument();
    theHeader->setPageSize(QSizeF(thePrinter->pageRect().size()));

    theHeader->setDocumentMargin(15.0/PT_MM);
    theHeader->setHtml(Total);
    thePrinter->setOrientation(QPrinter::Portrait);
    // 8-30 left margin to 1.0
   thePrinter->setPageMargins(QMarginsF(1.0,1.0,0,0));
   if (mySelect){
       QString aPath;
       aPath = QDir::homePath() + "/HPDReports/" + fileDir;
     //  QDir aDir (apath);
          // sends Cover.pdf to HPDReports
       thePrinter->setOutputFormat(QPrinter::PdfFormat);
       thePrinter->setOutputFileName(aPath + "/1_Cover_Input.pdf");
       theHeader->print(thePrinter);
   }else{
       QString aPath;
       aPath = QDir::homePath() + "/" + projectName;
       // sends Cover.pdf to project
       thePrinter->setOutputFormat(QPrinter::PdfFormat);
       thePrinter->setOutputFileName(aPath + "/1_Cover_Input.pdf");
       theHeader->print(thePrinter);
       //now send to printer
       thePrinterName=aprintName;
       unixPrint(thePrinterName,  "1_Cover_Input.pdf");

   }
 //  theHeader->print(thePrinter);
}

void HPDVAPrinterDialog::printHPDVACover(){
    projectName = HPDVAResultsPagePtr->getProjectName();
    QDir dir(homeDir.absoluteFilePath(projectName));
    theCurrentRun  = HPDVAResultsPagePtr->getCurrentToolRun();
    QString aFileName = dir.absoluteFilePath("R000.ans.run" + theCurrentRun);
    zType = HPDVAResultsPagePtr->getzType();
    QString toolName  = HPDVAToolsPagePtr->getVAtoolsName();

    thePrinter->setOrientation(QPrinter::Portrait);
    thePrinter->setFullPage(true);
    thePrinter->setPageMargins(QMarginsF(0,0.5,0,0));

    QString calcNote;
    QString LinzSubName;
    QString MMTSubName;

    QFileInfo theAnsInfo = QFileInfo(aFileName);
    QDateTime theDateInfo = theAnsInfo.lastModified();
    QString lines;

    QFont myFont;

    QString page0, page0h;

    myFont = getMonospaceFont();
    myFont.setPointSize(9);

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
    QString p2 = "\n<html><head><meta name=\"qrichtext\" content=\"1\" /></head><body align=\"center\" style=\" font-family:'Sans'; font-size:14pt; font-weight:400; font-style:normal;  margin-top:0px; margin-bottom:0px; margin-left:60px; margin-right:0px; -qt-block-indent:0; text-indent:0px;  \"> ";

    QString p4 = "<br>HPD_VA Report";
    QString p5 = "<p align=\"center\" style=\" font-size:9pt; font-family:'Sans'; \">";

    QString p6 = tr("Project Name: ") + projectName;
    QString p7 =  "</p>";

    QString p8 = "<p align=\"center\" style=\" font-size:9pt; font-family:'Sans';\">";
    QString p9 = tr("Run: ") + theCurrentRun;
    QString p10 = "</p>";
    QString p11 = "<p align=\"center\" style=\" font-size:9pt; font-family:'Sans';\">" + tr("Tool:  ") + toolName + "</p>";

    QString p12 = tr("<p align=\"center\" style=\" font-size:9pt; font-family:'Sans';\">Date: ") + theDateInfo.toString("ddd MMMM d, yyyy hh:mm:ss") + "</p>";
    QString p13 = "<p align=\"left\" style=\" font-size:9pt; font-family:'Sans'; \">" + lines + "</p>";
    QString pend =
        "</body></html>";

    QTextDocument *theHeader;

    QString note         = tr("NOTE: Your density distribution is stored in");
    QString normalizedNote = tr("NOTE: Your Histogram data is stored in");
    QString fittedNote = tr("          Your FITTED  density distribution is stored in");
    QString noteContinued = tr("   (You may wish to copy this file to your DEN directory with a new name for later usage.)");
    QString pearsonNote = tr("          Your Pearson System Fit equation is stored in");
    QString anglesNote = tr("Some input RVs are angles with Non-Unique Distributions");
    QFile contribAns(dir.absoluteFilePath("CAAns.txt.run" + theCurrentRun));

    if ( projectType == "MMT" ) {  // display the simulation runs

        p13 = p13 + "<p align=\"left\" style=\" font-size:9pt;  font-family:'Sans'; \" >" + tr("# Simulations Run: ") +
              readMMTSamples() + "</p>";
    }

    if ( projectType == "Linear" ) {
        p13 = p13 + "<p align=\"left\" style=\" font-size:8pt; font-family:'Sans'; \" >" +
              LinearCalculated() + "</p>" +
              "<p align=\"left\" style=\" font-size:8pt; font-family:'Sans'; \" >" +
              LinearNote() + "</p> ";
    }
    if ( projectType == "MMT" ) {
        MMTSubName = "MMT-" + readMMTOptionFile();
        p11 = "<p align=\"center\" style=\" font-size:9pt; font-family:'Sans';\">" + tr("Tool:  ") + MMTSubName + "</p>";
    }

    if ( projectType == "Linz" ) {
         if ( allNormal ) {
            LinzSubName = "Linz-1";
            calcNote = LinzCalculated();

            p11 = "<p align=\"center\" style=\" font-size:9pt; font-family:'Sans';\">" + tr("Tool:  ") + "Linz-1 </p>";

            p13 = p13 + "<p align=\"left\" style=\" font-size:8pt; font-family:'Sans'; \" >" +
                  calcNote + "</p>" +
                  "<p align=\"left\" style=\" font-size:8pt; font-family:'Sans'; \" >" +
                  LinzNote() + "</p> ";
        } else {
            LinzSubName = "Linz-2";
            calcNote = LinzCalculated();

            p11 = "<p align=\"center\" style=\" font-size:9pt; font-family:'Sans';\">" + tr("Tool:  ") + "Linz-2 </p>";

            p13 = p13 + "<p align=\"left\" style=\" font-size:8pt; font-family:'Sans'; \" >" +
                  calcNote + "</p>";
        }
    }

    if ( projectType == "TAVA" || LinzSubName == "Linz-2" ) {
        // display the note about saving the density
        p13 = p13 + densityNote( note );
    }

    if ( projectType == "MMT" ) {
        QString mmtOption = HPDVAResultsPagePtr->getMMTOption();

        // display the note about saving the density
        QString datLocation, formulaLocation, denLocation;
        QString homeString = "       Home/";
        QString indentedNote = "        " + noteContinued;
        denLocation     = "Home/" + projectName + "/R000.den.run" + theCurrentRun;
        datLocation     = "Home/" + projectName + "/hist.den.run" + theCurrentRun;

        formulaLocation =  "<br>           " + homeString + "FCN/" + projectName + ".run" + theCurrentRun + ".txt";
        p13 = p13 + "<p align=\"left\" style=\" font-size:8pt; font-family:'Sans'; \">"  ;
        p13 = p13 + "           " + histNote( normalizedNote) + "</p>";

        // do not print the fitted note  and pearNote for MMT-2
        if ( mmtOption != "2" ) {  // no print of plots for MMT-2
        p13 = p13 + "<p align=\"left\" style=\" font-size:8pt; font-family:'Sans'; \">" ;
        p13 = p13 +  densityNote( fittedNote ) + "</p>";

        p13 = p13 + "<p align=\"left\" style=\" font-size:8pt; font-family:'Sans'; \">" ;
        p13 = p13 + pearNote( pearsonNote ) + "</p>";

       }
    }

    if ( ( projectType == "Sensit" || projectType == "TAVA" ||
        ( projectType == "MMT" && theMMTOption == "1" ) ) && contribAns.exists() ){
        // display the note about angles
        QString denLocation;
        denLocation     = "Home/DEN/" + projectName + ".run" + theCurrentRun + ".den";

        p13 = p13 + "<p> </p><p align=\"left\" style=\" font-size:8pt; font-family:'Sans'; \">" + anglesNote ;
        p13 = p13 +  "</p>";
    }

    // the rv info
    // from the  project

    page0 = "\n \n" + getRVs(projectName, theCurrentRun);
    page0 = page0 + "\n \n" + getFuncs(projectName, theCurrentRun);

    // the Fortran statements
    page0 = page0  + getStatements(projectName, theCurrentRun);

    if ((projectType == "FRate" || projectType == "FRate-2")){

        // constraints from R000.tp3
        page0 = page0 + "\n \n" + getConstraints(projectName, theCurrentRun);
        // results from R000.ans
        page0 = page0 + "\n \n" +  getResults(projectName, theCurrentRun);
    }

    page0h = page0.replace("\n", "<br>");

    page0 = "<p align=\"left\" style=\" font-size:8pt; font-family:'Mono'; \">" + page0h + "</p>";

QString Total = p1+p2+p4+ p5+p6+p7+p8+p9+p10+p11+p12 + p13 +
        page0 +
        pend;
   const qreal PT_MM = 25.4/72.0;

   thePrinter->setOrientation(QPrinter::Portrait);
   thePrinter->setPageMargins(QMarginsF(0.5,1.0,0,0));

   theHeader = new QTextDocument();
   theHeader->setPageSize(QSizeF(thePrinter->pageRect().size()));
   theHeader->setDocumentMargin(15.0/PT_MM);
   theHeader->setHtml(Total);
   thePrinter->setOrientation(QPrinter::Portrait);

   thePrinter->setPageMargins(QMarginsF(0.5,1.0,0,0));
   if ( mySelect ) {
       QString aPath;
       aPath = QDir::homePath() + "/HPDReports/" + fileDir;
       // sends Cover.pdf to HPDReports
       thePrinter->setOutputFormat(QPrinter::PdfFormat);
       thePrinter->setOutputFileName(aPath + "/1_Cover_Input.pdf");
       theHeader->print(thePrinter);
   } else {
        QString aPath;
       aPath = QDir::homePath() + "/" + projectName;
       // sends Cover.pdf to project
       thePrinter->setOutputFormat(QPrinter::PdfFormat);
       thePrinter->setOutputFileName(aPath + "/1_Cover_Input.pdf");
       theHeader->print(thePrinter);
       //now send to printer
       thePrinterName=aprintName;
       unixPrint(thePrinterName, "1_Cover_Input.pdf");
   }
}

QString HPDVAPrinterDialog::readMMTSamples(){
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile aFile(dir.absoluteFilePath("simul.num"));
    QString number = "1000";  // default
    if (aFile.exists()){  // The file with the option information

       if (aFile.open(QIODevice::ReadOnly)){
           QTextStream input(&aFile);
           number = input.readLine();
       }
    }
    return number;
}

QString HPDVAPrinterDialog::nameOfSavedFile(){
    QDir dir(homeDir.absoluteFilePath( projectName ));
    QFile aFile(dir.absoluteFilePath( "SavedName.txt.run" + theCurrentRun));

    QString theName = "";
    if (aFile.open(QIODevice::ReadOnly))
    {
      QTextStream input(&aFile);

      theName = input.readLine();

      aFile.close();
    }
    return theName;
}

QString HPDVAPrinterDialog::LinearNote(){
    QString theNote = "<br>NOTE : ";
    QString warningNote = tr("<br>WARNING : Results obtained may be QUITE ROUGH or INCORRECT if Applicability Conditions are violated.");

    theNote = theNote + tr("Tool is for Designers (i.e. coefficents all = 1 in equation).  And valid only if all Inputs are Normal.  ");

    theNote =  theNote + "<br>";

    theNote =  theNote + "<br>"+ warningNote + "<br>";
    return theNote;
}

QString HPDVAPrinterDialog::LinearCalculated(){
    QString theCalculated = "<br>CALCULATED : ";

    theCalculated = theCalculated + "Corresponding zmin, zmax, sigma for different Cpks of what vendor would deliver, <br>                        and Failure Rates. (Also, if Worst Case values were used.)";

    return theCalculated;
}

QString HPDVAPrinterDialog::LinzCalculated(){
    QString theCalculated = "<br>CALCULATED : ";
    if (allNormal){
        theCalculated = theCalculated + "Resulting Tolerances/Variability bounds; Sensitivities; <br>                        Cumulative Distribution; (optional) Failure Rate";

     } else {
     // making same as allNormal case        theCalculated = theCalculated + "Resulting Tolerances/Variability bounds; Sensitivities; <br>                        Density and Cumulative Distributions";
        theCalculated = theCalculated + "Resulting Tolerances/Variability bounds; Sensitivities; <br>                        Cumulative Distribution; (optional) Failure Rate";
    }

    return theCalculated;
}

QString HPDVAPrinterDialog::LinzNote(){
    QString theNote = "<br>NOTE : ";
    if (allNormal){
        theNote = theNote + "Computed distribution is Normal; <br>            Goodness of Approximation depends on linearizability  ";
    }
    return theNote;
}

QString  HPDVAPrinterDialog::readMMTOptionFile(){
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile aFile(dir.absoluteFilePath("MMT.opt"));
    theMMTOption = "1";  // default
    if (aFile.exists()){  // The file with the option information
       if (aFile.open(QIODevice::ReadOnly)){
           QTextStream input(&aFile);
           theMMTOption = input.readLine();
       }
    }
    return theMMTOption;
 }

QString HPDVAPrinterDialog::readVariables()
{
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile variables(dir.absoluteFilePath("R000.var.run" + theCurrentRun));
    QFile top(dir.absoluteFilePath("R000.top.run" + theCurrentRun));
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

void HPDVAPrinterDialog::printHCResult(){
// for the inputs
 QFont myFont;
 QString pageHCInput;
 QTextDocument *someResults2;

 myFont = getMonospaceFont();
 myFont.setPointSize(7);
 const qreal PT_MM = 25.4/72.0;
 thePrinter->setOrientation(QPrinter::Portrait);
 thePrinter->setPageMargins(QMarginsF(1.0,1.0,0,0));

 pageHCInput = getRVs(projectName, theCurrentRun);
 pageHCInput = pageHCInput + "\n \n \n \n " + getFuncs(projectName, theCurrentRun);
 pageHCInput = pageHCInput + "\n \n \n \n " + getStatements(projectName, theCurrentRun);

 someResults2 = new QTextDocument ();
 someResults2->setDefaultFont(myFont);
 someResults2->setPageSize(QSizeF(thePrinter->pageRect().size()));
 // 8/30  to 30.0 for 1 inch
 someResults2->setDocumentMargin(30.0/PT_MM);
 someResults2->setPlainText(pageHCInput);
 someResults2->setDefaultFont(myFont);
 thePrinter->setPageMargins(QMarginsF(1.0,1.0,0,0));
 if (mySelect){
     QString aPath;
     aPath = QDir::homePath() + "/HPDReports/" + fileDir;
     // sends HCInput.pdf to HPDReports
     thePrinter->setOutputFormat(QPrinter::PdfFormat);
     thePrinter->setOutputFileName(aPath + "/4_HCInput.pdf");
     someResults2->print(thePrinter);
 }else{
     QString aPath;
     aPath = QDir::homePath() + "/" + projectName;
     // sends Cover.pdf to project
     thePrinter->setOutputFormat(QPrinter::PdfFormat);
     thePrinter->setOutputFileName(aPath + "/4_HCInput.pdf");
     someResults2->print(thePrinter);
     //now send to printer
     thePrinterName=aprintName;
     unixPrint(thePrinterName, "4_HCInput.pdf");
 }
}

QString HPDVAPrinterDialog::getLinzConstraint(){
   QString result;
   QString aLine;
   QDir dir(homeDir.absoluteFilePath(projectName));

   QFile zStringFile(dir.absoluteFilePath("LinFR.cstinfo.run" + theCurrentRun));

    // return  the constraint on z for printing

    if (zStringFile.exists()){
        zStringFile.open(QIODevice::ReadOnly);
        QTextStream input(&zStringFile);
        aLine = input.readLine();
        result =  "\n                     Failure criterion   " +
                    aLine  + "\n\n";
        zStringFile.close();
    }
    return result;
}

QString HPDVAPrinterDialog::getLinearConstraint(){
   QString result;
   QString aLine;
   QDir dir(homeDir.absoluteFilePath(projectName));

   QFile zStringFile(dir.absoluteFilePath("LinFR.cstinfo.run" + theCurrentRun));

    // return  the constraint on z for printing

    if (zStringFile.exists()){
        zStringFile.open(QIODevice::ReadOnly);
        QTextStream input(&zStringFile);
        aLine = input.readLine();
        result =  "\n                     Failure criterion   " +
                    aLine  + "\n\n";
        zStringFile.close();
    }
    return result;
}

QString HPDVAPrinterDialog::getLinzFailure(){
   QString result;
   QString aLine;
   QDir dir(homeDir.absoluteFilePath(projectName));

   QFile failureFile(dir.absoluteFilePath("LinFR.rst.run" + theCurrentRun));

    // return  the constraint on z for printing

    if (failureFile.exists()){
        failureFile.open(QIODevice::ReadOnly);
        QTextStream input(&failureFile);
        aLine = input.readAll();
        result = aLine;
        failureFile.close();
    }
    return result;
}

QString HPDVAPrinterDialog::getLinearFailure(){
   QString result;
   QString aLine;
   QDir dir(homeDir.absoluteFilePath(projectName));

   QFile failureFile(dir.absoluteFilePath("LinFR.rst.run" + theCurrentRun));

    // return  the constraint on z for printing

    if (failureFile.exists()){
        failureFile.open(QIODevice::ReadOnly);
        QTextStream input(&failureFile);
        aLine = input.readAll();
        result = aLine;
        failureFile.close();
    }
    return result;
}

QString HPDVAPrinterDialog::getScrFile(QString aProject, QString aRun){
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

 QString HPDVAPrinterDialog::getSensitComment(){

     QString a = "Note:";
     QString b = "The Contribution Analysis (CA) part was already performed in the Sensit Run you just made.";
     QString c = "The changes in the CA results in this TAVA Run with HCs are small enough to not matter.";
     return "\n \n \n \n \n \n \n \n" +a + "\n" + b + "\n" + c + "\n";
 }

QString HPDVAPrinterDialog::densityNote( QString note) {
     QString homeString = "Home/";
     if  (projectType == "MMT" ){
         homeString = "       Home/";
     }
     theCurrentRun  = HPDVAResultsPagePtr->getCurrentToolRun();
     QString savedDenFile;
     QString p13;
     p13 =  "<p align=\"left\" style=\" font-size:8pt; font-family:'Sans';\">" + note ;
     savedDenFile = nameOfSavedFile(projectName);

     if ( savedDenFile.size() > 0 ){


         p13 = p13 + "<br>           " +
 //                homeString + "DEN/" + savedDenFile + ".run"
 //                + theCurrentRun + ".den</p>";
                 homeString + "DEN/" + savedDenFile + ".den</p>";
     } else {
         p13 = p13 + "<br>           " +
                 homeString + "DEN/" + projectName + ".run"
                 +  theCurrentRun + ".den</p>";
     }
     return p13;
 }

QString HPDVAPrinterDialog::pearNote(  QString note )
{
     QString homeString = "Home/";
     if ( projectType == "MMT" ) {
         homeString = "       Home/";
     }
     theCurrentRun  = HPDVAResultsPagePtr->getCurrentToolRun();
     QString savedDenFile;
     QString p13;
     p13 =  "<p align=\"left\" style=\" font-size:8pt; font-family:'Sans';\">" + note ;
     savedDenFile = nameOfSavedFile(projectName);

     if( savedDenFile.size() > 0 ) {
         p13 = p13 + "<br>           " +
      //           homeString + "FCN/" + savedDenFile + ".run"
      //           + theCurrentRun + ".den</p>";
                 homeString + "FCN/" + savedDenFile + ".txt</p>";
                       //           + theCurrentRun + ".txt</p>";
     } else {
         p13 = p13 + "<br>           " +
                 homeString + "FCN/" + projectName + ".run"
                 +  theCurrentRun + ".txt</p>";
     }
     return p13;
 }

QString HPDVAPrinterDialog::histNote( QString note ) {
     QString homeString = "Home/";
     if ( projectType == "MMT" ) {
         homeString = "       Home/";
     }
     theCurrentRun  = HPDVAResultsPagePtr->getCurrentToolRun();
     QString savedDenFile, savedHistFile;
     QString p13;
     p13 =  "<p align=\"left\" style=\" font-size:8pt; font-family:'Sans';\">" + note ;
     savedDenFile = nameOfSavedFile(projectName);
     savedHistFile = savedDenFile;
     savedHistFile = savedDenFile + "Hist";

     if( savedDenFile.size() > 0 ){
         p13 = p13 + "<br>           " +
                     homeString + "DEN/" + savedHistFile  +  ".den</p>";
     } else {
         p13 = p13 + "<br>           " +
                     homeString + "DEN/" + projectName + "Hist.run"  + theCurrentRun + ".den</p>";
     }
     return p13;
 }

