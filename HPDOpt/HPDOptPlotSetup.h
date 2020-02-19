// copyright 2019 Variability Associates

#ifndef HPDOPTPLOTSETUP_H
#define HPDOPTPLOTSETUP_H
#include "VariabilityWizard.h"

class HPDOptPlotSetup : public QWizardPage
{
    Q_OBJECT

public:
   HPDOptPlotSetup(QWidget *parent = nullptr);

   int nextId() const;
   void initializePage();
   bool validatePage();
   int getNumberVariables(){ return NumberVariables; }
   QStringList getDesignVariables(){ return theVariableNames; }
   QStringList getUnselected() { return theUnselected; }
   QString     getXAxisVariable() { return xAxisVariable; }
   QString     getYAxisVariable() { return yAxisVariable; }
   QString     getZAxisVariable() { return zAxisVariable; }
   QString     getTwoNames(){ return twoNames; }
   QString     getTypeNumber(){ return typeNumber; }
   QStringList getPlotVariables() { return thePlotVariables; }
   QString     getZPlotVariable() { return theZPlotVariable; }

private slots:
    void xDesignVariable( int );
    void yDesignVariable( int );
    void zDesignVariable( int );
private:

    QDir currentDir;
    QDir homeDir;

    QCheckBox *aCheckBox;
    QList <QCheckBox *> checkBoxListA;
    QList <QCheckBox *> checkBoxListB;
    QList <QCheckBox *> checkBoxListC;
    QList <int> theXDesignVariableStates;
    QList <int> theYDesignVariableStates;
    QList <int> theZDesignVariableStates;

    QString projectName;
    QString TAVAProjectName;
    QString twoNames;

    QDir    projectDir;

    QString OptToolsName;
    QString theRunNumber;
    QString typeNumber;
    QString xAxisVariable;
    QString yAxisVariable;
    QString zAxisVariable;

    QStringList thePlotVariables;
    QString     theZPlotVariable;
    // read variable information for old project
    void getVariableInfo();
    void resetButtons();
     // Information to the user
    void createProjectInfoTable();
    void createDirectionsTable();
    void createVariableSelectionTable();
    void createPlotOrderSelectionTable();

    void fillProjectInfoTable();
    void fillDirectionsTable();

    void fillVariableSelectionTable();
    void fillPlotOrderSelectionTable();
    void fillWizardButtons();  // set cancel button to exit

    void defineLayout();

    void writeUnselected();

    void copyFile(QString fileName, QString project, QString aRunNumber);
    void copyOutputs(QString project, QString aRunNumber);
    bool checkVariables();

    QString thePlotVarFile;
    QString theFixedVarFile;
    QString theVarOrderFile;
    QString theDesignBoundsFile;

    int NumberVariables;
    QStringList theVariableNames;
    QStringList theUnselected;

    QTableWidget *projectInfoTable;
    QTableWidget *directionsTable;

    QTableWidget *variableSelectionTable;
    QTableWidget *plotOrderSelectionTable;
};

#endif // HPDOPTPLOTSETUP_H
