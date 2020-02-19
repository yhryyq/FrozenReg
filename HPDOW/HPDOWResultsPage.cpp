// copyright 2019 Variability Associates

#include "VariabilityWizard.h"
#include "HPDOW/HPDOWOptionsPage.h"
#include "HPDOW/HPDOWToolsPage.h"
#include "HPDOW/HPDOWPlotData.h"
#include "HPDOW/HPDOWResultsPage.h"
#include "HPDOW/HPDOWOldProject.h"
#include "HPDOW/HPDOWPrint.h"

#include <QRegExp>
#include <QSyntaxHighlighter>
#include <QAbstractItemView>

extern HPDOWOptionsPage *HPDOWOptionsPagePtr;
extern HPDOWToolsPage *HPDOWToolsPagePtr;
extern HPDOWResults *HPDOWResultsPagePtr;
extern HPDOWOldProjectPage *HPDOWOldProjectPagePtr;
extern HPDOWPlotData *HPDOWPlotDataPtr;

HPDOWResults::HPDOWResults(QWidget *parent)
    : QWizardPage(parent)
{
    homeDir            = QDir::homePath();
    theCaseDetailsFile = "in_target.ans";
    theDataFile        = "target.dat";
}

void HPDOWResults::defineLayout(){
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
    theResults  = tr("<font color=red>RESULTS (p. 2):  As they appear in the PROJECT REPORT </font>");

    layout->addWidget(caseSummaryResults, 20);
    layout->addWidget(buttonOptionsTable, 3);
    setLayout(layout);
    setTitle( theResults );
    setMinimumSize(aWidth,aHeight);
    resize(aWidth,aHeight);
}

void HPDOWResults::initializePage(){

    if (HPDOWToolsPagePtr->getProjectState() ==  HPDOWToolsPagePtr->newProject ){
       projectName = HPDOWToolsPagePtr->getOWProjectName();
       optProjectNames = HPDOWOptionsPagePtr->getProjectNames();
    } else {
        // an old project
       projectName = HPDOWOldProjectPagePtr->getOWProjectName();
       optProjectNames = HPDOWOldProjectPagePtr->getOWOptProjectNames();
   }
    VariableNamesFile ="rv.dat";
    NumberVariables = getNumberVariables(optProjectNames);
//    if (NumberVariables == 0)  // Add error message ?
    createCaseSummary();
    createButtonOptions();
    setButtonText(QWizard::CancelButton, "Exit");
    defineLayout();
    fillButtonOptions();
}

int HPDOWResults::nextId() const
{
    HPDOWResultsPagePtr->reinitTables();

    if (EditWeightsRadioButton->isChecked()){
        EditWeightsRadioButton->setAutoExclusive(false);
        EditWeightsRadioButton->setChecked(false);
        EditWeightsRadioButton->setAutoExclusive(true);

       return VariabilityWizard::HPD_OW_Modify_Weights_Page;
    }

    return VariabilityWizard::HPD_OW_Results_Page;
}

void HPDOWResults::createCaseSummary()
{
    caseSummaryResults = new QTextEdit();
}

void HPDOWResults::fillCaseSummary(){
    QString results;
    results = "";
    caseSummaryResults->clear();
    results = getRpt("Rpt1");
 //       results = results; // + "\n              " + getCommon();
 //   } else {
        results = results + getRpt("Rpt2");
 //   }
  
 //   results = results + HPDOWPlotDataPtr->getPrintData();
    caseSummaryResults->setReadOnly(false);
    caseSummaryResults->setFont(getMonospaceFont());
    caseSummaryResults->setFontPointSize(8);

    caseSummaryResults->setFontWeight(QFont::Normal);
    caseSummaryResults->setText(results);
    caseSummaryResults->setReadOnly(true);

//    if ( NumberVariables == 2 ) {
    caseSummaryResults->setTextInteractionFlags(Qt::NoTextInteraction);
}

QString HPDOWResults::getRpt(QString rpt){
     QDir dir(homeDir.absoluteFilePath(projectName));
     QFile file(dir.absoluteFilePath(rpt));

     bool opensOK;
     QString theReport;

    theReport = "";
    if (file.exists()){
      // Rpt1 has a text file for printing
       opensOK = file.open(QIODevice::ReadOnly);
       if (opensOK){
          QTextStream input(&file);
          theReport = input.readAll();
          file.close();
       }
   }
   return theReport;
}

bool HPDOWResults::validatePage(){
    if (PrintRadioButton->isChecked()) {
        printReport();
        PrintRadioButton->setAutoExclusive(false);
        PrintRadioButton->setChecked(false);
        PrintRadioButton->setAutoExclusive(true);

    }
    if (DeleteRadioButton->isChecked()){
        deleteProject();
        exit(0);
    }

    if (EditWeightsRadioButton->isChecked()){
        return false; // let wizard go back
    }
    return true;
}

// Deletes a project -- the directory and all files in the directory
void HPDOWResults::deleteProject(){

    QDir dir(homeDir.absoluteFilePath(projectName));
    QFileInfoList list = dir.entryInfoList();
    QFileInfo fileInfo;
    QString fileName;
    QString newProjectDirName;

    for (int i=0; i < optProjectNames.size(); i++)
    {
        newProjectDirName = optProjectNames[i]+ ".dat";

        dir.cd(newProjectDirName);
        QDir::setCurrent(newProjectDirName);
        QFileInfoList list = dir.entryInfoList();
        QFileInfo fileInfo;
        QString fileName;
        for (int i = 0; i < list.size(); ++i) {
            fileInfo = list.at(i);
            fileName = fileInfo.fileName();
            QFile::remove(fileInfo.filePath());
         }
         dir.cd("../");
         dir.rmdir(newProjectDirName);
    }
    // for top of project
    for ( int i = 0; i < list.size(); ++i ) {
        fileInfo = list.at(i);
        fileName = fileInfo.fileName();
        QFile::remove(fileInfo.filePath());
    }
  dir.rmdir(dir.absolutePath());
}

void HPDOWResults::reinitTables(){
    fillCaseSummary();
}

void HPDOWResults::createButtonOptions()
{
    buttonOptionsTable = new QTableWidget(2,6);
    buttonOptionsTable->horizontalHeader()->setDefaultSectionSize(90);
    buttonOptionsTable->horizontalHeader()->hide();
    buttonOptionsTable->verticalHeader()->hide();
    buttonOptionsTable->setShowGrid(false);

    buttonOptionsTable->setMaximumHeight(100);

    EditWeightsRadioButton = new QRadioButton("Modify Runs or Weights");
    EditWeightsRadioButton->setAutoFillBackground(true);
    EditWeightsRadioButton->setStyleSheet("background-color: rgb(255, 255, 255); color: rgb(255,0, 0)");

    DeleteRadioButton = new QRadioButton(tr("Delete Project    "));
    DeleteRadioButton->setAutoFillBackground(true);
    DeleteRadioButton->setStyleSheet("background-color: rgb(255, 255, 255); color: rgb(255,0, 0)");

    PrintRadioButton  = new QRadioButton(tr("Print Report   " ));
    PrintRadioButton->setAutoFillBackground(true);
    PrintRadioButton->setStyleSheet("background-color: rgb(255, 255, 255); color: rgb(255,0, 0)");
}

void HPDOWResults::fillButtonOptions()
{   
    QTableWidgetItem *dummyWidgetItem;

    for (int i = 0; i <= 5; i++){
        for (int j= 0; j <= 1; j++){
          dummyWidgetItem = new QTableWidgetItem("");
          dummyWidgetItem->setFlags(Qt::NoItemFlags);
          buttonOptionsTable->setItem(j, i, dummyWidgetItem);
        }
    }
    buttonOptionsTable->setCellWidget(0,1, EditWeightsRadioButton); // row 0, col 1
    buttonOptionsTable->setCellWidget(0,3, PrintRadioButton);       // row 0, col 3
    buttonOptionsTable->setCellWidget(0,5, DeleteRadioButton);      // row 0, col 5
    buttonOptionsTable->resizeColumnsToContents();
}

void  HPDOWResults::printReport(){

    QTextDocument *someResults1;
    QTextDocument *someResults2;
    QTextDocument *someResults3;
    QTextDocument *someResults4;

    QTextEdit *AnalysisResults1;
    QTextEdit *AnalysisResults2;
    QTextEdit *AnalysisResults3;
    QTextEdit *AnalysisResults4;

    QDir dir(homeDir.absoluteFilePath(projectName));
    QString projectDirName;
    char command[300];

    QPrinter thePrinter(QPrinter::HighResolution);

    QString  page1, page2, page3, page4;

    int printState;
    QString printerCommand;

    QByteArray ba;

    const char * str;

//    QString printerOptions = " -o page-left=0 -o page-right=0 -o page-top=0 -o page-bottom=0 -o PrintoutMode=Draft -o InputSlot=Default -o PageSize=Letter -o PageRegion=Letter -o Duplex=None -o Quality=FromPrintoutMode  ";
    QString printerName;
    QFont myFont;
    QFont boldFont;
    QTextCharFormat boldChars;
    QTextCharFormat normalChars;
    int len = 0;
    projectDirName = homeDir.absoluteFilePath(projectName);

    dir.cd(projectDirName);
    QDir::setCurrent(projectDirName);

    QString results;

    AnalysisResults1 = new QTextEdit;
    AnalysisResults2 = new QTextEdit;

    myFont = getMonospaceFont();
    myFont.setPointSize(7);
    boldFont = getMonospaceFont();

    boldFont.setPointSize(7);
    boldFont.setWeight(QFont::Bold);

    normalChars.setFont(myFont);
    boldChars.setFont(boldFont);

    printerName = thePrinter.printerName();

    thePrinter.setOutputFormat(QPrinter::PdfFormat);
    thePrinter.setOrientation(QPrinter::Landscape);
    thePrinter.setPageMargins(0.0,0.0,0.0,0.0,QPrinter::Inch);

   HPDOWPrint *dialog = new HPDOWPrint(this);
   if (dialog->exec() != QDialog::Accepted)
       return;  // exit w/o printing
   printState = dialog->getPrintState();

   printOWresults(projectName, AnalysisResults1, NumberVariables, "Rpt1");

   page1 = AnalysisResults1->toPlainText();

   const qreal PT_MM = 25.4/72.0;

   thePrinter.setOutputFileName("print1.pdf");

   someResults1 = new QTextDocument(page1);
   someResults1->setDefaultFont(myFont);
   someResults1->setDocumentMargin(0.0/PT_MM); // was 15

   someResults1->print(&thePrinter);

   printOWresults(projectName, AnalysisResults2, NumberVariables, "Rpt2");

   page2 = AnalysisResults2->toPlainText();

   thePrinter.setOutputFileName("print2.pdf");

   someResults2 = new QTextDocument(page2);
   someResults2->setDefaultFont(myFont);
   someResults2->setDocumentMargin(0.0/PT_MM); // was 15

   someResults2->print(&thePrinter);


   AnalysisResults3 = new QTextEdit;
   AnalysisResults4 = new QTextEdit;
  if (theFileExists(projectName, "Rpt3"))
  printOWresults(projectName, AnalysisResults3,NumberVariables, "Rpt3");
  if (theFileExists(projectName,"Rpt3"))
  printOWresults(projectName, AnalysisResults4,NumberVariables, "Rpt4");

  page3 = AnalysisResults3->toPlainText();

  if (page3 != ""){
  thePrinter.setOutputFileName("print3.pdf");

  someResults3 = new QTextDocument(page3);
  someResults3->setDefaultFont(myFont);
  someResults3->setDocumentMargin(0.0/PT_MM); // was 15

  someResults3->print(&thePrinter);

  }

  page4= AnalysisResults4->toPlainText();
  //     printPoints(projectName, AnalysisResults4, "Rpt4");
  if(page4 != ""){
      thePrinter.setOutputFileName("print4.pdf");

      someResults4 = new QTextDocument(page4);
      someResults4->setDefaultFont(myFont);
      someResults4->setDocumentMargin(0.0/PT_MM); // was 15

      someResults4->print(&thePrinter);



}
  switch (printState) {
      case 0:  // do not print anything
          break;
      case 1:  //the whole thing

      printerCommand = "lp -d" + printerName +  " print1.pdf";
      ba = printerCommand.toLatin1();
      str = ba.data();
      sprintf(command, "%s", str);
      len = system(command);  //
      printerCommand = "lp -d" + printerName +  " print2.pdf";
      ba = printerCommand.toLatin1();
      str = ba.data();
      sprintf(command, "%s", str);
      len = system(command);  //

      if (page3 != ""){
          printerCommand = "lp -d" + printerName +  " print3.pdf";
          ba = printerCommand.toLatin1();
          str = ba.data();
          sprintf(command, "%s", str);
          len = system(command);  //
      }
      if (page4 != ""){
          printerCommand = "lp -d" + printerName +  " print4.pdf";
          ba = printerCommand.toLatin1();
          str = ba.data();
          sprintf(command, "%s", str);
          len = system(command);  //
      }

      printerCommand = "lp -d" + printerName  + " -o fit-to-page" + " myoptplot.ps";
      ba = printerCommand.toLatin1();
      str = ba.data();
      sprintf(command, "%s", str);
      len = system(command);  //

     // add error message if does not exist?
      break;
    //   }


      case 2:  //the analysis report

               //  no separate report
  {break;}
      case 3:  //17x17 report

      // no 17x17 report for now
          printerCommand = "lp -d" + printerName  + " print1.pdf";
          ba = printerCommand.toLatin1();
          str = ba.data();
          sprintf(command, "%s", str);
          len = system(command);
          printerCommand = "lp -d" + printerName  + " print2.pdf";
          ba = printerCommand.toLatin1();
          str = ba.data();
          sprintf(command, "%s", str);
          len = system(command);
          if (page3 != ""){
              printerCommand = "lp -d" + printerName  + " print3.pdf";
              ba = printerCommand.toLatin1();
              str = ba.data();
              sprintf(command, "%s", str);
              len = system(command);
          }
          if (page4 != ""){
              printerCommand = "lp -d" + printerName  + " print4.pdf";
              ba = printerCommand.toLatin1();
              str = ba.data();
              sprintf(command, "%s", str);
              len = system(command);

          }



      break;
      case 4:  //OW Plot

          printerCommand = "lp -d" + printerName + " -o fit-to-page" + " myoptplot.ps";
          ba = printerCommand.toLatin1();
          str = ba.data();
          sprintf(command, "%s", str);
          len = system(command);  //

      break;
    }  //end switch
    len++;
}

QFont HPDOWResults::getMonospaceFont(){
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

bool HPDOWResults::isFixedPitch(const QFont & font) {
    const QFontInfo fi(font);
    qDebug() << fi.family() << fi.fixedPitch();
    return fi.fixedPitch();
}

bool  HPDOWResults::comparePts2(const QString &s1, const QString &s2) {

    QStringList caseA, caseB;
    caseA = s1.split(QRegExp("\\s+"),QString::SkipEmptyParts);
    caseB = s2.split(QRegExp("\\s+"),QString::SkipEmptyParts);

    return caseA[1].toInt() > caseB[1].toInt();  // number points

}

bool  HPDOWResults::comparePts3(const QString &s1, const QString &s2){

    QStringList caseA, caseB;
    caseA = s1.split(QRegExp("\\s+"),QString::SkipEmptyParts);
    caseB = s2.split(QRegExp("\\s+"),QString::SkipEmptyParts);

    return caseA[2].toInt() > caseB[2].toInt();  // number points

}

bool  HPDOWResults::comparePts4(const QString &s1, const QString &s2) {

    QStringList caseA, caseB;
    caseA = s1.split(QRegExp("\\s+"),QString::SkipEmptyParts);
    caseB = s2.split(QRegExp("\\s+"),QString::SkipEmptyParts);

    return caseA[3].toInt() > caseB[3].toInt();  // number points
}

bool  HPDOWResults::comparePts5(const QString &s1, const QString &s2) {

    QStringList caseA, caseB;
    caseA = s1.split(QRegExp("\\s+"),QString::SkipEmptyParts);
    caseB = s2.split(QRegExp("\\s+"),QString::SkipEmptyParts);

    return caseA[4].toInt() > caseB[4].toInt();  // number points
}

bool  HPDOWResults::comparePts6(const QString &s1, const QString &s2) {

    QStringList caseA, caseB;
    caseA = s1.split(QRegExp("\\s+"),QString::SkipEmptyParts);
    caseB = s2.split(QRegExp("\\s+"),QString::SkipEmptyParts);

    return caseA[5].toInt() > caseB[5].toInt();  // number points
}

// result will have sorted cases with title

void  HPDOWResults::printOWresults(QString aProjectName, QTextEdit *AnalysisResults, int NumberVariables, QString rptName) {

    QString results = "";
    results = sortCases(aProjectName, rptName, NumberVariables);

    AnalysisResults->setReadOnly(false);
    AnalysisResults->setFont(getMonospaceFont());
    AnalysisResults->setFontPointSize(7);
  //  AnalysisResults->setFontPointSize(9);
    AnalysisResults->append(results);

    AnalysisResults->find("chosen");
    AnalysisResults->insertHtml("<b>");

    AnalysisResults->find("to view");
    AnalysisResults->insertHtml("</b>");

    AnalysisResults->setReadOnly(true);
}
/*
void  HPDOWResults::printOWresults( QTextEdit *AnalysisResults ){

    QString results = "";
    results = getRpt("Rpt1");
    results = results + getRpt("Rpt2");
 //  results = results + HPDOWPlotDataPtr->getPrintData();

    AnalysisResults->setReadOnly(false);
    AnalysisResults->setFont(getMonospaceFont());
    AnalysisResults->setFontPointSize(7);
    AnalysisResults->append(results);

    AnalysisResults->setFontWeight(QFont::Normal);
    AnalysisResults->setReadOnly(true);
}
*/
int HPDOWResults::getNumberVariables(QStringList optProjectNames){
    int result;
    result = 0;
    QDir dir(homeDir.absoluteFilePath(projectName));
    QDir dirOpt(dir.absoluteFilePath(optProjectNames[0]+".dat" ));
    QFile Vars(dirOpt.absoluteFilePath(VariableNamesFile));
    QString aLine;

    if (Vars.open(QIODevice::ReadOnly)){
        QTextStream input(&Vars);

        while ( !input.atEnd() ){
          aLine = input.readLine();
          result ++;
        } // end while
    } // end if
    return result;
 }

QString HPDOWResults::getCommon(){
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile file(dir.absoluteFilePath("OWRP"));
    QString result;
    QString aLine;

    bool opensOK;

    result = "";
 //   if (file.exists()){

        opensOK = file.open(QIODevice::ReadOnly);
        if (opensOK){
           QTextStream input(&file);
           while (!input.atEnd()){
             aLine = input.readLine();
           }
           file.close();

     // last item is the number of common points
        result = "1                                " + aLine + "\n";
    }else {
        result = "No common points found \n";
    }
    return result;
}

// result will have sorted cases with title
QString HPDOWResults::sortCases (QString aProjectName, QString fileName, int NumberVariables) {

    QDir dir(homeDir.absoluteFilePath(aProjectName));
    QFile owFile(dir.absoluteFilePath(fileName));
    bool stopPrint = false;
    QString aLine = "";
    QString aCase;
    QStringList cases;
    QStringList aSplit;
    QString results = "";
    QStringList someSpace, extraSpace,moreFirstLineSpace;
    QString dashedLine =
            " -------------------------------------------------------------------------------------------------";
    someSpace << "" << "   " << "  " << " " << " ";
    moreFirstLineSpace<< "" << "      " << "      " << "      " << "      " << "      ";
    extraSpace<< "" << "        " << "      " << "    " << " ";
    if (owFile.exists() ){  // The file with results

     if (owFile.open(QIODevice::ReadOnly)){
         QTextStream input(&owFile);

         while ( !input.atEnd() ){
           aLine = input.readLine();
           if (!aLine.contains("N/A")){
               //discard 0 pt lines
           if (aLine[0] == '\t') {
               // replace tab with ' '
               aLine[0] = ' ';
           }
   /*        if (aLine.contains("(min ")){
               aLine = "                                      ";
               aLine = aLine + "(min sigma)(% fr. min)  (max |m|/s)(% fr.max)";

           }
           if (aLine.contains("Levels"))
           {
               // replace with another title line
               aLine = "Case #   At Level   # of Pts.        ";

               aLine = aLine + " ********** The Most Robust Points ***********";
           }
           */

           aCase = "";

           aSplit =  aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
           if ((aSplit.size() == NumberVariables + 2 && aSplit[NumberVariables - 1].toInt() > 0)){
                stopPrint = true;
                aCase = aLine; // add a non zero case
               // now input the rest of the case
                while (aLine != ""){
                aLine = input.readLine();
                aCase = aCase + aLine;
                }
                aCase = aCase + aLine;
                cases << aCase;
                aLine = "";  // to remove last line of case
           }
           if (!stopPrint)
               results = results + aLine +  "\n";
           } else {
               stopPrint = true; // N/A case
           }
         } // end while
         owFile.close();
         // now sort the cases
       if(NumberVariables == 2)
         qSort(cases.begin(), cases.end(), comparePts2);
       if(NumberVariables == 3)
         qSort(cases.begin(),cases.end(), comparePts3);
       if(NumberVariables == 4)
         qSort(cases.begin(),cases.end(), comparePts4);
       if(NumberVariables == 5)
         qSort(cases.begin(),cases.end(), comparePts5);
       if(NumberVariables == 6)
         qSort(cases.begin(),cases.end(), comparePts6);

       for (int i = 0; i < cases.size(); i ++){
            aSplit = cases[i].split(QRegExp("\\s+"),QString::SkipEmptyParts);
            aLine = "   " + aSplit[0] + "        ";  // case number
            // add the levels
            if (NumberVariables == 2){
                aLine = aLine + "    ";
            }
            if (NumberVariables == 3){
                aLine = aLine + "  ";
            }
             if (NumberVariables > 2){

              for (int k = 1; k < NumberVariables - 1; k++){
                 aLine =  aLine + aSplit[k] + "   ";
              }
             }
             // add the number of points
             aLine =  aLine + extraSpace[NumberVariables -1] + aSplit[NumberVariables -1] ;
             // add some space after the number of points
             aLine =  aLine + someSpace[aSplit[NumberVariables -1].size()] +
                      moreFirstLineSpace[NumberVariables -1];
       //      if (IntroPagePtr->getToolCategory()==IntroPage::OWTools){
                 aLine = aLine  +  "     "  ;  // add 5 more for ow
        //     }
             for (int j = NumberVariables; j < aSplit.size(); j++ ){
                 if (j == NumberVariables && j+1 < aSplit.size()){
                     // first line of case
                //     if (IntroPagePtr->getToolCategory()==IntroPage::OWTools){
               //          aLine = aLine  + aSplit[j] + "                  " + aSplit[j+1] ;

                 //    } else {
                        // assuming opt
                        aLine = aLine  + aSplit[j] + "             " + aSplit[j+1] ;
                  //   }
                     j++;
                 }else {
                     // second thru last line of case
                //     if (IntroPagePtr->getToolCategory()==IntroPage::OWTools){
                         aLine = aLine  +  "     "  ;  // add 5 more for ow
                 //    }

                     // check for last line of case
                     if (aSplit[j+1].indexOf("%") > 0){


                    aLine = aLine + aSplit[j] + "    " +  someSpace[aSplit[j+1].size()]
                            + aSplit[j+1] +
                            "     " + aSplit[j+2] +
                            "    " + someSpace[aSplit[j+1].size()] +aSplit[j+3];
                    j++; j++; j++;
                  //  j= j + NumberVariables;
                 } else{
                    aLine = aLine + aSplit[j] + "             " + aSplit[j+1] ;
                    j++;
                 }
             }
                 results = results + aLine + "\n";
                 aLine = "                                  ";
             }

             results = results + aLine + "\n";  /// extra line between cases
         }
     }
}
    // separator at end
    results = results + dashedLine + "\n";
    return results;
}

bool HPDOWResults::theFileExists(QString aProjectName, QString fileName){

    QDir dir(homeDir.absoluteFilePath(aProjectName));
    QFile owFile(dir.absoluteFilePath(fileName));

    return owFile.exists();

}
