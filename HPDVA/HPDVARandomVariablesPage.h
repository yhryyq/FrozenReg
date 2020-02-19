// copyright 2019 Variability Associates

#ifndef HPDVARANDOMVARIABLESPAGE_H
#define HPDVARANDOMVARIABLESPAGE_H
#include "VariabilityWizard.h"

class HPDVARandomVariablesPage : public QWizardPage
{
    Q_OBJECT

public:
    HPDVARandomVariablesPage(QWidget *parent = nullptr);

    bool getMasterState() {if (theMasterFileName == "") return false;
                           if (theMasterFileName == "<ENTER Master File Name>") return false;
                           return true;}
    int getNumberVariables() { return NumberVariables;}
    QStringList getVariableNames() { return theVariableNames;}
    QList <int>  getVariableTypeInts() { return theVariableTypeInts; }
    QStringList getVariableTypes() { return theVariableTypes; }
    QStringList getVariableParameters1() { return theVariableParameter1; }
    QStringList getVariableParameters2() { return theVariableParameter2; }
    QStringList getDataFileNames(){ return theDataFileNames; }
    QStringList getFdenVariableNames(){ return densityNames; }
    QStringList getFdenMins(){ return fdenMins; }
    QStringList getFdenMaxs(){ return fdenMaxs; }
    QString getMasterFileName(){ return theMasterFileName; }

    QString getVariableList() { return theVariableNames.join("  "); }  // put 2 spaces between names
    QString getProjectName() { return projectName; }
    QString getCurrentVariableName() { return CurrentVariableName; }
    QString getInternalVariableName(int i) { return theInternalVariableNames[i]; }
    QString getSegmentationLevels() { return SegmentationLevels; }
    QString getNumberIntegrations() { return numberIntegrations; }
    void    setEditMode(bool value) { editMode = value; }

    bool getLinzAllNormal() { return LinzAllNormal; }
    QString getLinzSubName() { return LinzSubName; }
    int nextId() const;
    bool validatePage();
    void initializePage();
    void reinitializePage();

private slots:
    void changeNumberVariables( int );
    void changeSegmentationLevel( int );
    void changeVariableType( const QString & );
    void changeVariable( QTableWidgetItem* );
//    void masterProjectName( int , int );
    void MasterFileButtonSelected(bool);

private:
    void initProjectInfoTable();
    void setRunNumber();
    void setOldRunNumber();
    void createParameterFile();

    void createNumberVariablesSpinBox();
    void createSegmentationLevelsSpinBox();
    void createComboBox();
    void createImportComboBox(int index);

    void createTypesTable();
    void fillTypesTable();
    void addOneToVariablesTable();
    void refillVariablesTable();
    void refillProjectInfoTable();
    void createProjectInfoTable();
    void fillProjectInfoTable();

    void createVariablesTable();
    void fillVariablesTable();
    void fillOldVariablesTable();
    void fillRunVariablesTable();  // from the variable file
    void importAndDisplayOldProject();  // display variable information from an old project
                                        // need to do this when user selects Edit on the Results Page
                                        // when an old project has its results displayed
    void createWindowTitleArea();
    void fillWindowTitleArea();
    void generateFdenHeading();   // used for the dialog to have
                                  // the max, min and density file name

    bool outputVariables();  // write file with random variables information
                             // normally returns true, but returns false if in error
                             // to stay on same page
    void writeExternalNames(); // write file with random variables external names

    void defineLayout();       // defines placement of window elements on the screen

    void setVariableTypeParameters( int row, const QString &text );
    void setCurrentVariable( const QString aCurrentVariableName );

    void importAndDisplayMaster();  // input information from the master file
                                    // which was specified in a file dialog (user will have clicked button)

    void refillEdit();    // alter page for edit mode

    void resetButtons();  // no back button
    void readRunList();   // set run number for old project

    QDir  homeDir;        // users home directory
    QString projectType;
    QString projectName;  // name user gives to project -- results in creation of project directory
                          // with that name in the user's home directory

    QString theMasterFileName;

    QStringList theRunList;

    bool densityPageNext;
    bool constraintsPageNext;
    bool outputsPageNext;
    bool importDone;

    bool editMode;

    QString CurrentVariableName;
    int     CurrentVariableIndex;

    QString LinzSubName;
    bool    LinzAllNormal;
    QString SegmentationLevels;
    QString numberIntegrations;
    QStringList IntegrationNumbers;       // Number of integrations dependent on number of random variables
    QStringList FRateIntegrationNumbers;  // Number of integrations for Failure Rate

    void  deleteVariables(int numberToDelete);

    QSpinBox *NumberVariablesSpinBox;
    QSpinBox *SegmentationLevelsSpinBox;
    QComboBox *VariableTypesComboBox ;
    QPushButton *MasterFilePushButton;

    QLabel *infoLabel;
    QLineEdit *nameProject;

    QString theFileName;  // used to pass a selected file name from dialogs for import master file, surrogate model ...

    int NumberVariables;       // current number random variables
                               // set by the spin box
    int MaxNumberVariables;

    int TavaMaxNumber;
    int MMTMaxNumber;
    int SensitMaxNumber;
    int FRateMaxNumber;
    int LinzMaxNumber;
    int dRssMaxNumber;
    int LinearMaxNumber;

    QString theDefaultVariableType;
    QStringList theVariableNames;
    QStringList theVariableTypes;
    QStringList theVariableParameter1;
    QStringList theVariableParameter2;
    QStringList theInternalVariableNames;
    QStringList theDataFileNames;
    QList <QComboBox *> boxList;
    QList <int> theVariableTypeInts;
    QStringList typeNames;
    QStringList densityNames;  // names of density variables
    QStringList fdenMins;      // mins for the fden variables
    QStringList fdenMaxs;      // maxs for the fden variables
    QStringList typesNoSpace;
    QStringList typeDescriptions;
    QStringList parameter1Labels;
    QStringList parameter2Labels;
    QStringList parameter1Defaults;
    QStringList parameter2Defaults;

    QString theRunFile;       // name of file with the current run number
    QString theRunListFile;   // name of file with all the run numbers for this project
    QString theRunNumber;     // current run number in string format

    QString theVariableFile;  // name of the file that contains the top level
                              // random variable names, their type and parameters
    QString anotherVariableFile; // same as theVariableFile except for
                                 // variables of type 5 -- density function variables
    QString theExternalNameFile;   //name of the file that contains just
                                   // the external names of the random variables,
                                   // one per line
    QString yetAnotherVariableFile; // name of the file that contains the top
                                    // level information without commas
    QString theDataFile;      // name of the file that contains a reorganization of
                              // the top level variables
    QString theDensityNameFile;  // name of the file that contains
                                 // the names of random variables that
                                 // have a function that defines the density

    // Display information on top of window listing the project name and the tool
    // also contains the spin box for the number of random variables
    QTableWidget *projectInfoTable;
    // Display information on each type that can be used for a variable such as Normal,...
    QTableWidget *typesTable;
    // Display information for the "any other" type that can be used for a variable
    QTextEdit *windowTitleArea;
    // A table that for each variable displays its parameters such as its type, mean and sigma or max and min
    QTableWidget *variablesTable;
};

#endif // HPDVARANDOMVARIABLESPAGE_H
