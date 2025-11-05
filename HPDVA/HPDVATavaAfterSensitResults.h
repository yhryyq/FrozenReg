// copyright 2019 Variability Associates

#ifndef HPDVATAVAAFTERSENSITRESULTS_H
#define HPDVATAVAAFTERSENSITRESULTS_H

#include "VariabilityWizard.h"
// to show TAVA results after checking high contributors
// on sensit check page

class HPDVATAVAResultsPage : public QWizardPage
{
    Q_OBJECT

public:
    HPDVATAVAResultsPage(QWidget *parent = nullptr);

    int  nextId() const;
    bool validatePage();
    void initializePage();

    QTextEdit *getAnalysisResults(){return AnalysisResults;}
    QString getTAVAProjectName(){return TAVAProjectName;}
    QString getDoubleName(){return doubleName;}
    int getNumberVariables(){return NumberVariables;}
    QString getSensitProjectName(){return sensitProjectName;}
    QString getSensitProjectRun(){return numberSensitRun;}
    QString getzType(){ return zType; }
    QString getDirName(){return theSelectedFile;}
    QPrinter *getThePrinter(){return thePrinter;}
private slots:
     void otherPrinter();
     void PrintToFileButtonSelected(bool);
private:
     void readNumberVariables();
     void myDefaultPrinter();
     void PrintToFileSelected();
     void printSensitHC();
     QDir currentDir;
     QDir homeDir;
     QPrinter *thePrinter;
     QPrinter *theOtherPrinter;
     QString projectType;
     QString projectName;
     QString doubleName;  // for Sensit followed by TAVA, contains both project names
     int FileNameRow;
     int FileNameColumn;  // column for the folder
     QString theCAFile;   // for averaged angle info in sensit run
     QString aCAFile;     // from the sensit run
     QString aSpreadFile;  // from the sensit run
     QString theSimpleSpreadsFile;
     QString theSimpleAnsFile;
     QDateTime projectDate;      // date of a project
     QString projectDateString;  // string form of the date
     int NumberVariables;
     QString VAtoolsName;
     QString numberSensitRun;
     QString sensitProjectName;
     void ExecuteHighContribUnSelected();

     // Information to the user
     void createProjectInfoTable();
     void fillProjectInfoTable();
     void createButtonOptions();
     void fillButtonOptions();

     bool myPrintDialog();  // standard dialog
     bool defaultPrintDialog();  // options to print dialog
     // Analysis results
     void createResultsArea();
     void executeAnalysis();
     void displayResults();
     // Window panel definitions
     void defineLayout();
     // Delete project or run
     bool deleteOneRun();
     void deleteAllFiles();
     void deleteCategory(QDir aDir, QString aStart, QString anEnd);
     void reinitialize();
     void readRunList();
     void resetRuns();
     QString readVariables();
     void readSensitProjectName(); //reads R000.srun
     QString getRVs(QString aProject, QString aRun);
     QString getStatements(QString aProject, QString aRun);
     QString getResults(QString aProject, QString aRun);
     QString getResults3(QString aProject, QString aRun);

     void readOptionFile(); // to print z represention type
     QString nameOfSavedFile();
     // fixed pitch font
     bool  isFixedPitch(const QFont & font);
     QFont getMonospaceFont();
     QString getVariableNames();
     bool testReportExists();
  //   void unixPrint(QString aPrinterName, QString aName);
     bool    fileSelected;
     QString theSelectedFile;  // for print to file

     QString TAVAProjectName;  // for TAVA after Sensit
     QString theOutFile;
     QString theAnsFile;
     QString theDenFile;
     QString theStatementFile;
     QString theZNamesFile;
     QString theConstraintsFile;
     QString theFortranFile;
     QString theRunFile;
     QString theRunListFile;
     QString theSavedFile;
     QString theCurrentRun;
     QString thePreviousRun;
     QString theVariablesFile;
     QString theSelectedContribFile;
     QString theHighContribFile;
     QString theOptionFile;
     QString theSensitRunFile;
     QString theAdustedDenFile;
     QString zType;

     QTextEdit *AnalysisResults;
     QStringList theVariables;
     QStringList projectNames;
     QStringList projectRuns;
     QStringList projectDates;

     QTableWidget *projectInfoTable;
     QTableWidget *buttonOptionsTable;

     QRadioButton *PrintToFileRadioButton;
     QRadioButton *SendToDefaultPrinterRadioButton;
     QRadioButton *SendToOtherPrinterRadioButton;

     QRadioButton *DeleteRadioButton;
     QRadioButton *DeleteAllRadioButton;
     QRadioButton *ViewPlotsRadioButton;

     QLineEdit    *FileName;
};

#endif // HPDVATAVAAFTERSENSITRESULTS_H
