// copyright 2019 Variability Associates

#ifndef HPDOPTCASES_H
#define HPDOPTCASES_H
#include "VariabilityWizard.h"

class HPDOptCases : public QWizardPage
{
    Q_OBJECT

public:
    HPDOptCases(QWidget *parent = nullptr);

    int  nextId() const;
    bool validatePage();
    void initializePage();

    QString getNumberText(){ return numberOfCasesText; }
    bool    getEditTargetState();
    QString nullableGetCasesText(int i, int j);
    QString getCasesText();
    QString getzTargetRange();
    QString getDesignRegionParameters();
    QString getNoiseParameters();
    QString getzNumber(){ return zNumber; }  // for wizard to test delete on cancel

    void printResults(QTextEdit  *MyAnalysisResults);

    QString getCurrentToolRun()   { return theCurrentRun; }

private slots:
     void comboChange(int);

signals:
      void window_loaded();

private:
     QDir currentDir;
     QDir homeDir;
     void resetButtons();
     void reinitOldTables();
     QString convertToE(QString str);
     QString convertToE4(QString str);
     QString projectName;
     QString TAVAProjectName;
     QString OptToolsName;
     QString typeNumber;
     bool    withLab;
     QString zNumber;

     QString theDataFile;
     QString anotherAnsFile;
     QString varFile;
     QString twoNames;
     QString theRunFile;
     QString theRunListFile;
     QString numberOfCasesText;

     int imax;  // for maximum number to display or print  -- up to 5
     // Information to the user
     void createProjectInfoTable();
     void fillProjectInfoTable();

     // Buttons to edit, print, view plots, delete project
     void createButtonOptions();
     void fillButtonOptions();

     // Display number of cases that meet the target
     void createCaseTotalNumberTable();
     void fillCaseTotalNumberTable();

     // Analysis results
     //   Case Summary
     void createCaseSummaryTable();
     void fillCaseSummaryTable();

     //   Detailed Case info
     void createCaseDetailsTable();
     void fillCaseDetailsTable();

     //  Sort Information for Before Sigmas
     void createCaseSortTable();
     void fillCaseSortTable();

     void reinitTables();

     // Window panel definitions
     void defineLayout();

     // Delete project or run
     bool deleteOneRun();
     void deleteAllFiles();
     QString readRunNumber();
     void readRunList();
     void resetRuns();
     void reloadRunNumber();
     void reload();
     void copyFile(QString sourceFileName, QString destFilename);
     QString removeLastNewLine(QString results);

     bool askReload;

     void setRunNumber();

     QString formSubTitle();

     QStringList getNoiseInfo(QString noiseInfoFile);

     QStringList getNames();

     QStringList getLows();

     QStringList getMids();

     QStringList getHighs();

     QStringList projectRuns;
     QStringList theRunList;
     // to form text
     void printReport();

     QRadioButton *EditRadioButton;
     QRadioButton *EditTargetRadioButton;
     QRadioButton *EditDistributionsRadioButton;
     QRadioButton *EditBoundsRadioButton;

     QRadioButton *PrintRadioButton;

     QRadioButton *DeleteRadioButton;
     QRadioButton *DeleteAllRadioButton;

     QRadioButton *ViewPlotsButton;

     QString theZMeanCaseSummaryFile;
     QString theCaseSummaryFile;
     QString theFFCaseSummaryFile;
     QString theCCCaseSummaryFile;
     QString theCaseDetailsFile;
     QString theFFCaseDetailsFile;
     QString theCCCaseDetailsFile;
     QString theCurrentRun;
     QString thePreviousRun;

     int numberCases;

     QTableWidget *projectInfoTable;
     QComboBox    *runComboBox;
     QTableWidget *caseSummaryResults;
     QTableWidget *caseDetailsResults;
     QTableWidget *buttonOptionsTable;

     QTableWidget *caseSortTable;
     QTableWidget *caseTotalNumberTable;

     QTextEdit    *AnalysisResults;
};

#endif // HPDOPTCASES_H
