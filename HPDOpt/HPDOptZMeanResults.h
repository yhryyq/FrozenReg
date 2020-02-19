// copyright 2019 Variability Associates

#ifndef HPDOPTZMEANRESULTS_H
#define HPDOPTZMEANRESULTS_H
#include "VariabilityWizard.h"

class HPDOptZMeanResults : public QWizardPage
{
    Q_OBJECT

public:
    HPDOptZMeanResults(QWidget *parent = nullptr);

    QString getNoiseParameters();
    QString getDesignRegionParameters();
    QString getzTargetRange();
    QString convertToE(QString str);
    QString convertToE4(QString str);

    // fixed pitch font
    bool  isFixedPitch(const QFont & font);
    QFont getMonospaceFont();

    void initializePage();
    int nextId() const;
    bool validatePage();
    QString getCurrentToolRun()   { return theCurrentRun; }

private slots:
    void otherPrinter();
    void myDefaultPrinter();
    void PrintToFileButtonSelected(bool);
    void comboChange(int);
private:
    int        FileNameRow;
    int        FileNameColumn;

    QString    indexFile;
    QString    theTwoFile;
    QString    aSigmaFile;
    QString    thePe1File;
    QPrinter  *thePrinter;
    QPrinter  *theOtherPrinter;
    bool       fileSelected;
    QString    variableInfo;
    QString    theSelectedFile;  // for print to file
    QLineEdit *FileName;         // dir name for print to file
    QString    theCasesFile;     // file of cases before internal noise
    int imax;  // for maximum number to display or print  -- up to 5

    int MaxNumberVariables;     // max number variables for the application
    int sortCol1;               // control for which column to sort for smallest sigma
    int sortCol2;               // control for which column to soft for largest mean/sigma
    int sortCol3;               // control for which column to sort for smallest spread
    int sortCol4;               // control for which column to soft for largest mean/spread
    // for print to folder
    void PrintToFileSelected();
    void copyFiles();
    void copySelectedFile(QString oldFileName, QString newFileName);
    void resetButtons();
    QString getCurrentLevel(QString caseNumber);
    QString getCaseLevel(QString theCaseNo);  // from the cases table
    QString getDisplayNames();  // lab file name or file names
    void createProjectInfoTable();
    void fillProjectInfoTable();
    QString  getNumberVariables();
    void createCasesTable();
    void fillCasesTable();

    void createCaseHeadingTable();
    void createCaseHeadingSpreadTable();

    void createCaseSortTable();
    void createSortFile();

    void ExecuteFileUnSelected(); // clear file selected button
    void createButtonOptions();
    void fillButtonOptions();
    bool myPrintDialog();
    bool defaultPrintDialog();
    void printReport();
    void defineLayout();
    // Delete project or run
    bool deleteOneRun();
    void deleteAllFiles();
    QString readRunNumber();
    void setRunNumber();
    void readRunList();
     QString  readCases();
    void  findTargetData();
    void resetRuns();
    void reload();
    void reloadRunNumber();
    void reinitTables();
    void copyFile(QString sourceFileName, QString destFilename);
    void createCaseSummaryTable();
    void fillCaseSummaryTable();
    QString getNumberText();
    QString getCasesText();
    QString getCaseLevels(QString theCase);
    QString getzRange();
     // Display number of cases that meet the target
    void createCaseTotalNumberTable();
    void fillCaseTotalNumberTable();
    void    printResults();
    QStringList getAllNames();
    QStringList getNames();

    QStringList getLows();
    QStringList getMids();
    QStringList getHighs();
    QStringList getNoiseNames();
    QStringList getNoiseTypes();
    QStringList getNoiseMeans();
    QStringList getNoiseSigmas();
    QString getDisplayLevel(QString displayCase);
    QDir    currentDir;
    QDir    homeDir;

    QString OptToolsName;
    QStringList theNames;
    QString twoNames;
    QString theAnsFile;
    QString theSubFile;
    QString errorFile;
    QString projectName;
    QString CCAnsFile;
    QString TAVAProjectName;
    QString varFile;
    QString parmFile;
    QString theRunFile;
    QString theRunListFile;
    QStringList projectRuns;
    QStringList theRunList;
    QString theCurrentRun;
    QString thePreviousRun;
    double lb, ub;
    bool askReload;
    bool usingTava;
    bool withLab;
    bool withTarget;

    bool analytical;

    QList <int> noiseIndices;
    QList <int> designIndices;
    QStringList theTypes;
    QString typeNumber;
    QString anAnsFile;
    QString nameFile;
    QString totalNumberMeetingConstraint;
    QRadioButton *EditRadioButton;
    QRadioButton *DeleteRadioButton;
    QRadioButton *DeleteAllRadioButton;

    QTableWidgetItem *aLabel;
    QRadioButton *PrintToFileRadioButton;
    QRadioButton *SendToDefaultPrinterRadioButton;
    QRadioButton *SendToOtherPrinterRadioButton;
    QTableWidget *caseSummaryResults;
    QTableWidget *projectInfoTable;
    QComboBox    *runComboBox;
    QTableWidget *caseHeadingTable;
    QTableWidget *caseHeadingSpreadTable;
    QTableWidget *casesTable;

    QTableWidget  *buttonOptionsTable;
    QLabel        *boundInfo;
    QLabel        *MinimumSigmaInfo;
    QLabel        *MaximumSigmaInfo;
    QTextEdit     *AnalysisResults;
    QTextDocument *DocumentResults;

    QTableWidget  *caseSortTable;
    QTableWidget  *caseSpreadTable;
    QTableWidget  *caseTotalNumberTable;
};

#endif // HPDOPTZMEANRESULTS_H
