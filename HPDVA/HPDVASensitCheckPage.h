// copyright 2019 Variability Associates

#ifndef HPDVASENSITCHECKPAGE_H
#define HPDVASENSITCHECKPAGE_H
#include "VariabilityWizard.h"

class HPDVASensitCheckPage : public QWizardPage
{
    Q_OBJECT

public:
    HPDVASensitCheckPage(QWidget *parent = 0);

    int getNumberVariables() { return NumberVariables;}
    QString getProjectName() { return projectName; }
    QString getCurrentVariableName() {return CurrentVariableName;}
    QStringList getSelectedVariableNames() {return theSelectedVariableNames;}
    void initializePage();
    int nextId() const;

    bool validatePage();

private:

    bool resultsNext;
    int MaxNumberVariables;     // max number variables for the application
    void writeRunNumberInfo();  // send info to tava run
    QString getSensitToolSpread();  // get spread from sensit run
    bool writeChosenData();
    void writeFirstPermFile();
    void writeThirdPermFile();
    void generateFortranCodeFile();
    void generateFortranMainFile();
    bool atLeastOne();  // check user checked
    QStringList readFortranFile();
    QStringList readContribs();
    void writeChosenContribs();
    void compileLinkFortanCode();
    void writeTmpDatFile();
    void createSpinBox();
//    bool checkNonUnique();  // allows use of up to 2 non-unique variables
    void createProjectInfoTable();
    void fillProjectInfoTable();
//    void reformData(QStringList theSplit); // rewrites R000.dat for angles into newdata
//    void copyData();  // copies the newdata back to R000.dat for new run of TAVA
//    void copyDen(int n);   // saves R000.den into a new file zn.den
    void createMoreInfoTable();
    void fillMoreInfoTable();

    void createVariablesTable();
    void fillVariablesTable();

    void createResultsTable();
    void fillResultsTable();
    void readOptionFile();
    void  writeSenseFile();

    void defineLayout();
    void runAnalysis();
 //   void runMultipleAnalyses();
    void copyOutputsFromSensit();
    void readVariablesFile();
    void rewriteOutputVariable();
    void getToolSense();
    void copyOtherSensitFiles();
    void translateZDataFile();
    void setSelections();
    QDir  homeDir;
    QString projectName;
    QString numberSensitRun;

    QString typeNumber;

    QStringList VariableChecked;

    QString CurrentVariableName;

    QString sensitProjectName;
    QString theSensitRunFile;
    QString theRunFile;
    QString theRunListFile;

    QString theVariableFile;
    QString theRawCodeFile;
    QString theMaxFile;
    QString theSMuxFile;
    QString theSNumFile;
    QString theMuxFile;
    QString theNumFile;
    QString theContribFile;
    QString theSelectedContribFile;
    QString theOptionFile;
    QString theAccurFile;
    QString theFirstPermFile;
    QString theSecondPermFile;
    QString theThirdPermFile;
    QString anotherVariableFile;
    QString yetAnotherVariableFile;

    QString theCAFile;   // for averaged angle info in sensit run
    QString aCAFile;     // from the sensit run
    QString aSpreadFile;  // from the sensit run
    QString aSimpleAnsFile; // from the sensit run
    QString theSimpleCrossFile;  // has averaged cross spreads
    QString theDataFile;
    QString theDensityNameFile ;
    QString theExternalNameFile;
    QString theSubFile;
    QString SensitOptFile;
    QString theSenseFile;
    QString theZDataName;
    QString theSDataFile;
    QString zDataFile;
    QString toolSense;

    QString SubNamesFile;
    QString zNamesFile;
    QString theTopFile;

    QString theTmpDatFile;
    QString theDatFile;
    QString theOutFile;
    QString theDenFile;
    QString theCumFile;
    QString theAnsFile;
    QString theTmpAnsFile;
    QString theFortranFile;     // has the user statement plus subprogram and terminators
                                      // is a compilable program
    QString theMainFile;
    QString anObjectFile;
    QString theExeFile;
    QString anExeFile;

    QString theVarFile;

    QString theZSensitFile;  // sensit with full sensit analysis
    QString thePartialZSensit; // sensit with partial sensit analysis

    // Fortran compiled file name for Sensitivity redefinition
    QString  RedefSensit;
    // TAVA Fortran compiled file names
    QString TavaSensitFile;
    QString TavaWSensitFile;
    QString TavaZSensitFile;
    QString TavaPrevZSensit;
    QString TavaOneRVFile;
    QString TavaMoreRVFile;
    QString ZTavaMoreRVFile;
    QString ZTavaOneRVFile;
    QString TavaMinFile;
    QString TavaProbability;
    QString theSimpleSpreadsFile;
    QString theSimpleAnsFile;
    QString theCompiledTools;

    int currentRunNumber;
    int numberSensitRuns;

    QCheckBox *aCheckBox;
    QList <QCheckBox *> checkBoxList;
    QLineEdit *nameProject;

    QLabel *resultsLabel;

    int NumberVariables;
    int theSelectedNumberVariables;
    int theVariableNumber;
    int NumberCrossFactorSpreads;
    QStringList IntegrationNumbers;       // Number of integrations dependent on number random variables
    QStringList theDenFileNames;
    QStringList FilesToCopy;
    QStringList OtherFilesToCopy;
    QStringList filesToRename;
    QStringList newName;
    QStringList theDataFileNames;
    QStringList theVariableNames;
    QStringList theSelectedVariableNames;
    QStringList theSelectedVariableTypes;
//    QStringList theSelectedNonUniqueVariables;
    QString SelectedNums;
    QStringList theUnSelectedVariableNames;
    QStringList theUnSelectedVariableMeans;
    QStringList theVariableContributions;
    QStringList theVariableSensitivities;
//    QStringList theNonUniqueVariables;  // the non-unique variables chosen in the Variable Dialog
    QStringList theVariableMeans;
    QStringList theVariableDeltaMinuses;
    QStringList theVariableDeltaPluses;
    QStringList theVariableXMins;
    QStringList theVariableXMaxes;
    QStringList theVariableTypes;
    QStringList theVariableQs;
    QStringList theVariableSpreads;
    QStringList theCrossVariableSpreads;
    QStringList theFirstCrossFactors;
    QStringList theSecondCrossFactors;
    QStringList typeNames;
    QStringList densityNames;
    QStringList theContribs;
    QStringList theSelectedContribs;
    QStringList theUnSelectedContribs;
    QStringList inputNames;
    QStringList inputTypes;
    QStringList inputParm1;
    QStringList inputParm2;
    QStringList theInternalVariableNames;

    QTableWidget *projectInfoTable;
    QTableWidget *variablesTable;
    QTableWidget *resultsTable;
    QTableWidget *moreInfoTable;
};
#endif // HPDVASENSITCHECKPAGE_H
