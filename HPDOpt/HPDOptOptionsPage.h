// copyright 2019 Variability Associates
#ifndef HPDOPTOPTIONSPAGE_H
#define HPDOPTOPTIONSPAGE_H

#include "VariabilityWizard.h"

class HPDOptOptionsPage : public QWizardPage
{
    Q_OBJECT
public:
    HPDOptOptionsPage(QWidget *parent = nullptr);

    typedef enum  { zTarget, NozTarget} OptionState;
    void         setOptionState(OptionState optionValue) { theOptionState = optionValue;}
    OptionState  getOptionState(){ return theOptionState; }
    QString      getOptionsString(){ return typeNumber; }
    QString      getTAVAProjectName(){ return TAVAProjectName;}
    QString      getTAVASigmaProjectName(){ return TAVASigmaProject;}
    QString      getTwoNames(){ return twoNames; }
    QString      getLabDisplayNames();
    QString      getDataFileName(){return theDataFileName;}
    QString      getSigmaFileName(){return theSigmaFileName;}

    QString      getDisplayNames();
    void         writeSingleLineFile(QString fileName, QString theData, QString project);
    int          getNumberVariables(){ return numberVars;}  // for lab data
    int nextId() const;
    bool validatePage();
    void initializePage();

private slots:
    void on_section1Clicked(int);
    void on_section2Clicked(int);
private:
     QGridLayout *layout ;
     QString projectType;
     QString projectName;
     QString OptToolsName;
     QString twoNames;
     QString typeNumber;
     int numberVars; // number variables from lab data
     QString currentProjectName1;
     QString currentProjectName2;

     QString theDataFileName;  // lab data for means
     QString theSigmaFileName; // lab data for sigmas
     QString theCompiledTools;
     QString someFortranSource;  // location Fortran source code

     bool withTarget;
     void resetButtons();
     void defineLayout1();
     void defineLayout2();
     void createWindowInfoTables();
     void fillWindowInfoTables();
     void copyLabData();    // copy lab data to new names in the project
     void generateFortran();     // generate fortran for lab case in CC
     // Table of options to choose from
     void createProjectInfoTables();
     void fillProjectInfoTables();
     // Table to specify Tava project
     void createTavaInfoTables();
     void fillTavaInfoTables();
     bool testForNormal();
     void reinit();
     void copyOutputsFromTAVA();

     QDir       homeDir;
     QLabel    *infoLabel;

     // TAVA project information
     QLabel    *nameLabel;
     QLineEdit *nameProject;
     QString TAVAProjectName;  // for analytical and lab zmean
     QString TAVASigmaProject; // for lab zsigma

     QTableWidget *projectInfoTable1;
     QTableWidget *projectInfoTable2;

     QTableWidget *windowInfoTable1;
     QTableWidget *windowInfoTable2;
     QTableWidget *windowInfoTable3;

     QTableWidget *TAVATable1;
     QTableWidget *TAVATable2;

     OptionState theOptionState;

     QDateTime projectDate;      // date of a project
     QStringList projectTypes;   // constant type names
     QString projectDateString;  // string form of the date
     // from old project page -- make public?
     // Returns list of directories in home directory that are Variability Analysis Directories
     QStringList findDirs(const QStringList &dirs);
     // Returns list of directories in home directory that use Lab data for Variability Analysis Directories
     QStringList findLabDirs(const QStringList &dirs);
     // Displays in the projectsTable, the projects with the specified project type
     void showDirs(QTableWidget *theTable, const QStringList &dirs, const QString projectType);
     // Return the project type for a project directory
     QString findProjectType(const QStringList &dirs, const int i);
     // Return the number of runs in a project directory
     QString findProjectRuns(const QStringList &dirs, const int i);
     bool  findDataFileType(QString aFileName);  // check for data files in DAT directory
     void splitLabData(const QString newName, const QString labData);
     void prepareMainProgram();  // rewrite main TAVA program
     void prepareTAVASubprogram(); // rewrite TAVA subprogram
     void compileLinkFortanCode();
     void compileLabFortran();  // for lab data
     void writeTAVAName();
     QStringList FilesToCopy;
     QString theMainFile;
     QString theFunctionFile;
     QString theVarFile;
     QString theVariableFile;
     QString theFirstParamFile;
     QString theThirdParamFile;
     QString theDatFile;
     QString theExeFile;
     QString anExeFile;
     QString tavaFortranObjects;
     QString optFortranObjects;
     QString mainSourceFile;
     QString subprogramSourceFile;
     QString TAVANameFile;

     QString theTmpDataFile;
     QString theLabDataFile;
     QString labMean;
     QString labSigma;
};

#endif // HPDOPTOPTIONSPAGE_H
