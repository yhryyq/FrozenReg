// copyright 2019 Variability Associates

#ifndef HPDVARESULTSPAGE_H
#define HPDVARESULTSPAGE_H

#include "VariabilityWizard.h"

class HPDVAResultsPage : public QWizardPage
{
    Q_OBJECT

public:

    explicit HPDVAResultsPage(QWidget *parent = nullptr);

    int  nextId() const;
    bool validatePage();
    void initializePage();

    void printHeader();
    void printFRate();
    void printSensit();
    void printTAVA();
    void printMMT();
    void printLinz();
    void printLinear();
    // Plot results
    void printBoth();
    void printDensity();
    void printCum();
    // access from dialog
    QString getzType(){ return zType; }
    QString getProjectType(){ return projectType; }
    QString getVariableNames(){ return theVariableNames; }
    QTextEdit *getAnalysisResults(){ return AnalysisResults; }
    QString getProjectName(){return projectName;}
    QString getMMTOption(){return theMMTOption;}
    bool    getPrintButtonState(){return PrintToFileRadioButton->isChecked();}
    bool    getTAVAExecuteButtonState() { return ExecuteHighContributionsRadioButton->isChecked(); }
    QString getTAVAProjectName()  { return TAVAProjectName; }
    bool    getAllNormal(){ return allNormal; }
    QString getSensitProjectName(){ return projectName; }
    QString getSensitProjectRun() { return readRunNumber(); }
    QString getCurrentToolRun()   { return theCurrentRun; }
    QString getPreviousToolRun() { return thePreviousRun; }
    QString getDoubleName()       { return doubleName; }
    QPrinter *getThePrinter(){return thePrinter;}
    QString getDirName(){return theSelectedFile;} //for print to Dir

private slots:
     void ExecuteHighContribSelected( bool );
     void ExecuteHighContribUnSelected();
     void comboChange(int);
     void analysisShown();
     void otherPrinter();
     void myDefaultPrinter();
     void PrintToFileButtonSelected( bool );

signals:
      void window_loaded();

private:
     int aCount;
     int FileNameRow;
     int FileNameColumn;

     int numberVariables;
     bool noBackButton;
     QDir currentDir;
     QDir homeDir;
     QPrinter *thePrinter;
     QPrinter *theOtherPrinter;
     QPoint p;  // for positioning pop up

     QString projectType;
     QString projectName;
     QString doubleName;  // for Sensit followed by TAVA

//// QDateTime projectDate;      // date of a project
////     QString projectDateString;  // string form of the date
     QString theFolder;  // from FileName
     bool newEdit;  // request for angle
     QString VAtoolsName;
     QString theMMTOption;
     QString zType;       // 1,2,or 3 denoting the type run
                          //  1 for analytical, 3 for zdata
                          //  2 for analytical with subprogram
     QString SensitOption;  // 1 for Full
                            // 2 for Simple - refers to zdata format
     // Information to the user
     bool testReportExists();  //Test for HPDReport exists, creates new folder if successful
     void writeSingleLineFile(QString fileName, QString theData, QString project);
     void saveRunNumber();
     void createProjectInfoTable();
     void fillProjectInfoTable();
     void createButtonOptions();
     void fillButtonOptions();
     void createLinearOptionsArea();
     void fillLinearOptionsArea();
     void formDoubleName();
     void setRunNumber();

     // Analysis results
     void createResultsArea();
     void createPrintArea();
     bool myPrintDialog();  // standard dialog
     bool defaultPrintDialog();  // options to print dialog
     void unixPrint(QString aPrinterName, QString aName);

     void displayResults();
     QString printToDate();
     // Window panel placement definitions
     void defineLayout();
     // Delete project or run
     bool deleteOneRun();
     void deleteAllFiles();
     void deleteCategory(QDir aDir, QString aStart, QString anEnd) ;
     QString readRunNumber();
     void reinitialize();
     void readRunList();
     void readinCAFile();
     void readinCrossFile();
     void resetRuns();
     void resetButtons();
     QString readVariables();
     bool setTAVAProjectName();
     bool checkTAVAProject();  // for TAVA project after Sensit
     void readOptionFile(); // to print z represention type
     void getSensitOption();  // to obtain the option for zdata:full or simple
     void PrintToFileSelected();
     QString readMMTOptionFile();  // to print MMT tool name,  MMT-1 or MMT-2
     QString readMMTSamples(); // to print number samples
     QString nameOfSavedFile();
     QString LinearNote();
     QString LinearCalculated();
     QString LinzNote();
     QString LinzCalculated();
     QString printFailureRate();
   //  QString printCA();
     QString getResults(QString aProject, QString aRun);
     QString getScrFile(QString aProject, QString aRun);

     void preparePrintLines();

     bool    allNormal;      // all random variables are normal

     // fixed pitch font
     bool  isFixedPitch(const QFont & font);
     QFont getMonospaceFont();

     bool    fileSelected;
     QString theSelectedFile;  // for print to file
     QLineEdit        *FileName; // dir name for print to file
     QString TAVAProjectName;  // for TAVA after Sensit
     QString theOutFile;
     QString theAnsFile;
     QString anotherAnsFile;  // for Linz-2
     QString theDenFile;
     QString theStatementFile;
     QString theSimpleCrossFile;
     QString theZNamesFile;
     QString theHighContribFile;
     QString theConstraintsFile;

     QString theRunFile;
     QString theRunListFile;
     QString theSavedFile;
     QString theCurrentRun;
     QString thePreviousRun;
     QString theVariablesFile;
     QString theSelectedContribFile;
     QString aCAFile;
     QString aSpreadFile;
     QString theOptionFile;
     QString theMMTOptionFile;
     QString SensitOptFile;
     QString MMTNumfile;
     QString FailureZStringFile;  // string for constraint
     QString theLinAnsFile;
     QString theVariableTopFile;
     QString theCpkFile;
     QString theWarnFile;
     QString theHistDenFile;
     QString theNewHistDenFile;
     QString theTextFile;  // for sensit angles contributions
     QString theVariableNames;
     QString CASimpleFile;
     QString CAPrintFile;  // for display of correct contributions and spreads
     QTextEdit *AnalysisResults;
     QTextEdit *PrintResults;
     QStringList projectNames;
     QStringList projectRuns;
     QStringList projectDates;
     QStringList theRunList;

     QStringList CANames;
     QStringList CAContribs;
     QStringList CASingleSpreads;
     QStringList CAFactorA;
     QStringList CAFactorB;
     QStringList CACross;
     QStringList CACount;

     QTableWidget *projectInfoTable;
     QComboBox    *runComboBox;
     QTableWidget *buttonOptionsTable;
     QTextEdit    *linearOptions;

     QRadioButton *EditRVsRadioButton;
     QRadioButton *PrintRadioButton;
     QRadioButton *BothPlotsRadioButton;
     QRadioButton *JustDensityRadioButton;
     QRadioButton *DeleteRadioButton;
     QRadioButton *DeleteAllRadioButton;

     QRadioButton *ViewPlotsRadioButton;
     QRadioButton *ExecuteHighContributionsRadioButton;
     QRadioButton *EnterCpksButton;
     QRadioButton *ComputeFailureRateButton;

     QTableWidgetItem *aLabel;
     QRadioButton *PrintToFileRadioButton;
     QRadioButton *SendToDefaultPrinterRadioButton;
     QRadioButton *SendToOtherPrinterRadioButton;
};

#endif // HPDVARESULTSPAGE_H
