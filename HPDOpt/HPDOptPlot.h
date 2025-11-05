// copyright 2019 Variability Associates

#ifndef HPDOPTPLOT_H
#define HPDOPTPLOT_H

#include "VariabilityWizard.h"

class HPDOptPlot : public QWizardPage
{
    Q_OBJECT

public:
   HPDOptPlot(QWidget *parent = nullptr);

   int nextId() const;
   void initializePage();
   bool validatePage();
   bool getprintWasClicked() { return printWasClicked; }
   // also used in HPDOW to print and display results
   void printOWresults( QString aProjectName, QTextEdit *AnalysisResults, int NumberVariables, QString rptName );
   void printCCOWResults( QString aProjectName, QTextEdit *AnalysisResults, QString rptName );
   void printPoints( QString aProjectName, QTextEdit *AnalysisResults, QString rptName );
   QString sortCases (QString aProjectName, QString fileName, int NumberVariables);
   QString getDirName(){return theSelectedFile;} //for print to Dir
   int getSpreadCondition(){return spreadCondition;}
   QString getTAVAName(){return TAVAProjectName;} //for print
   QString removeLastNewLine(QString results);
   QString getProjectName(){return projectName;}
   QString getOptToolsName() {return OptToolsName;}
private slots:
   void otherPrinter();
   void myDefaultPrinter();
   void PrintToFileButtonSelected(bool);
   void EditSelected(bool);
private:
   int FileNameRow;
   int FileNameColumn;

   bool printWasClicked;
   int  spreadCondition;  // for when spread is 1
   QDir currentDir;
   QDir homeDir;
   QString currentProjectName;
   QString currentNumberRuns;
   QString theVariablesFile;
   QString theRunFile;
   QString theSavedFile;
   QString compTypeNumber;
   QString typeNumber;
   QString levelDatFile;
   int     printState; // controls which page printed
   QString theZImageFile ;
   QString theZPrintFile;

    QString the17x17ImageFile;
    QString the17x17PrintFile;
    QString the17x17SpreadImage;
    QString the17x17SpreadPrint;

    QStringList theZDataFiles;
    QString theZPlotFile ;
    QString theZPlotParamFile;

    QString firstReportFile;
    QString secondReportFile;

    QString plotControlFile;
    QString theRunListFile;
    QString projectName;
    QString TAVAProjectName;
    QString OptToolsName;
    int NumberVariables;
    QStringList theRunList;
    QStringList theVariableNames;
    QStringList theUnselectedVariables;
    QStringList theUnselectedLevels;
    QString theRunNumber;
    QString theDesignBoundsFile;

    QStringList theDesignVariableNames;
    QStringList theDesignVariableLows;
    QStringList theDesignVariableMids;
    QStringList theDesignVariableHighs;
    QStringList theDesignVariableTypes;
    QStringList theDesignVariableNumbers;
    void unixPrint( QString aPrinterName, QString aName );
    bool testReportExists();
    void copyFiles();
    void copySelectedFile(QString oldFileName, QString newFileName);
    void resetButtons();
    void printButtonClicked();
    void PrintToFileSelected();
    // create the parameter files
    void createZPlotParameters();
    // Information to the user
    void createProjectInfoTable();
    void fillProjectInfoTable();
    void readHighMidLow ();
    void createPlotsArea();
    void setRunNumber();
    void fillWizardButtons();  // set cancel button to exit
    QPrinter  *thePrinter;
    QPrinter  *theOtherPrinter;
    bool       fileSelected;
    QString    theSelectedFile;  // for print to file
    QLineEdit *FileName;         // dir name for print to file

    // Plot results
    void ExecuteFileUnSelected(); // clear file selected button
    void createButtonOptions();
    void fillButtonOptions();
    bool myPrintDialog();
    bool defaultPrintDialog();
    void regenPlots();
    void generateZPlot( QString project );
    void generate17Plot( QString project );
    void addFile( QString aFileName, QString resultFileName );
    void copyX25Files();  // copy x25files with run number suffix
    void copyY25Files();  // copy y25files with run number suffix
    void copyFile( QString fileName, QString project, QString aRunNumber );  // copy one file with run number
    QString pageSplit(  QString thePage, QString searchString, int number );
    void displayPlots();

    void defineLayout();

    QStringList splitPage(QString page, QString test);
    QStringList projectNames;

    QTableWidget *projectInfoTable;
    QTableWidget *plotsTable;
    QTableWidget *buttonOptionsTable;
    QLabel *bImage;
    QLabel *cImage;
    QLabel *dImage;

    QTableWidgetItem *aLabel;

    QTableWidgetItem *infoLabel;

    QRadioButton *EditRadioButton;
    QRadioButton *PrintToFileRadioButton;
    QRadioButton *SendToDefaultPrinterRadioButton;
    QRadioButton *SendToOtherPrinterRadioButton;
};

#endif // HPDOPTPLOT_H
