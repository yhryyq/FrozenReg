// copyright 2019 Variability Associates
#include "VariabilityWizard.h"
#include "HPDM/HPDMOldProject.h"
#include "HPDM/HPDMToolsPage.h"
#include "HPDM/HPDMPlotsPage.h"

#include <QRegExp>
#include <QSyntaxHighlighter>
#include <QAbstractItemView>
#include <QPrinter>
#include <QPrintDialog>
extern HPDMOldProject *HPDMOldProjectPtr;
extern HPDMToolsPage * HPDMToolsPagePtr;
extern HPDMPlotsPage * HPDMPlotsPagePtr;

HPDMPlotsPage::HPDMPlotsPage(QWidget *parent)
    : QWizardPage(parent)
{
    theCumPlotFile    = "outcum.jpeg";
    theDenPlotFile    = "outden.jpeg";
    theDenFile        = "R000.den";
    theDatFile        = "life.plt";
    choiceFile        = "choice.dat";
    denNameFile       = "denName.dat";
    datNameFile       = "datName.dat";
    numbersFile       = "ff.dat";
    densityFiles      = "DEN";

    createProjectInfoTable();
    createPlotsArea();
    defineLayout();
}

void HPDMPlotsPage::defineLayout(){
    QVBoxLayout *layout = new QVBoxLayout;
    QScreen *screen = QGuiApplication::primaryScreen();
    QRect theDisplayRect = screen->availableGeometry();
    int theDisplayHeight = theDisplayRect.height();
    int theDisplayWidth = theDisplayRect.width();

    int aHeight;
    int aWidth;

    aHeight = (80*theDisplayHeight)/100; //int(0.80*theDisplayHeight);
    aWidth  = (85*theDisplayWidth)/100; //int(0.85*theDisplayWidth);

    layout->addWidget(projectInfoTable, 2);
    layout->addWidget(plotsTable, 5);
    setLayout(layout);
    setTitle(tr("Results Page"));
    setMinimumSize(aWidth,aHeight);
    resize(aWidth,aHeight);
}

void HPDMPlotsPage::initializePage(){
    QString  projectType;
    int anIndex;
    filesOK = false;  // just so only one check
    homeDir = QDir::homePath();
    if (HPDMToolsPagePtr->getProjectState() == HPDMToolsPagePtr->testNewState() ||
        HPDMToolsPagePtr->getProjectState() == HPDMToolsPagePtr->testrerunState()){
        projectName = HPDMToolsPagePtr->getProjectName();
        theChoice   = HPDMToolsPagePtr->getTheChoice();
        DatafileName = HPDMToolsPagePtr->getDatafileName();
        formula      = HPDMToolsPagePtr->getTheFormula();
        coeffs       = HPDMToolsPagePtr->getTheCoeffString();
        anIndex = DatafileName.indexOf('.');
        DatafilePrefix = DatafileName;
        DatafilePrefix.chop(DatafileName.length() - anIndex);
    }
    if (HPDMToolsPagePtr->getProjectState() == HPDMToolsPagePtr->testOldState() ){
        projectName = HPDMOldProjectPtr->getProjectName();
        getOldChoice();
        getOldDenName();
        getOldDatName();;
        DatafilePrefix = DatafileName;

        getOldFormula();

        theSavedDenFile = DenName + ".den";
        theSavedDatFile = DenName + ".dat";
        testTxtFileName = DenName + ".txt";
    }
    denFileName  = new QTableWidgetItem(projectName);

    projectDir = homeDir.absoluteFilePath(projectName);

    denDir = homeDir.absoluteFilePath(densityFiles);
    projectType = HPDMToolsPagePtr->getToolName() ;

    anIndex = DatafileName.indexOf('.');
    DatafilePrefix = DatafileName;
    DatafilePrefix.chop(DatafileName.length() - anIndex);

    denFileName->setTextColor(Qt::red);
    denFileName->setBackgroundColor(Qt::cyan);
    fillProjectInfoTable();

    projectInfoTable->setItem(1,6,denFileName);

    someSpace = new QTableWidgetItem("     ");
    someSpace->setFlags(Qt::NoItemFlags);
    // add some spaces before column 6
    projectInfoTable->setItem(0,5, someSpace);

    copyInfo1= new QTableWidgetItem(tr("If desired, alter the default PS Fit Name below:"));  // row 0, col 6
    copyInfo1->setFlags(Qt::NoItemFlags);
    copyInfo1->setTextColor(Qt::black);
    QTableWidgetItem *ToolSelected   = new QTableWidgetItem(tr("Tool You Selected: "));  // row 0, col 1
    ToolSelected->setFlags(Qt::NoItemFlags);
    ToolSelected->setTextColor(Qt::black);
    QTableWidgetItem *aToolItem      = new QTableWidgetItem(projectType);                // row 0, col 2
    aToolItem->setTextColor(Qt::red);
    aToolItem->setFlags(Qt::NoItemFlags);
    projectInfoTable->setItem(1,6,  denFileName);

    projectInfoTable->setItem(0,6, copyInfo1);

       // row 1, col 1
    projectInfoTable->item(1,6)->setBackgroundColor(Qt::cyan);

    QTableWidgetItem *dataFileNameItem = nullptr;
    QTableWidgetItem *aDatafileName = nullptr;
    theHeader = new QTextEdit();
    theHeader->setTextInteractionFlags(Qt::NoTextInteraction);
    plotsTable->setCellWidget(0,0, theHeader);

    if (HPDMToolsPagePtr->getProjectState() == HPDMToolsPagePtr->testNewState() ||
        HPDMToolsPagePtr->getProjectState() == HPDMToolsPagePtr->testrerunState()){

    if (theChoice == 4 && (DatafileName == "")){
      dataFileNameItem = new QTableWidgetItem(tr("from entered values  "));   // row 0, col 3
      dataFileNameItem->setFlags(Qt::NoItemFlags);
      dataFileNameItem->setTextColor(Qt::black);

      aDatafileName = new QTableWidgetItem(" ");
      aDatafileName->setFlags(Qt::NoItemFlags);
      aDatafileName->setTextColor(Qt::black);

    } else {
      dataFileNameItem = new QTableWidgetItem(tr("Datafile used:  "));
      dataFileNameItem->setFlags(Qt::NoItemFlags);
      dataFileNameItem->setTextColor(Qt::black);
      aDatafileName = new QTableWidgetItem(DatafileName); // row 0, col 4
      aDatafileName->setFlags(Qt::NoItemFlags);
      aDatafileName->setTextColor(Qt::red);
    }
}
    if (HPDMToolsPagePtr->getProjectState() == HPDMToolsPagePtr->testOldState() ){
        dataFileNameItem = new QTableWidgetItem(tr("Datafile used:  "));
        dataFileNameItem->setFlags(Qt::NoItemFlags);
        dataFileNameItem->setTextColor(Qt::black);

        aDatafileName = new QTableWidgetItem(DatafileName); // row 0, col 4
        aDatafileName->setFlags(Qt::NoItemFlags);
        aDatafileName->setTextColor(Qt::red);
        projectInfoTable->item(0,6)->setText(" ");
        projectInfoTable->item(1,6)->setText(" ");
        projectInfoTable->item(1,6)->setBackgroundColor(Qt::white);
    }
    projectInfoTable->setItem(0, 1, ToolSelected);
    projectInfoTable->setItem(0, 2, aToolItem);
    projectInfoTable->setItem(0, 3, dataFileNameItem);
    projectInfoTable->setItem(0, 4, aDatafileName);

    projectInfoTable->resizeColumnsToContents();
    wizard()->setOption(QWizard::HaveCustomButton1,true);

    wizard()->setButtonText(QWizard::CustomButton1,"Print Report");
 //   wizard()->setButtonText(QWizard::CustomButton2,"View Report");

    QList<QWizard::WizardButton> buttonlayout;
    buttonlayout << QWizard::Stretch  << QWizard::CustomButton1 <<
                 // no longer Next   QWizard::NextButton <<
                // no longer View Report   QWizard::CustomButton2 << QWizard::NextButton <<
                    QWizard::CancelButton ;
    wizard()->setButtonLayout(buttonlayout);
    setButtonText(QWizard::CancelButton, "Exit");

    connect(wizard(), SIGNAL(customButtonClicked ( int )), this, SLOT (printSelected(int)) );

    displayPlots();
    printSelected(7);  // to fill  like old View Report

}

// stay on same page
int HPDMPlotsPage::nextId() const
{
    return VariabilityWizard::HPD_M_Plots_Page;
}

void HPDMPlotsPage::createProjectInfoTable()
{
     projectInfoTable = new QTableWidget(2,8);
     projectInfoTable->horizontalHeader()->setDefaultSectionSize(90);
     projectInfoTable->horizontalHeader()->hide();
     projectInfoTable->verticalHeader()->hide();
     projectInfoTable->setShowGrid(false);
     projectInfoTable->setMaximumHeight(100);
}

void HPDMPlotsPage::fillProjectInfoTable(){
    QTableWidgetItem *dummyWidgetItem;
    QString projectType = HPDMToolsPagePtr->getToolName() ;

    QTableWidgetItem *ToolSelected   = new QTableWidgetItem(tr("Tool You Selected: "));
    QTableWidgetItem *aToolItem      = new QTableWidgetItem(projectType);
    QTableWidgetItem *ProjectName    = new QTableWidgetItem(tr("Project Name: "));
    QTableWidgetItem *aProjectName;

    aProjectName   = new QTableWidgetItem(projectName);

    aToolItem->setTextColor(Qt::red);
    aProjectName->setTextColor(Qt::red);

    for (int i = 0; i <= 8; i++){
        for (int j= 0; j <= 2; j++){
          dummyWidgetItem = new QTableWidgetItem("");
          dummyWidgetItem->setFlags(Qt::NoItemFlags);
          projectInfoTable->setItem(j, i, dummyWidgetItem);
        }
    }

    ToolSelected->setFlags(Qt::NoItemFlags);
    ToolSelected->setTextColor(Qt::black);
    projectInfoTable->setItem(0,1, ToolSelected);

    aToolItem->setFlags(Qt::NoItemFlags);
    projectInfoTable->setItem(0,2, aToolItem);

    ProjectName->setFlags(Qt::NoItemFlags);
    ProjectName->setTextColor(Qt::black);
    projectInfoTable->setItem(1,1, ProjectName);

    aProjectName->setFlags(Qt::NoItemFlags);
    projectInfoTable->setItem(1,2, aProjectName);

    projectInfoTable->resizeColumnsToContents();
}

void HPDMPlotsPage::createPlotsArea()
{
    plotsTable = new QTableWidget(3,1);
    anImage = new QLabel();
    anotherImage = new QLabel();

    anImage->setBackgroundRole(QPalette::Base);
    anImage->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);
    anImage->setScaledContents(true);

    anotherImage->setBackgroundRole(QPalette::Base);
    anotherImage->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);
    anotherImage->setScaledContents(true);

    plotsTable->horizontalHeader()->setDefaultSectionSize(90);
    plotsTable->horizontalHeader()->hide();
    plotsTable->verticalHeader()->hide();
    plotsTable->setCellWidget(1,0, anImage);
    plotsTable->setCellWidget(2,0, anotherImage);
    plotsTable->setShowGrid(false);
    plotsTable->setVerticalScrollMode(QAbstractItemView::ScrollPerPixel);
}

void HPDMPlotsPage::displayPlots()
{
  // plots in outcum.jpeg and outden.jpeg

    double scaleFactor;

    QFont font("Monospace");
    font.setStyleHint(QFont::TypeWriter);

    QFile aFile(projectDir.absoluteFilePath(theDenPlotFile ));
    QFile bFile(projectDir.absoluteFilePath(theCumPlotFile));

    if (aFile.exists()){  // display the density plot
        // set the information to save the file
        setTitle ("Results Page");

        QString fileName = projectDir.absoluteFilePath(theDenPlotFile);
        QImage image(fileName);
        if (image.isNull()) {
             QMessageBox::information(this, tr("Image Viewer"),
                                            tr("Cannot load %1.").arg(fileName));
             return;
        }
        anImage->setPixmap(QPixmap::fromImage(image));
        scaleFactor = 1.0;

        anImage->adjustSize();
        anImage->resize(scaleFactor * anImage->pixmap()->size());

        plotsTable->resizeColumnsToContents();
        plotsTable->resizeRowsToContents();
    } else {
        setTitle ("Results Page");
        projectInfoTable->item(1,6)->setText(" ");
        projectInfoTable->item(0,6)->setText(" ");
        projectInfoTable->item(1,6)->setText(" ");
        projectInfoTable->item(1,6)->setBackgroundColor(Qt::white);
        anImage->clear();
        plotsTable->resizeColumnsToContents();
        plotsTable->resizeRowsToContents();
    }

    if (bFile.exists()){  // display the cum file

        QString fileName = projectDir.absoluteFilePath(theCumPlotFile);
        QImage image(fileName);
        if (image.isNull()) {
            QMessageBox::information(this, tr("Image Viewer"),
                                           tr("Cannot load %1.").arg(fileName));
            return;
        }
        anotherImage->setPixmap(QPixmap::fromImage(image));
        //    scaleFactor = 1.0;
        scaleFactor = 0.5;

        anotherImage->resize(scaleFactor * anotherImage->pixmap()->size());

        anotherImage->adjustSize();

       plotsTable->resizeColumnsToContents();
       plotsTable->resizeRowsToContents();
     }
  }

bool HPDMPlotsPage::validatePage(){

    return true;  // for next page
}

// saves the generated dat file in the DAT directory with a new name
// it is life.plt that is saved
bool HPDMPlotsPage::saveDatFile(const QString &fileName)
{
    QFile datFile(projectDir.absoluteFilePath(theDatFile));
    QString theFile = QDir::homePath() + "/DAT/" + fileName;
    QFile savedFile(theFile);
    bool result;
    // test a file does not exist with that name
    result = savedFile.exists();
    if (savedFile.exists()){
        savedFile.remove();
    }
    // save file in DAT directory

    result =  datFile.copy(theFile);

    theSavedDatFile = fileName;
    return result;
}

// saves the density file in the DEN directory with a new name
//  it is R000.den that is saved

bool HPDMPlotsPage::saveDenFile(const QString &fileName)
{
    QFile denFile(projectDir.absoluteFilePath(theDenFile));
    QString theFile = QDir::homePath() + "/DEN/" + fileName;
    QFile savedFile(theFile);
    bool result;
    // test a file does not exist with that name
    result = savedFile.exists();
    if (savedFile.exists()){
        savedFile.remove();
          // error out to stay on page, changed to check before saving
        //user needs to enter a different name
      //  QMessageBox::warning(this, "", "There is already a saved density file with this name. Please enter another name !");

      //  return false;
    }
    // save file in DEN directory

       result =  denFile.copy(theFile);

 //   writeSavedFile(fileName);
    theSavedDenFile = fileName;

    return result;
}

void HPDMPlotsPage::printHeader(QPrinter * thePrinter){

    prepareHeader();

    thePrinter->setOrientation(QPrinter::Portrait);
    thePrinter->setPageMargins(1.0,1.0,0.5,0.5,QPrinter::Inch);

    theHeader->print(thePrinter);
}

void HPDMPlotsPage::printSelected(int anIndex){
    QPrinter thePrinter;
   // QMessageBox msgBox;

    if (anIndex == 6  || anIndex == 7){
        generatedName(1,6);
   }
    if (anIndex == 6 || anIndex == 7 ){
        // display header in row 0 of plots table
        prepareHeader();
        //    plotsTable->setCellWidget(0,0, theHeader);
        plotsTable->resizeColumnsToContents();
        plotsTable->resizeRowsToContents();
        plotsTable->resizeRowToContents(0);
    }

    if (anIndex == 6){
        // print dialog
        QPrintDialog *dialog = new QPrintDialog(&thePrinter, HPDMPlotsPagePtr);
        dialog->setWindowTitle(tr("Print Report"));

        if (dialog->exec() == QDialog::Accepted){
              printHeader(&thePrinter);
              printBoth(&thePrinter);
        }
    }
}

void HPDMPlotsPage::generatedName( int row, int col){
     QString filePrefix;
      if (HPDMToolsPagePtr->getProjectState() == HPDMToolsPagePtr->testNewState() ||
          HPDMToolsPagePtr->getProjectState() == HPDMToolsPagePtr->testrerunState()){

      if (row == 1 && col == 6) {

             filePrefix= projectInfoTable->item(row,col)->text();
             testDenFileName = filePrefix + ".den";
             testDatFileName = filePrefix + ".dat";
             testTxtFileName = filePrefix + ".txt";

         if (checkFile()){

         // need to check file exists
             writeSingleLineFile(denNameFile, filePrefix, projectName);
             generateFiles();
         }
      } // end if on name field
   }// end if on new project
}

bool HPDMPlotsPage::checkFile(){

    int     ret;

    QMessageBox msgBox;

    QString theDenFile  = QDir::homePath() + "/DEN/" + testDenFileName;
    QString theDataFile = QDir::homePath() + "/DAT/" + testDatFileName;
    QString theTxtFile  = QDir::homePath() + "/DAT/" + testTxtFileName;
    QString theWarning;
    QFile denFile(theDenFile);
    QFile datFile(theDataFile);
    QFile txtFile(theTxtFile);

    if (filesOK) return true;  // to prevent multiple checks
    theWarning = "";
    if (denFile.exists()||txtFile.exists()|| datFile.exists() ){
        msgBox.setIcon(QMessageBox::Warning);
        if (denFile.exists())
            theWarning = theWarning + tr("A density file  exists in your DEN directory with that name, do you want to rename it?");
        if (txtFile.exists())
            theWarning = theWarning + tr("A formula file  exists in your DEN directory with that name, do you want to rename it?");
        if (datFile.exists())
            theWarning = theWarning + tr("A data file  exists in your DAT directory with that name, do you want to rename it?");
        msgBox.setText(theWarning);
        msgBox.setStandardButtons(QMessageBox::Yes|QMessageBox::No);
        msgBox.setDefaultButton(QMessageBox::Yes);
        ret = msgBox.exec();
        switch (ret) {
          case QMessageBox::Yes:
              // Yes was clicked
            denFileName->setText( projectName);
            return false;

          case QMessageBox::No:
              filesOK = true;
              return true;

          default:
              // should never be reached
             return false;

        }
    }
    filesOK = true;
    return true;
}

void HPDMPlotsPage::generateFiles(){
    generateFormulaFile();
    saveDenFile(testDenFileName);
    if (theChoice != 4)
     saveDatFile(testDatFileName);
}

void HPDMPlotsPage::generateFormulaFile(){

    QString theFormulaFileName = QDir::homePath() + "/FCN/" + testTxtFileName;
    QString aLine;

    QFile formulaFile(theFormulaFileName);

    if ( formulaFile.open(QIODevice::WriteOnly)){
     QTextStream output(&formulaFile);
     aLine = formula + "\n";
     output << aLine;
     aLine = coeffs;
     output << aLine;

     formulaFile.close();
    }
}

void HPDMPlotsPage::getZMinMax(){
        QFile denFile(projectDir.absoluteFilePath(theDenFile));
        QString aLine;
        QStringList nums;
        double zMinDouble;
        double zMaxDouble;
        if ( denFile.open(QIODevice::ReadOnly)){
         QTextStream input(&denFile);

         aLine = input.readLine();
         nums = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
         zMin = nums[1];
         zMax = nums[2];
         zMinDouble = zMin.toDouble();
         zMaxDouble = zMax.toDouble();
         zMin = QString::number(zMinDouble,'E',3);
         zMax = QString::number(zMaxDouble,'E',3);
         denFile.close();
        }
 }

void HPDMPlotsPage::getOldChoice(){
    bool opensOK;

    QString aLine;
    QStringList aSplit;
    // read from the file in the project
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile aFile(dir.absoluteFilePath(choiceFile));

    opensOK = aFile.open(QIODevice::ReadOnly);

    if (opensOK){
       QTextStream input(&aFile);
       aLine = input.readLine();
       aSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
       theChoice = aSplit[0].toInt();
     }
     aFile.close();
     return;
}

void HPDMPlotsPage::getOldDenName(){
    bool opensOK;
    QString aLine;

    // read from the file in the project
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile aFile(dir.absoluteFilePath(denNameFile));

    opensOK = aFile.open(QIODevice::ReadOnly);

    if (opensOK){
       QTextStream input(&aFile);
       aLine = input.readLine();
       DenName = aLine;
     }
     aFile.close();
     return;
}

void HPDMPlotsPage::getOldDatName(){
    bool opensOK;

    QString aLine;
    QStringList aSplit;
    // read from the file in the project
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile aFile(dir.absoluteFilePath(datNameFile));

    opensOK = aFile.open(QIODevice::ReadOnly);
    DatafileName = "";
    if (opensOK){
       QTextStream input(&aFile);
       aLine = input.readLine();
       aSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
       if (aLine.size()>0)
       DatafileName = aSplit[0];
     }
     aFile.close();
     return;
}

void HPDMPlotsPage::getOldFormula(){
    bool opensOK;

    QString aLine;

    QString FormulaFileName;
    // read from the file in the project
    QDir dir(homeDir.absoluteFilePath("FCN"));
    FormulaFileName = DatafilePrefix + ".txt";
    QFile aFile(dir.absoluteFilePath(FormulaFileName));

    opensOK = aFile.open(QIODevice::ReadOnly);

    if (opensOK){
       QTextStream input(&aFile);
       aLine = input.readLine();
       formula = aLine;
       aLine = input.readLine();
       coeffs = aLine;
     }
     aFile.close();
     return;
}

void  HPDMPlotsPage::writeSingleLineFile(QString fileName, QString theData, QString project){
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

QStringList  HPDMPlotsPage::getNumbers(){
    QFile numFile(projectDir.absoluteFilePath(numbersFile));
    QString aLine;
    QStringList nums;

    if ( numFile.open(QIODevice::ReadOnly)){
     QTextStream input(&numFile);

     aLine = input.readLine();
     nums = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);

     numFile.close();
    }
    return nums;
}

void HPDMPlotsPage::prepareHeader(){

    QString lines0, lines1, lines2, lines4, lines5, lines6, lines7;
    QString lines1a, lines1b, lines2a, lines2b, lines3a, lines3b;
    QString lines8, lines9;

    QString savedDenFile, savedDatFile;

    QStringList numbers;
    numbers = getNumbers();
    getZMinMax();

    lines2 = "<p align=\"left\" style=\" font-size:9pt;\">";
    if ((theChoice == 1) || (theChoice == 2) || (theChoice == 3) || (theChoice == 4)){
        lines0 = "                    ********************";
        lines0 = "<p> </p><p align=\"left\" style=\" font-size:9pt;\">" +
                  lines0 + "</p><p> </p>";
        if (theChoice == 1){
         lines1 =  tr("          INPUT Info:  Simulation/lab Data ");
        }
        if (theChoice == 2){
         lines1 =  tr("          INPUT Info:  Histogram Data with Evenly Spaced Intervals ");
        }
        if (theChoice == 3){
         lines1 =  tr("          INPUT Info:  Histogram Data with Unevenly Spaced Intervals ");
        }
        if (theChoice == 4){
         lines1 =  tr("          INPUT Info:  Statistics (Moments +) only ");
        }
        if (theChoice == 1  || theChoice == 2 || theChoice == 3 || (theChoice == 4 && DatafileName != ""  )) {

   //     if (theChoice == 1  || theChoice == 2 || theChoice == 3 || (theChoice == 4 && HPDMToolsPagePtr->getTheButton()  )) {
            lines2 = "<p align=\"left\" style=\" font-size:9pt;\">";
            lines2 = lines2 + "                       Filename:    " + DatafileName + "   </p>";
        } else {
            lines2 = "";
        }
        if (theChoice == 4)
        {
            lines1a = tr("          NOTE: Your FITTED density Distribution is stored in");
            lines1b = "                    Home/DEN/" + theSavedDenFile ;

            lines2a = tr("                The density Function is stored in  ");
            lines2b = "                    Home/FCN/" + testTxtFileName;

            lines3a = "";
            lines3b = "";
        } else {
            lines1a = tr("          NOTE: Your (evenly-spaced) Histogram is stored in");
            lines1b = "                    Home/DAT/" + theSavedDatFile ;

            lines2a = tr("          Your FITTED density Distribution is stored in");
            lines2b = "                    Home/DEN/" + theSavedDenFile ;

            lines3a = tr("           The density Function is stored in  ");
            lines3b = "                    Home/FCN/" + testTxtFileName;
        }
    }
        lines4 = tr("          OUTPUT aside from Info on Plot:");
        lines4 = "<p> </p><p align=\"left\" style=\" font-size:9pt;\">" +
                lines4 + "</p>";

        lines5 =  "                  mean = " + numbers[1] +
                         + "             sigma = " + numbers[8] ;

        lines5 = "<p align=\"left\" style=\" font-size:9pt;\">" +
                lines5 + "</p>";
        lines6 = "                  skewness = " + numbers[9] + "         kurtosis  = " + numbers[10]   ;

        lines6 = "<p align=\"left\" style=\" font-size:9pt;\">" +
                lines6 + "</p>";
        lines7 = ""; lines8 = ""; lines9 = "";

        lines7 =  "                  zmin = " + zMin
                    + "              zmax = " + zMax ;
        lines7 = "<p align=\"left\" style=\" font-size:9pt;\">" +
                    lines7 + "</p>";
        if (numbers.count() > 11){
            lines9 =  "                  beta1 = " + numbers[11] +
                        + "            (beta2 = kurtosis)" ;
            lines9 = "<p align=\"left\" style=\" font-size:9pt;\">" +
                        lines9 + "</p>";
        } else {
             lines9 = " ";
        }

                    /*

    QString p12 = tr("<p> </p><p align=\"center\" style=\" font-size:11pt; \">Date: ") + theDateInfo.toString("ddd MMMM d, yyyy hh:mm:ss</p><p> </p>");
    */
 //   QString p13  =  "<p align=\"left\" style=\" font-size:11pt;\">" + lines1 + "</p>";
 //           p13 = p13 + lines2 ;

    QString p12 = printToDate() + "<p> </p>";
    QString p13 = "<p align=\"left\" style=\" font-size:9pt;\">" + lines1 + "</p>";
            p13 = p13 + lines2 ;

    QString p14 = lines4;
    QString p15 = lines5;
    QString p16 = lines6;
    QString p17 = lines7;
    QString p18 = lines8;
    QString p19 = lines9;

    QString pend = "</body></html>";

    QString p1a, p2a, p3a;
    QString p1b, p2b, p3b;

    // display the notes
    p1a = "";
    p1b = "";
    p2a = "";
    p2b = "";
    p3a = "";
    p3b = "";
    QString denLocation;
    denLocation  = projectDir.absoluteFilePath(theDenFile);
    p1a = "<p> </p><p> </p><p align=\"left\" style=\" font-size:9pt;\">" + lines1a;
    p1b = "<br>"  + lines1b + "</p>";
    p2a = "<p align=\"left\" style=\" font-size:9pt;\">" + lines2a;
    p2b = "<br>"  + lines2b + "</p>";
    p3a = "<p align=\"left\" style=\" font-size:9pt;\">" + lines3a;
    p3b = "<br>"  + lines3b + "</p>";

    savedDenFile = theSavedDenFile;
    savedDatFile = theSavedDatFile;

    QString Total = p12+ p1a + p1b + p2a + p2b + p3a + p3b + lines0 + p13 + p14 + p15 +
            p16 + p17 + p18 + p19 + pend;

    theHeader->setText(Total);
}

QString HPDMPlotsPage::printToDate(){
    // Generate the HTML for the cover page down to the date

    QString aFileName = projectDir.absoluteFilePath(theDenFile);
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
    QString p12 = tr("<p align=\"center\" style=\" font-size:10pt; font-family:'Sans'; \">Date: ") +      theDateInfo.toString("ddd MMMM d, yyyy hh:mm:ss</p>");

    return (p1+p2+p3+p4+p5+p6+p10+p11a+p11+p12);
}

void HPDMPlotsPage::printBoth(QPrinter* thePrinter){
  //  printCum(thePrinter);
    printDensity(thePrinter);
    printCum(thePrinter);
}

void HPDMPlotsPage::printDensity(QPrinter* thePrinter){
    QString aName = thePrinter->printerName();

     unixPrint(thePrinter->printerName(), "outden.ps");

}

void HPDMPlotsPage::printCum(QPrinter* thePrinter){
    QString aName = thePrinter->printerName();

     unixPrint(thePrinter->printerName(), "outcum.ps");

}

void HPDMPlotsPage::unixPrint(QString aPrinterName, QString aName){
// print the file named in aName to the printer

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

    if (scriptFile.open(QIODevice::WriteOnly)){

      QTextStream output(&scriptFile);

      theCommand =  "#! /bin/tcsh ";
      aLine = theCommand + "\n";
      output<< aLine;

      aLine = cdCmd + "\n";
      output << aLine;

      aLine = "lp -o fit-to-page -d" + aPrinterName +" " + aName + "\n";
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

}
