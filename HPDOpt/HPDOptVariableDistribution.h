// copyright 2019 Variability Associates
#ifndef HPDOPTVARIABLEDISTRIBUTION_H
#define HPDOPTVARIABLEDISTRIBUTION_H
#include "VariabilityWizard.h"

class HPDOptVariableDistribution : public QWizardPage
{
    Q_OBJECT
public:
    HPDOptVariableDistribution(QWidget *parent = nullptr);

    int getNumberVariables() { return NumberVariables;}
    QStringList getVariableNames(){ return theDesignVariableNames;}
    QString getVariableLow(QString aName){ return theDesignVariableLows[theDesignVariableNames.indexOf(aName)];}
    QString getVariableMid(QString aName){ return theDesignVariableMids[theDesignVariableNames.indexOf(aName)];}
    QString getVariableHigh(QString aName){ return theDesignVariableHighs[theDesignVariableNames.indexOf(aName)];}
    void initializePage();
    int nextId() const;
    bool validatePage();

private:

    int MaxNumberVariables;     // max number variables for the application

    void createProjectInfoTable();
    void fillProjectInfoTable();

    void createVariablesTable();
    void fillVariablesTable();
    void refillVariablesTable();
    void resetButtons();

    void importVariableInfo();
    bool writeDistributions();
    QString getDisplayNames();
    void displayError();
    void defineLayout();
    void runAnalysis();
    void getVariableInfo();
    void chooseIndices(int level);
    void copyFileFromSource(QString fileNameOld, QString fileNameNew);

    void runTava();  // currently orig tava--not stripped
    void runLevelAnalysis();
    void runSort();
    void rewriteAns();
    void rewriteTargetAns();
    bool readDistributions();
    void rewriteDat(QString aLine);
    void filterFile(int numberSolutions);
    void addAns();

    void copyFile(QString fileName, QString project, QString aRunNumber);
    void copyOutputs(QString project, QString aRunNumber);

    QDir  homeDir;
    QString projectName;
    QString TAVAProjectName;
    QString OptToolsName;
    QString typeNumber;
    QString theTwoFile; // for lab data file names
    QString theSSAnsFile ;  // output from Tava with mean, sigma, spread

    QString theVariableFile;
    QString theDesignVariableFile;
    QString theDesignBoundsFile;
    QString theDesignDistributionsFile;
    QString theCCDesignDistributionsFile;
    QString theCCDesignSigmasFile;
    QString theCCLabDesignSigmasFile;
    QString TAVANameFile;
    QString theTmpDataFile;
    QString theDataFile;
    QString aTmpFile ;
    QString aNumberFile;  // design variable numbers
    QString anExeFile;
    QString theTmpDatFile;
    QString theVarFile;
    QString aSigmaFile;
    QString aDataFile;  // lab data
    QString aSub8File;  // full FF solutions file
    QString anAnsFile;
    QString theTmpAnsFile;
    QString theCompiledTools;
    int NumberRandomVariables;
    int NumberVariables;  // design variables

    QString theRunNumber;
    QString zNumber;
    bool usingTava;
    bool analytical;
    bool withTarget;
    QStringList theDesignVariableNames;
    QStringList theDesignVariableLows;
    QStringList theDesignVariableMids;
    QStringList theDesignVariableHighs;
    QStringList theDesignVariableTypes;
    QStringList theDesignVariableNumbers;
    QStringList sigmaLowStrings, sigmaMidStrings, sigmaHighStrings;
    QStringList theVariableNames;
    QStringList theVariableTypes;
    QStringList theVariableParameter1;
    QStringList theVariableParameter2;
    QList <int> theVariableTypeInts;

    QStringList typeNames;

    QTableWidget *projectInfoTable;
    QTableWidget *variablesTable;
};

#endif // HPDOPTVARIABLEDISTRIBUTION_H
