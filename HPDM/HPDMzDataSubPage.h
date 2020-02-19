// copyright 2018 Variability Associates
#ifndef HPDMZDATASUBPAGE_H
#define HPDMZDATASUBPAGE_H

#include "VariabilityWizard.h"

class HPDMzDataSubPage : public QWizardPage
{
    Q_OBJECT

public:
    HPDMzDataSubPage(QWidget *parent = 0);

    void initializePage();
    int nextId() const;
    bool validatePage();

private slots:
    void myCustomButtonClicked( int );

private:

    int MaxNumberVariables;     // max number variables for the application

    QStringList levels;         // number levels for each variable
    void createProjectInfoTable();
    void fillProjectInfoTable();

    void createVariablesTable();
    void fillVariablesTable();
    int  FormatNumber;

    void printReport();
    void printHeader(QPrinter * thePrinter);
    void prepareHeader();
    QString printToDate();
    void deleteAllFiles();
    QString projectName;
    QString thePath;
    QString thePrintPath;
    QString zDataNameFile;
    QString theOptDataFile;  // has the FormatNumber
    QString subProgramFile;  // has the name of the file with
                             // the subprogram
    QString oldDataFile;     // the data file from old project
    QString theCompiledTools;  // object files for the tool
    void getVariableInfo();

    void writeLevels(QString fileName);
    bool writeHighsEtc();
    void generateASub();
    void removeFile(QString fileName);  // here to remove aSub.c

    int   executeProg(QString theProg);  // to execute a Fortran program

    int compileAndLink();
    void executeMain();

    void defineLayout();

    void createDirections();
    void fillDirections();

    void  writeSingleLineFile(QString fileName, QString theData, QString project);

    // When generate data from subprogram is selected
    // the Subprogram file needs to be specified along with the datafile name
    // that will be created
    void createProjectsTable();
    void fillzDataNameField(); // in the projectsTable
    void getOldFormatNumber();
    void getOldSubprogram();
    QString getOldDataFileName();
    QDir homeDir;

    double x[20][3];  // an array for the max no variables
                     // assumed to be 20, with up to 3 levels for each

    QString anExeFile;

    QString resultFile;

    QString subProgramNameFile;
    QString subProgramName;

    int NumberVariables;

    QString zNumber;
    QString nameEntryText;

    QStringList theVariableNames;
    QStringList theVariableLows;
    QStringList theVariableMids;
    QStringList theVariableHighs;

    QTableWidget *projectInfoTable;
    QTableWidget *variablesTable;
    QTableWidget *directionsTable;
    QTableWidget *projectsTable;

    QTextEdit *aDirection;
    QTextEdit *theHeader;
};

#endif // HPDMZDATASUBPAGE_H
