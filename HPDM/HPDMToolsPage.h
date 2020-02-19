// copyright 2017 Variability Associates
#ifndef HPDMTOOLSPAGE_H
#define HPDMTOOLSPAGE_H

#include "VariabilityWizard.h"

class HPDMToolsPage : public QWizardPage
{
    Q_OBJECT
public:
    HPDMToolsPage(QWidget *parent = 0);

    QString getToolName(){return toolName;}
    QString getToolNumber() {return theToolNumber;}
    QString getSubprogramFile(){return SubprogramName;}
    QString getDatafileName(){return DatafileName;}
    QString getTheFormula(){return theFormula;}
    bool getTheButton(){return (ByDataFile->isChecked());}
    int getFormatNumber(){return FormatNumber;}
    int getTheChoice(){return theChoice;}
    QStringList getCoeff(){return numbers;}
    QString getTheCoeffString(){return theCoeffs;}
    QString getProjectName(){return projectName;}
    void    writeSingleLineFile(QString fileName, QString theData, QString project);

    void setMomentCheck(bool value){ ckMoments = value; }  // communicate from dialog
    void setMomentString(QString value){momentString = value;}
    typedef enum  { newProject, oldProject, rerunProject} ProjectState;
    void         setProjectState(ProjectState projectValue) { theProjectState = projectValue;}
    ProjectState getProjectState(){ return theProjectState; }
    ProjectState testNewState(){ return newProject;}
    ProjectState testOldState(){ return oldProject;}
    ProjectState testrerunState(){return rerunProject;}
    int nextId() const;
    bool validatePage();
    void initializePage();

 private slots:
    void rowSelected(const QModelIndex &);
    void projectNameSlot(QTableWidgetItem*);
    void buttonSelected(bool);
    void oldProjectSelected(bool);
    void newProjectSelected(bool);
    void ValuesSelected( bool);
    void DataFileSelected( bool);

private:
     QGridLayout *layout;
     QDir  homeDir;
     QModelIndex theIndex;
     QString toolName;
     QString projectName;
     QString theOptionFile;
     QString SubprogramName;
     QString DatafileName;
     QString datNameFile;  // stores name in DatafileName
     int     FormatNumber;
     QString theFormula;  // fitted f(z) = ...
     int     theChoice;  // the subtool for PS  values 1..4
     QString theCoeffs;   // coefficients for the formula

     QStringList numbers;  // fit coefficients from Pearson fit
     QString theOptString; // for the tool options
     QString momentString;  // from the statistics table in the dialog
     QString theHistInputName;  // name for the hist.exe program
     QString theSimuInputName;  // name for the rdhist5.exe program
     QString theChoiceFile;    // saves PS choice for old project
     QString fZFileName;      // density file
     QString theType;     // thePearson type label
     QString theBetas;    // beta1 and beta2 from Pearsonfit
     QString masterFiles;
     QString dataFiles;
     QString toolNumberFile;
     QString theOptDataFile;
     QString theLifeFile;
     QString theZDataFile;

     QString simulDataFiles;
     QString histDataFiles;
     QString statisticsDataFiles;

     QString theCompiledTools;
     QString thePearsonFitTool;
     QString theSimulGenTool;
     QString theHistGenTool;
     QString PearsonParmFile;
     QString PearsonDataFile ;
     QString thePlotParameters;
     QString densityFiles;
     QString theCumParmFile;
     QString theSubprogramFile;
     QList <bool> toolImplemented;
     bool setSubprogramName();

     bool setDatafileName();

     QString getSubprogramName();
     int   executeProg(QString theProg);  // to execute a Fortran program
     // copy file to project
      bool copyToProject(QString DirName, QString FileName);

     // checks for existance
     bool checkExistance( QString aDir, QString aName);
     // performs validation for zDataSub tool
     bool zDataSubValidation();
     // performs validation for PS tool
     bool PSValidation();
     // performs validation for FullDataSub tool
  //   bool FullDataSubValidation();
     // execution for simulation data
     void generateHist();
     // execution for uneven histogram data
     void generateSimul();
     // performs the Pearson fit
     void executePearson();
     void executePearsonMoment();
     // forms the parameters for grace
     void createPearsonParameters( QString project );
     void correctParmsForScale( QString project );
     double getFZMax();
     void createCumParameters( QString project );
     // generates jpeg and ps files for display and print of plots
     void generateCumPlot();
     void generateDenPlot();

     // compiles the subprogram
     int  compileSub();

     // Information to the user
     void createTitleTable();
     void fillTitleTable();
     void refillTitleTable();
     void refillProjectsTable();
     void refillProjectNameTable();
     // Table of tools to choose from
     void createToolsTable();
     void fillToolsTable();
     // read the master file and set the statistics table
     void prepareMoments();
     bool ckMoments;
     // write out the statistics in the format for the pearson fit program
     void  writeMoments();
     // When generate data from subprogram is selected
     // the Subprogram file needs to be specified along with the datafile name
     // that will be created
     void createSubprogramNameField(); // in the projectsTable

     bool DeltaDataValidation(); // when the generate a formula tool is chosen

     // create button group for the format
     QGroupBox *createFormatGroup();
     void createFormatButtons();

     void fillFormatButtons();

     void fillDataFileName();

     void createPsButtons();
     void fillPsButtons();
     QGroupBox *createPsGroup();

     void setDeltaDataFile();
     void clearDeltaDataFile();

     void removeSubprogramName();

     void createButtonsTable();
     void fillButtonsTable();

     void createProjectsTable();
     void fillProjectsTable();

     void defineLayout();

     QLabel    *infoLabel;
     QLineEdit *nameSubprogram;
     QLineEdit *nameDataFile;

     // for projects table
 //    QTableWidgetItem *aProjectLabel;  // used in first row
 //    QTableWidgetItem *aProjectName;
 //    QTableWidgetItem *aLabel;         // used in second row
 //    QTableWidgetItem *theName;

     QStringList toolNames;

     QStringList toolDescriptions;

     QStringList statisticNames;

     QString     toolSummary;

     QTableWidget *titleTable;

     QTableWidget *toolsTable;

     QTableWidget *nameTable;

     QTableWidget *buttonsTable;

     QTableWidget *projectsTable;

 //    QDir theToolDirectory;

     // Table to define the project name
     void createProjectNameTable();
     void fillProjectNameTable();

     QGroupBox *createzDataSubGroup();
     void setzDataSubRadioButtons();
     void clearzDataSubRadioButtons();

     void setPSDataFile();
     void createPSRadioButtons();
     void setPSRadioButtons();
     void clearPSRadioButtons();
     void clearPSDataFile();
     void fillSubprogramName(); // for zsub tool

 //    void setFullDataFile();
  //   void clearFullDataFile();

     QGroupBox* firstGroup;  // for new and old
     QGroupBox *createFirstGroup();

     QGroupBox* secondGroup;  // for zDataSubformats
     QGroupBox *createSecondGroup();

     QGroupBox* thirdGroup;  // for PS types of input
     QGroupBox *createThirdGroup();

     QGroupBox* fourthGroup;
     QGroupBox* fifthGroup;
     QGroupBox* createStatisticsGroup();  // for statistics buttons
     QGroupBox* createHistogramGroup();  // for histogram buttons
     QGroupBox *PsGroup;
     bool createProjectDirectory();

     QLineEdit *nameProject;

     QRadioButton *OldProjectRadioButton;
     QRadioButton *NewProjectRadioButton;

     QString     theToolNumber;  // used to generate the first Permanent File

     ProjectState theProjectState;

     // zDataSub buttons
     QRadioButton *FullFormatRadioButton;
     QRadioButton *SimpleFormatRadioButton;

     //PS buttons
     QRadioButton *SimulationLabDataButton;
     QRadioButton *SimulationLabHistogramButton;
     QRadioButton *StatisticsButton;
     // PS buttons for statistics mode
     QRadioButton *ByDataFile;
     QRadioButton *ByValues;
     // PS buttons for histogram mode
     QRadioButton *UnevenlySpacedButton;
     QRadioButton *EvenlySpacedButton;

     QLabel* SimulationLabHistogramLabel;
};

#endif // HPDMTOOLSPAGE_H
