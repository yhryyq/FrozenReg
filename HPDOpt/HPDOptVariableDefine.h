// copyright 2019 Variability Associates

#ifndef HPDOPTVARIABLEDEFINE_H
#define HPDOPTVARIABLEDEFINE_H
#include "VariabilityWizard.h"

class HPDOptVariableDefine : public QWizardPage
{
    Q_OBJECT

public:
    HPDOptVariableDefine( QWidget *parent = nullptr );

    int getNumberVariables() { return NumberVariables;}
    QStringList getDesignVariables(){return theDesignVariableNames;}
    QString getDisplayNames();
    double getZLow() {return zLow;}
    double getZHigh() {return zHigh;}
    QStringList getLows(){return theLows;}
    QStringList getMids(){return theMids;}
    QStringList getHighs(){return theHighs;}
    QString getRunNumber(){return theRunNumber; }
    void initializePage();
    int nextId() const;
    bool validatePage();
private:
    void resetButtons();
    int MaxNumberVariables;     // max number variables for the application
    QVBoxLayout *layout ;
    void createProjectInfoTable();
    void fillProjectInfoTable();
    void createVariablesTable();
    void initVariablesTable();
    void readVariableInfo();
    bool writeBounds ();
    void compileAndLink();
    void rewriteDat(QString aLine);
    void runTzmain();
    void runRanges();
    void gen5Points(int i);
    void runAnalysis();
    void addAns();
    void trackMinMaxZ(int i);
    void copyFileFromSource(QString project, QString source, QString destination);
    void runZSimu();
    void modifyCoefs();
    void defineLayout1();
    void defineLayout2();
    void getVariableInfo();
    void getLabData();
    void reinit();
    void generateZmean();
    void generateTzmain();
    void saveBounds();
    void saveAll();
    void runZranges();
    void chooseIndices(int level);
    void readZrange();
    void setRunNumber();
    void setOldRunNumber();
    void reloadRunNumber();
    void displayError();
    QStringList  getAllNames();
    void getNoiseIndices();
    QStringList getNoiseMeans();
    QStringList getNoiseSigmas();
    QStringList getDesignVariableNames();
    QStringList getDesignVariableNumbers();
    QStringList getDesignVariableBounds();
    int getNumberRandomVariables();
    bool writeVarNames();

    void copyFile(QString fileName, QString project, QString aRunNumber);
    void copyOutputs(QString project, QString aRunNumber);

    QDir    homeDir;
    QString projectName;
    bool    oldProject;
    QString TAVAProjectName;
    QString theCompiledTools;
    QString typeNumber;
    QString zNumber;
    QString theVariableFile;
    QString theDesignVariableFile;
    QString theDesignBoundsFile;
    QString theDesignOpsFile1;  // number design variables and bounds
    QString theDesignOpsFile2;  // number noise variables and bounds
    QString theCoefDesignFile;
    QString theCoefNoiseFile;
    QString theZRangeFile;
    QString theAccuracyFile;
    QString theRunFile;
    QString theRunListFile;
    QString TAVANameFile;
    QString theTwoFile;
    QString theLabDataFile;
    QString theDataFile;
    QString aTmpFile;
    QString zValue;
    QString simpleDataFile;  // for CC and Mixed
    double zLow, zHigh;
    QString variableName;
    QString nameFile;
    QString theRunNumber;
    QString theDesignNosFile;
    QString someFortranSource;
    int NumberRandomVariables;
    int designCount;
    QString OptToolsName;
    int NumberVariables;

    QString theCCDesignVariableFile;
    QString aCCDesignVariableFile;

    double the5Points[6][5];  // 5 values for each design variable -- up to 6 variables
    QStringList theDesignVariableNames;
    QStringList theDesignVariableNumbers;
    QStringList theVariableTypes;

    QStringList theVariableParameters1;
    QStringList theVariableParameters2;
    QList <int> theVariableTypeInts;
    QList <int> noiseIndices;
    QList <int> designIndices;

    QStringList typeNames;
    QStringList XLows;
    QStringList XMids;
    QStringList XHighs;
    QStringList theLows;
    QStringList theMids;
    QStringList theHighs;
    QStringList NoiseMeans;
    QStringList NoiseSigmas;
    QStringList xAllLows;
    QStringList xAllMids;
    QStringList xAllHighs;

    QTableWidget *projectInfoTable;
    QTableWidget *variablesTable;
};

#endif // HPDOPTVARIABLEDEFINE_H
