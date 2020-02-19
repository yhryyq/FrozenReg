// copyright 2019 Variability Associates
#include <QtGui>
#include "VariabilityWizard.h"
#include "HPDOpt/HPDOptVariableSelect.h"
#include "HPDOpt/HPDOptOptionsPage.h"
#include "HPDOpt/HPDOptToolsPage.h"
//#include "HPDVA/HPDVAToolsPage.h"
#include "HPDVA/HPDVAOutputVariablesPage.h"

extern HPDOptOptionsPage *HPDOptOptionsPagePtr;
extern HPDOptToolsPage *HPDOptToolsPagePtr;
extern HPDOptVariableSelect *HPDOptVariableSelectPtr;
//extern HPDVAToolsPage *HPDVAToolsPagePtr;
extern HPDVAOutputVariablesPage *HPDVAOutputVariablesPagePtr;

HPDOptVariableSelect::HPDOptVariableSelect(QWidget *parent)
    : QWizardPage(parent)
{
    MaxNumberVariables = 20;

    NumberVariables = 0;

    GoodIntegrationNumbers << "29" <<  "29" <<  "29" << "29" << "25" << "23" <<  "17" <<  "13" <<  "9" ;
    VeryGoodIntegrationNumbers << "29" <<  "29" <<  "29" << "29" << "25" << "23" <<  "17" <<  "13" <<  "9" ;

    typeNames << tr("Normal")    << tr("Uniform") << tr("Exponential ")
              << tr("Datafile") << tr("Function");

    homeDir = QDir::homePath();

    theVariableFile       = "R000.top";
    theExeFile            = "R000.exe";
    theFortranFile        = "R000.f";
    theDesignVariableFile = "xv.dat";
    theDesignNosFile      = "wc.out";

    theOneRVFile          = "RV1.f";
    theMainFile           = "R000m.f";
    theTmpDataFile        = "tmp.dat";

    theCompiledTools  = QCoreApplication::applicationDirPath() + "/HPDOpt/Fortran/CompiledTools/Objects/";

    createProjectInfoTable();

    createMoreInfoTable();

    createVariablesTable();

    createNoiseVariablesTable();

    createButtonTable();

    defineLayout();
}

void  HPDOptVariableSelect::initializePage()
{
    projectName = HPDOptToolsPagePtr->getOptProjectName();
    TAVAProjectName = HPDOptOptionsPagePtr->getTAVAProjectName();

    fillProjectInfoTable();
    fillMoreInfoTable();
    getVariableInfo();

    fillVariablesTable();
    fillNoiseVariablesTable();
    fillButtonTable();
}

void  HPDOptVariableSelect::resetButtons(){
    // no back button has cancel button
    QList<QWizard::WizardButton> buttonlayout;
    buttonlayout << QWizard::Stretch  << QWizard::NextButton
                 << QWizard::CancelButton ;
    wizard()->setButtonLayout(buttonlayout);
 ////   setButtonText(QWizard::CancelButton, "Exit");
}

int HPDOptVariableSelect::nextId() const {
    HPDOptVariableSelectPtr->resetButtons();
    return VariabilityWizard::HPD_Opt_VariableDefinition_Page;
}

void HPDOptVariableSelect::createVariablesTable() {
    variablesTable = new QTableWidget(1,1);
    variablesTable->horizontalHeader()->setDefaultSectionSize(90);
    variablesTable->horizontalHeader()->hide();
    variablesTable->verticalHeader()->hide();
    variablesTable->setShowGrid(false);
    variablesTable->setMaximumHeight(40);
}

void HPDOptVariableSelect::createNoiseVariablesTable() {
    QStringList labels;

    labels << " " << tr("Noise Parameter") << tr("Type") << tr("Mean (or Xmin)") << tr("Sigma (or Xmax)");

    noiseVariablesTable = new QTableWidget(1,5);
    noiseVariablesTable->horizontalHeader()->setDefaultSectionSize(90);

    noiseVariablesTable->setHorizontalHeaderLabels(labels);
    noiseVariablesTable->verticalHeader()->hide();
    noiseVariablesTable->setShowGrid(false);
}

void HPDOptVariableSelect::defineLayout() {
    QString theSelect;
    QString theOpt;
    QVBoxLayout *layout  = new QVBoxLayout;
    QScreen *screen      = QGuiApplication::primaryScreen();
    QRect theDisplayRect = screen->availableGeometry();
    int theDisplayHeight = theDisplayRect.height();
    int theDisplayWidth  = theDisplayRect.width();

    int aHeight;
    int aWidth;

     aHeight = ( 80*theDisplayHeight )/100; //int(0.80*theDisplayHeight);
     aWidth  = ( 85*theDisplayWidth )/100; //int(0.85*theDisplayWidth);

    layout->addWidget( projectInfoTable , 1 );
    layout->addWidget( moreInfoTable , 1 );
    layout->addWidget( variablesTable, 1 );
    layout->addWidget( noiseVariablesTable, 20 );
    layout->addWidget( buttonTable, 5 );

    setLayout( layout );

    theSelect = tr( "<font color=red>SELECT </font>" );
    theOpt  = tr( "<font color=black>DESIGN VARIABLES for OPTIMIZATION </font>" );

    setTitle( theSelect + theOpt );
    setMinimumSize(aWidth,aHeight);
    resize(aWidth,aHeight);
}

void HPDOptVariableSelect::createProjectInfoTable() {
    projectInfoTable = new QTableWidget( 1, 6 );
    projectInfoTable->horizontalHeader()->hide();
    projectInfoTable->verticalHeader()->hide();
    projectInfoTable->setShowGrid(false);
    projectInfoTable->setMaximumHeight( 40 );
}

void HPDOptVariableSelect::fillProjectInfoTable() {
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

    OptToolsName = HPDOptToolsPagePtr->getOptToolsName();
    toolInfoDescription = QString(tr("Tool Selected:   ")) + Spaces + "<font color=red>" +
            OptToolsName + "</font>";

    projectInfoDescription = QString(tr("Project Name:")) + Spaces +
                             " <font color=red>" + projectName + "</font>";
    TAVAProjectInfoDescription = QString(tr("TAVA Project Name:  <font color=red>")) + Spaces + TAVAProjectName + "</font>";

    blanks = QString("    ");

    toolInfo= new QLabel(toolInfoDescription);
    toolInfo->setTextInteractionFlags(Qt::NoTextInteraction);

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

void HPDOptVariableSelect::createMoreInfoTable() {
    moreInfoTable = new QTableWidget(1,2);
    moreInfoTable->horizontalHeader()->hide();
    moreInfoTable->verticalHeader()->hide();
    moreInfoTable->setShowGrid(false);
    moreInfoTable->setMaximumHeight(40);
}

void HPDOptVariableSelect::fillMoreInfoTable() {
    QFont aFont;
    aFont.setItalic(true);
    QTableWidgetItem *dummyWidgetItem;

    QTableWidgetItem *projectDirectionItem;

    projectDirectionItem = new QTableWidgetItem;
    projectDirectionItem->setFlags(nullptr);  // clear all flags
    projectDirectionItem->setTextColor(Qt::red);
    projectDirectionItem->setFont(aFont);
    projectDirectionItem->setText(tr("IDENTIFY the Design Parameters from this TAVA project; AFTER EACH selection, that Parameter will DISAPPEAR from the list of Noise Parameters"));

    dummyWidgetItem = new QTableWidgetItem("");
    dummyWidgetItem->setFlags(Qt::NoItemFlags);

    moreInfoTable->setItem(0, 0, dummyWidgetItem);
    moreInfoTable->setItem(0, 1, projectDirectionItem);
    moreInfoTable->resizeColumnsToContents();
}

void HPDOptVariableSelect::createButtonTable() {
    QStringList labels;

    buttonTable = new QTableWidget(2,2);

    labels << " " << tr("CHOOSE Accuracy Option");
    buttonTable ->horizontalHeader()->setDefaultSectionSize(100);
    buttonTable ->setHorizontalHeaderLabels(labels);
    buttonTable ->horizontalHeaderItem(1)->setTextColor(Qt::red);
    buttonTable ->verticalHeader()->hide();
    buttonTable ->setShowGrid(false);
    buttonTable ->resizeColumnsToContents ();
    buttonTable ->setMaximumHeight(160);
}

void HPDOptVariableSelect::fillButtonTable() {
    VeryGoodRadioButton = new QRadioButton(tr("Very Good"));
    GoodRadioButton = new QRadioButton(tr("Good"));
    VeryGoodRadioButton->click();
    buttonTable->setCellWidget(0,1, VeryGoodRadioButton);
    buttonTable->setCellWidget(1,1, GoodRadioButton);
    VeryGoodRadioButton->setEnabled(false);
    GoodRadioButton->setEnabled(false);
}

void HPDOptVariableSelect::getVariableInfo() {
    // read the number from the file in the project
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile varFile(dir.absoluteFilePath(theVariableFile));
    if (varFile.open(QIODevice::ReadOnly))
    {
      QTextStream input(&varFile);
      QString aLine;
      QStringList firstSplit;

      theVariableNames.clear();
      theVariableTypes.clear();
      theVariableParameters1.clear();
      theVariableParameters2.clear();
      theVariableTypeInts.clear();
      checkBoxList.clear();

      while (!input.atEnd()){
         aLine = input.readLine();
         firstSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
         if (firstSplit.size() ==9 ){

             theVariableNames << firstSplit[2];
             theVariableTypeInts << firstSplit[4].toInt();
             theVariableTypes << typeNames[theVariableTypeInts.last() - 1];
             theVariableParameters1  << firstSplit[6];
             theVariableParameters2 << firstSplit[8];
             aCheckBox = new QCheckBox();
             checkBoxList <<  aCheckBox;
             NumberVariables++;
      }
     }
     varFile.close();
    }
}

void HPDOptVariableSelect::fillVariablesTable() {
    QTableWidgetItem *dummyWidgetItem;

    // display the random variables
    variablesTable->clearContents();
    variablesTable->setColumnCount(0);
    variablesTable->insertColumn(0);
    dummyWidgetItem = new QTableWidgetItem("");
    dummyWidgetItem->setFlags(Qt::NoItemFlags);
    variablesTable->setItem(0, 0, dummyWidgetItem);
    for (int i = 0; i <  NumberVariables; i++){

        variablesTable->insertColumn(i + 1);

        checkBoxList[i]->setText(theVariableNames[i]);
        variablesTable->setCellWidget(0, i+1, checkBoxList[i]);

        connect(checkBoxList[i], SIGNAL(stateChanged(int)),
                this, SLOT(designVariable(int)));
    }

    variablesTable->resizeColumnsToContents ();
}

void HPDOptVariableSelect::designVariable( int ) {

    fillNoiseVariablesTable();
}

void HPDOptVariableSelect::fillNoiseVariablesTable() {

    NumberNoiseVariables = 0;
    QTableWidgetItem *dummyWidgetItem;
    // display the noise variables

    QTableWidgetItem *theName;
    QTableWidgetItem *theXMin;
    QTableWidgetItem *theXMax;
    QTableWidgetItem *theType;

    noiseVariablesTable->clearContents();
    noiseVariablesTable->setRowCount(0);

    int j = 0;

    for (int i = 0; i < NumberVariables; i++){
        if (!checkBoxList[i]->isChecked()){

            noiseVariablesTable->insertRow(j);

            theName = new QTableWidgetItem(theVariableNames[i]);
            theName->setFlags(Qt::NoItemFlags);
            theName->setTextColor(Qt::black);
            theType = new QTableWidgetItem(theVariableTypes[i]);
            theType->setFlags(Qt::NoItemFlags);
            theType->setTextColor(Qt::black);
            theXMin = new QTableWidgetItem(theVariableParameters1[i]);
            theXMin->setFlags(Qt::NoItemFlags);
            theXMin->setTextColor(Qt::black);
            theXMax = new QTableWidgetItem(theVariableParameters2[i]);
            theXMax->setFlags(Qt::NoItemFlags);
            theXMax->setTextColor(Qt::black);

            dummyWidgetItem = new QTableWidgetItem("");
            dummyWidgetItem->setFlags(Qt::NoItemFlags);

            noiseVariablesTable->setItem(j, 0, dummyWidgetItem);
            noiseVariablesTable->setItem(j, 1, theName);
            noiseVariablesTable->setItem(j, 2, theType);
            noiseVariablesTable->setItem(j, 3, theXMin);
            noiseVariablesTable->setItem(j, 4, theXMax);
            j++;
        }
    }

    for (int i = 0; i < noiseVariablesTable->rowCount(); i++) {
        for (int j =  0; j < noiseVariablesTable->columnCount(); j++){
            if (noiseVariablesTable->item(i,j) != nullptr)
                noiseVariablesTable->item(i,j)->setTextAlignment(Qt::AlignHCenter);
        }
        dummyWidgetItem = new QTableWidgetItem("");
        dummyWidgetItem->setFlags(Qt::NoItemFlags);
        noiseVariablesTable->setItem(i, 0, dummyWidgetItem);
    }
    noiseVariablesTable->resizeColumnsToContents ();
}

bool HPDOptVariableSelect::validatePage () {
    // prepare and write files with information for Opt project

    QString aName = homeDir.absoluteFilePath(projectName);
    QDir::setCurrent(aName);
    writeDesignVariableInfo();
    writeDesignVariableNos();

    writeAccuracyFile(projectName, NumberVariables);
    rewriteTmpdataFile(projectName, TAVAProjectName);
    rewriteDataFile(projectName);

    // save noise data for print
    saveNoiseData();
    // if less cpu specified, ie direct computation
    // compile a new version of the exe from TAVA
    if (OptToolsName == "FF" && HPDOptToolsPagePtr->getComputationMethod() == "2")
        compileLinkFortanCode();
   return true;
}

void  HPDOptVariableSelect::writeDesignVariableInfo() {
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile varFile(dir.absoluteFilePath(theDesignVariableFile));
    designCount = 0;
    theDesignVariableNames.clear();
    theDesignVariableNumbers.clear();
    if (varFile.open(QIODevice::WriteOnly))
    {
      QTextStream output(&varFile);
      for (int i = 0; i < NumberVariables; i++){
           if (checkBoxList[i]->isChecked()){
                designCount++;
                output << theVariableNames[i] + "\n";
                theDesignVariableNames << theVariableNames[i];
                theDesignVariableNumbers << QString::number(i);
           }
      }
      varFile.close();
    }
}

void  HPDOptVariableSelect::writeDesignVariableNos() {
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile varFile(dir.absoluteFilePath(theDesignNosFile));

    if (varFile.open(QIODevice::WriteOnly))
    {
      QTextStream output(&varFile);
      output<< QString::number(designCount)  + "\n";
      for (int i = 0; i < NumberVariables; i++){
           if (checkBoxList[i]->isChecked()){
                designCount++;
                output << QString::number(i+1) + "\n";
           }
      }
      varFile.close();
    }
}

void  HPDOptVariableSelect::writeAccuracyFile(QString theProject, int numvars) {
    QDir dir(homeDir.absoluteFilePath(theProject));
    QFile varFile(dir.absoluteFilePath("accur.dat"));

    if (varFile.open(QIODevice::WriteOnly))
    { QString theGood;
      QTextStream output(&varFile);
      /// Change to always use very good case
 ///     if (VeryGoodRadioButton->isChecked()){
        // very good case
       /*   i = 29;
             if ( nrv == 4 ) i = 17;
             if ( nrv >= 5 ) i = 11;
             */
          theGood = "29";
          if (numvars == 4) theGood = "17";
          if (numvars >= 5) theGood = "11";

          output << theGood;

        //  output<< VeryGoodIntegrationNumbers[NumberVariables - 1];
  ///    }else{
          // good case
       /*   i = 19;
           if ( nrv == 4 ) i = 15;
           if ( nrv >= 5 ) i = 9;*/

 ///         theGood = "19";
 ///         if (NumberVariables == 4) theGood = "15";
 ///         if (NumberVariables >= 5) theGood = "9";

  ///        output << theGood;

        //  output<< GoodIntegrationNumbers[NumberVariables - 1];
  ///    }
      varFile.close();
    }
}

void  HPDOptVariableSelect::copyOneRVFile() {

    QString fullNewPath;

    fullNewPath = QDir::homePath() + "/" + projectName + "/" + theMainFile;

    QString FortranPrograms = "HPDVA/Fortran";

    QFile RVFile(QCoreApplication::applicationDirPath() + FortranPrograms  + theOneRVFile);

    QFile::remove( fullNewPath );
    RVFile.copy( fullNewPath );
}

void HPDOptVariableSelect::rewriteTmpdataFile(QString theProject, QString theTAVAProject) {
    // read in the old tmpdata file
    // substitute the new project name for the old TAVA project name
    // then write out the new tmpdata file
    QDir dir(homeDir.absoluteFilePath(theProject));
    QFile varFile(dir.absoluteFilePath("tmp.dat"));
    QFile tmpFile(dir.absoluteFilePath("tmp.dat"));
    QString aLine;
    QStringList newData;

    if (varFile.open(QIODevice::ReadOnly))
    {
      QTextStream input(&varFile);
      while (!input.atEnd()){
         aLine = input.readLine();
         if (aLine.contains(theTAVAProject)){
             aLine.replace(theTAVAProject, theProject);
         }
         newData << aLine;
      }
      varFile.close();
      varFile.remove();
      if (tmpFile.open(QIODevice::WriteOnly))
    {
          QTextStream output(&tmpFile);
          for (int i = 0; i < newData.size(); i++){
              output << newData[i] + "\n";
          }
      }
    }
}

void HPDOptVariableSelect::rewriteDataFile(QString theProject) {
    // read in the old data file
    // the data remains the same, but the parameters
    // are in E12.5 format
    // then write out the new data file
    QString theDataFile = "R000.dat";
    QDir dir(homeDir.absoluteFilePath(theProject));
    QFile dataFile(dir.absoluteFilePath(theDataFile));
    QFile tmpFile(dir.absoluteFilePath(theDataFile));
    QString aLine;
    QStringList newData;
    QStringList firstSplit;
    double p1, p2;
    QString ps1, ps2;
    QString type;
    QString name;

    if (dataFile.open(QIODevice::ReadOnly))
    {
      QTextStream input(&dataFile);
      aLine = input.readLine();  // just copy the first line
      newData << " " + aLine;
      while (!input.atEnd()){
         aLine = input.readLine();
         firstSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
         if (firstSplit.size() == 4 ){  // need to add error handler
             type = firstSplit[0];
             // convert parameters to doubles
             p1 = firstSplit[1].toDouble();
             p2 = firstSplit[2].toDouble();
             name = firstSplit[3];
             // then back to an E12.5 format
             ps1 = QString("%1").arg(p1, 12, 'E', 5);
             ps2 = QString("%1").arg(p2, 12, 'E', 5);
             aLine = " " + type + ps1 + ps2 + " " + name;
         }
         newData << aLine;
      }
      dataFile.close();
      dataFile.remove();
      if (tmpFile.open(QIODevice::WriteOnly))
    {
          QTextStream output(&tmpFile);
          for (int i = 0; i < newData.size(); i++){
              output << newData[i] + "\n";
          }
      }
    }
}

void HPDOptVariableSelect::compileLinkFortanCode() {

    int len;

    QString aName = homeDir.absoluteFilePath(projectName);
    QString prog;  // compile and link command
    QString iFort = "ifort -diag-file=errorfile.txt  -O -o ";
    QString fprogName;
    QString sminName;
    QString sdenName;
    QString zdenName;

    QDir::setCurrent(aName);
    fprogName = theCompiledTools + "fprog10d-3.o";
    sminName  = theCompiledTools + "smin.o" ;
    sdenName  = theCompiledTools + "sdenf" + QString::number(NumberVariables) + ".o";

    zdenName = theCompiledTools + "zdenf" + QString::number(NumberVariables) + ".o";
    QDir::setCurrent(aName);
    if (NumberVariables == 1 ){
        // for one RV, the file RV1.f replaces R000m.f
        copyOneRVFile();
    }
    prog = iFort + theExeFile + " " + theMainFile + " " + fprogName + " " + sminName + " " + zdenName +
                 + " " + sdenName + " " + theFortranFile;

     // compile and link
    len = HPDVAOutputVariablesPagePtr->executeCommand(prog, projectName);
    if (len != 0){
         // display error, and return to page
     }
}

void HPDOptVariableSelect::saveNoiseData() {
    theNoiseNames.clear();
    theNoiseTypes.clear();
    theNoiseMeans.clear();
    theNoiseSigmas.clear();
    for (int i = 0; i < noiseVariablesTable->rowCount(); i++){
        theNoiseNames << noiseVariablesTable->item(i,1)->text();
        theNoiseTypes << noiseVariablesTable->item(i,2)->text();
        theNoiseMeans << noiseVariablesTable->item(i,3)->text();
        theNoiseSigmas << noiseVariablesTable->item(i,4)->text();
    }
    writeNoiseInfo("noiseNames.txt", theNoiseNames);
    writeNoiseInfo("noiseTypes.txt", theNoiseTypes);
    writeNoiseInfo("noiseMeans.txt", theNoiseMeans);
    writeNoiseInfo("noiseSigmas.txt",theNoiseSigmas);

}

void  HPDOptVariableSelect::writeNoiseInfo( QString noiseFileName, QStringList noiseInfo ) {
    QDir dir( homeDir.absoluteFilePath( projectName ) );
    QFile aNoiseFile( dir.absoluteFilePath( noiseFileName ) );

    if ( aNoiseFile.open( QIODevice::WriteOnly ) ) {
      QTextStream output( &aNoiseFile );
      for ( int i = 0; i < noiseInfo.size(); i++ ) {
           output << noiseInfo[i] + "\n";
       }
      aNoiseFile.close();
    }
}
