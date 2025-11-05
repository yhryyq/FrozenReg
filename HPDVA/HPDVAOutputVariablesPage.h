// copyright 2019 Variability Associates

#ifndef HPDVAOUTPUTVARIABLESPAGE_H
#define HPDVAOUTPUTVARIABLESPAGE_H
#include "VariabilityWizard.h"

class HPDVAOutputVariablesPage : public QWizardPage
{
    Q_OBJECT
public:
    HPDVAOutputVariablesPage(QWidget *parent = nullptr);
    void initializePage();
    int  nextId() const;
    bool validatePage();

    void setVariableNumber( int aNumber) {theVariableNumber = aNumber;}
    bool previousOK (QString aLine, int testLen, QString type);
    bool nextOK (QString aLine, int testLen, QString type);

    int  checkFortranCode(QString project);
    void preparePlots(QString projectType, QString project, QString denFile);
    void copyOutputs(QString project, QString aRunNumber);
    int  executeCommand (QString aCommand, QString project); // for compile of Fortran
    void writeAccurFile();
    void writeSingleLineFile(QString fileName, QString theData, QString project);

public slots:
    void samplesChanged(QTableWidgetItem*);
    void subprogramButtonSelected(bool);
    void dataButtonSelected(bool);
    void formulaButtonSelected(bool);

private:
     QModelIndex theIndex;
     QString typeNumber;
     QLabel *topLabel;

     QString theType;     // thePearson type label

     bool checkSubFile();
     bool checkZFile();
     bool checkFortranEntry();
     void readTypeNumber();
     void saveSuprogramInfo();
     void saveZDataInfo();
     void readSuprogramInfo();
     void readZDataInfo();
     void pruneFile (QString afileName, QString bFileName);

     QPushButton *subProgramPushButton;
     QPushButton *dataPushButton;
     QPushButton *formulaPushButton;

     QString    subProgramName;
     QString    formulaFileName;
     QString    dataFileName;

     void createProjectInfoTable();
     void createMMTSamplesTable();
     void fillMMTSamplesTable();
     void createSubprogramButton(); // create and display button in Example Table
     void createFormulaButton();
     void createDataButton();
     void createExampleTable();
     void fillExampleTable();
     void clearExampleTable();

     void reInitExampleTable();
     void createFortranCode();

    void writeOptionFile();

    void writeFirstPermFile();
    void writeSecondPermFile();
    void writeThirdPermFile();
    void writeFortranFile();
    void writeFormulaFile(QString Type,QString Coeffs,QString Formula, QString zMean);
    void generateFortranCodeFile();
    void generateFortranTmpFile();
    void writeFortranDensityFiles();
    int  compileFortranDensityFiles(QString aDensity);
    int  compileLinkFortanCode();
    void writeTmpDatFile();
    void writeMMTNumFile();     // save the number of Monte Carlo samples
    void writeConstraintFile(); // has constraint rules for failure rate
    void histResult();          // histogram for MMT
    void copyCumFile(QString project);
    void copyDenFiles(QString project);
    void runAnalysis();
    void readRunList();
    void copyMMTFiles();
    QString getRunNumber; // read from file
    void copyFile(QString fileName, QString project, QString aRunNumber);       // copy to fileName.run#
    void defineLayout();
    void displayOldCode();
    void displayMasterCode();
    void generateInternalZData();
    void copyInternalZData();
    void fillSensitOptions();
    void correctParmsForScale(QString project, QString denFile);
//    void correctParmsForThickness(QString project);
    double  getFZMax(QString project);
    QString getZMax(QString project, QString denFile);

    QString processFormula();  // turns the Formula into
                               // one that uses the means
    void displayNameInFortran(QString aName, QString extra); // For display of subprogram name or data file name

    QTableWidget *projectInfoTable;
    QTableWidget *windowInfoTable;
    QTableWidget *functionTable;
    QTableWidget *exampleTable;
    QTableWidget *samplesTable;
    QTextEdit    *FortranCodeInfo;
    QTableWidget *typesTable;

    void resetButtons();
    void writeZDataNameFile();
    void updateName();  // change name on page for different constraint variable
    void createFortanCode();
    void generateFortranMainFile();
    void writeFormulaFortran();  // change Formula to Fortran subprogram
    void fixCumFile(QString project);
    void fixDenFile(QString project);
    void createCumParameters(QString theTail, QString project);
    void createDenParameters(QString project);
    void createThickDenParameters(QString project);
    void createDensity(QString project);
    void generateCumPlot(QString project);
    void generateDenPlot(QString project);
    void generateThickDenPlot(QString project);

    void createPearsonParameters(QString project);

    void contributionAnalysis();  // performs contribution analysis for
                                  // an old project when there is a new run
    void readContribs();
    void setAnglesInfo();
    void extractContribs(QString aFileName);
    void extractSpreads(QString aFileName);
    bool extractCrossTerms(QString aFileName);
    void doRuns();
    void reformData(QStringList theSplit);
    void copyData(QString fromFile, QString toFile);
    void writeAns(QString text, QString fileName);
    void saveAns();
    void writeSpreads();
    void saveTheOutFile();
    void restoreTheOutFile();
    QStringList generateSublines();
    QDir    homeDir;
    QString projectType;
    QString CurrentCode;
    QString enterText;
   // typedef enum { partial, full , all} sensitDataState;
    QString theSensitDataState;  // partial vs full analysis

    QString SubNamesFile;
    QString zNamesFile;
    QString theSubFile;
    QString theFirstPermFile;
    QString theSecondPermFile;
    QString theThirdPermFile;
    QString theAdustedDenFile;

    QString FRate2Pzs;
    QString FRate2Utils;

    QLabel *infoLabel;
    QLineEdit *nameProject;
    QLineEdit *aNumber;

    QString projectName;
    QString theVariableName;
    QString theRunNumber;
    QStringList theRunList;
    QString anotherAnsFile;  // Linz-2 has part of results
    QString theAccurFile;   // defines good or very good computation
    QString theRawCodeFile;
    QString theFortranFile;
    QString theRunFile;
    QString theRunListFile;
    QString anObjectFile;
    QString theExeFile;
    QString anExeFile;
    QString momentExeFile;
    QString theSensitFile;
    QString theZSensitFile;
    QString thePartialZSensit;
    QString SensitOptFile;
    QString theVarFile;
    QString theTmpDatFile;
    QString theConstraintFile;      // has constraints
    QString theTmpOutFile;
    QString theTopFile;        // file with user's random variable data
    QString theLinzObjectFile;
    QString theLinearObjectFile;

    QString theCompiledTools;  // path to Fortran object files
    QString someFortranSource; // path to prepared Fortran source
    QString thePlotParameters; // path to parameter files for Grace

    QString theDatFile;
    QString theOutFile;
    QString theDenFile;
    QString theCumFile;
    QString theAnsFile;
    QString theTmpAnsFile;

    QString theMaxFile;
    QString theMuxFile;
    QString theNumFile;
    QString theContribFile;
    QString theSimpleSpreadsFile;
    QString theSimpleAnsFile;
    QString theCumPlotFile;
    QString theDenPlotFile;

    QString theDenJpegFile;
    QString theCumJpegFile;

    QString theDenPsFile;
    QString theCumPsFile;

    QString theCumParmFile;
    QString theDenParmFile;
    QString theThickDenParmFile;  // for line thickness of 6 and font bold (font 2)

    QString theMainFile;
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
    // FRate Fortran compiled file names
    QString FRateOneRVFile;  // name for one random variable
    QString FRateMoreRVFile; // name for more than one random variable
    // FRate-2 Fortran compiled file names
    QString FRate2OneRVFile;  // name for one random variable
    QString FRate2MoreRVFile; // name for more than one random variable
    // FRate and FRate-2 Fortran compiled file names
    QString ZFRateOneRVFile; // name for one random variable with z data
    QString ZFRateMoreRVFile; // name for more than one random variable with z data
    QString ZFRate2OneRVFile; // name for one random variable with z data
    QString ZFRate2MoreRVFile; // name for more than one random variable with z data

    QString ZDataFileName;

    QString MMTSimulFile;
    QString MMTZSimulFile;
    QString MMTExeFile;
    QString MMTHistExeFile;
    QString MMTNumfile;
    QString MMTOptFile;
    QString MMTOptionFile;
    QString theOption;  // for MMT
    QString OptionFile;
    QString PearsonExeFile;
    QString PearsonParmFile;
    QString PearsonDataFile;
    QString PearsonDenFile;
    QString PearsonFormulaFile;
    QString thePlotFile;
    QString theHistFile;
    QString theNewHistFile;
    QString theZMomentFile;
    QString theFormulaName; // absolute file with formula from HPD_M

    QString theCAAnsFile;
    QString theTextFile;
    QString theSpreadsFile;
    QString angleContribFile;
    QString NumberMMTSamples;

    QStringList theDenFileNames;
    QStringList FilesToCopy;
    QStringList OutputVariablesComplete;
    QStringList subprogramFiles;
    QStringList subprogramNames;
    QStringList dataFiles;
    QStringList theAngles;
    QStringList theVariables;  // random variable name
    QStringList variableNames;  // random variable names used in contribution analysis
    QList <bool> angleVariables;

    QList <double> contribValues;
    QList <double> spreadValues;

    bool firstTime;
    bool firstTimeSpread;
    bool firstCross;

    QStringList factorA;    // (factorA, factorB) for cross terms
    QStringList factorB;
    QList <double> spreads; //cross term spreads
    QList <int> counts;     // count that this cross term occurs

    int     theVariableNumber;
    int     numberContribs;  // number of points to average for contribution analysis
    QString theZDataName;

    int numberVariables;
    QString numberVariablesString;

    QString zMin;
    QString zMax;
};
#endif // HPDVAOUTPUTVARIABLESPAGE_H
