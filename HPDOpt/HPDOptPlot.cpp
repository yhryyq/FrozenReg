// copyright 2019 Variability Associates

#include "VariabilityWizard.h"
#include "IntroPage.h"
#include "HPDOpt/HPDOptOptionsPage.h"
#include "HPDOpt/HPDOptToolsPage.h"
#include "HPDOpt/HPDOptVariableDefine.h"
#include "HPDOpt/HPDOptVariableDistribution.h"
#include "HPDOpt/HPDOptPlotSetup.h"
#include "HPDOpt/HPDOptPlotData.h"
#include "HPDOpt/HPDOptPlot.h"
#include "HPDVA/HPDVAOutputVariablesPage.h"
#include "HPDOpt/HPDOptCases.h"
#include "HPDOpt/HPDOptZMeanResults.h"
#include "HPDOpt/HPDOptOldProject.h"
#include <QPrinterInfo>
#include "HPDOpt/HPDOptPrinterDialog.h"

#include <QRegExp>
#include <QSyntaxHighlighter>
#include <QAbstractItemView>
extern "C" {
#include "Opt2.h"
}
extern IntroPage *IntroPagePtr;

extern HPDOptOptionsPage *HPDOptOptionsPagePtr;
extern HPDOptToolsPage *HPDOptToolsPagePtr;
extern HPDOptVariableDefine *HPDOptVariableDefinePtr;
extern HPDOptVariableDistribution *HPDOptVariableDistributionPtr;
extern HPDOptPlotSetup* HPDOptPlotSetupPtr;
extern HPDOptPlotData* HPDOptPlotDataPtr;
extern HPDVAOutputVariablesPage *HPDVAOutputVariablesPagePtr;
extern HPDOptPlot* HPDOptPlotPtr;
extern HPDOptCases *HPDOptCasesPtr;
extern HPDOptZMeanResults *HPDOptZMeanResultsPtr;
extern HPDOptOldProjectPage *HPDOptOldProjectPtr;

HPDOptPlot::HPDOptPlot(QWidget *parent)
    : QWizardPage(parent)
{
    levelDatFile         = "level.dat";
    theDesignBoundsFile  = "xlv3.dat";
    theZPlotParamFile    = "z2d.par";
    theZImageFile        = "zPlot.jpeg";
    theZPrintFile        = "zPlot.ps";
    the17x17ImageFile    = "myoptplot.jpeg";
    the17x17PrintFile    = "myoptplot.ps";
    the17x17SpreadImage  = "myoptspread.jpeg";
    the17x17SpreadPrint  = "myoptspread.ps";
    theRunFile              = "R000.run";   // has the number of runs
    theRunListFile          = "R000.runs";  // has the list of runs
    theZDataFiles << "z1.dat" << "z2.dat" << "z3.dat" << "z4.dat" << "z5.dat";
    theZPlotFile         = "z.dat";
    firstReportFile      = "Rpt1";
    secondReportFile     = "Rpt2";
    plotControlFile      = "OWRP";
    printWasClicked      = false;
    theRunNumber         = "1";
    spreadCondition      = 0;

    homeDir = QDir::homePath();
}

void HPDOptPlot::defineLayout() {
    QVBoxLayout *layout = new QVBoxLayout;
    QScreen *screen = QGuiApplication::primaryScreen();
    QRect theDisplayRect = screen->availableGeometry();
    int theDisplayHeight = theDisplayRect.height();
    int theDisplayWidth = theDisplayRect.width();

    int aHeight;
    int aWidth;

    aHeight = (80*theDisplayHeight)/100; //int(0.80*theDisplayHeight);
    aWidth  = (85*theDisplayWidth)/100; //int(0.85*theDisplayWidth);

    layout->addWidget(projectInfoTable, 3);
    layout->addWidget(plotsTable, 20);
    layout->addWidget(buttonOptionsTable, 6);
    setLayout(layout);
    setTitle(tr("Design Plots"));
    setMinimumSize(aWidth,aHeight);
    resize(aWidth,aHeight);
}

void HPDOptPlot::initializePage() {
    // set the printer to the default printer
    QPrinterInfo myPrinterInfo = QPrinterInfo::defaultPrinter();
    thePrinter = new QPrinter(myPrinterInfo);
    theOtherPrinter = new QPrinter(myPrinterInfo);
    FileNameRow    = 0;
    FileNameColumn = 0;
    OptToolsName = HPDOptToolsPagePtr->getOptToolsName();

    if (HPDOptToolsPagePtr->getProjectState() ==  HPDOptToolsPagePtr->newProject ){
       projectName = HPDOptToolsPagePtr->getOptProjectName();
       TAVAProjectName = HPDOptOptionsPagePtr->getTAVAProjectName();
       compTypeNumber = HPDOptToolsPagePtr->getComputationMethod();
       typeNumber = HPDOptToolsPagePtr->getTypeNumber();
       if (OptToolsName == "CC" && (typeNumber== "2" || typeNumber == "3")){
           NumberVariables = HPDOptVariableDistributionPtr->getNumberVariables();
           theVariableNames = HPDOptVariableDistributionPtr->getVariableNames();
       } else {
           NumberVariables = HPDOptVariableDefinePtr->getNumberVariables();
           theVariableNames = HPDOptVariableDefinePtr->getDesignVariables();
       }
    } else {
       projectName = HPDOptOldProjectPtr->getOptProjectName();
       TAVAProjectName = HPDOptOldProjectPtr->getTAVAProjectName();
       compTypeNumber = HPDOptOldProjectPtr->getComputationMethod();
       typeNumber = HPDOptOldProjectPtr->getTypeNumber();
       NumberVariables = HPDOptPlotSetupPtr->getNumberVariables();
       theVariableNames = HPDOptPlotSetupPtr->getDesignVariables();
    }
    if (compTypeNumber == "1"){
        spreadCondition = 1;
    } else {
        spreadCondition = 0;
    }

    theUnselectedVariables = HPDOptPlotSetupPtr->getUnselected();
    theUnselectedLevels = HPDOptPlotDataPtr->getUnselectedLevels();

    createProjectInfoTable();

    createPlotsArea();

    createButtonOptions();
    fillButtonOptions();
    fillWizardButtons();
    defineLayout();

    theRunNumber = HPDOptCasesPtr->getCurrentToolRun();
    fillProjectInfoTable();
}

void HPDOptPlot::regenPlots() {

    if (HPDOptToolsPagePtr->getProjectState() ==  HPDOptToolsPagePtr->newProject ){
        if (OptToolsName == "CC"&& (typeNumber== "2" || typeNumber == "3")){
            NumberVariables = HPDOptVariableDistributionPtr->getNumberVariables();
            theVariableNames = HPDOptVariableDistributionPtr->getVariableNames();
        } else {
            NumberVariables = HPDOptVariableDefinePtr->getNumberVariables();
            theVariableNames = HPDOptVariableDefinePtr->getDesignVariables();
        }

    } else {
       NumberVariables = HPDOptPlotSetupPtr->getNumberVariables();
       theVariableNames = HPDOptPlotSetupPtr->getDesignVariables();
    }

    theUnselectedVariables = HPDOptPlotSetupPtr->getUnselected();
    theUnselectedLevels = HPDOptPlotDataPtr->getUnselectedLevels();

    theRunNumber = HPDOptCasesPtr->getCurrentToolRun();

    createZPlotParameters();

    generateZPlot(projectName);

    generate17Plot(projectName);

    displayPlots();
}

int HPDOptPlot::nextId() const {
    HPDOptPlotPtr->regenPlots();
    if (HPDOptPlotPtr->printWasClicked) {
        // stay on page
        HPDOptPlotPtr->printWasClicked = false;
        return VariabilityWizard::HPD_Opt_Plot_Page;
    }

    if (EditRadioButton->isChecked()){
        EditRadioButton->setAutoExclusive(false);
        EditRadioButton->setChecked(false);
        EditRadioButton->setAutoExclusive(true);

        return VariabilityWizard::HPD_Opt_VariableDefinition_Page;
    }
    return VariabilityWizard::HPD_Opt_Plot_Page;

  //  return VariabilityWizard::HPD_Opt_Plot_Data_Page;
}

void HPDOptPlot::createProjectInfoTable() {
    projectInfoTable = new QTableWidget(1,6);
    projectInfoTable->horizontalHeader()->hide();
    projectInfoTable->verticalHeader()->hide();
    projectInfoTable->setShowGrid(false);
    projectInfoTable->setMaximumHeight(40);
}

void HPDOptPlot::fillProjectInfoTable() {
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
    if (HPDOptToolsPagePtr->getProjectState() ==  HPDOptToolsPagePtr->newProject ){
        twoNames = HPDOptOptionsPagePtr->getDisplayNames();

    } else {
        // an old project
        twoNames = HPDOptOldProjectPtr->getDisplayNames();
    }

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

void HPDOptPlot::createPlotsArea() {
    plotsTable = new QTableWidget(3, 1);  // two plots displayed

    bImage = new QLabel();
    cImage = new QLabel();
    dImage = new QLabel();

    bImage->setBackgroundRole(QPalette::Base);
    bImage->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);
    bImage->setScaledContents(true);

    cImage->setBackgroundRole(QPalette::Base);
    cImage->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);
    cImage->setScaledContents(true);

    dImage->setBackgroundRole(QPalette::Base);
    dImage->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);
    dImage->setScaledContents(true);

    plotsTable->horizontalHeader()->setDefaultSectionSize(90);
    plotsTable->horizontalHeader()->hide();
    plotsTable->verticalHeader()->hide();

    plotsTable->setCellWidget(0,0, bImage);
    plotsTable->setCellWidget(1,0, cImage);
    plotsTable->setCellWidget(2,0, dImage);

    plotsTable->setShowGrid(false);
    plotsTable->setVerticalScrollMode(QAbstractItemView::ScrollPerPixel);
}

void HPDOptPlot::displayPlots() {
    double scaleFactor;

    QFont font("Monospace");
    font.setStyleHint(QFont::TypeWriter);

    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile bFile(dir.absoluteFilePath(theZImageFile));
    QFile cFile(dir.absoluteFilePath(the17x17ImageFile));
    QFile dFile(dir.absoluteFilePath(the17x17SpreadImage));

    if (bFile.exists()){  // display the z plot file

        QString fileName = dir.absoluteFilePath(theZImageFile );
        QImage image(fileName);
        QPixmap myPixmap;
        QTransform myRotation;

        if (image.isNull()) {
            QMessageBox::information(this, tr("Image Viewer"),
                                           tr("Cannot load %1.").arg(fileName));
            return;
        }
        myPixmap = QPixmap::fromImage(image);
        myRotation.rotate(90);
        bImage->setPixmap(myPixmap.transformed(myRotation));
        scaleFactor = 0.5;

        bImage->resize(scaleFactor * bImage->pixmap()->size());

        bImage->adjustSize();

     }

    if (cFile.exists()){  // display the 17x17 plot

        QString fileName = dir.absoluteFilePath(the17x17ImageFile);
        QImage image(fileName);
        if (image.isNull()) {
             QMessageBox::information(this, tr("Image Viewer"),
                                            tr("Cannot load %1.").arg(fileName));
             return;
        }
        cImage->setPixmap(QPixmap::fromImage(image));
        scaleFactor = 1.0;
        cImage->adjustSize();
        cImage->resize(scaleFactor * cImage->pixmap()->size());
    }

    if (dFile.exists()){  // display the 17x17 plot

        QString fileName = dir.absoluteFilePath(the17x17SpreadImage);
        QImage  image(fileName);
        if (image.isNull()) {
             QMessageBox::information(this, tr("Image Viewer"),
                                            tr("Cannot load %1.").arg(fileName));
             return;
        }
        dImage->setPixmap(QPixmap::fromImage(image));
        scaleFactor = 1.0;
        dImage->adjustSize();
        dImage->resize(scaleFactor * cImage->pixmap()->size());
    }
    plotsTable->resizeColumnsToContents();
    plotsTable->resizeRowsToContents();
  //     plotsTable->resizeColumnsToContents();
}

bool HPDOptPlot::validatePage() {

    QString aName = homeDir.absoluteFilePath(projectName);
    QDir::setCurrent(aName);

    theSelectedFile = theSelectedFile = buttonOptionsTable->item(FileNameRow,FileNameColumn)->text();

    if ( SendToOtherPrinterRadioButton ->isChecked() ){
        fileSelected = false;
        // choose the other printer

        thePrinter = theOtherPrinter;
        HPDOptPrinterDialog *dialog = new HPDOptPrinterDialog(this);
        if (dialog->exec() != QDialog::Accepted)
               return false;  // exit w/o printing
        printState = dialog->getPrintState();
        printButtonClicked();
        SendToOtherPrinterRadioButton->setAutoExclusive(false);
        SendToOtherPrinterRadioButton->setChecked(false);
        SendToOtherPrinterRadioButton->setAutoExclusive(true);
        return true;
    }
    if ( SendToDefaultPrinterRadioButton->isChecked()  ){

        fileSelected = false;
        // set the printer to the default printer
        QPrinterInfo myPrinterInfo = QPrinterInfo::defaultPrinter();
        thePrinter = new QPrinter(myPrinterInfo);
        HPDOptPrinterDialog *dialog = new HPDOptPrinterDialog(this);
        if (dialog->exec() != QDialog::Accepted)
               return false;  // exit w/o printing
        printState = dialog->getPrintState();
        printButtonClicked();
        SendToDefaultPrinterRadioButton->setAutoExclusive(false);
        SendToDefaultPrinterRadioButton->setChecked(false);
        SendToDefaultPrinterRadioButton->setAutoExclusive(true);
        return true;
    }

   if ( PrintToFileRadioButton->isChecked()){

        // print full report  to specified file
        fileSelected = true;
        theSelectedFile = buttonOptionsTable->item(FileNameRow,FileNameColumn)->text();
        if ( theSelectedFile != "< ENTER the Folder Name >" ){
             PrintToFileSelected();
        } else {
             QMessageBox::warning(this, "", "Please enter a Folder Name !");
             return false;
        }

        PrintToFileRadioButton->setAutoExclusive(false);
        PrintToFileRadioButton->setChecked(false);
        PrintToFileRadioButton->setAutoExclusive(true);
        fileSelected = false;

    //   return false;
        return true;
   }
    //in case of going back
   if (EditRadioButton->isChecked()){
  //     askReload          = true;  // to load the last run's results
  //                                 // done at start and
         setRunNumber();  // put the new run number in the file
 //      resetRuns();     // and then in the combo box

       //  for the old project, we go to a new page rather than going back
       if(HPDOptToolsPagePtr->getProjectState() == HPDOptToolsPagePtr->testOldState()){
           return true; // to go to the variable Define page, allowing bounds to change
       } else {

           // return false to have wizard go back to the
           // define the bounds
   //    askReload=true;  // to have a new run's answers
       return false; // let wizard go back to variable define page
       }
   }
   // no button checked
  //  return false;  // to go back to cases page
   return true;
}

void  HPDOptPlot::createZPlotParameters() {
    QString theHome = QDir::homePath() + "/" + projectName + "/";

    QString theZPlotParmFileName = theHome + theZPlotParamFile;

    QString thePlotParameters = QCoreApplication::applicationDirPath() + "/PlotParms/";
    QString xAxisVariableName;
    QString yAxisVariableName;
    QString xAxisVarLow, xAxisVarMid, xAxisVarHigh;
    QString yAxisVarLow, yAxisVarMid, yAxisVarHigh;

    int ic;  // number of cases within the target
    int num;  // constraint type
    int len;  // number unselected design variables;
    double ylo;  // plot variable
    QString ylow; // formatted plot variable;
    QString title;

    QString anUnselectedVariable;
    QString anUnselectedLevel;

    QDateTime today = QDateTime::currentDateTime();

    QString aLine;

    QString plotHeadParamFile = thePlotParameters + "par1.txt";
    QString plot2ParamFile    = thePlotParameters + "par2_5.txt";
    QString plot3ParamFile    = thePlotParameters + "par2_6.txt";
    QString plot4ParamFile    = thePlotParameters + "par2_7.txt";
    QString plot5ParamFile    = thePlotParameters + "par6_1.txt";
    QString plot6ParamFile    = thePlotParameters + "par6_2.txt";
    QString plot7ParamFile    = thePlotParameters + "par6_3.txt";

    QString plot8ParamFile    = thePlotParameters + "par7.txt";

    QString plot9ParamFile    = thePlotParameters + "par8.txt";
    QString plot10ParamFile   = thePlotParameters + "par9.txt";
    QString plot11ParamFile   = thePlotParameters + "par10.txt";

    QString targetDataFile    = "target.dat";
    QString wdFile            = "wd.txt";
    QString aLines;

    len = theUnselectedVariables.length();
    // load number of solutions from plot data
    // was loading from a file
    ic = HPDOptPlotDataPtr->getSelectedNumberSolutions();

    // form date string
    aLine = "@    string def \"Date: " + today.toString("  MM/dd/yy hh:mm:ss") + "\"" + "\n";

    QFile headFile(plotHeadParamFile);

    QFile plotParmFile(theZPlotParmFileName);  //z2d.par

    QTextStream output(&plotParmFile);
    if (headFile.exists()  &&  plotParmFile.open(QIODevice::WriteOnly) &&
        headFile.open(QIODevice::ReadOnly)) {
        QTextStream inputHead(&headFile);

        // read the head file and write to the plot parameter file along with the date and time
        aLines = inputHead.readAll();
        output << aLines + aLine;

        headFile.close();

     }  //end if

      // when more than 2 design variables, add parameters for the fixed levels
      if ( NumberVariables > 2 ){

           QFile aFixedFile(plot2ParamFile);
           QTextStream inputFixed(&aFixedFile);

           aFixedFile.open(QIODevice::ReadOnly);
           aLines = inputFixed.readAll();
           output << aLines;

             aFixedFile.close();

             ylo = 0.5;
             ylow = QString::number(ylo, 'f', 2);
             for (int i = 0; i < len; i++){
                  anUnselectedVariable = theVariableNames[theUnselectedVariables[i].toInt()-1];
                  anUnselectedLevel    = theUnselectedLevels[i];

                  aLines = "@with string\n";
                  aLines = aLines + "@     string on\n";
                  aLines = aLines + "@     string loctype view\n";
                  aLines = aLines + "@     string 1.1, " + ylow + "\n";
                  aLines = aLines + "@     string linewidth 1\n";
                  aLines = aLines + "@     string color 1\n";
                  aLines = aLines + "@     string rot 0\n";
                  aLines = aLines + "@     string font 4\n";
                  aLines = aLines + "@     string just 0\n";
                  aLines = aLines + "@     string char size 0.6\n";
                  aLines = aLines + "@     string def \"" + anUnselectedVariable + " = level " +
                                                          anUnselectedLevel + "\"\n";

                 output << aLines;
                 ylo = ylo - 0.025;
                 ylow = QString::number(ylo, 'f', 2);
             }
       }
       if (ic == 0){  // no case within target

                QFile aFixedFile(plot3ParamFile);
                QTextStream inputFixed(&aFixedFile);

                aFixedFile.open(QIODevice::ReadOnly);
                aLines = inputFixed.readAll();
                output << aLines;

                aFixedFile.close();
       }

       if (ic == 25){  // all cases within target

                QFile aFixedFile(plot4ParamFile);
                QTextStream inputFixed(&aFixedFile);

                aFixedFile.open(QIODevice::ReadOnly);
                aLines = inputFixed.readAll();
                output << aLines;

                aFixedFile.close();
        }

        {
                QFile aFixedFile(wdFile);
                QTextStream inputFixed(&aFixedFile);

                aFixedFile.open(QIODevice::ReadOnly);
                aLines = inputFixed.readAll();
                output << aLines;

                aFixedFile.close();
        }

            // create title for the plot
       if (OptToolsName != "CC") {
            if (compTypeNumber == "1") {
                title = "@   title \""  + projectName  +
                        " Run " + theRunNumber   + " [ Method used : TAVA ]\"\n";
            } else {
                title = "@   title \""  + projectName  +
                        " Run " + theRunNumber   + " [ Method used : Direct computation sigma ]\"\n";
            }
       } else {
              title = "@   title \""  + projectName  +
                      " Run " + theRunNumber   + " \"\n";
       }
            output << title;

            {
               // create subtitle for the plot
                 QFile target(targetDataFile);
                 QTextStream input(&target);
                 QStringList aSplit;

                 target.open(QIODevice::ReadOnly);
                 aLine = input.readLine();
                 target.close();

                 aSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
                 num = aSplit[0].toInt();

                 aLine = "@   subtitle \"Internal & External Noises Considered ( constraint : ";

                 switch (num ) {
                 case 1: {
                            QFile aFixedFile(plot5ParamFile);
                            QTextStream inputFixed(&aFixedFile);
                            aLine = aLine + "z > " + aSplit[1] + " ) ";
                            output << aLine + "\"\n";

                            aFixedFile.open(QIODevice::ReadOnly);
                            aLines = inputFixed.readAll();
                            output << aLines;
                            aFixedFile.close();
                         }
                         break;
                 case 2: {
                            QFile aFixedFile(plot5ParamFile);
                            QTextStream inputFixed(&aFixedFile);
                            aLine = aLine + "z < " + aSplit[1] + " ) ";
                            output << aLine + "\"\n";

                            aFixedFile.open(QIODevice::ReadOnly);
                            aLines = inputFixed.readAll();
                            output << aLines;
                            aFixedFile.close();
                         }
                         break;
                 case 3: {
                            QFile aFixedFile(plot7ParamFile);
                            QTextStream inputFixed(&aFixedFile);
                            double theLow;
                            double theHigh;
                            theLow = aSplit[1].toDouble() - aSplit[2].toDouble();
                            theHigh = aSplit[1].toDouble() + aSplit[2].toDouble();

                            aLine = aLine + QString::number(theLow) + " < zmean < " +
                                    QString::number(theHigh) + " ) ";

                            output << aLine + "\"\n";

                            aFixedFile.open(QIODevice::ReadOnly);
                            aLines = inputFixed.readAll();
                            output << aLines;
                            aFixedFile.close();
                         }

                         break;
                 case 4:{
                           QFile aFixedFile(plot6ParamFile);
                           QTextStream inputFixed(&aFixedFile);
                           double theLow;
                           double theHigh;
                           theLow = aSplit[1].toDouble() - aSplit[2].toDouble();
                           theHigh = aSplit[1].toDouble() + aSplit[2].toDouble();
                           aLine = aLine + QString::number(theLow) + " < zmean < " +
                                   QString::number(theHigh) + " ) ";
                           output << aLine + "\"\n";
                           aFixedFile.open(QIODevice::ReadOnly);
                           aLines = inputFixed.readAll();
                           output << aLines;
                           aFixedFile.close();
                         }
                         break;
                 }

            }

            {
                double xTickMajor, xTickMinor;
                // x axis tick definitions
                xAxisVariableName = HPDOptPlotSetupPtr->getXAxisVariable();
                yAxisVariableName = HPDOptPlotSetupPtr->getYAxisVariable();
     if (HPDOptToolsPagePtr->getProjectState() ==  HPDOptToolsPagePtr->newProject ){
                xAxisVarLow       = HPDOptVariableDistributionPtr->getVariableLow(xAxisVariableName);
                xAxisVarMid       = HPDOptVariableDistributionPtr->getVariableMid(xAxisVariableName);
                xAxisVarHigh      = HPDOptVariableDistributionPtr->getVariableHigh(xAxisVariableName);

                yAxisVarLow       = HPDOptVariableDistributionPtr->getVariableLow(yAxisVariableName);
                yAxisVarMid       = HPDOptVariableDistributionPtr->getVariableMid(yAxisVariableName);
                yAxisVarHigh      = HPDOptVariableDistributionPtr->getVariableHigh(yAxisVariableName);

   } else {
         // for old project read data from file  do this for new too!
         readHighMidLow();
          xAxisVarLow   = theDesignVariableLows[theDesignVariableNames.indexOf(xAxisVariableName)];
          xAxisVarMid   = theDesignVariableMids[theDesignVariableNames.indexOf(xAxisVariableName)];
          xAxisVarHigh  = theDesignVariableHighs[theDesignVariableNames.indexOf(xAxisVariableName)];
          yAxisVarLow   = theDesignVariableLows[theDesignVariableNames.indexOf(yAxisVariableName)];
          yAxisVarMid   = theDesignVariableMids[theDesignVariableNames.indexOf(yAxisVariableName)];
          yAxisVarHigh  = theDesignVariableHighs[theDesignVariableNames.indexOf(yAxisVariableName)];
     }
                xTickMajor = xAxisVarMid.toDouble() - xAxisVarLow.toDouble();
                xTickMinor = 0.5*xTickMajor;

                aLine = "@   xaxis tick major " + QString::number(xTickMajor);
                output << aLine + "\n";
                aLine = "@   xaxis tick minor " + QString::number(xTickMinor);
                output << aLine + "\n";
            }
            {
                QFile aFixedFile(plot8ParamFile);
                QTextStream inputFixed(&aFixedFile);

                aFixedFile.open(QIODevice::ReadOnly);
                aLines = inputFixed.readAll();
                output << aLines;

                aFixedFile.close();
            }

            // x axis label
            aLine = "@ xaxis  label  \"" + xAxisVariableName + "\" \n";
            output << aLine;
          {
                QFile aFixedFile(plot9ParamFile);
                QTextStream inputFixed(&aFixedFile);

                aFixedFile.open(QIODevice::ReadOnly);
                aLines = inputFixed.readAll();
                output << aLines;

                aFixedFile.close();
          }

          {
                // y ticks
                QFile yTicks("ytick.txt");
                QTextStream input(&yTicks);

                yTicks.open(QIODevice::ReadOnly);
                aLine = input.readAll();
                yTicks.close();

                output<< aLine;
          }
          {
                  QFile aFixedFile(plot10ParamFile);
                  QTextStream inputFixed(&aFixedFile);

                  aFixedFile.open(QIODevice::ReadOnly);
                  aLines = inputFixed.readAll();
                  output << aLines;

                  aFixedFile.close();
            }
            {
                // linestyle
                QFile linestyle("linestyle.txt");
                QTextStream input(&linestyle);

                linestyle.open(QIODevice::ReadOnly);
                aLine = input.readAll();
                linestyle.close();

                output<< aLine;
            }

            // led with values
         switch (num ) {
         case 1:

                    aLine = "@ legend string 10  \"" +  yAxisVariableName +
                            " = " + yAxisVarLow;
                    output << aLine + "\"\n";
                    aLine = "@ legend string 11  \"" +  yAxisVariableName +
                            " = " + yAxisVarMid;
                    output << aLine + "\"\n";
                    aLine = "@ legend string 12  \"" +  yAxisVariableName +
                            " = " + yAxisVarHigh;
                    output << aLine + "\"\n";

                 break;
         case 2:
             aLine = "@ legend string 10  \"" +  yAxisVariableName +
                     " = " + yAxisVarLow;
             output << aLine + "\"\n";
             aLine = "@ legend string 11  \"" +  yAxisVariableName +
                     " = " + yAxisVarMid;
             output << aLine + "\"\n";
             aLine = "@ legend string 12  \"" +  yAxisVariableName +
                     " = " + yAxisVarHigh;
             output << aLine + "\"\n";

                 break;
         case 3:
             aLine = "@ legend string 11  \"" +  yAxisVariableName +
                     " = " + yAxisVarLow;
             output << aLine + "\"\n";
             aLine = "@ legend string 12  \"" +  yAxisVariableName +
                     " = " + yAxisVarMid;
             output << aLine + "\"\n";
             aLine = "@ legend string 13  \"" +  yAxisVariableName +
                     " = " + yAxisVarHigh;
             output << aLine + "\"\n";

                 break;
         case 4:
             aLine = "@ legend string 11  \"" +  yAxisVariableName +
                     " = " + yAxisVarLow;
             output << aLine + "\"\n";
             aLine = "@ legend string 12  \"" +  yAxisVariableName +
                     " = " + yAxisVarMid;
             output << aLine + "\"\n";
             aLine = "@ legend string 13  \"" +  yAxisVariableName +
                     " = " + yAxisVarHigh;
             output << aLine + "\"\n";

                 break;
         }

            {
                // legend 0
                QFile stc1("stc1.txt");
                QTextStream input(&stc1);

                stc1.open(QIODevice::ReadOnly);
                aLine = input.readLine();
                stc1.close();

                output<< "@ legend string 0 \"" + aLine + "\"\n";

            }
            {
                // legend 3
                QFile stc2("stc2.txt");
                QTextStream input(&stc2);

                stc2.open(QIODevice::ReadOnly);
                aLine = input.readLine();
                stc2.close();

                output<< "@ legend string 3 \"" + aLine + "\"\n";

            }
            {
                // legend 6
                QFile stc3("stc3.txt");
                QTextStream input(&stc3);

                stc3.open(QIODevice::ReadOnly);
                aLine = input.readLine();
                stc3.close();

                output<< "@ legend string 6 \"" + aLine + "\"\n";

            }
         plotParmFile.close();

         addFile(plot11ParamFile, theZPlotParmFileName);

}

// use xmgrace to generate a jpeg  and a ps file of the ow plot

// use xmgrace to generate a jpeg  and a ps file of the z plot

void  HPDOptPlot::generateZPlot(QString project) {
    QString theHome = QDir::homePath() + "/" + projectName + "/";
    // to correct the image file for the z plot
    QString thePlotUtils = QCoreApplication::applicationDirPath() + "/Utils/gs.exe";

    QString theZParmFileName  = theHome + theZPlotParamFile;

    QString theZPlotFileName  = theHome + theZPlotFile;
    QString aDataFileName;
    QString plotZCmd;
    QFile zPlot(theZPlotFileName);
    QFile zParm(theZParmFileName);
    QString zPlotVar = HPDOptPlotSetupPtr->getZPlotVariable();
    QStringList xyPlotVariables = HPDOptPlotSetupPtr->getPlotVariables();
    QString otherVariable;
    QString level;
    QString alevel;
    int len;

    // pick the 5 z plots that correspond to
    // zn_m.dat
    // n is 1..5 which is the jj index
    // m is the level
    if (zPlotVar == xyPlotVariables[0]) {
        otherVariable = xyPlotVariables[1];
    } else {
        otherVariable = xyPlotVariables[0];
   }
    // concatenate the parameter file and the data file into z.dat
    len = zPlot.remove();  //remove if it exists
    len = zParm.copy(theZPlotFileName);  // copying the parameter file

    for (int i = 0; i < 5; i++) {
        // add the proper z data file

        if (NumberVariables == 2){
            aDataFileName = theHome + "z" + QString::number(i+1) + ".dat";
       ////     addFile(aDataFileName, theZPlotFileName);
        }
        if (NumberVariables == 3){
        // need to treat the level, the first number
            level = theUnselectedLevels[0];  // one unselected
            for (int j = 1; j < theUnselectedLevels.size(); j++){
                level = level + theUnselectedLevels[j];
            }

            aDataFileName = theHome + "z" + QString::number(i+1)+ "_" + level + ".dat";


        }
        if (NumberVariables > 3){
            // need to treat the level, the first number
                // when the UnselectedLevel is 5, use 3
                // or when 3, use 2
                // but when 1, use 1
                alevel = theUnselectedLevels[0];
                if (theUnselectedLevels[0] == "5") alevel = "3";
                if (theUnselectedLevels[0] == "3") alevel = "2";
                level = alevel;
                for (int j = 1; j < theUnselectedLevels.size(); j++){
                    alevel = theUnselectedLevels[j];
                    if (theUnselectedLevels[j] == "5") alevel = "3";
                    if (theUnselectedLevels[j] == "3") alevel = "2";
                    level = level + alevel;
                }
                aDataFileName = theHome + "z" + QString::number(i+1)+ "_" + level + ".dat";
        }

        addFile(aDataFileName, theZPlotFileName);
    }

    zPlot.close();

    // should use grace for this
    plotZCmd = "xmgrace -hardcopy -hdevice PostScript -autoscale xy -printfile zPlot.ps z.dat";
    HPDVAOutputVariablesPagePtr->executeCommand(plotZCmd, project);
    // using gs because of grace problem
    plotZCmd = thePlotUtils + " -dBATCH -dNOPAUSE -sDEVICE=jpeg -sOutputFile=zPlot.jpeg -r100 zPlot.ps";
    HPDVAOutputVariablesPagePtr->executeCommand(plotZCmd, project);
    len++; // need to add error checking, len should be zero
          // increment added to prevent compiler warning
}

// Add the contents of aFileName to the resultFileName
void  HPDOptPlot::addFile(QString aFileName, QString resultFileName) {
    QString aLines;
    QFile plotData(aFileName);
    QFile resultFile(resultFileName);
    plotData.open(QIODevice::ReadOnly);
    resultFile.open(QIODevice::Append);
    QTextStream input(&plotData);
    QTextStream output(&resultFile);

    aLines = input.readAll();
    output << aLines;
    plotData.close();
    resultFile.close();
}

// use xmgrace to generate a jpeg  and a ps file of the 17x17 plot
void  HPDOptPlot::generate17Plot(QString project) {

    QString theHome = QDir::homePath();

    QByteArray HomeBytes = theHome.toLocal8Bit();
    QByteArray projectBytes = project.toLocal8Bit();
    QByteArray runBytes = theRunNumber.toLocal8Bit();
    QByteArray exeBytes = QCoreApplication::applicationDirPath().toLocal8Bit();
    QFile Plot17(plotControlFile);
    QFile LevelDat(levelDatFile);

    // remove OWRP before running plot command
    Plot17.remove();
    // remove level.dat before running plot command
    LevelDat.remove();

    if (OptToolsName  == "FF")
        Opt2(HomeBytes.data(), projectBytes.data(), 0, runBytes.data(), 0, exeBytes.data());
    if (spreadCondition){
        Plot17.remove();
        Opt2(HomeBytes.data(), projectBytes.data(), 0, runBytes.data(), 1, exeBytes.data());
    }
    if  (OptToolsName == "CC")
        Opt2(HomeBytes.data(), projectBytes.data(), 1, runBytes.data(), 0, exeBytes.data());

    if (OptToolsName == "Mixed")
        Opt2(HomeBytes.data(), projectBytes.data(), 2, runBytes.data(), 0, exeBytes.data());

    copyX25Files();
    copyY25Files();
}

void  HPDOptPlot::printButtonClicked() {
    QTextDocument *someResults0;
    QTextDocument *someResults1;
    QTextDocument *someResults3;

    QTextEdit *AnalysisResults1;
    QTextEdit *AnalysisResults2;
    QTextEdit *AnalysisResults2s;
    QTextEdit *AnalysisResults3;
    QTextEdit *AnalysisResults3s;  // added for spread

    QStringList pages;

    int len;

    QDir dir(homeDir.absoluteFilePath(projectName));
    QString projectDirName;

    thePrinter->setOutputFileName("print0.ps");

    QString page0, page1, page2, page3, page4;
    QString page3s,page4s;  // added for spread
    QString page3a, page3b;  // added to split page3
    QString page4Comment1 =
            "The full set of ordered solutions for small sigma is found in the file named \"Min.run" + theRunNumber + "\" (in which next to last column has sigma)\n\n";
    QString page4Comment2 =
            "The full set of ordered solutions for large |mean|/sigma is found in the file named \"Max.run" + theRunNumber + "\" (in which last column has |mean|/sigma)\n\n";
    QString page4Comment3 =
            "The full set of ordered solutions for small spread is found in the file named \"Min.run" + theRunNumber + "\" (in which next to last column has spread)\n\n";
    QString page4Comment4 =
            "The full set of ordered solutions for large |mean|/spread is found in the file named \"Max.run" + theRunNumber + "\" (in which last column has |mean|/spread)\n\n";

    int j1;
    bool page1Avail;
    QString printerCommand;
    char command[300];

    QString addedCommentFF =
            "   All ordered solutions are stored in the file named \"tsub8s.ans.run" + theRunNumber + "\"";
    QString addedCommentCC =
            "\n   All ordered solutions are stored in the file named \"tsub8sx.ans.run" + theRunNumber  + "\"";

    QByteArray ba;

    const char * str;

    len = 0;
   // QString printerOptions = " -o page-left=0 -o page-right=0 -o page-top=0 -o page-bottom=0 -o PrintoutMode=Draft -o InputSlot=Default -o PageSize=Letter -o PageRegion=Letter -o Duplex=None -o Quality=FromPrintoutMode  ";
    QString printerName;
    QFont myFont;
    QFont boldFont;
    QTextCharFormat boldChars;
    QTextCharFormat normalChars;

    projectDirName = homeDir.absoluteFilePath(projectName);

    dir.cd(projectDirName);
    QDir::setCurrent(projectDirName);

   AnalysisResults1 = new QTextEdit;
   AnalysisResults2 = new QTextEdit;
   AnalysisResults2s = new QTextEdit;

   AnalysisResults3 = new QTextEdit;
   AnalysisResults3s = new QTextEdit;

   myFont = HPDOptZMeanResultsPtr->getMonospaceFont();
   myFont.setPointSize(7);  // was 9
   boldFont = HPDOptZMeanResultsPtr->getMonospaceFont();

   boldFont.setPointSize(7);  // was 9
   boldFont.setWeight(QFont::Bold);

   normalChars.setFont(myFont);
   boldChars.setFont(boldFont);

   printerName = thePrinter->printerName();

   thePrinter->setOutputFormat(QPrinter::PdfFormat);
   thePrinter->setOrientation(QPrinter::Landscape);
   thePrinter->setPageMargins(0.0,0.0,0.0,0.0,QPrinter::Inch);

   HPDOptCasesPtr->printResults(AnalysisResults1);

   page0 = AnalysisResults1->toPlainText();

   j1 = page0.indexOf("3 levels analysis :", 0);

   page1 = page0;
   if (j1 != -1){
      page0.chop(page0.size()-j1);
      page1 = page1.remove(0,j1);  // delete from top to 3 levels
   }  else {
       // check 5 levels
       j1 = page0.indexOf("5 levels analysis", 0);
       if (j1  != -1){
           page0.chop(page0.size()-j1);
           page1 = page1.remove(0,j1);
       }
   }

   page2 = page1;

   j1 = page1.indexOf("For 5 level gridpoints",0);
   if(j1 != -1){
      page1.chop(page1.size()-j1);
      page2 = page2.remove(0,j1);
      page1Avail = true;
   // now remove the 3 levels analysis
      j1 = page1.indexOf("5 levels analysis");
   if (j1 > 0 ) page1.remove(0,j1);
   QChar char1, char2, char3, char4, char5;  // for testing format
   int asize = page1.size();
   int ii = asize -1;
   int noToChop = 1;
   bool done = false;
   while (ii > asize - 20 && !done){
       if (page1[ii] == '\n'){
           page1.chop(noToChop);
           done = true;
       } else {
           noToChop++;
       }
       ii--;
   }

   // for testing
     asize = page1.size();
     char1 = page1[asize - 4];
     char2 = page1[asize - 3];
     char3 = page1[asize - 2];
     char4 = page1[asize - 1];
     char5 = page1[asize - 0];
     // add the comment about the other sorted file
     if (OptToolsName == "FF"){
      page1 = page1 + addedCommentFF + "\n   ";
     }
     if (OptToolsName == "CC"){
      page1 = page1 + addedCommentCC + "\n   ";
     }
   }
   else {
      page1Avail = false;
   }

   // now combine page1 and page 2
   page1 = page1 + page2;
   printOWresults(projectName, AnalysisResults2,NumberVariables, "Rpt1");
   page3 = AnalysisResults2->toPlainText();
   // toPlainText adds at least one new line at the end
//   page3 = removeLastNewLine(page3);
   printPoints(projectName, AnalysisResults3, "Rpt2");
   page4 = AnalysisResults3->toPlainText();
   // toPlainText adds at least one new line at the end
   page4 = removeLastNewLine(page4);

   if (spreadCondition){
       printOWresults(projectName, AnalysisResults2s,NumberVariables, "Rpt3");
       page3s = AnalysisResults2s->toPlainText();
       printPoints(projectName, AnalysisResults3s, "Rpt4");
       page4s = AnalysisResults3s->toPlainText();

   }
   // combining pages 3 and page 4
   page3 = page3 + page4 + page3s + page4s;

   if(spreadCondition){
       page3 = page3 + page4Comment3 + page4Comment4;
   } else {
       page3 = page3 + page4Comment1 + page4Comment2;
   }

   page3a = pageSplit(page3, "10 ORDERED solutions",0);
   page3b = pageSplit(page3, "10 ORDERED solutions",1);

   const qreal PT_MM = 25.4/72.0;
   someResults0 = new QTextDocument(page0);
   someResults0->setDefaultFont(myFont);
   someResults0->setDocumentMargin(0.0/PT_MM);  //was 15

   pages.clear();
   // When page0 has more than one page of text
   pages << splitPage(page0, "Input Variability Information");

   thePrinter->setOutputFileName("print0.pdf");
   someResults0->print(thePrinter);

   if (page1Avail){
       thePrinter->setOutputFileName("print1.pdf");

       someResults1 = new QTextDocument(page1);
       someResults1->setDefaultFont(myFont);
       someResults1->setDocumentMargin(0.0/PT_MM); //was 10

       thePrinter->setOrientation(QPrinter::Landscape);
       thePrinter->setPageMargins(0.0,0.0,0.0,0.0,QPrinter::Inch);
       someResults1->print(thePrinter);
   }

   thePrinter->setOutputFileName("print3A.pdf");

   someResults3 = new QTextDocument(page3a);
   someResults3->setDefaultFont(myFont);
   someResults3->setDocumentMargin(0.0/PT_MM);  //was 10
   someResults3->print(thePrinter);

   thePrinter->setOutputFileName("print3B.pdf");

   someResults3 = new QTextDocument(page3b);
   someResults3->setDefaultFont(myFont);
   someResults3->setDocumentMargin(0.0/PT_MM);  //was 10
   someResults3->print(thePrinter);


   if (fileSelected) printState = 0;
   switch (printState) {
      case 0:  // do not print anything // for file selecte
          copyFiles();
          break;
      case 1:  //the whole thing
      {
     printerCommand = "lp -d" + printerName +   " print0.pdf";
 //     printerCommand = "lpr -P" + printerName + printerOptions + "print0.pdf";
      ba = printerCommand.toLatin1();
      str = ba.data();
      sprintf(command, "%s", str);
      len = system(command);    // original variables and z

      if (page1Avail){
          printerCommand = "lp -d" + printerName   + " print1.pdf";
   //         printerCommand = "lpr -P" + printerName + printerOptions + "print1.pdf";
          ba = printerCommand.toLatin1();
          str = ba.data();
          sprintf(command, "%s", str);
          len = system(command);  //
      }
      printerCommand = "lp -d" + printerName  + " print3A.pdf";

       ba = printerCommand.toLatin1();
       str = ba.data();
       sprintf(command, "%s", str);
       len = system(command);  //

       printerCommand = "lp -d" + printerName  + " print3B.pdf";

        ba = printerCommand.toLatin1();
        str = ba.data();
        sprintf(command, "%s", str);
        len = system(command);  //

        // no more page4
       printerCommand = "lp -d" + printerName  + " myoptplot.ps";

 //      printerCommand = "lpr -P" + printerName  + " myoptplot.ps";
       ba = printerCommand.toLatin1();
       str = ba.data();
       sprintf(command, "%s", str);
       len = system(command);  //
       if (spreadCondition){
           printerCommand = "lp -d" + printerName  + " myoptspread.ps";

      //     printerCommand = "lpr -P" + printerName  + " myoptspread.ps";
           ba = printerCommand.toLatin1();
           str = ba.data();
           sprintf(command, "%s", str);
           len = system(command);  //
       }

     // add error message if does not exist?
       printerCommand = "lp -d" + printerName  + " zPlot.ps";

  //    printerCommand = "lpr -P" + printerName  + " zPlot.ps";
      ba = printerCommand.toLatin1();
      str = ba.data();
      sprintf(command, "%s", str);
      len = system(command);  //
      }
      break;
      case 2:  //the analysis report
      {
    ////      printerCommand = "lpr -P" + printerName + printerOptions + "print0.pdf";
    ////      ba = printerCommand.toLatin1();
   ////       str = ba.data();
    ////      sprintf(command, "%s", str);
   ////       system(command);  // original results
          if (page1Avail){
           printerCommand = "lp -d" + printerName +" print1.pdf";
           ba = printerCommand.toLatin1();
           str = ba.data();
           sprintf(command, "%s", str);
           len = system(command);
           }
      }
      break;
      case 3:  //17x17 report
      {
         printerCommand = "lp -d" + printerName  + " print3A.pdf";

        ba = printerCommand.toLatin1();
        str = ba.data();
        sprintf(command, "%s", str);
        len = system(command);  //

        printerCommand = "lp -d" + printerName  + " print3B.pdf";

         ba = printerCommand.toLatin1();
         str = ba.data();
         sprintf(command, "%s", str);
         len = system(command);  //

// no longer printing page 4
      }
      break;
      case 4:  //OW Plot
      {

          printerCommand = "lp -d" + printerName  + " myoptplot.ps";
          ba = printerCommand.toLatin1();
          str = ba.data();
          sprintf(command, "%s", str);
          len = system(command);  //
          if (spreadCondition){
           //   system("lp myoptspread.ps");
              printerCommand = "lp -d" + printerName  + " myoptspread.ps";
              ba = printerCommand.toLatin1();
              str = ba.data();
              sprintf(command, "%s", str);
              len = system(command);  //
          }

      }
      break;

      case 5:  // zplot
      {
          printerCommand = "lp -d" + printerName  + " zPlot.ps";
          ba = printerCommand.toLatin1();
          str = ba.data();
          sprintf(command, "%s", str);
          len = system(command);
      }
      break;


    case 7: //Cover Page
   {
       printerCommand = "lp -d" + printerName +   " print0.pdf";

       ba = printerCommand.toLatin1();
       str = ba.data();
       sprintf(command, "%s", str);
       len = system(command);    // original variables and z
   }
   break;
  }
    printWasClicked = true;
    len++;
}

bool  comparePts2(const QString &s1, const QString &s2) {

    QStringList caseA, caseB;
    caseA = s1.split(QRegExp("\\s+"),QString::SkipEmptyParts);
    caseB = s2.split(QRegExp("\\s+"),QString::SkipEmptyParts);

    return caseA[1].toInt() > caseB[1].toInt();  // number points

}
bool  comparePts3(const QString &s1, const QString &s2){

    QStringList caseA, caseB;
    caseA = s1.split(QRegExp("\\s+"),QString::SkipEmptyParts);
    caseB = s2.split(QRegExp("\\s+"),QString::SkipEmptyParts);

    return caseA[2].toInt() > caseB[2].toInt();  // number points

}

bool  comparePts4(const QString &s1, const QString &s2) {

    QStringList caseA, caseB;
    caseA = s1.split(QRegExp("\\s+"),QString::SkipEmptyParts);
    caseB = s2.split(QRegExp("\\s+"),QString::SkipEmptyParts);

    return caseA[3].toInt() > caseB[3].toInt();  // number points
}

bool  comparePts5(const QString &s1, const QString &s2) {

    QStringList caseA, caseB;
    caseA = s1.split(QRegExp("\\s+"),QString::SkipEmptyParts);
    caseB = s2.split(QRegExp("\\s+"),QString::SkipEmptyParts);

    return caseA[4].toInt() > caseB[4].toInt();  // number points
}

bool  comparePts6(const QString &s1, const QString &s2) {

    QStringList caseA, caseB;
    caseA = s1.split(QRegExp("\\s+"),QString::SkipEmptyParts);
    caseB = s2.split(QRegExp("\\s+"),QString::SkipEmptyParts);

    return caseA[5].toInt() > caseB[5].toInt();  // number points
}

void  HPDOptPlot::printOWresults(QString aProjectName, QTextEdit *AnalysisResults, int NumberVariables, QString rptName) {

    QString results = "";
    results = sortCases(aProjectName, rptName, NumberVariables);

    AnalysisResults->setReadOnly(false);
    AnalysisResults->setFont(HPDOptZMeanResultsPtr->getMonospaceFont());
        AnalysisResults->setFontPointSize(8);
  //  AnalysisResults->setFontPointSize(9);
    AnalysisResults->append(results);

    AnalysisResults->find("chosen");
    AnalysisResults->insertHtml("<b>");

    AnalysisResults->find("to view");
    AnalysisResults->insertHtml("</b>");

    AnalysisResults->setReadOnly(true);
}

void  HPDOptPlot::printCCOWResults(QString aProjectName, QTextEdit *AnalysisResults, QString rptName) {
    QDir ahomeDir = QDir::homePath();
    QDir dir(ahomeDir.absoluteFilePath(aProjectName));

    QFile owFile(dir.absoluteFilePath(rptName));

    QString results = "";

    QString aLine = "";

    if (owFile.exists()){  // The file with results

         if (owFile.open(QIODevice::ReadOnly)){
             QTextStream input(&owFile);

             while ( !input.atEnd() ){
                   aLine = input.readLine();
                   results = results + aLine +  "\n";

             } // end while
             owFile.close();
         }
    }

    AnalysisResults->setReadOnly(false);
    AnalysisResults->setFont(HPDOptZMeanResultsPtr->getMonospaceFont());
    AnalysisResults->setFontPointSize(8);  //was 9
    AnalysisResults->append(results);

    AnalysisResults->setFontWeight(QFont::Normal);

    AnalysisResults->setReadOnly(true);

}

void  HPDOptPlot::printPoints(QString aProjectName, QTextEdit *AnalysisResults, QString rptName) {

    QDir ahomeDir = QDir::homePath();
    QDir dir(ahomeDir.absoluteFilePath(aProjectName));

    QFile owFile(dir.absoluteFilePath(rptName));

    QString results = "";

    QString aLine = "";

    if (owFile.exists()){  // The file with ordered points results

         if (owFile.open(QIODevice::ReadOnly)){
             QTextStream input(&owFile);

             while ( !input.atEnd() ){
               aLine = input.readLine();

               results = results + aLine +  "\n";

             } // end while
             owFile.close();
         }
    }

    // add 2 new lines, but need just new page
     results = results + "\n\n";

    AnalysisResults->setReadOnly(false);
    AnalysisResults->setFont(HPDOptZMeanResultsPtr->getMonospaceFont());
    AnalysisResults->setFontPointSize(8); //was 9
    AnalysisResults->append(results);
    AnalysisResults->setReadOnly(true);
}

void  HPDOptPlot::readHighMidLow () {
    // read the design variables from the file in the project
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile varFile(dir.absoluteFilePath(theDesignBoundsFile));
    if (varFile.open(QIODevice::ReadOnly))
    {
      QTextStream input(&varFile);
      QString aLine;
      QStringList firstSplit;

      theDesignVariableNames.clear();
      theDesignVariableLows.clear();
      theDesignVariableMids.clear();
      theDesignVariableHighs.clear();
      while (!input.atEnd()){
         aLine = input.readLine();
         firstSplit = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);

         theDesignVariableLows << firstSplit[0];
         theDesignVariableMids << firstSplit[1];
         theDesignVariableHighs << firstSplit[2];
         theDesignVariableNames << firstSplit[3];
      }
     varFile.close();
    }
 }

// result will have sorted cases with title
QString HPDOptPlot::sortCases (QString aProjectName, QString fileName, int NumberVariables) {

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
         // now sort the cases  // need to fix for 5,6 variables
       if(NumberVariables == 2)
         qSort(cases.begin(),cases.end(), comparePts2);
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
             if (IntroPagePtr->getToolCategory()==IntroPage::OWTools){
                 aLine = aLine  +  "     "  ;  // add 5 more for ow
             }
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
                     if (IntroPagePtr->getToolCategory()==IntroPage::OWTools){
                         aLine = aLine  +  "     "  ;  // add 5 more for ow
                     }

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

void HPDOptPlot::copyX25Files() {

// copy files to ones suffixed with the run number

   QStringList theFilesToCopy;
   QString anotherFile, yetAnother, andAnother;
   theFilesToCopy.clear();
   theFilesToCopy << ".ans" << ".com" << ".dat"  << ".plt";
   anotherFile = "OWRP";
   yetAnother  = "Min";
   andAnother  = "Max";
   QString filePrefix;
   for (int i = 0 ; i < theFilesToCopy.size(); i++) {
      filePrefix = "x25" + theFilesToCopy[i];
      copyFile(filePrefix, projectName, theRunNumber);
      filePrefix = "x25s" + theFilesToCopy[i];
      copyFile(filePrefix, projectName, theRunNumber);
      for (int j = 1; j < 6; j++){
        filePrefix = "x25_" + QString::number(j) + theFilesToCopy[i];
        copyFile(filePrefix, projectName, theRunNumber);
        filePrefix = "x25_" + QString::number(j) + "s" + theFilesToCopy[i];
        copyFile(filePrefix, projectName, theRunNumber);
    }
   }
   for (int i = 0; i < theFilesToCopy.size(); i++){
       for (int j = 1; j < 4; j++){
           for (int k = 1; k < 4; k++){
               filePrefix = "x25_" + QString::number(j) + QString::number(k)+ theFilesToCopy[i];
               copyFile(filePrefix, projectName, theRunNumber);
               filePrefix = "x25_" + QString::number(j) + QString::number(k) + "s" + theFilesToCopy[i];
               copyFile(filePrefix, projectName, theRunNumber);

           }
       }
   }

   copyFile(anotherFile, projectName, theRunNumber);
   copyFile(yetAnother, projectName, theRunNumber);
   copyFile(andAnother, projectName, theRunNumber);
}

void HPDOptPlot::copyY25Files() {

// copy files to ones suffixed with the run number

   QStringList theFilesToCopy;

   theFilesToCopy << ".ans" << ".com" << ".dat"  << ".plt";

   QString filePrefix;
   for (int i = 0 ; i < theFilesToCopy.size(); i++) {
      filePrefix = "y25" + theFilesToCopy[i];
      copyFile(filePrefix, projectName, theRunNumber);
      filePrefix = "y25s" + theFilesToCopy[i];
      copyFile(filePrefix, projectName, theRunNumber);
      for (int j = 1; j < 6; j++){
        filePrefix = "y25_" + QString::number(j)  + theFilesToCopy[i];
        copyFile(filePrefix, projectName, theRunNumber);
        filePrefix = "y25_" + QString::number(j) + "s" + theFilesToCopy[i];
        copyFile(filePrefix, projectName, theRunNumber);
    }
   }
   for (int i = 0; i < theFilesToCopy.size(); i++){
       for (int j = 1; j < 4; j++){
           for (int k = 1; k < 4; k++){
               filePrefix = "y25_" + QString::number(j) + QString::number(k)+ theFilesToCopy[i];
               copyFile(filePrefix, projectName, theRunNumber);
               filePrefix = "y25_" + QString::number(j) + QString::number(k) + "s" + theFilesToCopy[i];
               copyFile(filePrefix, projectName, theRunNumber);

           }
       }
   }

 //  copyFile(anotherFile, projectName, theRunNumber);
 //  copyFile(yetAnother, projectName, theRunNumber);
 //  copyFile(andAnother, projectName, theRunNumber);
}

void HPDOptPlot::copyFile(QString fileName, QString project, QString aRunNumber) {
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
len++;  // to remove compiler warning, should do error check
}

QStringList HPDOptPlot::splitPage(QString page, QString test) {
    QTextDocument *pages = new QTextDocument(page);
    QStringList thePages;
    int j1;
    QString firstPage;
    QString secondPage;
    if (pages->pageCount() == 1){
        thePages << page;
    } else {
        // perform split on test text
        j1 = page.indexOf(test);
        if (j1 != -1){
            firstPage = page;
            secondPage = page;
            firstPage.chop(firstPage.size()-j1);
            secondPage.remove(0,j1);
            thePages << firstPage << secondPage;
        } else {
            // do not split
            thePages << page;
        }
    }
    return thePages;
 }

QString HPDOptPlot::removeLastNewLine(QString results) {
    QChar char1, char2, char3, char4, char5;
    int asize = results.size();
    int ii = asize -1;
    int noToChop = 1;
    bool done = false;
    char1 = results[asize - 1];
    char2 = results[asize - 2];
    char3 = results[asize - 3];
    char4 = results[asize - 4];
    char5 = results[asize - 5];

    while (ii > asize - 20 && !done){
        if (results[ii] == '\n'){
            results.chop(noToChop);
            done = true;
        } else {
            noToChop++;
        }
        ii--;
    }
    asize = results.size();
    char1 = results[asize - 1];
    char2 = results[asize - 2];
    char3 = results[asize - 3];
    char4 = results[asize - 4];
    char5 = results[asize - 5];
    return results;
}

void HPDOptPlot::createButtonOptions() {
    QTableWidgetItem *dummyWidgetItem;

    QString toolInfo;
    QString Spaces = QString(QChar::Nbsp) +
            QString(QChar::Nbsp) +
            QString(QChar::Nbsp) +
            QString(QChar::Nbsp);

    toolInfo = QString(tr("Modify")) + Spaces +
            QString(tr("Distribution Info,")) + Spaces +
            QString(tr("zTarget Range,")) + Spaces +
            QString("• • •");
  //          QString(tr("or")) + Spaces +
 //           QString(tr("Design Regions"));


    aLabel = new QTableWidgetItem(tr(" Print Report"));
    aLabel->setTextColor(Qt::red);

    infoLabel = new QTableWidgetItem(tr(" For viewing another case, use Back button"));
    infoLabel->setTextColor(Qt::red);

    buttonOptionsTable = new QTableWidget(4,6);
     for (int i = 0; i <= 5; i++){
            for (int j= 0; j <= 3; j++){
              dummyWidgetItem = new QTableWidgetItem("");
              dummyWidgetItem->setFlags(Qt::NoItemFlags);
              buttonOptionsTable->setItem(j, i, dummyWidgetItem);
            }
        }

    buttonOptionsTable->horizontalHeader()->setDefaultSectionSize(90);
    buttonOptionsTable->horizontalHeader()->hide();
    buttonOptionsTable->verticalHeader()->hide();
    buttonOptionsTable->setShowGrid(false);

    // create the buttons

    PrintToFileRadioButton   = new QRadioButton(tr("   Print to Folder"));
    PrintToFileRadioButton->setAutoFillBackground(true);
    PrintToFileRadioButton->setStyleSheet("background-color: rgb(255, 255, 255); color: rgb(255,0, 0)");

    SendToDefaultPrinterRadioButton  = new QRadioButton(tr("   Send to Default Printer"));
    SendToDefaultPrinterRadioButton->setAutoFillBackground(true);
    SendToDefaultPrinterRadioButton->setStyleSheet("background-color: rgb(255, 255, 255); color: rgb(255,0, 0)");

    SendToOtherPrinterRadioButton = new QRadioButton(tr("   Send to Other Printer"));
    SendToOtherPrinterRadioButton->setAutoFillBackground(true);
    SendToOtherPrinterRadioButton->setStyleSheet("background-color: rgb(255, 255, 255); color: rgb(255,0, 0)");

    EditRadioButton = new QRadioButton(toolInfo);
  //  EditRadioButton->setText(toolInfo);
    EditRadioButton->setAutoFillBackground(true);
    EditRadioButton->setStyleSheet("background-color: rgb(255, 255, 255); color: rgb(255,0, 0)");
    EditRadioButton->setText(toolInfo);

    connect(PrintToFileRadioButton, SIGNAL(clicked(bool)), this, SLOT(PrintToFileButtonSelected(bool)));

    connect(SendToOtherPrinterRadioButton, SIGNAL(clicked()),
            this, SLOT(otherPrinter()));
    connect(SendToDefaultPrinterRadioButton , SIGNAL(clicked()),
            this, SLOT(myDefaultPrinter()));

    connect(EditRadioButton, SIGNAL(clicked(bool)), this, SLOT(EditSelected(bool)));
}

void HPDOptPlot::fillButtonOptions() {
   QPalette *paletteButton = new QPalette();

 //  QList<QWizard::WizardButton> buttonlayout;

   paletteButton->setColor(QPalette::Text, Qt::red);

   QTableWidgetItem *aLabel = new QTableWidgetItem( tr( "Print Report" ) );
   aLabel->setTextColor(Qt::red);

   QTableWidgetItem *infoLabel = new QTableWidgetItem( tr(" For viewing another case, use Back button"));
   infoLabel->setTextColor(Qt::red);

   FileNameRow = 3;
   FileNameColumn = 4;

   buttonOptionsTable->setCellWidget( 0,1, EditRadioButton );
   buttonOptionsTable->setItem( 0, 3, aLabel );      // row 0, col 3
   buttonOptionsTable->setItem( 0, 5, infoLabel );   // row 0, col 5
   buttonOptionsTable->setCellWidget( FileNameRow ,3, PrintToFileRadioButton );     // row 3, col 3

   buttonOptionsTable->setCellWidget( 1,3, SendToDefaultPrinterRadioButton );     // row 1, col 3
   buttonOptionsTable->setCellWidget( 2,3, SendToOtherPrinterRadioButton );   // row 2, col 3
   buttonOptionsTable->resizeRowsToContents();
   buttonOptionsTable->resizeColumnsToContents();
   buttonOptionsTable->setColumnWidth( 1, 400 );
   buttonOptionsTable->setColumnWidth( 4, 210 );

}

void HPDOptPlot::fillWizardButtons() {

   QList<QWizard::WizardButton> buttonlayout;

   buttonlayout.clear();

   buttonlayout << QWizard::Stretch  << QWizard::BackButton << QWizard::NextButton
                 << QWizard::CancelButton ;
   // Change text on Cancel button to "Exit"
   setButtonText(QWizard::CancelButton, "Exit");

   wizard()->setButtonLayout(buttonlayout);
}

bool HPDOptPlot::myPrintDialog() {
    int ret;
    ExecuteFileUnSelected();
    QPrintDialog *dialog = new QPrintDialog(theOtherPrinter, HPDOptPlotPtr);
    dialog->setWindowTitle(tr("Print Analysis Results"));

    ret = dialog->exec();
    theOtherPrinter = dialog->printer();

    return (ret == QDialog::Accepted);
}

void HPDOptPlot::otherPrinter() {
    fileSelected = false;
    ExecuteFileUnSelected();

    if (myPrintDialog()){
        thePrinter= theOtherPrinter;
    } else {
        // printer problem
    }
}

bool HPDOptPlot::defaultPrintDialog() {
    bool result;

    HPDOptPrinterDialog printerDialog(this);
    printerDialog.setWindowTitle(tr("Print Options"));
    result = printerDialog.exec();

    return result;
}

void HPDOptPlot::myDefaultPrinter(){
     QPrinterInfo myPrinterInfo = QPrinterInfo::defaultPrinter();
     thePrinter = new QPrinter(myPrinterInfo);
     fileSelected = false;
}

void HPDOptPlot::EditSelected(bool b) {
    int len = 0;
   if (b){
        len = 0;
    }
   len++;
}

void HPDOptPlot::PrintToFileButtonSelected( bool b ) {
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
            int bSize = 400;

            buttonOptionsTable->setColumnWidth(FileNameColumn,aSize);
            buttonOptionsTable->setColumnWidth(1,bSize);
        }

    } else {
        // on unselect, remove the line edit
        aLabel->setTextColor(Qt::black);
        aLabel->setBackgroundColor(Qt::white);
    }
}

void HPDOptPlot::ExecuteFileUnSelected() {

    // clear file selected button
    QString theText;
    QBrush *theBrush;
    theBrush = new QBrush(Qt::white);
    // and the print to file gets cleared if there was no entry
    //, but if it has a file name, it becomes unselected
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

void HPDOptPlot::PrintToFileSelected() {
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

    printButtonClicked();

    QMessageBox::information(this, tr("Print to Folder"),
                                   tr("Your report is located in  %1.").arg(userPath));
    // remove file name
    ExecuteFileUnSelected(); ;
}

void HPDOptPlot::copyFiles() {
    // copy pdf files to HPDReports
    copySelectedFile( "print0.pdf", "1_Cover.pdf") ;
    copySelectedFile( "print1.pdf", "2_AnalysisReport.pdf" );
    copySelectedFile( "print3A.pdf", "3A_17x17Report.pdf" );
    copySelectedFile( "print3B.pdf", "3B_17x17Report.pdf" );

    copySelectedFile( "myoptplot.ps", "4_OWSigmaPlot.ps" );
    copySelectedFile( "myoptspread.ps", "5_OWSpreadPlot.ps" );
    copySelectedFile( "zPlot.ps", "6_zPlot.ps" );
}

void HPDOptPlot::copySelectedFile( QString oldFileName, QString newFileName ) {
    // copy file to HPDReports with new name
    QString bPath = QDir::homePath() + "/HPDReports/" + theSelectedFile;
    QDir bDir (bPath);

    QDir  homeDir = QDir::homePath();
    QString t;
    QDir dir( homeDir.absoluteFilePath( projectName ) );

    QFile aFile( dir.absoluteFilePath( oldFileName ) );
    QFile bFile( bDir.absoluteFilePath( newFileName ) );
    int len = 0;;

    t = bFile.fileName();
    if ( aFile.exists() ){
       if (bFile.exists() ) bFile.remove();
       len = aFile.copy( bFile.fileName() );
    }
    len++;  // to remove compiler warning, should do error check
}

QString HPDOptPlot::pageSplit( QString thePage, QString searchString,int number ){
    int j1;
    QString newPage;
    newPage = thePage;
    j1 = thePage.indexOf(searchString, 0);
    if (j1  != -1){


    if (number == 0){
        // take up to searchString
        newPage.chop(thePage.size()-j1);
    } else {
        newPage.remove(0,j1);
    }
    }
    return newPage;
}

void  HPDOptPlot::setRunNumber() {
    QString aLine;
    int theCount;
    QString theRunNumber;

    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile aFile(dir.absoluteFilePath(theRunFile));
    QFile aListFile(dir.absoluteFilePath(theRunListFile));

    theCount = 1;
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
    HPDOptToolsPagePtr->writeSingleLineFile(theRunListFile, aLine, projectName);
    //  rewrite the file with the count of runs
    HPDOptToolsPagePtr->writeSingleLineFile(theRunFile, QString::number(theCount), projectName);
}
