// copyright 2019 Variability Associates
#include <QtGui>
#include "VariabilityWizard.h"
#include "HPDM/HPDMOldProject.h"
#include "HPDM/HPDMToolsPage.h"
#include "HPDM/HPDMzDataSubPage.h"

extern HPDMToolsPage    *HPDMToolsPagePtr;
extern HPDMzDataSubPage *HPDMzDataSubPagePtr;
extern HPDMOldProject   *HPDMOldProjectPtr;

HPDMzDataSubPage::HPDMzDataSubPage(QWidget *parent)
    : QWizardPage(parent)
{
    FormatNumber = 0;
    MaxNumberVariables = 20;
    NumberVariables = 0;
    homeDir         = QDir::homePath();
    anExeFile       = "zDataSub.exe";
    theOptDataFile  = "opt.dat";
    resultFile      = "zData.ans";
    zDataNameFile   = "zDataName.dat";
    subProgramFile  = "zSubName";

    createProjectInfoTable();
    createVariablesTable();
    createProjectsTable();
    createDirections();
}

void HPDMzDataSubPage::initializePage()
{
    theCompiledTools  = QCoreApplication::applicationDirPath() + "/HPDM/Fortran/CompiledTools/Objects/";

    if (HPDMToolsPagePtr->getProjectState() == HPDMToolsPagePtr->testNewState() ||
        HPDMToolsPagePtr->getProjectState() == HPDMToolsPagePtr->testrerunState()){
        projectName = HPDMToolsPagePtr->getProjectName();
        subProgramNameFile = HPDMToolsPagePtr->getSubprogramFile();
        FormatNumber = HPDMToolsPagePtr->getFormatNumber();
    }
    if (HPDMToolsPagePtr->getProjectState() == HPDMToolsPagePtr->testOldState() ){
        projectName = HPDMOldProjectPtr->getProjectName();
        getOldFormatNumber();
        getOldSubprogram();
    }

    thePath = QDir::homePath() + "/MF/zDataFiles/";
    thePrintPath = QDir::homePath() + "/" + projectName;

    nameEntryText =   tr("< Enter Name (It will be stored in your MF/zDataFiles directory) >");
    theHeader = new QTextEdit();

    QDir::setCurrent(thePath);
    fillProjectInfoTable();
    fillzDataNameField();
    getVariableInfo();  // Variable Names
    fillVariablesTable();
    fillDirections();
    // no back button,
    // Next will cause save of data
    // Cancel has exit
    wizard()->setButtonText(QWizard::CustomButton1, tr("&Print Report"));
    wizard()->setOption(QWizard::HaveCustomButton1, true);
    wizard()->setButtonText(QWizard::CustomButton2, tr("&Delete Project"));
    wizard()->setOption(QWizard::HaveCustomButton2, true);

    QList<QWizard::WizardButton> buttonlayout;
    buttonlayout << QWizard::Stretch
                 << QWizard::CustomButton2
                 << QWizard::CustomButton1
                 << QWizard::NextButton
                 << QWizard::CancelButton ;
    wizard()->setButtonLayout(buttonlayout);
    setButtonText(QWizard::CancelButton, "Exit");
    defineLayout();
    connect(wizard(), SIGNAL(customButtonClicked(int)),
            this, SLOT(myCustomButtonClicked(int)));
}

void HPDMzDataSubPage::myCustomButtonClicked( int n){
    if (n == 6){
        // Custom button 1, the print
        printReport();
    }
    if (n == 7){
        deleteAllFiles();
        exit(1000);  //and exit
    }
}

void HPDMzDataSubPage::printReport(){
    QPrinter thePrinter;
    QDir::setCurrent(thePrintPath);

    QPrintDialog *dialog = new QPrintDialog(&thePrinter, HPDMzDataSubPagePtr);
    dialog->setWindowTitle(tr("Print Report"));

    if (dialog->exec() == QDialog::Accepted){
          printHeader(&thePrinter);
    }
    QDir::setCurrent(thePath);

}

void HPDMzDataSubPage::printHeader(QPrinter * thePrinter){

    prepareHeader();

    thePrinter->setOrientation(QPrinter::Portrait);
    thePrinter->setPageMargins(1.0,1.0,0.5,0.5,QPrinter::Inch);

    theHeader->print(thePrinter);
}

void HPDMzDataSubPage::prepareHeader(){

    QString lines0,  lines2;
    QString lines1a, lines1b, lines2a, lines2b, lines3a, lines3b;

    lines2 = "<p align=\"left\" style=\" font-size:9pt;\">";

    QString p12 = printToDate() + "<p> </p>";
    QString p13 = "<p align=\"left\" style=\" font-size:9pt;\">" + lines2 + "</p>";

    QString pend = "</body></html>";

    QString p1a, p2a, p3a;
    QString p1b, p2b, p3b;

    // display the notes
    lines1a = "Subprogram:  " + subProgramNameFile;
 //   lines1b = subProgramName;
    lines2a = "Format:  " + QString::number(FormatNumber);
 //   lines2b = QString::number(FormatNumber);
    lines3a = "zData File Name:  "  + projectsTable->item(1, 4)->text();
 //   lines3b = projectsTable->item(1, 4)->text();

    p1a = "<p> </p><p> </p><p align=\"left\" style=\" font-size:9pt;\">" + lines1a;
    p1b = "</p>";
    p2a = "<p align=\"left\" style=\" font-size:9pt;\">" + lines2a;
    p2b = "</p>";
    p3a = "<p align=\"left\" style=\" font-size:9pt;\">" + lines3a;
    p3b = "</p>";

    QString Total = p12+ p1a + p1b + p2a + p2b + p3a + p3b + lines0 + p13
              + pend;

    theHeader->setText(Total);
}


void HPDMzDataSubPage::deleteAllFiles(){
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFileInfoList list = dir.entryInfoList();
    QFileInfo fileInfo;
    QString fileName;
    for (int i = 0; i < list.size(); ++i) {
         fileInfo = list.at(i);
         fileName = fileInfo.fileName();
          QFile::remove(fileInfo.filePath());
    }
    dir.rmdir(dir.absolutePath());
}

QString HPDMzDataSubPage::printToDate(){
    // Generate the HTML for the cover page down to the date
    QDir dir(homeDir.absoluteFilePath(projectName));

    QString aFileName = dir.absoluteFilePath("zDataName.dat");
    QFileInfo info(aFileName);
    QString toolName  = HPDMToolsPagePtr->getToolName();

    QDateTime theDateInfo = info.lastModified();

    QString p1 =
      "<!DOCTYPE HTML PUBLIC \"-//W3C//DTD HTML 4.0//EN\" \"http://www.w3.org/TR/REC-html40/strict.dtd\">";
    QString p2 =    "\n<html><head><meta name=\"qrichtext\" content=\"1\" /></head><body align=\"left\" style=\" font-family:'Mono'; font-size:9pt; font-weight:400; font-style:normal;\">";

    QString p3 =
      "<p align=\"center\" style=\" font-size:14pt; font-family:'Sans'; margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\">";
    QString p4 = "HPD_M Report";
    QString p5 = "<p align=\"center\" style=\" font-size:10pt; font-family:'Sans'; \">";
    QString p6 = tr("Project Name: ") + projectName;
    QString p10 = "</p>";
    QString p11a = "<p align=\"center\" style=\" font-size:10pt; font-family:'Sans'; \">";
    QString p11 = tr("Tool: ") + toolName + "</p>";
    QString p12 = tr("<p align=\"center\" style=\" font-size:10pt; font-family:'Sans'; \">Date: ") +      theDateInfo.toString("ddd MMMM d, yyyy hh:mm:ss </p>");

    return (p1+p2+p3+p4+p5+p6+p10+p11a+p11+p12);
}
int HPDMzDataSubPage::nextId() const
{
  return VariabilityWizard::HPD_M_zData_Sub_Page;
}

void HPDMzDataSubPage::createProjectInfoTable()
{
     QTableWidgetItem *dummyWidgetItem; // for no select

     projectInfoTable = new QTableWidget(1,6);
     projectInfoTable->horizontalHeader()->setDefaultSectionSize(90);
     projectInfoTable->horizontalHeader()->hide();
     projectInfoTable->verticalHeader()->hide();
     projectInfoTable->setShowGrid(false);
     projectInfoTable->setMaximumHeight(40);

     for (int j= 0; j < 6; j++){
           dummyWidgetItem = new QTableWidgetItem("");
           dummyWidgetItem->setFlags(Qt::NoItemFlags);
           projectInfoTable->setItem(0, j, dummyWidgetItem);
         }
 }

void HPDMzDataSubPage::fillProjectInfoTable(){

    QString projectType = "zDataSub" ;

    QTableWidgetItem *ToolSelected   = new QTableWidgetItem(tr("Tool You Selected: "));
    QTableWidgetItem *aToolItem      = new QTableWidgetItem(projectType);
    QTableWidgetItem *ProjectName    = new QTableWidgetItem(tr("Project Name: "));
    QTableWidgetItem *aProjectName;
    QTableWidgetItem *theProjectFormatAndFile;
    QString FormatString;
    QString FileNameString;

    FormatString = "(Format   " + QString::number(FormatNumber);
    FileNameString = "    " + subProgramNameFile  + " )";
    aProjectName    = new QTableWidgetItem(projectName);

    aToolItem->setFlags(Qt::NoItemFlags);
    aToolItem->setTextColor(Qt::red);

    ProjectName->setFlags(Qt::NoItemFlags);
    ProjectName->setTextColor(Qt::black);
    aProjectName->setFlags(Qt::NoItemFlags);
    aProjectName->setTextColor(Qt::red);

    ToolSelected->setFlags(Qt::NoItemFlags);
    ToolSelected->setTextColor(Qt::black);

    projectInfoTable->setItem(0,1, ToolSelected);
    projectInfoTable->setItem(0,2, aToolItem);

    projectInfoTable->setItem(0,3, ProjectName);
    projectInfoTable->setItem(0,4, aProjectName);

    theProjectFormatAndFile = new QTableWidgetItem(FormatString + FileNameString);
    projectInfoTable->setItem(0,5, theProjectFormatAndFile);
    theProjectFormatAndFile->setTextColor(Qt::red);
    projectInfoTable->resizeColumnsToContents();
}

void HPDMzDataSubPage::getVariableInfo(){
    // read the variables from the file in the project directory
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile subFile(dir.absoluteFilePath(subProgramNameFile));

    if (subFile.open(QIODevice::ReadOnly))
    {
      QTextStream input(&subFile);
      QString aLine;
      QStringList firstSplit;

      theVariableNames.clear();
      theVariableLows.clear();
      theVariableMids.clear();
      theVariableHighs.clear();

      NumberVariables = 0;
      while (!input.atEnd()){
         aLine = input.readLine();
         firstSplit = aLine.split(QRegExp("\\W+"), QString::SkipEmptyParts);
         // searching for function key word
         if (firstSplit[0].toLower() == "function" ){
             // found the function header
             // set the name
             subProgramName = firstSplit[1];
             // now find the variable names

         for (int i = 2; i < firstSplit.size(); i++){

           // test for letter ?
              // assume a variable
             theVariableNames << firstSplit[i];

             NumberVariables++;  // test for max?
           }
              subFile.close();
              return;  // done with variables
          }
      }
     subFile.close();
    }
}

void HPDMzDataSubPage::createVariablesTable()
{
    QStringList labels;
    if (FormatNumber == 1){
    labels << " " << tr(" Variable") <<  " " << tr("   Low    ")
           << " " << tr("   Mid   ") << " " <<  tr("   High ") ;
    } else {
        labels << " " << tr(" Variable") <<  " " << tr("   Low    ")
               << " " <<  "  " << " " <<  tr("   High ") ;
    }
    variablesTable = new QTableWidget(1,8);
    variablesTable->horizontalHeader()->setDefaultSectionSize(45);
    variablesTable->setHorizontalHeaderLabels(labels);
    variablesTable->verticalHeader()->hide();
    variablesTable->setShowGrid(false);
}

void HPDMzDataSubPage::fillVariablesTable(){
    QDir dir(homeDir.absoluteFilePath(projectName));
    // file that contains the name of the result
    QFile aFile(dir.absoluteFilePath(oldDataFile));
    int dataStart=0;
    QString aLine;
    QString aLine1= "";
    QString aLine2 = "";
    QStringList aSplit;
    QStringList aLines;


    // display  variables and instructions
    QString Bound2;
    QString Bound1  = tr("ENTER Low Value");
    if (FormatNumber == 1){
      Bound2  = tr("ENTER Mid Value");
    } else {
        Bound2 = " ";
    }
    QString Bound3  = tr("ENTER High Value");
    QTableWidgetItem *dummyWidgetItem;
    QTableWidgetItem *theName;
    QTableWidgetItem *theXLow;
    QTableWidgetItem *theXMid;
    QTableWidgetItem *theXHigh;

    int currentRowCt = variablesTable->rowCount();
    for (int i = currentRowCt - 1; i >= 0; i--){
        variablesTable->removeRow(i);
    }

        // get the name of the file
    if (oldDataFile != "" && aFile.exists()){
        aFile.open(QIODevice::ReadOnly);

        QTextStream input(&aFile);
        aLines.clear();
        while (!input.atEnd()){
            aLines<< input.readLine();
        }

        aFile.close();
    }
        if(FormatNumber==1) {
            dataStart = 2;
        } else {
            dataStart = 1;
        }

        // name of the data file in

    for (int i = 0; i <  NumberVariables; i++){

        variablesTable->insertRow(i);
        dummyWidgetItem = new QTableWidgetItem("");
        dummyWidgetItem->setFlags(Qt::NoItemFlags);

        theName = new QTableWidgetItem(theVariableNames[i]);
        theName->setFlags(Qt::NoItemFlags);
        theName->setTextColor(Qt::black);
        theXLow = new QTableWidgetItem(Bound1);
        theXMid = new QTableWidgetItem(Bound2);
        theXHigh = new QTableWidgetItem(Bound3);
        variablesTable->setItem(i, 0, dummyWidgetItem);
        variablesTable->setItem(i, 1, theName);
        dummyWidgetItem = new QTableWidgetItem("");
        dummyWidgetItem->setFlags(Qt::NoItemFlags);
        variablesTable->setItem(i, 2, dummyWidgetItem);
        variablesTable->setItem(i, 3, theXLow);
        dummyWidgetItem = new QTableWidgetItem("");
        dummyWidgetItem->setFlags(Qt::NoItemFlags);
        variablesTable->setItem(i, 4, dummyWidgetItem);
        variablesTable->setItem(i, 5, theXMid);
        dummyWidgetItem = new QTableWidgetItem("");
        dummyWidgetItem->setFlags(Qt::NoItemFlags);
        variablesTable->setItem(i, 6, dummyWidgetItem);
        variablesTable->setItem(i, 7, theXHigh);

        // reset values if old project
        if (HPDMToolsPagePtr->getProjectState() == HPDMToolsPagePtr->testOldState() ){
            // read 2 lines if format 1, 1 line if format 2
            // get the name of the file
        if (oldDataFile != "" && aFile.exists()){

      
            // name of the data file in

            aSplit = aLines[i+dataStart].split(QRegExp("\\s+"),QString::SkipEmptyParts);
            if (aSplit.size()==3){
                variablesTable->item(i,3)->setText(aSplit[0]);
                variablesTable->item(i,5)->setText(aSplit[1]);
                variablesTable->item(i,7)->setText(aSplit[2]);
            }
             if (aSplit.size()==2){
                 variablesTable->item(i,3)->setText(aSplit[0]);
                 variablesTable->item(i,5)->setText(" ");
                 variablesTable->item(i,7)->setText(aSplit[1]);
             }
        }
        }
        variablesTable->item(i, 3)->setBackgroundColor( Qt::cyan );
            if (FormatNumber == 1){
        variablesTable->item(i, 5)->setBackgroundColor( Qt::cyan );
            }
        variablesTable->item(i, 7)->setBackgroundColor( Qt::cyan );
    }
    if (oldDataFile != "" && aFile.exists())
        aFile.close();
    variablesTable->resizeColumnsToContents ();
}

void HPDMzDataSubPage::defineLayout()
{
    QString theDefine;
    QString theOpt;
    QVBoxLayout *layout = new QVBoxLayout;

    QScreen *screen = QGuiApplication::primaryScreen();
    QRect theDisplayRect = screen->availableGeometry();
    int theDisplayHeight = theDisplayRect.height();
    int theDisplayWidth = theDisplayRect.width();

    int aHeight;
    int aWidth;

    aHeight = (80*theDisplayHeight)/100; //int(0.80*theDisplayHeight);
    aWidth  = (85*theDisplayWidth)/100; //int(0.85*theDisplayWidth);


    layout->addWidget(projectInfoTable , 1);
    layout->addWidget(variablesTable, 4);
    layout->addWidget(directionsTable, 2);
    layout->addWidget(projectsTable,2);
    setLayout(layout);

    theDefine = tr("<font color=red>DEFINE </font>");
    theOpt  = tr("<font color=black>the  Variable Information </font>");

    setTitle(theDefine+theOpt);
 //   setMinimumSize(100, 200);
  //  resize(1000, 800);
    setMinimumSize(aWidth,aHeight);
    resize(aWidth,aHeight);
}

bool HPDMzDataSubPage::validatePage ()
{
    QMessageBox msgBox;
    QString theInformation;
    // write the number of variables in the data file
//    if (   wizard()->button(QWizard::NextButton)->isChecked())
//        exit (0);
    resultFile  =   projectsTable->item(1, 4)->text();

    if (resultFile == nameEntryText){
        // user did not enter a file name
        QMessageBox::warning(this, "", "Please ENTER a valid Filename for the result!");
        return false;
    }

 //   QDir dir(homeDir.absoluteFilePath(projectName));
    QDir dir(homeDir.absoluteFilePath("MF/zDataFiles"));

    QFile dataFile(dir.absoluteFilePath(resultFile));

    if (dataFile.exists()) dataFile.remove();

     writeSingleLineFile(resultFile,  "   " + QString::number(NumberVariables), projectName);
     writeSingleLineFile(zDataNameFile, resultFile, projectName);

     if (FormatNumber == 1) writeLevels(resultFile);  // levels written for format 1
     if (!writeHighsEtc()){return false;}
     generateASub();
     if (compileAndLink() != 0){return false;}

     executeMain();
     // display message that file was generated and return to page
     QString aName = QDir::homePath() + "/MF/zDataFiles/" + resultFile;
     QString bName = QDir::homePath() + "/"+ projectName +"/"+ resultFile;
     // copy the result file to the MF/zDataFiles directory
     QFile aFile(aName);
  //   QFile bFile(QDir::homePath() + "/"+ projectName +"/"+ resultFile);

     if (aFile.exists()) aFile.remove();
     QFile::copy(bName, aName);
      theInformation = tr("  The " ) + resultFile +
                  tr(" is now in your MF/zDataFiles directory.");
           msgBox.setIcon(QMessageBox::Information);

           msgBox.setText(theInformation);
           msgBox.setStandardButtons(QMessageBox::Ok);
           msgBox.setDefaultButton(QMessageBox::Ok);
           msgBox.exec();

         //  exit(0);

      //     setFinalPage(true);

         //  wizard()->button(QWizard::BackButton)->hide();
         //  wizard()->button(QWizard::CancelButton)->hide();
         //  wizard()->button(QWizard::NextButton)->hide();

     return true;
}

bool HPDMzDataSubPage::writeHighsEtc (){
    QStringList xlow, xmid, xhigh;

    QString aLow, aMid, aHigh;
    QString aValue;
  //  QString errorText;
    bool result;
    bool lowOk, midOk, highOk;
    bool parameterCheck;
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile varFile(dir.absoluteFilePath(resultFile));
    QTextStream output(&varFile);
    QString aLine;
    lowOk  = false;
    midOk  = false;
    highOk = false;
    result = true;
    parameterCheck = true;
    if (varFile.open(QIODevice::Append)){
        output << "\n";
    for( int i = 0; i < NumberVariables; i++){
        aLow  = variablesTable->item(i, 3)->text();
        aMid  = variablesTable->item(i, 5)->text();
        aHigh = variablesTable->item(i, 7)->text();
        aValue.setNum(aLow.toFloat(&lowOk),'f',6);
        xlow  << aValue;
        x[i][0] = aLow.toDouble(&lowOk);
        parameterCheck = parameterCheck && lowOk;

        aValue.setNum(aHigh.toFloat(&highOk),'f',6);
        xhigh << aValue;
        aHigh.toDouble(&highOk);
        parameterCheck = parameterCheck && highOk;

        if (FormatNumber == 1){
        aMid = variablesTable->item(i, 5)->text();
        if (aMid.startsWith("ENTER") || aMid == "" || aMid == " "){
            aLine = xlow[i] + "            " +
                    xhigh[i] ;
            xmid << "";
            x[i][1] = aHigh.toDouble(&highOk);
            parameterCheck = parameterCheck && highOk;

        } else {
            aValue.setNum(aMid.toFloat(&midOk),'f',6);
            xmid << aValue;
            if (lowOk && midOk  && highOk){
                aLine = xlow[i] + "  " + xmid[i] + "  " +
                    xhigh[i] ;
            }
            x[i][1] = aMid.toDouble(&midOk);
            parameterCheck = parameterCheck && midOk;

            x[i][2] = aHigh.toDouble(&highOk);
            parameterCheck = parameterCheck && highOk;
        }
        }
        if (FormatNumber == 2){
            x[i][2] = aHigh.toDouble(&highOk);
            x[i][1] = (aLow.toDouble(&lowOk) + aHigh.toDouble(&highOk))/ 2.0;
            parameterCheck = parameterCheck && highOk && lowOk;
            aValue.setNum(x[i][1], 'f', 6);
            xmid << aValue;
            if (lowOk && midOk  && highOk){
                aLine = xlow[i] + "  " + xmid[i] + "  " + xhigh[i];
            }
        }
        output << "  " + aLine + "\n";
        if (!parameterCheck){

           QMessageBox::warning(this, "", tr("Specified values for the Variable ") +
                                         variablesTable->item(i, 1)->text() + " are not valid. Please correct!");
           return false;
        }
        }

    varFile.close();
    }
    return result;  // need to add error detection
}

void HPDMzDataSubPage::createProjectsTable(){
     projectsTable = new QTableWidget(2,5);  // projectsTable has 2 rows and 5 columns
     projectsTable->setSelectionBehavior(QAbstractItemView::SelectItems);
     projectsTable->horizontalHeader()->hide();
     projectsTable->verticalHeader()->hide();
     projectsTable->setShowGrid(false);
}

 void HPDMzDataSubPage::fillzDataNameField(){
    QTableWidgetItem *dummyWidgetItem;
 //   QTableWidgetItem *aLabel;
 //   QTableWidgetItem *theName;

    QColor color( Qt::cyan );

 //   aLabel = new QTableWidgetItem(QString(tr("                      The Output zDatafile Name:   ")));

//    aLabel->setFlags(Qt::NoItemFlags);
//    aLabel->setTextColor(Qt::black);

 //   theName = new QTableWidgetItem(nameEntryText);

 //   theName->setBackgroundColor( color );

    for (int i = 0; i <= 4; i++){
        for (int j= 0; j <= 1; j++){
          dummyWidgetItem = new QTableWidgetItem("");
          dummyWidgetItem->setFlags(Qt::NoItemFlags);
          projectsTable->setItem(j, i, dummyWidgetItem);
        }
    }

    projectsTable->item(1, 3)->setText(tr("                      The Output zDatafile Name:   "));
    projectsTable->item(1, 3)->setTextColor(Qt::black);

    projectsTable->item(1, 4)->setText(nameEntryText);
    projectsTable->item(1, 4)->setTextColor(Qt::black);
    projectsTable->item(1, 4)->setBackgroundColor( color );
    projectsTable->item(1, 4)->setFlags(Qt::ItemIsEnabled | Qt::ItemIsSelectable | Qt::ItemIsEditable );

     // reset with old data if old project
    if (HPDMToolsPagePtr->getProjectState() == HPDMToolsPagePtr->testOldState() ){
       oldDataFile = getOldDataFileName();
       projectsTable->item(1, 4)->setText(oldDataFile);
    }
    projectsTable->resizeColumnsToContents();
 }

void HPDMzDataSubPage:: createDirections(){

    aDirection = new QTextEdit();
    aDirection->setFrameStyle(QFrame::NoFrame);
    aDirection->setLineWrapMode (QTextEdit::NoWrap);
    directionsTable = new QTableWidget(2,2);  // directionsTable has 2 rows and 2 columns

    directionsTable->horizontalHeader()->hide();
    directionsTable->verticalHeader()->hide();
    directionsTable->setShowGrid(false);
}

void HPDMzDataSubPage::fillDirections(){
    QTableWidgetItem *dummyWidgetItem;
     dummyWidgetItem = new QTableWidgetItem("");
     if (FormatNumber == 1) {
         aDirection->setHtml(QString(tr("          <font color=red>         (If 2 levels, enter as <b>Low</b> and <b>High</b>.)</font>")));
     }

  //   dummyWidgetItem = new QTableWidgetItem("");
   dummyWidgetItem->setFlags(Qt::NoItemFlags);
   directionsTable->setItem(0,0,dummyWidgetItem);
   dummyWidgetItem = new QTableWidgetItem("");
   dummyWidgetItem->setFlags(Qt::NoItemFlags);
   directionsTable->setItem(0,1,dummyWidgetItem);
   dummyWidgetItem = new QTableWidgetItem("");
   dummyWidgetItem->setFlags(Qt::NoItemFlags);
   directionsTable->setItem(1,0,dummyWidgetItem);
   aDirection->setTextInteractionFlags(Qt::NoTextInteraction);
   directionsTable->setCellWidget(1, 1, aDirection);
   directionsTable->setRowHeight(0,50);
   directionsTable->setRowHeight(1,90);
   directionsTable->setColumnWidth(0, 300);
   directionsTable->setColumnWidth(1, 300);
}

void  HPDMzDataSubPage::writeSingleLineFile(QString fileName, QString theData, QString project){
    bool opensOK;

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

void  HPDMzDataSubPage:: writeLevels(QString fileName){
    // write to the file in MF/zDataFiles
    QDir dir(homeDir.absoluteFilePath(projectName));
 //   QDir dir(homeDir.absoluteFilePath("MF/zDataFiles"));
    QFile aFile(dir.absoluteFilePath(fileName));

    aFile.open(QIODevice::Append);
    QTextStream output(&aFile);
    output << "\n  ";
    for (int i =0; i < NumberVariables; i++){
        // prepare the level number
        // the levels are 2 or 3
        // when 2, the mid value starts with "ENTER"
        if (variablesTable->item(i, 5)->text().startsWith("ENTER") ){
            levels << " 2 ";
        } else {
            levels << " 3 ";
        }
        output << levels[i];
    }
    aFile.close();
 }

void  HPDMzDataSubPage::generateASub(){
    QString header = " float ";
    QString body   = " float aSub(float X[]){ \n";
    QString theName = subProgramName;

    // new name is old name plus '_'

    theName = theName + "_";

    header = header + theName + "(";

    body = body + " return " + theName  + "(";

    for (int i=0; i < NumberVariables; i++){
        header = header + "float *";
        body   = body + "&X[" + QString::number(i) + "]";
        if (NumberVariables > i + 1){
            // add comma betwen names
            header = header + ", ";
            body = body + ",";
        }
    }
    header = header + "); \n";
    body = body + "); \n }";
    // write the file to compile
    writeSingleLineFile("aSub.c", header + body, projectName);
}

int  HPDMzDataSubPage::compileAndLink(){
    int len;

    QString aFileName = subProgramName + ".o";

    QString mainName = theCompiledTools + "theMain.o";


//    QString prog = "gcc -o theMain.exe :/HPDM/theMain.c aSub.c " + aFileName;
    QString prog = "gcc -o theMain.exe " + mainName + "  aSub.c " + aFileName;
    // compile the subprogram function file

    len = executeProg(prog);
    if (len != 0){
        // display error, and return to page
        QString theErrors;
        QFile inputFile("errorfile.txt");
        QMessageBox msgBox;
        inputFile.open(QIODevice::ReadOnly);

        QTextStream in(&inputFile);
        theErrors = tr(" The following syntax error was found: \n") +
                in.readAll();

        msgBox.setIcon(QMessageBox::Critical);

        msgBox.setText(theErrors);
        msgBox.setStandardButtons(QMessageBox::Ok);
        msgBox.setDefaultButton(QMessageBox::Ok);
        msgBox.exec();
        // display error, and return to page
    }
    // remove the generated c file
 //   removeFile("aSub.c");
    return len;
}

void  HPDMzDataSubPage::executeMain(){

    int totalNumZs  = 1;
    int divisor     = 1;
    int q = 1;
    int k = 0;
    int indices[20];

    QStringList p;

    int len;
    int pair;

    QString prog;

    // compile the subprogram function file
    QString aName = homeDir.absoluteFilePath(projectName);
    QDir::setCurrent(aName);

    for (int j = 0; j < NumberVariables; j++){

        if (FormatNumber == 2){
             totalNumZs = 1 + 2 * NumberVariables;
        }
        if (FormatNumber == 1) {
            totalNumZs = totalNumZs * levels[j].toInt();
        }
    }

    pair = 0;
    for (int i = 0; i < totalNumZs; i++){

        if (FormatNumber == 2){
            // reset the indices to the midpoint
            for (int j = 0; j < NumberVariables; j++){
                  indices [j] = 1;  // indicating midpoint value
            }
            for (int j = 0; j < NumberVariables; j++){

                  if ( i != 0){
                // other than the first line, output pairs with the low and high
                // values for  the pair variable
                      pair = (i-1)/2;
                      if ( i % 2 == 1){
                          // odd lines, pair variable at low
                          indices[pair] = 0;
                      }else {
                          // even lines, pair variable at high
                          indices[pair] = 2;
                      }
              }
          }
        }
        if (FormatNumber == 1){
        divisor = 1;
        for (int j = 0; j < NumberVariables; j++){
            q = i/divisor;
            indices [j] = q % levels[j].toInt();
            divisor = divisor * levels[j].toInt();
        }
        }
        p.clear();
        for (int j = 0; j < NumberVariables; j++){
            k = indices[j];
            p<< QString::number(x[j][k]);
        }
        // call the subprogram
        prog = "./theMain.exe ";
        for (int j = 0; j < NumberVariables; j++){
            prog = prog + p[j] + " ";
        }
        prog = prog + resultFile;
        // try to use as one line command
        len = executeProg(prog);

        len++; // for compiler -- should change to have error check
   }
}

void  HPDMzDataSubPage::getOldFormatNumber(){
    bool opensOK;
    QString aLine;
    QStringList aSplit;
    // write to the file in the project
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile aFile(dir.absoluteFilePath(theOptDataFile));

    opensOK = aFile.open(QIODevice::ReadOnly);

    if (opensOK){
       QTextStream input(&aFile);
       aLine = input.readLine();
       aSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
       FormatNumber = aSplit[0].toInt();
     }
     aFile.close();
}

void  HPDMzDataSubPage::getOldSubprogram(){
    bool opensOK;
    QString aLine;
    QStringList aSplit;

    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile aFile(dir.absoluteFilePath(subProgramFile));

    opensOK = aFile.open(QIODevice::ReadOnly);

    if (opensOK){
       QTextStream input(&aFile);
       aLine = input.readLine();
       aSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
       subProgramNameFile = aSplit[0];
     }
     aFile.close();
}

QString  HPDMzDataSubPage::getOldDataFileName(){
    bool opensOK;
    QString theDataFileName;
    QString aLine;
    QStringList aSplit;
    // read from the file in the project
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile aFile(dir.absoluteFilePath(zDataNameFile));

    opensOK = aFile.open(QIODevice::ReadOnly);

    if (opensOK){
       QTextStream input(&aFile);
       aLine = input.readLine();
       aSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
       theDataFileName = aSplit[0];
     }
     aFile.close();
     return theDataFileName;
}

void HPDMzDataSubPage::removeFile(QString fileName){
    // remove file in project directory

    QDir dir(homeDir.absoluteFilePath(projectName));

    QFile aFile(dir.absoluteFilePath(fileName));

    if (aFile.exists()) aFile.remove();
 }
int   HPDMzDataSubPage::executeProg(QString theProg) {  // to execute a Fortran program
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

      aCommand =  "#! /bin/tcsh ";
      aLine = aCommand + "\n";
      output<< aLine;

      aLine = cdCmd + "\n";
      output << aLine;

      aLine = theProg + "\n";
      output << aLine;

      scriptFile.close();
    }
    aCommand = "/bin/chmod 777 tempscript.sh";
    ba = aCommand.toLatin1();
    str = ba.data();

    sprintf(command, "%s", str);
    len = system(command); // for chmod

    aCommand = aName +"/tempscript.sh";
    ba = aCommand.toLatin1();
    str = ba.data();

    sprintf(command, "%s", str);
    len = system(command); //for execution
// should do error check

    return len;
}
