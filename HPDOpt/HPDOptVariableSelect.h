// copyright 2019 Variability Associates

#ifndef HPDOPTVARIABLESELECT_H
#define HPDOPTVARIABLESELECT_H
#include "VariabilityWizard.h"

class HPDOptVariableSelect : public QWizardPage
{
    Q_OBJECT

public:
    HPDOptVariableSelect(QWidget *parent = nullptr);

    int getNumberVariables() { return NumberVariables;}  // random variables
    QStringList getDesignVariableNames(){return theDesignVariableNames;}
    QStringList getDesignVariableNumbers(){return theDesignVariableNumbers;}
    void rewriteTmpdataFile(QString theProject, QString theTAVAProject);
    void writeAccuracyFile(QString theProject, int numvars);   // write accur.dat, integration nos

    QStringList getNoiseNames() { return theNoiseNames; }
    QStringList getNoiseTypes() { return theNoiseTypes; }
    QStringList getNoiseMeans() { return theNoiseMeans; }
    QStringList getNoiseSigmas(){ return theNoiseSigmas; }

    void rewriteDataFile(QString theProject);  // rewrite variable parameters in E format
    void initializePage();
    int nextId() const;

    bool validatePage();

private slots:
     void designVariable( int );
private:
    void resetButtons();
    int MaxNumberVariables;     // max number variables for the application
    void writeDesignVariableInfo();  // write xv.dat
    void writeDesignVariableNos();   // write wc.out
    void copyOneRVFile();       // for one RV, copy over RV1.f
    void createProjectInfoTable();
    void fillProjectInfoTable();

    void createMoreInfoTable();
    void fillMoreInfoTable();

    void createVariablesTable();
    void fillVariablesTable();

    void createNoiseVariablesTable();
    void fillNoiseVariablesTable();

    void createButtonTable();
    void fillButtonTable();

    void readOptionFile();

    void defineLayout();

    void getVariableInfo();

    void compileLinkFortanCode();
    void saveNoiseData();

    void  writeNoiseInfo(QString noiseFileName, QStringList noiseInfo);

    QDir  homeDir;
    QString projectName;
    QString OptToolsName;
    QString TAVAProjectName;
    QString typeNumber;
    QString theVariableFile;
    QString theDesignVariableFile;
    QString TAVANameFile;
    QString theOneRVFile;
    QString theMainFile;
    QString theTmpDataFile;
    QString theExeFile;
    QString theFortranFile;
    QString theCompiledTools;
    QString theDesignNosFile;

    QStringList theNoiseNames;
    QStringList theNoiseTypes;
    QStringList theNoiseMeans;
    QStringList theNoiseSigmas;

    int designCount;

    QCheckBox *aCheckBox;
    QList <QCheckBox *> checkBoxList;

    int NumberVariables;
    int NumberNoiseVariables;

    QStringList GoodIntegrationNumbers;
    QStringList VeryGoodIntegrationNumbers;
    QStringList theVariableNames;
    QStringList theVariableTypes;

    QStringList theVariableParameters1;
    QStringList theVariableParameters2;
    QList <int> theVariableTypeInts;

    QStringList theDesignVariableNames;
    QStringList theDesignVariableNumbers;

    QStringList typeNames;

    QTableWidget *projectInfoTable;
    QTableWidget *variablesTable;
    QTableWidget *noiseInfoTable;
    QTableWidget *noiseVariablesTable;
    QTableWidget *buttonTable;

    QTableWidget *moreInfoTable;

    // Option Buttons
    QRadioButton *VeryGoodRadioButton;
    QRadioButton *GoodRadioButton;
};
#endif // HPDOPTVARIABLESELECT_H
