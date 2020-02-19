// copyright 2019 Variability Associates

#include <QtGui>
#include "VariabilityWizard.h"
#include "HPDOpt/HPDOptVariableSelect.h"
#include "HPDOpt/HPDOptOptionsPage.h"
#include "HPDOpt/HPDOptToolsPage.h"
//#include "HPDVA/HPDVAToolsPage.h"
#include "HPDOpt/HPDOptVariableDefine.h"
#include "HPDVA/HPDVAOutputVariablesPage.h"
#include "HPDOpt/HPDOptOldProject.h"

extern HPDOptOptionsPage *HPDOptOptionsPagePtr;
extern HPDOptToolsPage *HPDOptToolsPagePtr;
extern HPDOptVariableSelect *HPDOptVariableSelectPtr;
//extern HPDVAToolsPage *HPDVAToolsPagePtr;
extern HPDVAOutputVariablesPage *HPDVAOutputVariablesPagePtr;
extern HPDOptVariableDefine *HPDOptVariableDefinePtr;
extern HPDOptOldProjectPage *HPDOptOldProjectPtr;

HPDOptVariableDefine::HPDOptVariableDefine(QWidget *parent)
    : QWizardPage(parent)
{
    MaxNumberVariables    = 20;
    NumberVariables       = 0;
    NumberRandomVariables = 0;

    typeNames << tr(" Normal")    << tr(" Uniform") << tr(" Exponential ")
              << tr("*Datafile") << tr("*Any other function");

    homeDir = QDir::homePath();

    theVariableFile       = "R000.top";
    theDesignVariableFile = "xv.dat";
    theDesignBoundsFile   = "xlv3.dat";
    theAccuracyFile       = "accur.dat";
    theDataFile           = "R000.dat";
    aTmpFile              = "R000_s.dat";
    theZRangeFile         = "zrange.ans";
    theLabDataFile        = "R000z1.file";

    simpleDataFile        = "R000Zsimp.file";
    theDesignOpsFile1     = "R000z1.file";
    theDesignOpsFile2     = "R000z2.file";

    theCoefDesignFile     = "coef_d.dat";
    theCoefNoiseFile      = "coef_n.dat";

    theRunFile            = "R000.run";   // has the number of runs
    theRunListFile        = "R000.runs";  // has the list of runs

    theCCDesignVariableFile = "xvar.dat";

    aCCDesignVariableFile = "R000.var";
    nameFile              = "R000.var";
    theTwoFile            = "two.file";
    theDesignNosFile      = "wc.out";

    theCompiledTools  = QCoreApplication::applicationDirPath() + "/HPDOpt/Fortran/CompiledTools/Objects/";

    someFortranSource  = QCoreApplication::applicationDirPath() + "/HPDOpt/Fortran/CompiledTools/Sources/";

    variableName      = QString (tr("ENTER Name"));
 //   editMode = false;
    createProjectInfoTable();

    createVariablesTable();
}

void  HPDOptVariableDefine::initializePage()
{
    layout = nullptr;

    if (HPDOptToolsPagePtr->getProjectState() ==  HPDOptToolsPagePtr->newProject ){
       projectName = HPDOptToolsPagePtr->getOptProjectName();
       TAVAProjectName = HPDOptOptionsPagePtr->getTAVAProjectName();
       zNumber = HPDOptToolsPagePtr->getZTargetNumber() ;
       typeNumber = HPDOptToolsPagePtr->getTypeNumber();
       oldProject = false;
       // set the run number in a file
       setRunNumber();  // set the run number in a file
    } else {
       // an old project
       oldProject = true;
       projectName = HPDOptOldProjectPtr->getOptProjectName();
       TAVAProjectName = HPDOptOldProjectPtr->getTAVAProjectName();
       zNumber = HPDOptOldProjectPtr->getZTargetNumber() ;
       typeNumber = HPDOptOldProjectPtr->getTypeNumber();
       setOldRunNumber(); //set the run number
    }

    fillProjectInfoTable();

    getVariableInfo();  // Design Variables

    if (typeNumber == "1"){
       defineLayout1();
    }else{
       defineLayout2();
    }

    initVariablesTable();
}

void  HPDOptVariableDefine::resetButtons() {
    // no back button has cancel button
    QList<QWizard::WizardButton> buttonlayout;
    buttonlayout << QWizard::Stretch  << QWizard::NextButton
                 << QWizard::CancelButton ;
    wizard()->setButtonLayout(buttonlayout);
}

int HPDOptVariableDefine::nextId() const {
    // get the run number from the file because possible
    // change in cases page
    HPDOptVariableDefinePtr->resetButtons();
    HPDOptVariableDefinePtr->reloadRunNumber();
    if (zNumber == "2"){
        return VariabilityWizard::HPD_Opt_Target_Page;
     }
     return VariabilityWizard::HPD_Opt_VariableDistribution_Page;
}

void HPDOptVariableDefine::createProjectInfoTable() {
    projectInfoTable = new QTableWidget(1,6);
    projectInfoTable->horizontalHeader()->hide();
    projectInfoTable->verticalHeader()->hide();
    projectInfoTable->setShowGrid(false);
    projectInfoTable->setMaximumHeight(40);
}

void HPDOptVariableDefine::fillProjectInfoTable() {
    QLabel *toolInfo;
    QLabel *projectInfo;
    QLabel *TAVAProjectInfo;

    QTableWidgetItem *blankInfo1;
    QTableWidgetItem *blankInfo2;

    QString toolInfoDescription;
    QString projectInfoDescription;
    QString TAVAProjectInfoDescription;
    QString blanks;
    QString twoNames;

    QString Spaces = QString(QChar::Nbsp) +
            QString(QChar::Nbsp) +
            QString(QChar::Nbsp) +
            QString(QChar::Nbsp);
    QTableWidgetItem *dummyWidgetItem;

    for (int i = 0; i <= 5; i++){
         dummyWidgetItem = new QTableWidgetItem("");
         dummyWidgetItem->setFlags(Qt::NoItemFlags);
         projectInfoTable->setItem(0, i, dummyWidgetItem);
    }

    OptToolsName = HPDOptToolsPagePtr->getOptToolsName();
    toolInfoDescription = QString(tr("Path Selected:   ")) + Spaces + "<font color=red>" +
            OptToolsName + "</font>";

    twoNames = getDisplayNames();
    projectInfoDescription = QString(tr("Project Name:")) + Spaces +
                             " <font color=red>" + projectName + "</font>";

    if (OptToolsName == "CC" && typeNumber == "2") {
        TAVAProjectInfoDescription = QString(tr("Datafile Names:  <font color=red>")) + Spaces + twoNames + "</font>";
    }

    if (OptToolsName == "CC" && typeNumber == "3") {
        TAVAProjectInfoDescription = QString(tr("Datafile Name:  <font color=red>")) + Spaces + twoNames + "</font>";
    }

    if (OptToolsName == "FF" || typeNumber == "1") {
        TAVAProjectInfoDescription = QString(tr("TAVA Project Name:  <font color=red>")) + Spaces + twoNames + "</font>";
    }

    blanks = QString("    ");
    toolInfo= new QLabel(toolInfoDescription);
    toolInfo->setTextInteractionFlags(Qt::NoTextInteraction);
    projectInfo = new QLabel(projectInfoDescription);
    projectInfo->setTextInteractionFlags(Qt::NoTextInteraction);
    TAVAProjectInfo = new QLabel(TAVAProjectInfoDescription);
    TAVAProjectInfo->setTextInteractionFlags(Qt::NoTextInteraction);

    blankInfo1 = new QTableWidgetItem(blanks);
    blankInfo2 = new QTableWidgetItem(blanks);

    projectInfoTable->setCellWidget(0,1,toolInfo);
    projectInfoTable->setItem(0,2,blankInfo1);
    projectInfoTable->setCellWidget(0, 3, projectInfo);
    projectInfoTable->setItem(0, 4, blankInfo2);
    projectInfoTable->setCellWidget(0, 5, TAVAProjectInfo);
    projectInfoTable->resizeColumnsToContents();
}

void HPDOptVariableDefine::getVariableInfo() {
    if ( typeNumber == "1"){
        if (HPDOptToolsPagePtr->getProjectState() ==  HPDOptToolsPagePtr->newProject ){

    // if a new project import the information from the variable select page
    theDesignVariableNames = HPDOptVariableSelectPtr->getDesignVariableNames();
    theDesignVariableNumbers = HPDOptVariableSelectPtr->getDesignVariableNumbers();
    NumberVariables = theDesignVariableNames.size();
        } else {
            // set data from files xlv3.dat and wc.out
            getDesignVariableNames();
            getDesignVariableNumbers();
            NumberVariables = theDesignVariableNames.size();
            getDesignVariableBounds();
        }
    } else {
        // import the information from the data file
        readVariableInfo();
    }
}

void HPDOptVariableDefine::createVariablesTable() {
    QStringList labels;
    labels << " " << "Design Variable" << "xlow" << " " << "xhigh" << " " << " ";
    variablesTable = new QTableWidget(1,7);
    variablesTable->horizontalHeader()->setDefaultSectionSize(90);
    variablesTable->setHorizontalHeaderLabels(labels);
    variablesTable->verticalHeader()->hide();
    variablesTable->setShowGrid(false);
}

void HPDOptVariableDefine::initVariablesTable() {
    QTableWidgetItem *dummyWidgetItem;

    QString theDeduction;
    theDeduction = "( Deduced from the datafile  " +
                     TAVAProjectName + " )";
    // display the design variables
    int currentRowCt = variablesTable->rowCount();
    for (int i = currentRowCt - 1; i >= 0; i--){
        variablesTable->removeRow(i);
    }

    if (typeNumber == "1"){
        for (int i = 0; i <  NumberVariables; i++){
           QTableWidgetItem *theName;
           QTableWidgetItem *theXLow;
           QTableWidgetItem *theXHigh;
           QString XLow;
           QString XHigh;
           if (HPDOptToolsPagePtr->getProjectState() ==  HPDOptToolsPagePtr->newProject ){
             XLow  = tr("ENTER xlow");
             XHigh = tr("ENTER xhigh");
           }else {
             XLow  = XLows[i];
             XHigh = XHighs[i];
           }
           variablesTable->insertRow(i);
           // make row non selectable
           for (int j = 0; j <= 7; j++){
                dummyWidgetItem = new QTableWidgetItem("");
                dummyWidgetItem->setFlags(Qt::NoItemFlags);
                   // column 1 is selectable for cc

                variablesTable->setItem(i, j, dummyWidgetItem);
           }
           theName = new QTableWidgetItem(theDesignVariableNames[i]);
           if (theDesignVariableNames[i] == "ENTER Name"){
               theName->setFlags(Qt::ItemIsEnabled);
               variablesTable->item(i, 1)->setBackgroundColor( Qt::cyan );
           }else{
            theName->setFlags(Qt::NoItemFlags);
            theName->setTextColor(Qt::black);
           }

           theXLow = new QTableWidgetItem(XLow);
           if (XLow.contains("ENTER ")){
               theXLow->setFlags(Qt::ItemIsEditable | Qt::ItemIsSelectable | Qt::ItemIsEnabled);
               variablesTable->item(i, 2)->setBackgroundColor( Qt::cyan );
           }else{
               theXLow->setFlags(Qt::ItemIsEditable | Qt::ItemIsSelectable | Qt::ItemIsEnabled);
               theXLow->setTextColor(Qt::black);
           }

           theXHigh = new QTableWidgetItem(XHigh);
           if (XHigh.contains("ENTER ")){
               theXHigh->setFlags(Qt::ItemIsEditable | Qt::ItemIsSelectable | Qt::ItemIsEnabled);
               variablesTable->item(i, 2)->setBackgroundColor( Qt::cyan );
           }else{
               theXHigh->setFlags(Qt::ItemIsEditable | Qt::ItemIsSelectable | Qt::ItemIsEnabled);
               theXHigh->setTextColor(Qt::black);

           }

           variablesTable->setItem(i, 1, theName);
           variablesTable->setItem(i, 2, theXLow);
           variablesTable->setItem(i, 4, theXHigh);
           variablesTable->item(i, 2)->setBackgroundColor( Qt::cyan );
           variablesTable->item(i, 4)->setBackgroundColor( Qt::cyan );
       } // end for
    } else { // Lab data
        QStringList labels;
        labels << " " << "Design Variable" << "Low" << "Mid" << "High"  << " " << theDeduction;
        variablesTable->setHorizontalHeaderLabels(labels);
        getLabData();
        for (int i = 0; i <  NumberVariables; i++){
                QTableWidgetItem *theName;
                QTableWidgetItem *theXLow;
                QTableWidgetItem *theXMid;
                QTableWidgetItem *theXHigh;
                QString XLow;
                QString XMid;
                QString XHigh;

                XLow = XLows[i];
                XMid = XMids[i];
                XHigh = XHighs[i];

             variablesTable->insertRow(i);
             // make row non selectable
             for (int j = 0; j <= 7; j++){
                  dummyWidgetItem = new QTableWidgetItem("");
                  dummyWidgetItem->setFlags(Qt::NoItemFlags);
                  variablesTable->setItem(i,j,dummyWidgetItem);
               }

             theName = new QTableWidgetItem(theDesignVariableNames[i]);

             theXLow = new QTableWidgetItem(XLow);
             theXLow->setFlags(Qt::NoItemFlags);
             theXLow->setTextColor(Qt::black);

             theXMid = new QTableWidgetItem(XMid);
             theXMid->setFlags(Qt::NoItemFlags);
             theXMid->setTextColor(Qt::black);

             theXHigh = new QTableWidgetItem(XHigh);
             theXHigh->setFlags(Qt::NoItemFlags);
             theXHigh->setTextColor(Qt::black);

             variablesTable->setItem(i, 1, theName);
             variablesTable->setItem(i, 2, theXLow);
             variablesTable->setItem(i, 3, theXMid);
             variablesTable->setItem(i, 4, theXHigh);
             if (theDesignVariableNames[i] == "ENTER Name"){
                 variablesTable->item(i, 1)->setFlags(Qt::ItemIsEditable | Qt::ItemIsSelectable | Qt::ItemIsEnabled);
                 variablesTable->item(i, 1)->setTextColor(Qt::black);

                 variablesTable->item(i, 1)->setBackgroundColor( Qt::cyan );

             } else {

                  variablesTable->item(i, 1)->setFlags(Qt::NoItemFlags);
                  variablesTable->item(i, 1)->setTextColor(Qt::black);

             }

         } // end for i
    } //end if
    variablesTable->item(0,6)->setFlags(Qt::NoItemFlags);
    variablesTable->resizeColumnsToContents ();
}

void HPDOptVariableDefine::defineLayout1() {
    QString theDefine;
    QString theOpt;
    QScreen *screen = QGuiApplication::primaryScreen();
    QRect theDisplayRect = screen->availableGeometry();
    int theDisplayHeight = theDisplayRect.height();
    int theDisplayWidth = theDisplayRect.width();

    int aHeight;
    int aWidth;

    aHeight = (80*theDisplayHeight)/100; //int(0.80*theDisplayHeight);
    aWidth  = (85*theDisplayWidth)/100; //int(0.85*theDisplayWidth);

    if (layout == nullptr){
    layout = new QVBoxLayout;

    layout->addWidget(projectInfoTable , 1);
    layout->addWidget(variablesTable, 1);

    setLayout(layout);

    theDefine = tr("<font color=red>DEFINE </font>");
    theOpt    = tr("<font color=black>the BOUNDS of the optimization region </font>");

    setTitle(theDefine+theOpt);
    setMinimumSize(aWidth,aHeight);
    resize(aWidth,aHeight);

    }
}

void HPDOptVariableDefine::defineLayout2() {
    QString theDefine;
    QScreen *screen = QGuiApplication::primaryScreen();
    QRect theDisplayRect = screen->availableGeometry();
    int theDisplayHeight = theDisplayRect.height();
    int theDisplayWidth = theDisplayRect.width();

    int aHeight;
    int aWidth;

    aHeight = (80*theDisplayHeight)/100; //int(0.80*theDisplayHeight);
    aWidth  = (85*theDisplayWidth)/100; //int(0.85*theDisplayWidth);

    if (layout == nullptr) {
    layout = new QVBoxLayout;

    layout->addWidget(projectInfoTable , 1);
    layout->addWidget(variablesTable, 1);

    setLayout(layout);

    if (OptToolsName == "FF")
        theDefine = tr("<font color=red>DISPLAY of MEANS of Design Variables  </font>");

    if (OptToolsName == "CC")
        theDefine = tr("<font color=red>IDENTIFY the NAMES for the Design Variables to the Info in the Datafile(s)  </font>");

    setTitle(theDefine);

    setMinimumSize(aWidth,aHeight);
    resize(aWidth,aHeight);
    }
}

bool HPDOptVariableDefine::validatePage () {
   QString zRange;
   QString aLow, aHigh;
   QDir dir = homeDir.absoluteFilePath(projectName);

   QFile multilineFile(dir.absoluteFilePath("dopt.ans"));

   QString prog;  // execute command
   int len=0;

   QString theTzMain      =  "./tzmain.exe level.dat";
   QString theMinSig      =  "./minsig.exe";

   // on old project with target FF and lab or CC and lab do not recompute
  // just copy outputs as they exist because of run number

   if (multilineFile.exists()){
         // remove the file
       multilineFile.remove();
   }

   bool result;
   bool lowOK, highOK;
   result = true;

   if (typeNumber == "1"){
        // check that the lows are < the highs
        for (int i = 0; i <  NumberVariables; i++){
            aLow  = variablesTable->item(i, 2)->text();
            aHigh = variablesTable->item(i, 4)->text();
            if (aLow.toDouble(&lowOK) >= aHigh.toDouble(&highOK))
            {    result = false;}
            // check that the input numbers are valid numbers
            if (!(lowOK && highOK)){
                QMessageBox::warning(this, "", tr("The entered bounds for ")
                                     + theDesignVariableNames[i] +
                                     tr(" are invalid!"));
                return false;
            }
        }
        if (!result){
            QMessageBox::warning(this, "", tr("Please make sure every xlow is < every xhigh !"));
            return false;
        }
    }


    if (writeBounds()){

        if (OptToolsName == "FF" && zNumber == "2"){
            // have a z target range
            // need to run the zrange for every case
            // to determine bounds
            runTzmain();
            // form String with zLow, zHigh
            zRange = QString::number(zLow) + " " +
                     QString::number(zHigh);
            HPDOptToolsPagePtr->writeSingleLineFile(theZRangeFile, zRange, projectName);
        }
        saveBounds();
        saveAll();
        generateZmean();
        runZSimu();
        if (OptToolsName == "CC" && (typeNumber == "1"  && zNumber == "2")){
            // have a z target range
            // need to run a level 3 function to determine the range
            runZranges();
        }
        if (OptToolsName == "CC"  && (typeNumber == "2"  || typeNumber =="3")) {
            // CC lab data

            if (!writeVarNames()) return false;
                          //  copyFile(theDesignDistributionsFile, theCCDesignDistributionsFile);
                          //  copyFile(theCCDesignSigmasFile,theCCLabDesignSigmasFile);
            chooseIndices(3);  // set for level 3 first

             if (zNumber == "2"){ // with target

                  prog = theTzMain;
                  len = HPDVAOutputVariablesPagePtr->executeCommand(prog, projectName);

                  if (typeNumber == "2"){ // mean and sigma
                      prog = theMinSig;

                      len = HPDVAOutputVariablesPagePtr->executeCommand(prog, projectName);

                  }
                  chooseIndices(5);  // set for level 5 second

                  // execute again

                  prog = theTzMain;
                  len = HPDVAOutputVariablesPagePtr->executeCommand(prog, projectName);

                  if (typeNumber == "2"){ // mean and sigma
                      prog = theMinSig;

                      len = HPDVAOutputVariablesPagePtr->executeCommand(prog, projectName);

                   }

                } else { // no target first

                }
        }
        copyOutputs(projectName, theRunNumber);
        len++;  // need to add error checks
        for (int i = 0; i < NumberVariables; i++){
           variablesTable->item(i, 1)->setFlags(Qt::NoItemFlags);
           variablesTable->item(i, 1)->setTextColor(Qt::black);
        }
       return result;
    }else {
        return false;
    }
}

bool HPDOptVariableDefine::writeBounds () {
    double xlow, xmid, xhigh;
    QString xmidString;
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile varFile(dir.absoluteFilePath(theDesignBoundsFile));
    QFile var2File(dir.absoluteFilePath(theDesignOpsFile1));
    QFile var3File(dir.absoluteFilePath(theDesignOpsFile2));
    QTextStream output(&varFile);
    QTextStream output2(&var2File);
    QTextStream output3(&var3File);
    QString aLine, bLine;

    double aMean;
    double aSigma;
    double low,high;
    int NumberNoiseVariables;
    if (typeNumber == "1"){
        NumberRandomVariables = getNumberRandomVariables();
        NumberNoiseVariables = NumberRandomVariables - NumberVariables;

        // using  bounds file that has the same name as
        // a lab file when CC or Mixed analytical
        if (var2File.open(QIODevice::WriteOnly)){
            // write the number of the design variables
            bLine =  QString::number(NumberVariables);
            output2 << bLine + "\n";
            if (HPDOptToolsPagePtr->getProjectState() ==  HPDOptToolsPagePtr->newProject ){
                NoiseMeans = HPDOptVariableSelectPtr->getNoiseMeans();
                NoiseSigmas = HPDOptVariableSelectPtr->getNoiseSigmas();
            } else {
                getNoiseIndices();
                NoiseMeans = getNoiseMeans();
                NoiseSigmas = getNoiseSigmas();
           }
        }

        if (var3File.open(QIODevice::WriteOnly)){
            // write the number of the noise variables
            bLine =  QString::number(NumberNoiseVariables);
            output3 << bLine + "\n";

        for (int i = 0; i < NumberNoiseVariables; i ++){
            aMean = NoiseMeans[i].toDouble();
            aSigma = NoiseSigmas[i].toDouble();
            low = aMean - 3.0*aSigma;
            high = aMean + 3.0*aSigma;
            bLine = QString::number(low)+ " " +
                    QString::number(aMean) + " " +
                    QString::number(high);
            output3 << bLine + "\n";
        }
        var3File.close();
        }

    }

    if (varFile.open(QIODevice::WriteOnly))
    {

    for( int i = 0; i < NumberVariables; i++){
        xlow  = variablesTable->item(i, 2)->text().toDouble();
        xhigh = variablesTable->item(i, 4)->text().toDouble();
        if (typeNumber == "2" || typeNumber == "3"){
            xmid = variablesTable->item(i, 3)->text().toDouble();
        } else {
            xmid = 0.5*(xlow + xhigh);
        }
        xmidString = QString::number(xmid,'g', 3);
        bLine = variablesTable->item(i, 2)->text() + " " +
                xmidString + " " +
                variablesTable->item(i, 4)->text();
        aLine = bLine + " " +
                theDesignVariableNames[i] ;

        output << aLine + "\n";
        output2 << bLine + "\n";
    }
       varFile.close();
       var2File.close();
    }

    for (int i = 0; i < NumberVariables; i++){
        // generate 5 points for each design variable
        gen5Points(i);
    }
    return true;  // need to add error detection
}

void HPDOptVariableDefine::generateTzmain() {
    // for lab data
    if (typeNumber != "1"){
        QDir dir(homeDir.absoluteFilePath(projectName));

        QFile TZMain(dir.absoluteFilePath("tzmain.f"));
        QFile aFile(someFortranSource + "f4.txt");

        QString parameterString;

        if ( TZMain.open(QIODevice::WriteOnly)) {

            QTextStream output(&TZMain);

            QString aLine;
            QString noVar = QString::number(NumberRandomVariables);

            // add a line with the maximum number variables
                parameterString =  "       parameter(maxv=" + noVar + ")";
                output << parameterString + "\n";
            // add fixed text for lab data

             if (aFile.open(QIODevice::ReadOnly)  )
             {
                QTextStream input(&aFile);
                aLine =  input.readAll();

                aFile.close();

                output << aLine;
                aFile.close();
             }

             TZMain.close();
       }
    }
}

void HPDOptVariableDefine::runTzmain() {
    QDir project(homeDir.absoluteFilePath(projectName));
    QFile multilineFile(project.absoluteFilePath("topt.ans"));
    // remove old answer file
    if (multilineFile.exists()){
        // remove the file
        multilineFile.remove();
    }
    generateTzmain();
    compileAndLink();
    // remove old answer file
    runRanges();  // 5 levels
}

void HPDOptVariableDefine::compileAndLink() {
    QString prog;  // compile and link command
    QString iFort = "ifort -Bstatic -mcmodel=medium -diag-file=errorfile.txt  -O -o tzmain.exe ";
    int len;
    if (typeNumber == "1"){
    // for the analytical case
    //  link in tzmain.o with R000.f to generate tzmain.exe
    //  ifort -Bstatic -O -o tzmain.exe tzmain.o R000.f

    QString theFortranFile = "R000.f";
    QString theTzName = theCompiledTools + "tzmain.o";

    prog = iFort  + theTzName + " " + theFortranFile ; 

    } else {
        // for lab data
        QString aZFunc = theCompiledTools +"zfnc" + QString::number(NumberRandomVariables) + ".o";
        QString theFortranFiles = "tzmain.f ";
        theFortranFiles = theFortranFiles + "R000t_s.f " + aZFunc;
        prog = iFort  + " " + theFortranFiles ;
    }

    // compile and link
    len = HPDVAOutputVariablesPagePtr->executeCommand(prog, projectName);
    if (len != 0){
        // display error, and return to page
    }
}

void HPDOptVariableDefine::runRanges( ) {
    // calculate number of range cases
    int levelCases = 5; //numberLevels;
    QString theData = QCoreApplication::applicationDirPath()  + "/HPDOpt/IndexData/";

    QString indexFile =  theData + "ii" + QString::number(NumberVariables) + ".dat";

    QString fullNewPath, fullOldPath;

    QFile varFile(indexFile);
    QDir project(homeDir.absoluteFilePath(projectName));
    QFile dataFile(project.absoluteFilePath(theDataFile));
    QFile tmpFile(project.absoluteFilePath(aTmpFile));

    QString aLine;
    for (int i = 1; i < NumberVariables; i++){
        levelCases = 5 * levelCases;
    }

    // copy data file with parameters
    // to a temp file  at the end copy back
    fullNewPath = QDir::homePath() + "/" + projectName + "/" + aTmpFile;
    fullOldPath = QDir::homePath() + "/" + projectName + "/" + theDataFile;

    dataFile.copy(fullNewPath);
    if (varFile.open(QIODevice::ReadOnly))
    {
        QTextStream input(&varFile);
        for (int i = 0; i < levelCases; i++ ){
            aLine= input.readLine();
            rewriteDat(aLine);
            runAnalysis();
            trackMinMaxZ(i);
        }
        varFile.close();
    }
    dataFile.remove();
    tmpFile.copy(fullOldPath);
}

void HPDOptVariableDefine::rewriteDat( QString aLine ) {
    QDir project(homeDir.absoluteFilePath(projectName));
    QFile dataFile(project.absoluteFilePath(theDataFile));
    QFile tmpFile(project.absoluteFilePath(aTmpFile));
    QTextStream input(&tmpFile);
    QTextStream output(&dataFile);
    QString newLine;
    QString genLine;
    QStringList aSplit;
    int varIndex;
    int varNum;
    QString type;
    QString name;

    QString x, sigma;
    double xvalue;
    // set up indices
    QStringList theIndices;

    QString anIndex;
    if (typeNumber == "1"){
        NumberRandomVariables = getNumberRandomVariables();
    } else {
        NumberRandomVariables = NumberVariables;
    }
    if (tmpFile.open(QIODevice::ReadOnly) && dataFile.open(QIODevice::WriteOnly)){
        newLine = input.readLine();
        output << newLine + "\n";  // copy the first line back to the data

        theIndices = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);

    for (int i = 0; i < NumberRandomVariables; i++){
        // read a line from the tmp file
        newLine = input.readLine();
        genLine = newLine;

        // is this a design variable line?
        aSplit = newLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);

        for (int j = 0; j < theDesignVariableNumbers.size(); j++){
            varNum = i;
            if (QString::number(varNum) == theDesignVariableNumbers[j]){
                // have a design variable
                // rewrite genLine
                type = aSplit[0];
                name = aSplit[3];
                sigma = aSplit[2];
                anIndex = theIndices[j];
                varIndex = anIndex.toInt() - 1;
                xvalue = the5Points[j][varIndex];
                x      = QString::number(xvalue);
                // for lab data with target
  ////              if ((HPDOptToolsPagePtr->getZTargetNumber() == "2")&&(typeNumber == "2"  || typeNumber == "3")){
                if ((zNumber == "2")&&(typeNumber == "2"  || typeNumber == "3")){
                    if (type == "1" || type == "3"){
                       sigma = "1";  // Normal and exponential type

                    } else {
                        sigma = QString::number (xvalue + xvalue  - 1.0);
                        x = "1";     // uniform type
                    }
                }
                genLine = " " + type + " " + x + " " +
                        sigma + " " + name;

            }
        }

        output << genLine + "\n";
      }

    }

tmpFile.close(); dataFile.close();

}

void HPDOptVariableDefine::gen5Points( int i ) {
    double xlow, xmid, xhigh;
    double pt3, pt4;
    xlow  = variablesTable->item(i, 2)->text().toDouble();
    xhigh = variablesTable->item(i, 4)->text().toDouble();

    if (typeNumber == "2" || typeNumber == "3"){
        xmid = variablesTable->item(i, 3)->text().toDouble();
    } else {
        xmid = 0.5*(xlow + xhigh);
    }

    pt3   = 0.5 * (xlow + xmid);
    pt4   = 0.5 * (xmid + xhigh);

    the5Points[i][0] = xlow;
    the5Points[i][1] = pt3;
    the5Points[i][2] = xmid;
    the5Points[i][3] = pt4;
    the5Points[i][4] = xhigh;
}

void HPDOptVariableDefine::runAnalysis() {

    QString aName = homeDir.absoluteFilePath( projectName );
    int len;
    QString tzName;
    QDir::setCurrent(aName);

    // execute the program,  using the tzmain.exe

    tzName = "./tzmain.exe > tzmain.ans";
 //   tzName = "./tzmain.exe";
    len = HPDVAOutputVariablesPagePtr->executeCommand(tzName, projectName);
    // tzmain will set R000.exit if a run time error is detected.
    displayError();
    addAns();
    len++; // need to add error checking, len should be zero
          // increment added to prevent compiler warning
}

void HPDOptVariableDefine::addAns(){
    // reads the single line file
    // formats and adds to answer file from tzmain
    // runs for all cases
    QDir project(homeDir.absoluteFilePath(projectName));
    QFile onelinedataFile(project.absoluteFilePath("tz.ans"));
    QFile multilineFile(project.absoluteFilePath("topt.ans"));

    QTextStream input(&onelinedataFile);
    QTextStream output(&multilineFile);
    QString newLine;
    QStringList theValues;

    // add the single line  to the multiline eliminating
    // extraneous spaces

    if (onelinedataFile.open(QIODevice::ReadOnly) && multilineFile.open(QIODevice::Append)){
        newLine = input.readLine();

        theValues = newLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);

        zValue = theValues[0];
        output << theValues[0] + "\n";
    }
    onelinedataFile.close(); multilineFile.close();
}

void HPDOptVariableDefine::trackMinMaxZ( int i ) {
    double z;
    z = zValue.toDouble();
    if (i == 0){ // to start
        zLow = z; zHigh = z;
    } else {
        if (z < zLow)  { zLow = z; }
        if (z > zHigh) { zHigh = z;}
    }
}

void HPDOptVariableDefine::reinit(){

    getVariableInfo();  // Design Variables

    initVariablesTable();

}

void HPDOptVariableDefine::readVariableInfo() {
    // read the data from the file in the project
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile varFile(dir.absoluteFilePath(theVariableFile));
    QFile dataFile(dir.absoluteFilePath(theDesignOpsFile1 ));
    NumberVariables = 0;
    if (OptToolsName == "FF"){
    if (varFile.open(QIODevice::ReadOnly))
    {
      QTextStream input(&varFile);
      QString aLine;
      QStringList firstSplit;

      theDesignVariableNames.clear();
      theDesignVariableNumbers.clear();

      while (!input.atEnd()){
         aLine = input.readLine();
         firstSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
         if (firstSplit.size() ==9 ){

             theDesignVariableNames << firstSplit[2];

             theDesignVariableNumbers <<  QString::number(NumberVariables);
             NumberVariables++;
      }
     }
     varFile.close();
    }
    } else {
        // read from the data file when a new project
        if  (HPDOptToolsPagePtr->getProjectState() ==  HPDOptToolsPagePtr->newProject ){
          if (dataFile.open(QIODevice::ReadOnly))
          {
          QTextStream input(&dataFile);
          QString aLine;
          QStringList firstSplit;

          theDesignVariableNames.clear();
          theDesignVariableNumbers.clear();

          while (!input.atEnd()){
             aLine = input.readLine();
             firstSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
             if ( firstSplit.size() == 3 ){

                 theDesignVariableNames << "ENTER Name";

                 theDesignVariableNumbers <<  QString::number(NumberVariables);

                 NumberVariables++;
          }
         }
         dataFile.close();
      }  // end if open

   }  else {
            // old project
            // use data from xlv3.dat

            theDesignVariableNumbers.clear();

            // set data from files xlv3.dat and wc.out
            getDesignVariableNames();

            NumberVariables = theDesignVariableNames.size();

            for (int i = 0; i < NumberVariables; i++){
                theDesignVariableNumbers << QString::number(i+1);
            }
            getDesignVariableBounds();
        }

    }
    NumberRandomVariables = NumberVariables;
}

void HPDOptVariableDefine::getLabData() {
    // read the data from the file in the project
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile varFile(dir.absoluteFilePath(theLabDataFile));
    int aNumber;
    XLows.clear();
    XMids.clear();
    XHighs.clear();
    if (varFile.open(QIODevice::ReadOnly))
    {
      QTextStream input(&varFile);
      QString aLine;
      QStringList firstSplit;

      aLine = input.readLine();
      firstSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
      aNumber = firstSplit[0].toInt(); // number variables

      for ( int i = 0; i < aNumber; i++){

         aLine = input.readLine();
         firstSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);

         XLows << firstSplit[0];
         XMids << firstSplit[1];
         XHighs << firstSplit[2];
      }
     varFile.close();
    }
}

void HPDOptVariableDefine::saveBounds() {
     double aMid;
     theLows.clear();
     theMids.clear();
     theHighs.clear();

     if (typeNumber == "1"){
        for (int i = 0; i < variablesTable->rowCount(); i++){
            theLows << variablesTable->item(i,2)->text();

            theHighs << variablesTable->item(i,4)->text();
            aMid = 0.5 * (theLows[i].toDouble() + theHighs[i].toDouble());      
            theMids << QString::number(aMid);
        }

     }else {
         //lab data
         theLows = XLows;
         theMids = XMids;
         theHighs = XHighs;
     }
}

QStringList HPDOptVariableDefine::getDesignVariableNames() {
    // read the data from the file in the project
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile varFile(dir.absoluteFilePath(theDesignBoundsFile));
    QString aName;

    theDesignVariableNames.clear();

    if (varFile.open(QIODevice::ReadOnly))
    {
      QTextStream input(&varFile);
      QString aLine;
      QStringList firstSplit;

      while(!input.atEnd()){

      aLine = input.readLine();
      firstSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);

      aName = firstSplit[3] ; // check for 4 items?

      theDesignVariableNames << aName;

      }

     varFile.close();
    }
    return theDesignVariableNames;
}

QStringList HPDOptVariableDefine::getDesignVariableNumbers() {
    // read the data from the file in the project
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile varFile(dir.absoluteFilePath(theDesignNosFile ));
    int aNumber;
     theDesignVariableNumbers.clear();

    if (varFile.open(QIODevice::ReadOnly))
    {
      QTextStream input(&varFile);
      QString aLine;
      QStringList firstSplit;

      aLine = input.readLine();
      firstSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
   //   aNumber = firstSplit[0].toInt(); // number design variables

      while (!input.atEnd()){

         aLine = input.readLine();
         firstSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
         aNumber = firstSplit[0].toInt() - 1 ; // number design variables

         theDesignVariableNumbers << QString::number(aNumber);
      }
     varFile.close();
    }
    return theDesignVariableNumbers;
}

QStringList HPDOptVariableDefine::getDesignVariableBounds() {
    // read the data from the file in the project
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile varFile(dir.absoluteFilePath(theDesignBoundsFile));
   // int aNumber;
    XLows.clear();
    XMids.clear();
    XHighs.clear();
    if (varFile.open(QIODevice::ReadOnly))
    {
      QTextStream input(&varFile);
      QString aLine;
      QStringList firstSplit;

      while (!input.atEnd()){

         aLine = input.readLine();
         firstSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);

         XLows << firstSplit[0];
         XMids << firstSplit[1];
         XHighs << firstSplit[2];
      }
     varFile.close();
    }
  // for now the XMids
    return XMids;
}

QString HPDOptVariableDefine::getDisplayNames() {
   QStringList theNames;
   QString Spaces = QString(QChar::Nbsp) +
           QString(QChar::Nbsp) +
           QString(QChar::Nbsp) +
           QString(QChar::Nbsp);
   QString displayNames;
   // read the names from the file in the project
   QDir dir(homeDir.absoluteFilePath(projectName));
   QFile varFile(dir.absoluteFilePath(theTwoFile));

   theNames.clear();

   if (varFile.open(QIODevice::ReadOnly))
   {
     QTextStream input(&varFile);
     QString aLine;
     QStringList firstSplit;

        aLine = input.readLine();
        firstSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);

        if (firstSplit.size()==2){
            displayNames = firstSplit[0] + Spaces + firstSplit[1];
        } else {
            displayNames = firstSplit[0];
        }

    varFile.close();
   }

   return displayNames;
}

int HPDOptVariableDefine::getNumberRandomVariables() {
    // read the number from the file in the project
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile varFile(dir.absoluteFilePath(theVariableFile));
    int aNumber;
    aNumber = 0;
    if (varFile.open(QIODevice::ReadOnly))
    {
      QTextStream input(&varFile);
      QString aLine;
      QStringList firstSplit;

      while (!input.atEnd()){
         aLine = input.readLine();
         firstSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
         if (firstSplit.size() ==9 ){

            aNumber++;
      }
     }
     varFile.close();
    }
    return aNumber;
}

void HPDOptVariableDefine::saveAll() {
    // for CC and Mixed write the R000ZSimp.file
    // and the sigma_n.dat file

    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile varFile(dir.absoluteFilePath(simpleDataFile));
    QFile sigmaFile(dir.absoluteFilePath("sigma_n.dat"));

    QTextStream output(&varFile);
    QTextStream output2(&sigmaFile);

    QString aLine;

    double aMean;

    double aSigma;
    double low,high;
    int NumberNoiseVariables;
    int j = 0;
    int k = 0;
    int m = 0;
    if (typeNumber == "1"  && OptToolsName != "FF"){
        xAllLows.clear();
        xAllMids.clear();
        xAllHighs.clear();
        NumberRandomVariables = getNumberRandomVariables();
        NumberNoiseVariables = NumberRandomVariables - NumberVariables;
        // using  bounds file that has the same name as
        // a lab file when CC or Mixed analytical
        if (varFile.open(QIODevice::WriteOnly)){
            // write the number of the random variables
           aLine =  QString::number(NumberRandomVariables);
           output << aLine + "\n";

           //write out lows, mids, highs for all variables
           k = 0; // noise counter
           m = 0; // design counter
           for (int i = 0; i < NumberRandomVariables; i++){
               if (m < NumberVariables){
                   // test for design variable
                   j = theDesignVariableNumbers[m].toInt();
               }
             //  j = theDesignVariableNumbers[i].toInt()  - 1;
               if (j == i){
                   // have design variable
                   xAllLows<< theLows[m];
                   xAllMids<< theMids[m];
                   xAllHighs<< theHighs[m];
                   m++;

               } else {
                   // have noise variable

                   aMean = NoiseMeans[k].toDouble();
                   aSigma = NoiseSigmas[k].toDouble();
                   low = aMean - 3.0*aSigma;
                   high = aMean + 3.0*aSigma;

                   xAllLows << QString::number(low);
                   xAllMids << QString::number(aMean);
                   xAllHighs << QString::number(high);
                    k++;
               }
               aLine = xAllLows[i]+ " " +
                       xAllMids[i] + " " +
                       xAllHighs[i];
               output << aLine + "\n";
           }

   }
        varFile.close();
        if (sigmaFile.open(QIODevice::WriteOnly)){

        for (int i = 0; i < NumberNoiseVariables; i++){
            output2 << NoiseSigmas[i] + "\n";
        }
        sigmaFile.close();
      }
   }

}
void HPDOptVariableDefine::generateZmean() {
    // for CC and Mixed write the zmean.f file which
    // when compiled with R000.f and executed writes the
    // additional data for R000Zsimp.file

    QDir dir(homeDir.absoluteFilePath(projectName));

 //   QString FortranPrograms = "Fortran";
    QString theHeaderFile = "zmean1.f";
    QString theTailFile   = "zmean2.f";
    QString theProgramFile = "zmean.f";
    QString theExeName = "R000.exe";
    QString zfuncName  = "R000.f";

   QString theToolDirectory = QCoreApplication::applicationDirPath() + "/HPDOpt/Fortran/";

   int len;
   QDir progDir(theToolDirectory);

   QFile inputFile1(progDir.absoluteFilePath(theHeaderFile));
   QFile inputFile2(progDir.absoluteFilePath(theTailFile));
   QFile outputFile(dir.absoluteFilePath(theProgramFile));
   QString theStatements;
   QString aLine;
   QString index;

   QString iFort = "ifort -Bstatic -mcmodel=medium -diag-file=errorfile.txt  -O -o ";
   QString prog;  // compile and link command

    if (typeNumber == "1"  && OptToolsName != "FF"){

        outputFile.open(QIODevice::WriteOnly);
        inputFile1.open(QIODevice::ReadOnly);

         QTextStream in1(&inputFile1);
         QTextStream out1(&outputFile);
         theStatements = in1.readAll();
         inputFile1.close();

         out1 << theStatements;
      // generating the middle
         aLine = "      nrv=" + QString::number(NumberRandomVariables);
         out1 << aLine + "\n";
         for (int i = 0; i < NumberRandomVariables; i++){
             index = "(" + QString::number(i+1) + ")";
             aLine = "      xlow" + index + "=" + xAllLows[i];
             out1 << aLine + "\n";
             aLine = "      xmean" + index + "=" + xAllMids[i];
             out1 << aLine + "\n";
             aLine = "      xhigh" + index + "=" + xAllHighs[i];
             out1 << aLine + "\n";
         }

         inputFile2.open(QIODevice::ReadOnly);

         QTextStream in2(&inputFile2);
         theStatements = in2.readAll();
         inputFile2.close();

         out1 << theStatements;

         outputFile.close();

         // compile and execute
         prog = iFort + theExeName  + " " + zfuncName + " " + theProgramFile;

         // compile and link
         len = HPDVAOutputVariablesPagePtr->executeCommand(prog, projectName);
         // execute if len is 0
         if (len == 0){
             prog = "./" + theExeName;
             // creates R000Zsimp.file
             len = HPDVAOutputVariablesPagePtr->executeCommand(prog, projectName);
             // now copy R000Z1.file to coef_d.dat
             //          R000Z2.file to coef_n.dat

             copyFileFromSource(projectName, theDesignOpsFile1, "coef_d.dat");
             copyFileFromSource(projectName, theDesignOpsFile2, "coef_n.dat");
             // then execute zsimu1.exe
             // which generates Coef.file
         }
    }
}

void HPDOptVariableDefine::copyFileFromSource( QString project, QString source, QString destination ) {

    QDir dir(homeDir.absoluteFilePath(project));

    QFile aFile(dir.absoluteFilePath(source));

    QFile bFile(dir.absoluteFilePath(destination));

    if (bFile.exists()){
        bFile.remove();
    }
    aFile.copy(bFile.fileName());
 }

void HPDOptVariableDefine::runZSimu() {
    // for CC and Mixed run zSimul

    QString prog;  // execute command
    int len;

    QString theZSimuName = theCompiledTools + "zsimu1.exe";
    prog = theZSimuName  ;

    if (typeNumber == "1"  && OptToolsName != "FF"){
        len = HPDVAOutputVariablesPagePtr->executeCommand(prog, projectName);
        if (len == 0){
            // fix the coeficient files
            modifyCoefs();
        }
    }
}

void HPDOptVariableDefine::modifyCoefs() {
    // for CC and Mixed modify coeficient files after zSimu run

    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile varFile(dir.absoluteFilePath("Coef.file"));
    QFile var2File(dir.absoluteFilePath(theCoefDesignFile));
    QFile var3File(dir.absoluteFilePath(theCoefNoiseFile));
    QTextStream input(&varFile);
    QTextStream output2(&var2File);
    QTextStream output3(&var3File);
    QString  bLine;

    int j = 0;
    int k = 0;
    int m = 0;

    NumberRandomVariables = getNumberRandomVariables();
    // using  bounds file that has the same name as
    // a lab file when CC or Mixed analytical
    if (varFile.open(QIODevice::ReadOnly)  && var2File.open(QIODevice::Append)
            && var3File.open(QIODevice::Append)){
       // read the first value in Coef.file and write it to coef_d.dat

        bLine = input.readLine();
        output2 << bLine + "\n";

        //write out coefs
        k = 0; // noise counter
        m = 0; // design counter
        for (int i = 0; i < NumberRandomVariables; i++){
            if (m < NumberVariables){
                // test for design variable
                j = theDesignVariableNumbers[m].toInt();
            }

            if (j == i){
                // have design variable
                bLine = input.readLine();
                output2 << bLine+ "\n";

                m++;

            } else {
                // have noise variable

                bLine = input.readLine();
                output3 << bLine+ "\n";
                 k++;
            }

        }
        varFile.close();
        var2File.close();
        var3File.close();
    }
}

void HPDOptVariableDefine::runZranges() {
    QString prog;  // execute command
    int len;
    QString theDDMean2_1_3n = theCompiledTools + "ddmean2_1_3n.exe";

    QString theDMean2_35d = theCompiledTools + "dmean2_35d.exe level5.dat";

    chooseIndices(5);  // set for level 5
    prog = theDDMean2_1_3n;
    len = HPDVAOutputVariablesPagePtr->executeCommand(prog, projectName);

   // execute dmean2_35d.exe
    HPDOptToolsPagePtr->writeSingleLineFile("level5.dat", "5", projectName);

    prog = theDMean2_35d;
    len = HPDVAOutputVariablesPagePtr->executeCommand(prog, projectName);
    // transfer the answer in zrange.ans to the global variables
    readZrange();
    len++; // to remove compile warning, should add error check
}

void HPDOptVariableDefine::chooseIndices( int level ) {
   // set up ij.dat
    QString theIndexData  = QCoreApplication::applicationDirPath() + "/HPDOpt/IndexData/";
    QString index3File   = theIndexData + "i"  + QString::number(NumberVariables) + ".dat";
    QString index5File   = theIndexData + "ii" + QString::number(NumberVariables) + ".dat";

    QFile var3File(index3File);
    QFile var5File(index5File);

    QDir project(homeDir.absoluteFilePath(projectName));
    QFile data3File(project.absoluteFilePath("ij3.dat"));
    QFile data5File(project.absoluteFilePath("ij5.dat"));
    QFile levelFile(project.absoluteFilePath("ij.dat"));
    // copy the index3File to ij3.dat
    var3File.copy(data3File.fileName());
    // copy the index5File to ij5.dat
    var5File.copy(data5File.fileName());
    // then copy ij3.dat or ij5.dat to ij.dat depending
    // on the level
    // remove ij.dat if exists
    if (levelFile.exists()){
        levelFile.remove();
    }
    if (level == 3){
        var3File.copy(levelFile.fileName());
        HPDOptToolsPagePtr->writeSingleLineFile("level.dat", "3", projectName);
    } else {
        var5File.copy(levelFile.fileName());
        HPDOptToolsPagePtr->writeSingleLineFile("level.dat", "5", projectName);
    }
}

void HPDOptVariableDefine::readZrange() {
    QDir project(homeDir.absoluteFilePath(projectName));
    QFile rangeFile(project.absoluteFilePath(theZRangeFile));
    QTextStream input(&rangeFile);

    QString aLine;
    QStringList aSplit;

    // read a line from the zrange.ans file
    rangeFile.open(QIODevice::ReadOnly);
    aLine = input.readLine();

    aSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);

    // use the data to set the variables zlow and zhigh
    zLow = aSplit[0].toDouble();
    zHigh = aSplit[1].toDouble();
}

bool HPDOptVariableDefine::writeVarNames() {

    QDir project(homeDir.absoluteFilePath(projectName));
    QFile varFile(project.absoluteFilePath(theCCDesignVariableFile));
    QFile boundsFile(project.absoluteFilePath(theDesignBoundsFile));
    QFile anotherVarFile(project.absoluteFilePath(aCCDesignVariableFile));
    bool result;
    QString aName;
    QString xName;
    QString aLine;
    result = false;
    if (varFile.open(QIODevice::WriteOnly))
    {
      QTextStream output(&varFile);

      for (int i = 0; i < NumberVariables; i++){
          theDesignVariableNames[i] = variablesTable->item(i,1)->text();

          aName = theDesignVariableNames[i];
          if (aName == variableName){
              // user prompt instead of a name

               //user needs to enter a name
                  QMessageBox::warning(this, "", "Please choose an Name for each Design Variable !");
                 result = false;
                 varFile.close();
                 return result;
              } else {
              // generate line
              xName = "      x0" + QString::number(i+1) + " = " + aName + "\n";
              output << xName;
          }
          }

     varFile.close();
    }

    if (anotherVarFile.open(QIODevice::WriteOnly)) {
        QTextStream output(&anotherVarFile);
        for (int i = 0; i < NumberVariables; i++){

            aLine = " " + theDesignVariableNames[i] + "\n";
            output << aLine;
        }
        anotherVarFile.close();
    }

    if (boundsFile.open(QIODevice::WriteOnly)){
        QTextStream output(&boundsFile);
        for (int i = 0; i < NumberVariables; i++){

           aLine = XLows[i] + " " +  XMids[i] + " " +
                XHighs[i] + " " + theDesignVariableNames[i] + "\n";
           output << aLine;
        }
        boundsFile.close();
        result = true;
    }
    return result;
 }

void HPDOptVariableDefine::getNoiseIndices() {
    QStringList allNames = getAllNames();

    noiseIndices.clear();
    designIndices.clear();
    bool found;
    for (int j = 0; j <  NumberRandomVariables; j++){
        found = false;
      for (int i = 0; i < theDesignVariableNames.size(); i++){
          if (allNames[j] == theDesignVariableNames[i]){
              found = true;
          }
      }
      if (!found){
         // have a noise name;
          // add to the noise indices
          noiseIndices <<  j;
      } else {
          // add to the design indices
          designIndices << j;
      }

    }
}

QStringList  HPDOptVariableDefine::getAllNames() {
    QString aLine;
    QStringList aSplit;
    QStringList result;

    QString aName;
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile parms ( dir.absoluteFilePath(nameFile));
    if (parms.exists()){  // The file with the variable information
        if (parms.open(QIODevice::ReadOnly)){
            QTextStream input(&parms);
            //lineCt = 0;
            while ( !input.atEnd() ){
                aLine = input.readLine();

                aSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
                aName = aSplit[0];
                result << aName;

            } // end while
            parms.close();
        }
     }
      return result;
}

QStringList  HPDOptVariableDefine::getNoiseMeans() {
    QString aLine;
    QStringList aSplit;
    QStringList result;
    int lineCt;
    QString aMean;
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile parms ( dir.absoluteFilePath(theDataFile ));
    if (parms.exists()){  // The file with the variable information
        if (parms.open(QIODevice::ReadOnly)){
            QTextStream input(&parms);
            lineCt = 0;
            aLine = input.readLine();  //swollow a line
            while ( !input.atEnd() ){
                aLine = input.readLine();

                for (int i = 0; i < noiseIndices.size(); i++){
                if (noiseIndices[i] == lineCt){
                aSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
                aMean = aSplit[1];
                result << aMean;
                }  //end if
                }  // end for i
                lineCt++;
            } // end while
            parms.close();
        }
     }
      return result;
}

QStringList  HPDOptVariableDefine::getNoiseSigmas() {
    QString aLine;
    QStringList aSplit;
    QStringList result;
    int lineCt;
    QString aSigma;
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile parms ( dir.absoluteFilePath(theDataFile ));
    if (parms.exists()){  // The file with the variable information
        if (parms.open(QIODevice::ReadOnly)){
            QTextStream input(&parms);
            lineCt = 0;
            aLine = input.readLine();  //swollow a line
            while ( !input.atEnd() ){
                aLine = input.readLine();

                for (int i = 0; i < noiseIndices.size(); i++){
                if (noiseIndices[i] == lineCt){
                aSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
                aSigma = aSplit[2];
                result << aSigma;
                }  //end if
                }  // end for i
                lineCt++;
            } // end while
            parms.close();
        }
     }
      return result;
}

void  HPDOptVariableDefine::setRunNumber() {

    QString aLine;
    QStringList theRunList;
    int theCount;

    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile aFile(dir.absoluteFilePath(theRunFile));
    QFile aListFile(dir.absoluteFilePath(theRunListFile));

    theCount = 1;
    if (HPDOptToolsPagePtr->getStartState()){
        // when starting
        aLine = "1" ;
        theRunNumber = "1";
        theCount = 1;
    } else {

    // if the run list file exists, add the run number to the file list and rewrite the file
    if (aListFile.exists()){
        if (aListFile.open(QIODevice::ReadOnly))
        {
         QTextStream input(&aListFile);

         aLine = input.readLine();

         theRunList = aLine.split(" "); // = aLine + " " + theRunNumber;

         aFile.close();

         int aNum = theRunList.last().toInt();
         aNum++;  // the next number
         theRunNumber = QString::number(aNum);
         aLine = aLine + " " + theRunNumber;
         theCount = theRunList.count() + 1;
        }
    } else{
        aLine = "1" ;
        theRunNumber = "1";
        theCount = 1;
    // if the run file does not exist set the run number to 1 and write the file
    }
    }
    HPDOptToolsPagePtr->writeSingleLineFile(theRunListFile, aLine, projectName);
    //  rewrite the file with the count of runs
    HPDOptToolsPagePtr->writeSingleLineFile(theRunFile, QString::number(theCount), projectName);
 //   haveNewRunNumber = true;
}

void  HPDOptVariableDefine::setOldRunNumber() {

    QString aLine;
    QStringList theRunList;
    int theCount;

    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile aFile(dir.absoluteFilePath(theRunFile));
    QFile aListFile(dir.absoluteFilePath(theRunListFile));

    theCount = 1;

    // if the run list file exists, take the last run number
    // from the file list
    if (aListFile.exists()){
        if (aListFile.open(QIODevice::ReadOnly))
        {
         QTextStream input(&aListFile);

         aLine = input.readLine();

         theRunList = aLine.split(" "); // = aLine + " " + theRunNumber;

         aFile.close();

         int aNum = theRunList.last().toInt();

         theRunNumber = QString::number(aNum);
       }

     } else {
        aLine = "1" ;
        theRunNumber = "1";
        theCount = 1;
    // if the run file does not exist set the run number to 1 and write the file
        HPDOptToolsPagePtr->writeSingleLineFile(theRunListFile, aLine, projectName);
        //  rewrite the file with the count of runs
        HPDOptToolsPagePtr->writeSingleLineFile(theRunFile, QString::number(theCount), projectName);
     //   haveNewRunNumber = true;

    }

}

void  HPDOptVariableDefine::copyOutputs(QString project, QString aRunNumber) {
    // copy files to ones suffixed with the run number
    QStringList theFilesToCopy;

    theFilesToCopy << "R000.exe" << "R000.dat" << "R000z1.file" << "R000z2.file" <<
                      "R000.var" <<
                      "R000t_s.f"<< "xlv3.dat" << "zrange.ans" << "xvar.dat" <<
                      "noiseNames.txt" << "noiseTypes.txt" << "noiseMeans.txt" << "noiseSigmas.txt" <<
                   "R000Zsimp.file" << "sigma_n.dat" << "coef_n.dat" << "coef_d.dat" <<
                   "zmean.f" << "Z000.file" << "Coef.file" << "Coef1.file"  << "Coef2.file" <<
                   "minsig.exe" << "topt.ans" << "tzmain.f" << "tzmain.exe" <<
                   "dopt.ans" << "target.ans";

    for (int i = 0 ; i < theFilesToCopy.size(); i++) {
        copyFile(theFilesToCopy[i], project, aRunNumber);
     }
}

void HPDOptVariableDefine::copyFile(QString fileName, QString project, QString aRunNumber) {
    // copy file to one suffixed with the run number
    QString newName;
    QDir  homeDir = QDir::homePath();
    QString t;
    QDir dir(homeDir.absoluteFilePath(project));

    QFile aFile(dir.absoluteFilePath(fileName));
    int len = 0;
    newName = fileName + ".run" + aRunNumber;

    QFile bFile(dir.absoluteFilePath(newName));
    t = bFile.fileName();
    if (aFile.exists()){
        if (bFile.exists()) bFile.remove();
        len = aFile.copy(bFile.fileName());
    }
    len++;  // need to add error check
}

void HPDOptVariableDefine::displayError() {
// if R000.exit exists, the Fortran program returned an error,
// display the message in the file and exit
// for an early exit
QDir dir(homeDir.absoluteFilePath(projectName));
QFile aFile(dir.absoluteFilePath("R000.exit"));
QMessageBox msgBox;
QString theErrors;

if (aFile.exists()){

    aFile.open(QIODevice::ReadOnly);

    QTextStream in(&aFile);

    theErrors = tr(" The following execution error was found: \n") +
            in.readAll();

    msgBox.setIcon(QMessageBox::Critical);
    msgBox.setText(theErrors);
    msgBox.setStandardButtons(QMessageBox::Ok);
    msgBox.setDefaultButton(QMessageBox::Ok);
    msgBox.exec();
    // display error, and exit
    exit(111);
 }
}

void HPDOptVariableDefine::reloadRunNumber() {

    QString aLine;
    QStringList theRunList;

    QDir dir( homeDir.absoluteFilePath( projectName ) );
    QFile aFile( dir.absoluteFilePath( theRunFile ) );
    QFile aListFile( dir.absoluteFilePath( theRunListFile ) );

    if ( aListFile.exists() ) {
        if ( aListFile.open( QIODevice::ReadOnly ) ) {
         QTextStream input( &aListFile );

         aLine = input.readLine();

         theRunList = aLine.split( " " );

         aFile.close();

         int aNum = theRunList.last().toInt();

         theRunNumber = QString::number( aNum );

        }

    } else {
        theRunNumber = "1";
    }
}
