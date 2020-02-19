// copyright 2019 Variability Associates

#include "VariabilityWizard.h"
#include "HPDVA/HPDVAOldProjectPage.h"
#include "HPDVA/HPDVAOutputVariablesPage.h"
#include "HPDVA/HPDVAToolsPage.h"
#include "HPDVA/HPDVAResultsPage.h"
#include "HPDVA/HPDVARandomVariablesPage.h"
#include "HPDVA/HPDVALinzFailureRate.h"
#include "HPDVA/HPDVAEnterCpkPage.h"
#include "HPDVA/HPDVACpkResultsPage.h"

#include <QRegExp>
#include <QSyntaxHighlighter>
#include <QAbstractItemView>

extern HPDVAOutputVariablesPage *HPDVAOutputVariablesPagePtr;
extern HPDVAToolsPage *HPDVAToolsPagePtr;
extern HPDVAOldProjectPage *HPDVAOldProjectPagePtr;
extern HPDVARandomVariablesPage *HPDOptVariableDefinePtr;
extern HPDVALinzFailureRatePage* HPDVALinzFailureRatePtr;
extern HPDVAResultsPage *HPDVAResultsPagePtr;
extern HPDVAEnterCpkPage * HPDVAEnterCpkPagePtr;
extern HPDVACpkResultsPage *HPDVACpkResultsPagePtr;

HPDVACpkResultsPage::HPDVACpkResultsPage(QWidget *parent)
    : QWizardPage(parent)
{
    homeDir      = QDir::homePath();
    theCpkFile   = "LinCpk.rst";     // result from Linear on multiple Cpks
    FailureZStringFile = "LinFR.cstinfo";  // string for constraint
    theLinzAnsFile     = "LinFR.rst";

}

void HPDVACpkResultsPage::initializePage() {

    projectType = HPDVAToolsPagePtr->getVAtoolsName() ;
    if (HPDVAToolsPagePtr->getProjectState() == HPDVAToolsPagePtr->testNewState() ||
         HPDVAToolsPagePtr->getProjectState() == HPDVAToolsPagePtr->testrerunState()){
         projectName = HPDVAToolsPagePtr->getVAprojectName();
     }
     if (HPDVAToolsPagePtr->getProjectState() == HPDVAToolsPagePtr->testOldState() ){
         projectName = HPDVAOldProjectPagePtr->getVAprojectName();
     }

     currentRun = HPDVAResultsPagePtr->getCurrentToolRun();

     createProjectInfoTable();
     createAnalysisResults();
     createButtonsTable();

     fillProjectInfoTable();
     fillAnalysisResults();
     fillButtonsTable();

     defineLayout();
     QList<QWizard::WizardButton> buttonlayout;
     buttonlayout << QWizard::Stretch  << QWizard::NextButton
            << QWizard::CancelButton ;
     wizard()->setButtonLayout(buttonlayout);
     setButtonText(QWizard::CancelButton, "Exit");
}

void HPDVACpkResultsPage::defineLayout() {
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

    layout->addWidget(projectInfoTable, 75);
    layout->addWidget(AnalysisResults, 400);
    layout->addWidget(buttonOptionsTable, 300);

    setLayout(layout);

    theResults  = tr("<font color=black> Results with Different Cpks </font>");
    setTitle( theResults );
 //   setMinimumSize(1200, 600);
    setMinimumSize(aWidth,aHeight);
    resize(aWidth,aHeight);
}

bool HPDVACpkResultsPage::validatePage() {
 if (ComputeFailureRateButton->isChecked()){
     return false; // go to Linz Failure Rate page
 }  else {
    return (true); // go back to results page
 }
}

int HPDVACpkResultsPage::nextId() const {
    HPDVACpkResultsPagePtr->fillAnalysisResults();
    if (ComputeFailureRateButton->isChecked()){
        return VariabilityWizard::HPD_VA_Linz_Failure_Rate_Page;
    } else {
        // clear out the Failure Rate results for the run if the
        // failure rate button is not set
       HPDVACpkResultsPagePtr->clearFailureRate();
       return VariabilityWizard::HPD_VA_Results_Page;
    }
}

void HPDVACpkResultsPage::createProjectInfoTable() {
    projectInfoTable = new QTableWidget(2,7);
    projectInfoTable->horizontalHeader()->setDefaultSectionSize(90);
    projectInfoTable->horizontalHeader()->hide();
    projectInfoTable->verticalHeader()->hide();
    projectInfoTable->setShowGrid(false);
    projectInfoTable->setMaximumHeight(75);
    projectInfoTable->setSizePolicy(QSizePolicy::Preferred,QSizePolicy::Maximum);
}

void HPDVACpkResultsPage::createAnalysisResults() {

    AnalysisResults = new QTextEdit();
}

void HPDVACpkResultsPage::createButtonsTable() {
    buttonOptionsTable = new QTableWidget(3,9);
    buttonOptionsTable->horizontalHeader()->setDefaultSectionSize(90);
    buttonOptionsTable->horizontalHeader()->hide();
    buttonOptionsTable->verticalHeader()->hide();
    buttonOptionsTable->setShowGrid(false);

    // create the buttons

    ComputeFailureRateButton   = new QRadioButton(tr("Enter Failure Criterion "));
    ComputeFailureRateButton->setAutoFillBackground(true);
    ComputeFailureRateButton->setStyleSheet("background-color: rgb(255, 255, 255); color: rgb(255,0, 0)");
}

void HPDVACpkResultsPage::fillProjectInfoTable() {
    QTableWidgetItem *ToolSelected   = new QTableWidgetItem(tr("Tool You Selected: "));  // row 0, col 1
                      ToolSelected->setFlags(Qt::NoItemFlags);
                      ToolSelected->setTextColor(Qt::black);
    QTableWidgetItem *aToolItem      = new QTableWidgetItem(projectType);                // row 0, col 2
                      aToolItem->setFlags(Qt::NoItemFlags);
                      aToolItem->setTextColor(Qt::red);

    QTableWidgetItem *projectNameItem   = new QTableWidgetItem(tr("Project Name:  "));   // row 0, col 3
                      projectNameItem->setFlags(Qt::NoItemFlags);
                      projectNameItem->setTextColor(Qt::black);

    QTableWidgetItem *aProjectName      = new QTableWidgetItem(projectName);             // row 0, col 4
                      aProjectName->setFlags(Qt::NoItemFlags);
                      aProjectName->setTextColor(Qt::red);

    QTableWidgetItem *projectRunItem = new QTableWidgetItem( tr("Run Number:  "));       // row 1, col 1
                      projectRunItem->setFlags(Qt::NoItemFlags);
                      projectRunItem->setTextColor(Qt::black);

    QTableWidgetItem *aRunNumber      = new QTableWidgetItem(currentRun);                // row 1, col 2
                      aRunNumber->setFlags(Qt::NoItemFlags);
                      aRunNumber->setTextColor(Qt::red);

     QTableWidgetItem *dummyWidgetItem;
     for ( int i = 0; i <= 6; i++ ) {
         for ( int j= 0; j <= 1; j++ ) {
              dummyWidgetItem = new QTableWidgetItem("");
              dummyWidgetItem->setFlags(Qt::NoItemFlags);
              projectInfoTable->setItem(j, i, dummyWidgetItem);
         }
    }
    projectInfoTable->setItem(0, 1, ToolSelected);
    projectInfoTable->setItem(0, 2, aToolItem);
    projectInfoTable->setItem(0, 3, projectNameItem);
    projectInfoTable->setItem(0, 4, aProjectName);
    projectInfoTable->setItem(1, 1, projectRunItem);
    projectInfoTable->setItem(1, 2, aRunNumber);

    projectInfoTable->resizeColumnsToContents();
}

void HPDVACpkResultsPage::fillAnalysisResults() {
    displayResults();
}

void HPDVACpkResultsPage::fillButtonsTable() {
    QTableWidgetItem *dummyWidgetItem;
                     for (int i = 0; i <= 8; i++){
                         for (int j= 0; j <= 2; j++){
                           dummyWidgetItem = new QTableWidgetItem("");
                           dummyWidgetItem->setFlags(Qt::NoItemFlags);
                           buttonOptionsTable->setItem(j, i, dummyWidgetItem);
                         }
                     }

    QTableWidgetItem *moreInfo;
    moreInfo = new QTableWidgetItem(tr("(or Click Next if no Fail Criterion is to be entered)"));
    moreInfo->setFlags(Qt::NoItemFlags);
    moreInfo->setTextColor(Qt::red);

    buttonOptionsTable->setCellWidget(0,7, ComputeFailureRateButton);
    buttonOptionsTable->setItem(0,8, moreInfo);
    buttonOptionsTable->resizeColumnsToContents();
}

void HPDVACpkResultsPage::displayResults() {
    QString projectRunNumber;
    projectRunNumber = currentRun;
    // results are in output file and answer file

    QString results = "";

    QDir dir(homeDir.absoluteFilePath(projectName));

    QFile cpkFile(dir.absoluteFilePath(theCpkFile + ".run" + projectRunNumber));

    if (cpkFile.exists()){
        if (cpkFile.open(QIODevice::ReadOnly))
        {
            QTextStream input(&cpkFile);

             results = results + input.readAll();
             cpkFile.close();
         }
    }
    AnalysisResults->setReadOnly(false);
    AnalysisResults->setPlainText(results);
    AnalysisResults->setTextInteractionFlags(Qt::NoTextInteraction);
    AnalysisResults->setFocusPolicy(Qt::NoFocus);
    AnalysisResults->setReadOnly(true);
}

void HPDVACpkResultsPage::clearFailureRate() {
    QDir dir(homeDir.absoluteFilePath(projectName));

    QFile FailureFileA(dir.absoluteFilePath(FailureZStringFile + ".run" + currentRun));
    QFile FailureFileB(dir.absoluteFilePath(FailureZStringFile ));
    QFile FailureFileC(dir.absoluteFilePath(theLinzAnsFile + ".run" + currentRun));
    QFile FailureFileD(dir.absoluteFilePath(theLinzAnsFile ));

    if (FailureFileA.exists()){
        FailureFileA.remove();
    }
    if (FailureFileB.exists()){
        FailureFileB.remove();
    }
    if (FailureFileC.exists()){
        FailureFileC.remove();
    }
    if (FailureFileD.exists()){
        FailureFileD.remove();
    }
}
