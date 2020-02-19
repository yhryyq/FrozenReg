// copyright 2019 Variability Associates
#include "VariabilityWizard.h"
#include "HPDVA/HPDVAOutputVariablesPage.h"
#include "HPDOpt/HPDOptToolsPage.h"
#include "HPDOpt/HPDOptVariableDistribution.h"
#include "HPDOpt/HPDOptVariableDefine.h"
#include "HPDOpt/HPDOptTargetPage.h"
#include "HPDOpt/HPDOptOptionsPage.h"
#include "HPDOpt/HPDOptOldProject.h"

#include <QRegExp>
#include <QSyntaxHighlighter>
#include <QAbstractItemView>

extern HPDVAOutputVariablesPage *HPDVAOutputVariablesPagePtr;
extern HPDOptOptionsPage *HPDOptOptionsPagePtr;
extern HPDOptToolsPage *HPDOptToolsPagePtr;
extern HPDOptVariableDistribution *HPDOptVariableDistributionPtr;
extern HPDOptVariableDefine *HPDOptVariableDefinePtr;
extern HPDOptTargetPage* HPDOptTargetPagePtr;
extern HPDOptOldProjectPage *HPDOptOldProjectPtr;

HPDOptTargetPage::HPDOptTargetPage(QWidget *parent)
    : QWizardPage(parent)
{
    homeDir = QDir::homePath();
    theCompiledTools  = QCoreApplication::applicationDirPath() + "/HPDOpt/Fortran/CompiledTools/Objects/";

    theLevel5AnsFile  = "tsub8s.ans";  // has the grid points
    theDataFile       = "target.dat";
    theBoundFile      = "ckbd.dat";
    theZRangeFile     = "zrange.ans";  // for CC lab
}

void HPDOptTargetPage::defineLayout() {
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
    if (withTarget){
         layout->addWidget(targetGridTable, 10);
         layout->addWidget(buttonsTable,10);
    } else {
         layout->addWidget(targetInfo, 7);
         layout->addWidget(targetGridTable, 3);
         layout->addWidget(buttonsTable,4);
    }
    setLayout(layout);

    theResults  = tr("<font color=red>PICK</font><font color=black> zTarget </font>");

    setTitle( theResults );

    setMinimumSize(aWidth,aHeight);
    resize(aWidth,aHeight);
}

void HPDOptTargetPage::initializePage(){

    theTypeNumber = 1;
    withTarget = false;
    withLab    = false;
 //   withInner  = true;
    OptToolsName = HPDOptToolsPagePtr->getOptToolsName();
    withInner =  (HPDOptToolsPagePtr->getNoiseNumber() == "1");
    if (HPDOptToolsPagePtr->getProjectState() ==  HPDOptToolsPagePtr->newProject ){
       projectName = HPDOptToolsPagePtr->getOptProjectName();
       TAVAProjectName = HPDOptOptionsPagePtr->getTAVAProjectName();

       analytical = HPDOptToolsPagePtr->getTypeNumber() == "1";
       withLab    = !analytical;
       usingTava  = HPDOptToolsPagePtr->getComputationMethod() == "1";
       withTarget = HPDOptToolsPagePtr->getZTargetNumber() == "2";

       typeNumber = HPDOptToolsPagePtr->getTypeNumber();

    } else {
        // an old project
       projectName = HPDOptOldProjectPtr->getOptProjectName();
       TAVAProjectName = HPDOptOldProjectPtr->getTAVAProjectName();

       typeNumber = HPDOptOldProjectPtr->getTypeNumber();
       theTargetType = HPDOptOldProjectPtr->getTargetTypeNumber();
       theTypeNumber = theTargetType.toInt();
       analytical = HPDOptOldProjectPtr->getTypeNumber() == "1";
       withLab    = !analytical;
       usingTava  = HPDOptOldProjectPtr->getComputationMethod() == "1";
       withTarget = HPDOptOldProjectPtr->getZTargetNumber() == "2";



    }
 //   withLab = typeNumber == "2" || typeNumber == "3";

    createProjectInfoTable();
    createInfo();
    createGridTable();
    createButtonsTable();
    fillProjectInfoTable();
    fillInfoTable();
    fillGridTable();
    fillButtonsTable();
    defineLayout();

    setButtonText(QWizard::CancelButton, "Cancel");

    clearButtons();
}

bool HPDOptTargetPage::validatePage(){
    QString theLow;
    QString theHigh;
    double low, high;
    double mid, delta;
    QString theLine = QString::number(theTypeNumber);
    bool result = false;
    bool lowOk, highOk;
    QString theRunNumber;
    // must select a target type if with specified zmean - no target
    if (!withTarget){
        // check one of the buttons was selected
        if ( !(LowerZBoundRadioButton->isChecked() ||
            UpperZBoundRadioButton->isChecked() ||
            ZRangeRadioButton->isChecked()      ||
            ZMeanRangeRadioButton->isChecked() ) ){
            // if not, pop up problem and return false
            // to stay on page
            QMessageBox::warning(this, "", tr("Pick z target !"));
            return false;

        }
    }

    switch (theTypeNumber) {
    case 1:
        lowText = buttonsTable->item(0,1)->text();
        highText = buttonsTable->item(0,1)->text();
        low =  buttonsTable->item(0,1)->text().toDouble(&lowOk);
        if (!lowOk){
            QMessageBox::warning(this, "", tr("Please correct the value for a !"));
            return false;
        }
        high = low;
        result = ( low  >= zMinLB.toDouble());
        theLow = QString::number(low,'f', 6);
        theHigh = theLow;
        zTargetString = "z > " + lowText;
        if (!result){
            QMessageBox::warning(this, "", tr("Please correct the value for a !"));
            return false;
        }
        break;
    case 2:
        highText = buttonsTable->item(1,1)->text();
        lowText = buttonsTable->item(1,1)->text();
        high =  buttonsTable->item(1,1)->text().toDouble(&highOk);
        low = high;
        theHigh = QString::number(high,'f', 6);
        theLow = theHigh;
        result = ( high  <= zMaxUB.toDouble()) ;
        if (!highOk){
            QMessageBox::warning(this, "", tr("Please correct the value for b !"));
            return false;
        }
        zTargetString = "z < " + highText;
        if (!result){
            QMessageBox::warning(this, "", tr("Please correct the value for b !"));
            return false;
        }
        break;
    case 3 :
        lowText = buttonsTable->item(2,1)->text();
        highText = buttonsTable->item(2,2)->text();

        low =  buttonsTable->item(2,1)->text().toDouble(&lowOk);
        high = buttonsTable->item(2,2)->text().toDouble(&highOk);

        if (!(lowOk && highOk)){
            QMessageBox::warning(this, "", tr("Please correct the values for c and/or d !"));
            return false;
        }

        mid = 0.5*(low + high);
        delta = mid - low;
        zTargetString = lowText + " < z < " + highText;
        result = ( low  >= zMinLB.toDouble())  && ( high <= zMaxUB.toDouble());
        if (!result){
           QMessageBox::warning(this, "", tr("Please correct the values for c and/or d !"));
            return false;
        }
        // for this case the first value is a mid value
        // the second value is a delta
        theLow = QString::number(mid,'f', 6);
        theHigh = QString::number(delta,'f', 6);

        break;
    case 4:
        if (withTarget){
            lowText = buttonsTable->item(0,1)->text();
            highText = buttonsTable->item(0,3)->text();

            low =  buttonsTable->item(0,1)->text().toDouble(&lowOk);
            high = buttonsTable->item(0,3)->text().toDouble(&highOk);

        } else {
            lowText = buttonsTable->item(3,1)->text();
            highText = buttonsTable->item(3,2)->text();

            low =  buttonsTable->item(3,1)->text().toDouble(&lowOk);
            high = buttonsTable->item(3,2)->text().toDouble(&highOk);
        }

        if (!(lowOk && highOk)){
            QMessageBox::warning(this, "", tr("Please correct the zTarget values !"));
             return false;
        }
        theLow = QString::number(low);
        theHigh = QString::number(high);
        theZLow = QString::number(low);  // saved for results
        theZHigh = QString::number(high);
        mid = 0.5*(low + high);
        delta = mid - low;
        zTargetString = lowText + " < zmean < " + highText;
        if (withTarget){
            result = true;
        } else {

            // no range check for with target
            result = ( low  >= zMeanLB.toDouble() )  && ( high <= zMeanUB.toDouble());
        }
        if (!result){
            QMessageBox::warning(this, "", tr("Please correct the zTarget values !"));
            return false;
        }

        // for this case the first value is a mid value
        // the second value is a delta
        theLow = QString::number(mid,'f', 6);
        theHigh = QString::number(delta,'f', 6);

        break;
    default: break;
             return false;  // message?
            }
    if (withTarget){

        theLine = "";
    }
    theLine = theLine + " " + theLow + " " + theHigh;

    writeSingleLineFile(theDataFile, theLine, projectName);
    // execute function that depends on number of design variables --
    // looks to be no more than 6 design variables are possible
    runCaseAnalysis();

    theRunNumber = HPDOptVariableDefinePtr->getRunNumber();

    copyOutputs(projectName,theRunNumber);

    return true;
}

int HPDOptTargetPage::nextId() const
{
    HPDOptTargetPagePtr->reinit();
    return VariabilityWizard::HPD_Opt_Cases_Page;
}

void HPDOptTargetPage::createProjectInfoTable()
{
    projectInfoTable = new QTableWidget(1,6);
    projectInfoTable->horizontalHeader()->hide();
    projectInfoTable->verticalHeader()->hide();
    projectInfoTable->setShowGrid(false);
    projectInfoTable->setMaximumHeight(40);
}

void HPDOptTargetPage::createInfo(){
    targetInfo = new QTextEdit();
    targetInfo->setMaximumHeight(240);
}

void HPDOptTargetPage::createGridTable(){
    QStringList labels;
    QTableWidgetItem *header1;

    labels << " " << " ";
    if (withTarget){
       header1  = new QTableWidgetItem(tr("From the deterministic analysis,  we have the following in the Design Region"));
    } else {
       header1  = new QTableWidgetItem(tr("For Properly Specifying the zTarget(s), the 5-level analysis yields the following in the Design Region"));
    }
    header1->setForeground(Qt::red);
    targetGridTable = new QTableWidget(3,2); // 3 rows 2 columns
    targetGridTable->setHorizontalHeaderLabels(labels);
    targetGridTable->setHorizontalHeaderItem(1,header1);

    targetGridTable->verticalHeader()->hide();
    targetGridTable->setShowGrid(false);
    targetGridTable->setMaximumHeight(200);
}

void HPDOptTargetPage::createButtonsTable()
{
    QTableWidgetItem *col2;
    QStringList labels;
    if (withTarget){
        col2 = new QTableWidgetItem(tr("SET zmeanTarget Range"));
        theTypeNumber = 4;

    } else {
       col2 = new QTableWidgetItem(tr("SET zTarget"));
       theTypeNumber = 1;
    }
    col2->setForeground(Qt::red);
    labels << " " << " " << " " << " " << " " << " " << " " << " " ;
    buttonsTable = new QTableWidget(4,8);
    buttonsTable->horizontalHeader()->setDefaultSectionSize(90);
    buttonsTable->setHorizontalHeaderLabels(labels);
    buttonsTable->setHorizontalHeaderItem(1,col2);
    buttonsTable->verticalHeader()->hide();
    buttonsTable->setShowGrid(false);
    buttonsTable->setMaximumHeight(320);

    // create the buttons
    LowerZBoundRadioButton = new QRadioButton(tr("Type 1 "));
    LowerZBoundRadioButton->setAutoFillBackground(true);
    LowerZBoundRadioButton->setStyleSheet("background-color: rgb(255, 255, 255); color: rgb(255,0, 0)");

    UpperZBoundRadioButton = new QRadioButton(tr("Type 2 "));
    UpperZBoundRadioButton->setAutoFillBackground(true);
    UpperZBoundRadioButton->setStyleSheet("background-color: rgb(255, 255, 255); color: rgb(255,0, 0)");

    ZRangeRadioButton      = new QRadioButton(tr("Type 3 "));
    ZRangeRadioButton->setAutoFillBackground(true);
    ZRangeRadioButton->setStyleSheet("background-color: rgb(255, 255, 255); color: rgb(255,0, 0)");

    ZMeanRangeRadioButton  = new QRadioButton(tr("Type 4 " ));
    ZMeanRangeRadioButton->setAutoFillBackground(true);
    ZMeanRangeRadioButton->setStyleSheet("background-color: rgb(255, 255, 255); color: rgb(255,0, 0)");

    connect(LowerZBoundRadioButton, SIGNAL(clicked(bool)), this, SLOT(ExecuteLowerZSelected(bool)));
    connect(UpperZBoundRadioButton, SIGNAL(clicked(bool)), this, SLOT(ExecuteUpperZSelected(bool)));
    connect(ZRangeRadioButton, SIGNAL(clicked(bool)), this, SLOT(ExecuteZRangeSelected(bool)));
    connect(ZMeanRangeRadioButton, SIGNAL(clicked(bool)), this, SLOT(ExecuteZMeanRangeSelected(bool)));
}

void HPDOptTargetPage::fillProjectInfoTable()
{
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

    twoNames = HPDOptVariableDefinePtr->getDisplayNames();
    OptToolsName = HPDOptToolsPagePtr->getOptToolsName();
    toolInfoDescription = QString(tr("Path Selected:   ")) + Spaces + "<font color=red>" +
            OptToolsName + "</font>";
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

void HPDOptTargetPage::fillInfoTable(){
    QString tableData;
    QString startData;
    QString optionData;
    QString endData;

    startData =  tr("<p>  Now, you have the <font color = red>OPTION</font> to define the <font color = red>specific zTarget</font>. ") +
            tr("(If you <font color = red>CHOOSE NOT TO</font>, just click <font color = red>Exit</font>.) </p>") ;

    if (theTypeNumber == 4 ){
        // have a zmean target range
        // so do not allow the choice of other targets
        optionData = tr("<p> There are <font color = red>4 TYPES</font> of Target constraints users encounter.  However you have chosen the zmean constraint on a previous page. </p> ");

    } else {
        optionData = tr("<p> There are <font color = red>4 TYPES</font> of Target constraints users encounter: </p> ") ;
    }
    if (OptToolsName == "FF"){
    endData =   tr("<p><font color = red> Type 1:</font> &nbsp; &nbsp; &nbsp; &nbsp; z &gt; <font color = red> a </font> &nbsp; &nbsp; &nbsp; &nbsp; &nbsp; &nbsp;where  <font color = red>a</font> =  mean - 3 sigma (equivalent) </p>") +
            tr("<p><font color = red> Type 2:</font> &nbsp; &nbsp; &nbsp; &nbsp; z &lt; <font color = red> b </font> &nbsp; &nbsp; &nbsp; &nbsp; &nbsp; &nbsp;where  <font color = red>b</font> =  mean + 3 sigma (equivalent) </p>") +
            tr("<p><font color = red> Type 3:</font> &nbsp; &nbsp; &nbsp; &nbsp; <font color = red>c</font> &lt; z &lt; <font color = red>d</font> &nbsp; &nbsp; &nbsp;where  <font color = red>c</font> =  mean - 3 sigma (equivalent) and <font color = red>d</font> =  mean + 3 sigma (equivalent) </p> " ) +
            tr("<p><font color = red> Type 4:</font> &nbsp; &nbsp; &nbsp; &nbsp; <font color = red>e1</font> &lt; zmean &lt; <font color = red>e2</font> &nbsp; &nbsp; &nbsp;(where zmean is to be within some Target <font color = red>range</font>) </p> ") +
            tr("<p> &nbsp; &nbsp; &nbsp; &nbsp; &nbsp; &nbsp; &nbsp; &nbsp; &nbsp; &nbsp; &nbsp; &nbsp; &nbsp; &nbsp; &nbsp; &nbsp; (Note:  If we want an exact target for zmean, we can't set zmean = e.  </p> ") +
            tr("<p> &nbsp; &nbsp; &nbsp; &nbsp; &nbsp; &nbsp; &nbsp;  &nbsp; &nbsp; &nbsp; &nbsp; &nbsp;&nbsp; &nbsp; &nbsp; &nbsp; &nbsp; Instead, we have to set a small region about e.) </p> ") ;
    } else {
        endData =   tr("<p><font color = red> Type 1:</font> &nbsp; &nbsp; &nbsp; &nbsp; z &gt; <font color = red> a </font> &nbsp; &nbsp; &nbsp; &nbsp; &nbsp; &nbsp;where  <font color = red>a</font> =  mean - 3 sigma ( = zmin ) </p>") +
                tr("<p><font color = red> Type 2:</font> &nbsp; &nbsp; &nbsp; &nbsp; z &lt; <font color = red> b </font> &nbsp; &nbsp; &nbsp; &nbsp; &nbsp; &nbsp;where  <font color = red>b</font> =  mean + 3 sigma ( = zmax) </p>") +
                tr("<p><font color = red> Type 3:</font> &nbsp; &nbsp; &nbsp; &nbsp; <font color = red>c</font> &lt; z &lt; <font color = red>d</font> &nbsp; &nbsp; &nbsp;where  <font color = red>c</font> =  mean - 3 sigma and <font color = red>d</font> =  mean + 3 sigma </p> " ) +
                tr("<p><font color = red> Type 4:</font> &nbsp; &nbsp; &nbsp; &nbsp; <font color = red>e1</font> &lt; zmean &lt; <font color = red>e2</font> &nbsp; &nbsp; &nbsp;(where zmean is to be within some Target <font color = red>range</font>) </p> ") +
                tr("<p> &nbsp; &nbsp; &nbsp; &nbsp; &nbsp; &nbsp; &nbsp; &nbsp; &nbsp; &nbsp; &nbsp; &nbsp; &nbsp; &nbsp; &nbsp; &nbsp; (Note:  If we want an exact target for zmean, we can't set zmean = e.  </p> ") +
                tr("<p> &nbsp; &nbsp; &nbsp; &nbsp; &nbsp; &nbsp; &nbsp;  &nbsp; &nbsp; &nbsp; &nbsp; &nbsp;&nbsp; &nbsp; &nbsp; &nbsp; &nbsp; Instead, we have to set a small region about e.) </p> ") ;
    }
    tableData = startData + optionData + endData;

    targetInfo->setHtml(tableData);
    targetInfo->setTextInteractionFlags(Qt::NoTextInteraction);
}

void HPDOptTargetPage::fillGridTable(){
    QTableWidgetItem *dummyWidgetItem;
    QTableWidgetItem *row2Item;
    QString row2 = tr("Note:  The range you choose below can be outside the above deterministic range due to effects of Variability.");

    QString theRunNumber = HPDOptVariableDefinePtr->getRunNumber();

    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile lev5File( dir.absoluteFilePath(theLevel5AnsFile + ".run" + theRunNumber ));
    QFile boundFile(dir.absoluteFilePath(theBoundFile + ".run" + theRunNumber));
    int row = 0;
    QString aLine;
    QString bLine;
    QString cLine;
    QStringList firstSplit;
    QTableWidgetItem *someData;
    QFont f;

    f.setUnderline(true);

//    int currentRowCt = targetGridTable->rowCount();
  //  for (int i = currentRowCt - 1; i >= 0; i--){
    //    targetGridTable->removeRow(i);
//    }
    row2Item = new QTableWidgetItem("");
    if (withTarget){

        setZMeanBounds();

        aLine = tr("The low value of z is > ") + zMeanLB  + tr("   and    the high value of z is < " )+ zMeanUB;


  //      targetGridTable->insertRow(0);
        dummyWidgetItem = new QTableWidgetItem("");

        someData = new QTableWidgetItem(aLine);
        someData->setFlags(Qt::NoItemFlags);
        someData->setTextColor(Qt::black);
        targetGridTable->setItem(0,0, dummyWidgetItem);
        targetGridTable->setItem(0,1, someData);
        targetGridTable->setItem(2,1, row2Item);
        row2Item->setFlags(Qt::NoItemFlags);
        row2Item->setTextColor(Qt::black);

        targetGridTable->item(2,1)->setText(row2);
   //     targetGridTable->insertRow(1);

    } else {

    if (OptToolsName == "FF" && lev5File.exists()){  // The file with the  level 5 results

          if (lev5File.open(QIODevice::ReadOnly))
          {
              QTextStream input(&lev5File);

              // discard all lines down to "For 5 level"
              while (! (input.atEnd()  || aLine.contains("For 5 level") )){
                  aLine = input.readLine();
              }
              row = 0;
              while (! (input.atEnd())){
                 aLine = input.readLine();
                 if (!(aLine.contains ("****") ||
                       aLine.contains ("5 level") || aLine == " " || aLine == "  ")){ // discard asterisx lines

               //    targetGridTable->insertRow(row);

                   firstSplit = aLine.split(QRegExp("[,()]"),QString::SkipEmptyParts);
                   bLine = firstSplit[1].remove(' ');
                   cLine = firstSplit[2].remove(' ');
                   switch (row){
                   case 0:
                       zMeanLB = bLine;
                       zMeanUB = cLine;
                       break;
                   case 1:
                       zMinLB = bLine;
                       zMinUB = cLine;
                       break;
                   case 2:
                       zMaxLB = bLine;
                       zMaxUB = cLine;
                       break;
                   default: break;
                   }
                   dummyWidgetItem = new QTableWidgetItem("");

                   someData = new QTableWidgetItem(aLine);
                   someData->setFlags(Qt::NoItemFlags);
                   someData->setTextColor(Qt::black);
                   targetGridTable->setItem(row,0, dummyWidgetItem);
                   targetGridTable->setItem(row,1, someData);

                   row++;
                  }
               }

               lev5File.close();
           }
     }
        // for CC use ckbd.dat
     if (OptToolsName == "CC" && boundFile.exists()){  // The file with the bounds results

              if (boundFile.open(QIODevice::ReadOnly))
              {
                  QTextStream input(&boundFile);

                  // file has 3 lines with lower and upper bounds

                  for (int i = 0; i<3; i++){
                     aLine = input.readLine();

                  //   targetGridTable->insertRow(row);
                     firstSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
                     bLine = firstSplit[0];
                     cLine = firstSplit[1];
                       switch (i){
                       case 0:
                           zMeanLB = bLine;
                           zMeanUB = cLine;
                           aLine = "mean of z lies in ( "  + bLine  + " , " + cLine + " )";
                           break;
                       case 1:
                           zMinLB = bLine;
                           zMinUB = cLine;
                           aLine = "mean - 3 sigma lies in ( "  + bLine  + " , " + cLine + " )";
                           break;
                       case 2:
                           zMaxLB = bLine;
                           zMaxUB = cLine;
                           aLine = "mean + 3 sigma lies in ( "  + bLine  + " , " + cLine + " )";
                           break;
                       default: break;
                       }
                       dummyWidgetItem = new QTableWidgetItem("");

                       someData = new QTableWidgetItem(aLine);
           ////            someData->setFlags(Qt::NoItemFlags);
                       someData->setTextColor(Qt::black);

                       targetGridTable->setItem(i,0, dummyWidgetItem);
                       targetGridTable->setItem(i,1, someData);

                       row++;
                      }
                   }

                   boundFile.close();
               }
    }
    targetGridTable->resizeColumnsToContents();
    targetGridTable->resizeRowsToContents();
}

void HPDOptTargetPage::fillButtonsTable(){
    QTableWidgetItem *dummyWidgetItem;
    QTableWidgetItem *theValueLB;
    QTableWidgetItem *theValueUB;

    QColor color( Qt::cyan );

    for (int i = 0; i <= 7; i++){
        for (int j= 0; j <= 3; j++){
          dummyWidgetItem = new QTableWidgetItem("");
          dummyWidgetItem->setFlags(Qt::NoItemFlags);
          buttonsTable->setItem(j, i, dummyWidgetItem);
        }
    }
    if (HPDOptToolsPagePtr->getProjectState() ==  HPDOptToolsPagePtr->newProject ){

        theValueLB = new QTableWidgetItem(QString (tr("ENTER the low value for zmeanTarget  ")));

        theValueUB = new QTableWidgetItem(QString (tr("ENTER the high value for zmeanTarget ")));
        theValueLB->setBackgroundColor( color );

        theValueUB->setBackgroundColor( color );
    } else {
        // old project
        theValueLB = new QTableWidgetItem(HPDOptOldProjectPtr->getZLow());

        theValueUB = new QTableWidgetItem(HPDOptOldProjectPtr->getZHigh());
        theValueLB->setBackgroundColor( color );

        theValueUB->setBackgroundColor( color );
    }
    if (withTarget){

       setZMeanBounds();

       buttonsTable->setItem(0,1,theValueLB);
       buttonsTable->setItem(0,3,theValueUB);

  } else {
       buttonsTable->setCellWidget(0,0, LowerZBoundRadioButton); // row 0, col 1
       buttonsTable->setCellWidget(1,0, UpperZBoundRadioButton); // row 1, col 1
       buttonsTable->setCellWidget(2,0, ZRangeRadioButton);      // row 2, col 1
       buttonsTable->setCellWidget(3,0, ZMeanRangeRadioButton);
   }
   buttonsTable->resizeColumnsToContents();
}

void HPDOptTargetPage::ExecuteLowerZSelected(bool){
    QTableWidgetItem *dummyWidgetItem;

    QTableWidgetItem *theValue;
    QTableWidgetItem *anotherValue;

    QString maxLower = tr("   a  should be > ") + zMinLB;

    QColor color( Qt::cyan );

    theTypeNumber = 1;

    if (HPDOptToolsPagePtr->getProjectState() ==  HPDOptToolsPagePtr->newProject ){
        theValue = new QTableWidgetItem(QString (tr("< ENTER a >")));
        theValue->setBackgroundColor( color );
    } else {
        // old project
        theValue = new QTableWidgetItem(HPDOptOldProjectPtr->getZLow());
        theValue->setBackgroundColor( color );
    }

    anotherValue = new QTableWidgetItem(maxLower);

    for (int i = 1; i <= 3; i++){
        for (int j= 0; j <= 3; j++){
          dummyWidgetItem = new QTableWidgetItem("");
          dummyWidgetItem->setFlags(Qt::NoItemFlags);
          buttonsTable->setItem(j, i, dummyWidgetItem);
        }
    }

    buttonsTable->setItem(0,1,theValue);
    buttonsTable->setItem(0,2,anotherValue);

    buttonsTable->resizeColumnsToContents();
}

void HPDOptTargetPage::ExecuteUpperZSelected(bool){
    QTableWidgetItem *theValue;
    QTableWidgetItem *anotherValue;
    QTableWidgetItem *dummyWidgetItem;

    QString minUpper = tr("   b  should be < ") + zMaxUB;
    QColor color( Qt::cyan );

    theTypeNumber = 2;

    if (HPDOptToolsPagePtr->getProjectState() ==  HPDOptToolsPagePtr->newProject ){

       theValue = new QTableWidgetItem(QString (tr("< ENTER b >")));
       theValue->setBackgroundColor( color );

    } else {
        // old project

        theValue = new QTableWidgetItem(HPDOptOldProjectPtr->getZHigh());
        theValue->setBackgroundColor( color );

    }

    anotherValue = new QTableWidgetItem(minUpper);

    for (int i = 1; i <= 3; i++){
        for (int j= 0; j <= 3; j++){
          dummyWidgetItem = new QTableWidgetItem("");
          dummyWidgetItem->setFlags(Qt::NoItemFlags);
          buttonsTable->setItem(j, i, dummyWidgetItem);
        }
    }

    buttonsTable->setItem(1,1,theValue);
    buttonsTable->setItem(1,2,anotherValue);

    buttonsTable->resizeColumnsToContents();
}

void HPDOptTargetPage::ExecuteZRangeSelected(bool){

    QTableWidgetItem *theValueLB;
    QTableWidgetItem *theValueUB;
    QTableWidgetItem *anotherValue;
    QTableWidgetItem *dummyWidgetItem;

    QString zRange = tr("   c  should be > ") + zMinLB  + tr(" and d  should be  < ") + zMaxUB;
    QColor color( Qt::cyan );

    theTypeNumber = 3;

    if (HPDOptToolsPagePtr->getProjectState() ==  HPDOptToolsPagePtr->newProject ){

        theValueLB = new QTableWidgetItem(QString (tr("< ENTER c >")));
        theValueLB->setBackgroundColor( color );
        theValueUB = new QTableWidgetItem(QString (tr("< ENTER d >")));
        theValueUB->setBackgroundColor( color );
    } else {
        // old project
        theValueLB = new QTableWidgetItem(HPDOptOldProjectPtr->getZLow());
        theValueLB->setBackgroundColor( color );

        theValueUB = new QTableWidgetItem(HPDOptOldProjectPtr->getZHigh());
        theValueUB->setBackgroundColor( color );

    }

    anotherValue = new QTableWidgetItem(zRange);
    for (int i = 1; i <= 3; i++){
        for (int j= 0; j <= 3; j++){
          dummyWidgetItem = new QTableWidgetItem("");
          dummyWidgetItem->setFlags(Qt::NoItemFlags);
          buttonsTable->setItem(j, i, dummyWidgetItem);
        }
    }
    buttonsTable->setItem(2,1,theValueLB);
    buttonsTable->setItem(2,2,theValueUB);

    buttonsTable->setItem(2,3,anotherValue);

    buttonsTable->resizeColumnsToContents();
}

void HPDOptTargetPage::ExecuteZMeanRangeSelected(bool){

    QTableWidgetItem *theValueLB;
    QTableWidgetItem *theValueUB;
    QTableWidgetItem *anotherValue;
    QTableWidgetItem *dummyWidgetItem;

    QString zRange;
    if (withTarget){

        setZMeanBounds();
    }

    zRange = tr("   e1  should be > ") + zMeanLB  + tr(" and  e2  should be < ")+ zMeanUB;

    QColor color( Qt::cyan );
    theTypeNumber = 4;

    if (HPDOptToolsPagePtr->getProjectState() ==  HPDOptToolsPagePtr->newProject ){

     theValueLB = new QTableWidgetItem(QString (tr("ENTER e1 ")));
     theValueUB = new QTableWidgetItem(QString (tr("ENTER e2 ")));
     theValueLB->setBackgroundColor( color );
     theValueUB->setBackgroundColor( color );
    } else {
        // old project
        theValueLB = new QTableWidgetItem(HPDOptOldProjectPtr->getZLow());

        theValueUB = new QTableWidgetItem(HPDOptOldProjectPtr->getZHigh());
        theValueLB->setBackgroundColor( color );
        theValueUB->setBackgroundColor( color );

    }

    anotherValue = new QTableWidgetItem(zRange);
    for (int i = 1; i <= 3; i++){
        for (int j= 0; j <= 3; j++){
          dummyWidgetItem = new QTableWidgetItem("");
          dummyWidgetItem->setFlags(Qt::NoItemFlags);
          buttonsTable->setItem(j, i, dummyWidgetItem);
        }
    }
    buttonsTable->setItem(3,1,theValueLB);
    buttonsTable->setItem(3,2,theValueUB);

    buttonsTable->setItem(3,3,anotherValue);

    buttonsTable->resizeColumnsToContents();
}

void  HPDOptTargetPage::writeSingleLineFile(QString fileName, QString theData, QString project){
    bool opensOK;
    QDir  homeDir = QDir::homePath();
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

void  HPDOptTargetPage::runCaseAnalysis(){
    QString aCommand;
    QString aName = homeDir.absoluteFilePath(projectName);
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile aFile(dir.absoluteFilePath("ddms.ans"));
    QFile FFsolutionFile(dir.absoluteFilePath("tsub5.ans"));
    QFile CCsolutionFile(dir.absoluteFilePath("tsub6.ans"));
    QFile zSigmaFile(dir.absoluteFilePath("zsigma.dat"));

    int len;
    int NumberVariables = HPDOptVariableDefinePtr->getNumberVariables();
    QString CompiledToolsLocation =  theCompiledTools;
    QString tsubName;
    QDir::setCurrent(aName);
    QString zSigma2Name;

    if (analytical){
        CompiledToolsLocation = theCompiledTools + "Analytical/";
    }else {
        CompiledToolsLocation = theCompiledTools + "LabData/";
    }

    if (OptToolsName == "FF"){
        if (withTarget){

        // have a zmean target range
        // delete zsigma.dat if it exists

            if (zSigmaFile.exists()) zSigmaFile.remove();
            // tsub2_n.exe  where n is the number of design variables
            tsubName = CompiledToolsLocation + "tsub2_" + QString::number(NumberVariables) + ".exe > tsub2.ans";
            zSigma2Name = CompiledToolsLocation + "tssub2_" + QString::number(NumberVariables) + ".exe";
    } else {
        if (analytical ){
        //  tsub5_n.exe where n is the number of design variables
        tsubName = CompiledToolsLocation + "tsub5_" + QString::number(NumberVariables)  + ".exe > tsub5.ans";
   //      tsubName = CompiledToolsLocation + "tsub5_" + QString::number(NumberVariables)  + ".exe \"" +
   //              theRunNumber  + "\" > tsub5.ans";
        } else {
   //       tsubName = CompiledToolsLocation + "tssub5_" + QString::number(NumberVariables)  + ".exe > tsub5.ans";
            tsubName = CompiledToolsLocation + "tsub5_" + QString::number(NumberVariables)  + ".exe > tsub5.ans";

        }
        zSigma2Name = "";
    }
        aCommand = tsubName;
        len = HPDVAOutputVariablesPagePtr->executeCommand(aCommand, projectName);
        len++; // need to add error checking, len should be zero
              // increment added to prevent compiler warning
        if (zSigma2Name != "" && withLab){
            aCommand = zSigma2Name;
            len = HPDVAOutputVariablesPagePtr->executeCommand(aCommand, projectName);
            len++; // need to add error checking, len should be zero
        }
    }
    if (OptToolsName == "CC") {
       if (withTarget){
           // have a zmean target range
           // delete zsigma.dat if it exists

            if (zSigmaFile.exists()) zSigmaFile.remove();
            //  tsub2s.exe
            tsubName = CompiledToolsLocation + "tsub2s.exe > tsub2.ans";
            // for full set of zSigmas
            zSigma2Name = CompiledToolsLocation + "tssub2s.exe";

            aCommand = tsubName;
            len = HPDVAOutputVariablesPagePtr->executeCommand(aCommand, projectName);

            aCommand = zSigma2Name;
            len = HPDVAOutputVariablesPagePtr->executeCommand(aCommand, projectName);
            len++; // need to add error checking, len should be zero

            // if inner noise, tsub5s_1.exe
         //   if (withInner){
          //     tsubName = CompiledToolsLocation + "tsub5s_1.exe > tsub5.ans";
          //      aCommand = tsubName;
          //      len = HPDVAOutputVariablesPagePtr->executeCommand(aCommand, projectName);

          ////  } else {
           //     tsubName = CompiledToolsLocation + "tsub5s_2.exe > tsub5.ans";
          //      aCommand = tsubName;
          //      len = HPDVAOutputVariablesPagePtr->executeCommand(aCommand, projectName);

          //  }

      } else {  // No target
        //  tsub2s_1.exe

        tsubName = CompiledToolsLocation + "tsub2s_1.exe > tsub2.ans";
        aCommand = tsubName;
        len = HPDVAOutputVariablesPagePtr->executeCommand(aCommand, projectName);

        // check that ddms.ans exists
        //  if not, do not execute tsub6s_1.exe
        if (aFile.exists()){

        //  tsub6s_1.exe
           tsubName = CompiledToolsLocation + "tsub6s_1.exe > tsub6.ans";
           aCommand = tsubName;
           len = HPDVAOutputVariablesPagePtr->executeCommand(aCommand, projectName);
        } else {
            //no solutions
            aCommand = "cat 'No Solutions Exist' > tsub6.ans";
            len = HPDVAOutputVariablesPagePtr->executeCommand(aCommand, projectName);
        }
        // and copy the 5 level cases that meet the target to tsub5.ans
        // for the printout
        if (FFsolutionFile.exists()){
            // remove the file
            FFsolutionFile.remove();
        }
        CCsolutionFile.copy(FFsolutionFile.fileName());
    }
        len++; // need to add error checking, len should be zero

              // increment added to prevent compiler warning
   }
}

void  HPDOptTargetPage::reinit(){
  fillGridTable();
  refillButtonsTable();
//  fillButtonsTable();
  resetButtons();
}

void HPDOptTargetPage::clearButtons(){
    switch (theTypeNumber) {
     case 1:
        LowerZBoundRadioButton->blockSignals(true);

        LowerZBoundRadioButton->setChecked(false);
        LowerZBoundRadioButton->blockSignals(false);
        LowerZBoundRadioButton->click();

        break;
     case 2:
        UpperZBoundRadioButton->blockSignals(true);

        UpperZBoundRadioButton->setChecked(false);
        UpperZBoundRadioButton->blockSignals(false);
        UpperZBoundRadioButton->click();

         break;
     case 3 :
        ZRangeRadioButton->blockSignals(true);

        ZRangeRadioButton->setChecked(false);
        ZRangeRadioButton->blockSignals(false);
        ZRangeRadioButton->click();

        break;
     case 4:
        if (!withTarget){
           ZMeanRangeRadioButton->blockSignals(true);
           ZMeanRangeRadioButton->setChecked(false);
           ZMeanRangeRadioButton->blockSignals(false);
           ZMeanRangeRadioButton->click();
        }
         break;
     default: break;
                // message?
             }
}
void HPDOptTargetPage::resetButtons(){
    if (!withTarget){
    switch (theTypeNumber) {
     case 1:
        LowerZBoundRadioButton->blockSignals(true);

        LowerZBoundRadioButton->setChecked(true);
        LowerZBoundRadioButton->blockSignals(false);
    //    LowerZBoundRadioButton->click();

        break;
     case 2:
        UpperZBoundRadioButton->blockSignals(true);

        UpperZBoundRadioButton->setChecked(true);
        UpperZBoundRadioButton->blockSignals(false);
   //     UpperZBoundRadioButton->click();

         break;
     case 3 :
        ZRangeRadioButton->blockSignals(true);

        ZRangeRadioButton->setChecked(true);
        ZRangeRadioButton->blockSignals(false);
  //      ZRangeRadioButton->click();

        break;
     case 4:
        if (!withTarget){
           ZMeanRangeRadioButton->blockSignals(true);
           ZMeanRangeRadioButton->setChecked(true);
           ZMeanRangeRadioButton->blockSignals(false);
    //       ZMeanRangeRadioButton->click();
        }
         break;
     default: break;
                // message?
             }
    }
}

void  HPDOptTargetPage::refillButtonsTable(){

  if (withTarget){
      setZMeanBounds();
   }else {
      refillNoTarget();
  }
//  if (ZMeanRangeRadioButton->isChecked()){
//      ExecuteZMeanRangeSelected(true);
//  }
}

void HPDOptTargetPage::refillNoTarget(){

 //   QColor color( Qt::cyan );
    QDir  homeDir = QDir::homePath();
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile aFile(dir.absoluteFilePath(theDataFile));
    QString aLine;
    QStringList aSplit;
    bool opensOK;
    QString ZMid;
    QString ZDelta;

    if (HPDOptToolsPagePtr->getProjectState() ==  HPDOptToolsPagePtr->newProject ){
        // when there is a modify for a new project, check for existance
        // of target.dat and use those values
         if (aFile.exists()){

            opensOK = aFile.open(QIODevice::ReadOnly);

            if (opensOK){
            QTextStream input(&aFile);
            aLine = input.readLine();
            aSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
        //    if (!withTarget){  //no target case
             theTargetType = aSplit[0];
             theTypeNumber = theTargetType.toInt();

            // element 0 is the target case , "1" through "4"
            switch(theTypeNumber ){
            case 1 :

                theZLow = aSplit[1];
                theZHigh = aSplit[2];
                buttonsTable->item(0,1)->setText(theZLow);
                break;
            case 2 :

                theZLow = aSplit[1];
                theZHigh = aSplit[2];
                buttonsTable->item(1,1)->setText(theZHigh);
                break;

            case 3 :

                ZMid = aSplit[1];
                ZDelta = aSplit[2];
                theZLow = QString::number( (ZMid.toDouble() - ZDelta.toDouble()));
                theZHigh = QString::number( (ZMid.toDouble() + ZDelta.toDouble()));
                buttonsTable->item(2,1)->setText(theZLow);
                buttonsTable->item(2,2)->setText(theZHigh);

                break;
            case 4 :

                ZMid = aSplit[1];
                ZDelta = aSplit[2];
                theZLow = QString::number( (ZMid.toDouble() - ZDelta.toDouble()));
                theZHigh = QString::number( (ZMid.toDouble() + ZDelta.toDouble()));
                buttonsTable->item(3,1)->setText(theZLow);
                buttonsTable->item(3,2)->setText(theZHigh);

                break;
            default :
                // should not reach error msg?
                break;
            }

/*
            } else {
                // with target case

                theTargetType = "4";
                ZMid = aSplit[0];
                ZDelta = aSplit[1];
                theZLow = QString::number( (ZMid.toDouble() - ZDelta.toDouble()));
                theZHigh = QString::number( (ZMid.toDouble() + ZDelta.toDouble()));
            }
            */
         }

     }// exists
 } //new
/*
 }else {
        // old project
        theValueLB = new QTableWidgetItem(HPDOptOldProjectPtr->getZLow());

        theValueUB = new QTableWidgetItem(HPDOptOldProjectPtr->getZHigh());
        theValueLB->setBackgroundColor( color );

        theValueUB->setBackgroundColor( color );
    }
    if (withTarget){

       setZMeanBounds();

       buttonsTable->setItem(0,1,theValueLB);
       buttonsTable->setItem(0,3,theValueUB);

  } else {
       buttonsTable->setCellWidget(0,0, LowerZBoundRadioButton); // row 0, col 1
       buttonsTable->setCellWidget(1,0, UpperZBoundRadioButton); // row 1, col 1
       buttonsTable->setCellWidget(2,0, ZRangeRadioButton);      // row 2, col 1
       buttonsTable->setCellWidget(3,0, ZMeanRangeRadioButton);
   }
   */
   buttonsTable->resizeColumnsToContents();
}

void HPDOptTargetPage::setZMeanBounds(){
    if ( (typeNumber == "2" || typeNumber == "3")){
        zMeanLB = getCCZLow();
        zMeanUB = getCCZHigh();
    } else {
        zMeanLB = QString::number(HPDOptVariableDefinePtr->getZLow());
        zMeanUB = QString::number(HPDOptVariableDefinePtr->getZHigh());
    }
}

QString  HPDOptTargetPage::getCCZLow(){
    QDir dir(homeDir.absoluteFilePath(projectName));

    QFile zRangeFile(dir.absoluteFilePath(theZRangeFile));

    QStringList firstSplit;
    QString zLow = "";
    if (zRangeFile.open(QIODevice::ReadOnly)) {
        QTextStream input(&zRangeFile);
    QString aLine;


    aLine = input.readLine();


    firstSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);

    zRangeFile.close();
   }
    if (firstSplit.size()== 2){
        zLow = firstSplit[0];
    }
    return zLow;
}

QString  HPDOptTargetPage::getCCZHigh(){
    QDir dir(homeDir.absoluteFilePath(projectName));

    QFile zRangeFile(dir.absoluteFilePath(theZRangeFile));


    QStringList firstSplit;
    QString zHigh = "";

    if (zRangeFile.open(QIODevice::ReadOnly)) {
        QTextStream input(&zRangeFile);
    QString aLine;

    aLine = input.readLine();

    firstSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);

    zRangeFile.close();
   }
    if (firstSplit.size()== 2){
        zHigh = firstSplit[1];
    }
    return zHigh;
}

void  HPDOptTargetPage::copyOutputs(QString project, QString aRunNumber){
    // copy files to ones suffixed with the run number

    QStringList theFilesToCopy;

    theFilesToCopy << "target.dat" << "tsub2.ans" << "ddms.ans"  <<

                      "tsub5.ans" << "tsub6.ans" << "tsub6s.ans" << "tsub8.ans" << "tsub8s.ans" <<
                      "tsub8s.filtered" << "case.dat" <<

                      "target.ans" << "in_target.ans" << "tsub8sx.ans" << "zsigma.dat";

    for (int i = 0 ; i < theFilesToCopy.size(); i++) {
        copyFile(theFilesToCopy[i], project, aRunNumber);
     }

}

void HPDOptTargetPage::copyFile(QString fileName, QString project, QString aRunNumber){
    // copy file to one suffixed with the run number
    QString newName;
    QDir  homeDir = QDir::homePath();
    QString t;
    QDir dir(homeDir.absoluteFilePath(project));

    QFile aFile(dir.absoluteFilePath(fileName));
    int len;
    newName = fileName + ".run" + aRunNumber;

    QFile bFile(dir.absoluteFilePath(newName));
    t = bFile.fileName();
    if (aFile.exists()){
        if (bFile.exists()) bFile.remove();
        len = aFile.copy(bFile.fileName());
    }
    len++;  // to remove compiler warning, should do error check
}


