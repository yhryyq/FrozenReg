// copyright 2019 Variability Associates

#ifndef HPDOPTPLOTDATA_H
#define HPDOPTPLOTDATA_H

#include "VariabilityWizard.h"

class HPDOptPlotData : public QWizardPage
{
    Q_OBJECT

public:
   HPDOptPlotData( QWidget *parent = nullptr );

   int nextId() const;
   void initializePage();
   bool validatePage();

   QStringList getUnselectedLevels() { return theUnselectedLevels; }
   QStringList getNumberSolutionsList() { return theNumberSolutionsList; }
   int         getSelectedNumberSolutions() { return theSelectedNumberSolutions; }

private slots:
   void rowSelected(const QModelIndex &);
private:

    QDir currentDir;
    QDir homeDir;
    QString theRunNumber ; // for Opt2
    QString savedCaseId;
    QString projectName;
    QString TAVAProjectName;
    QString OptToolsName;
    QString typeNumber;
    QString xAxisVariable;
    QString yAxisVariable;
    QString zAxisVariable;
    void resetButtons();
     // Information to the user
    void createProjectInfoTable();
    void createDirectionsTable();
    void createCasesTable();

    void fillProjectInfoTable();
    void fillDirectionsTable();
    void fillCasesTable();
    void refillCasesTable();
    void doOne();  //plot one case
    void genData();
    void regenData();
    void generate17Plot( QString project );
    QString getNumberPoints( QString aFileName );

    void defineLayout();
    void fillWizardButtons();  // set cancel button to exit
    int  spreadCondition;  // for when spread is 1
    QString compTypeNumber;
    void    executePlotFile();
    QString getNumberSolutions();
    QString plotControlFile;
    QString levelDatFile;
    QString thePlotVarFile;
    QString theFixedVarFile;
    QString theVarOrderFile;
    QString theLevelFile;
    QString anotherLevelFile;
    QString theDesignBoundsFile;
    QString theNumberSolutionsFile;
    QStringList theNumberSolutionsList;
    int theSelectedNumberSolutions;

    QString theCaseIdFile;
    QString theCompiledTools;
    int     NumberVariables;
    bool    theFinalValue;
    QStringList theVariableNames;
    QStringList theUnselectedVariables;
    QStringList theUnselectedLevels;
    QStringList selectedLevels;
    QTableWidget *projectInfoTable;
    QTableWidget *plotDirectionsTable;
    QTableWidget *caseSelectionTable;
};

#endif // HPDOPTPLOTDATA_H
