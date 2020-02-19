// copyright 2018 Variability Associates
#ifndef HPDOWNOWTPLOTDATA_H
#define HPDOWNOWTPLOTDATA_H
#include "VariabilityWizard.h"

class HPDOWNoWtPlotData : public QWizardPage
{
    Q_OBJECT

public:
   HPDOWNoWtPlotData(QWidget *parent = 0);

   int nextId() const;
   void initializePage();
   bool validatePage();

   QStringList getUnselectedLevels(){ return theUnselectedLevels; }
   QString getPrintData(){ return printData; }
private:

    QDir currentDir;
    QDir homeDir;

    QString projectName;

    QString xAxisVariable;
    QString yAxisVariable;
    QString zAxisVariable;

    QStringList xList;
    QStringList yList;
    QString printData;  //for the report
     // Information to the user
    void createDirectionsTable();
    void createCasesTable();
    void createSortedCasesTable();
    void fixForGrace(QString chkString, QString plotName, int numb );
    void fillDirectionsTable();
    void fillCasesTable();
    QString preparePrintOW();
    QStringList getOWOptProjectRuns();
    void defineLayout();
    bool getSigmaState();
    QStringList getNumberPoints();
    QString getL1Digit(int chk);  // to choose plot file
    void refillTables();
    void generatePlot(QString caseId);
    void addString(QString aFile, QString aString);
    void addFile(QString aFileName, QString resultFileName);
    void generateDisplayPlot();
    void setV2List(QString aProjectName);
    QStringList getOWRP();
    void getUnselectedVariables();
    QStringList getVariables(QString aProjectName);
    bool plotFileExists();
    void initFromOWRP();

    int NumberProjects;
    QStringList theFileData;

    QList<QStringList> V2List;
    QStringList V2SubList;
    QString thePlotVarFile;
    QString theFixedVarFile;
    QString theVarOrderFile;
    QString theLevelFile;
    QString theNumberPointsFile;
    QString theCaseId;
    QString theCompiledTools;
    QString projectDirName;
    int NumberFixedVariables;
    int NumberVariables;
    bool theSigmaPlot;
    QStringList theVariableNames;
    QStringList fixedNames;
    QStringList optProjectNames;
    QStringList optProjectRuns;
    QStringList theUnselectedVariables;
    QStringList theUnselectedLevels;

    QTableWidget *plotDirectionsTable;
    QTableWidget *caseSelectionTable;
    QTableWidget *sortedCasesTable;
};
#endif // HPDOWNOWTPLOTDATA_H
