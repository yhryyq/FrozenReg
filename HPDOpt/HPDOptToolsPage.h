// copyright 2019 Variability Associates

#ifndef HPDOPTTOOLSPage_H
#define HPDOPTTOOLSPage_H

#include "VariabilityWizard.h"

class HPDOptToolsPage : public QWizardPage
{
    Q_OBJECT
public:
    HPDOptToolsPage(QWidget *parent = nullptr);

    QString getOptToolsName(){return OptToolsName;}
    QString getOptProjectName() {return OptProjectName;}
    QString getComputationMethod() {return theComputationMethod;}
    QString getTypeNumber(){return typeNumber;}
    QString getZTargetNumber() {return zTargetNumber;}
    QString getNoiseNumber() {return noiseNumber;}
    QString getNameField();
    void writeSingleLineFile(QString fileName, QString theData, QString project);

    typedef enum  { newProject, oldProject, rerunProject} ProjectState;
    void         setProjectState(ProjectState projectValue) { theProjectState = projectValue;}
    ProjectState getProjectState(){ return theProjectState; }
    ProjectState testNewState(){ return newProject;}
    ProjectState testOldState(){ return oldProject;}
    ProjectState testrerunState(){return rerunProject;}
    bool getStartState(){return startState;}
    void setStartState(bool aState){ startState = aState;}
    int nextId() const;
    bool validatePage();
    void initializePage();

 private slots:
    void oldProjectSelected(bool);
    void newProjectSelected(bool);
    void rowSelected(const QModelIndex &);
    void analyticalSelected(bool);
    void labMeanSelected(bool);
    void labMeanSigmaSelected(bool);
private:
     QVBoxLayout *layout ;
     QModelIndex theIndex;
     QString OptToolsName;
     QString OptProjectName;
     bool startState;
     QList <bool> toolImplemented;
     void resetButtons();  // no back button
     // Information to the user
     void createTitleTable();
     void fillTitleTable();
     // Table of tools to choose from
     void createToolsTable();
     void fillToolsTable();
     // Table to choose old or new project
     void createProjectsTable();
     void fillProjectsTable();
     // define the project name
     void fillProjectNameTable();

     // Write the type.run file, for now always has "3"
//     void writeTypeRun(); removing
     // Write the type.dat file which has the number
     // representing the "type option"
     // "1" for analytic z, "2" for lab z mean and sigma
     // "3" for lab z mean
     void writeTypeDat();
     void writeLevelDatFile();
     void createFirstGroup();
     void createSecondGroup();  // buttons for tools
     void modifySecondGroup();
     void createThirdGroup();
     void createFourthGroup();

     // Display Computation Method radio buttons
     void setMethodRadioButtons();

     bool createProjectDirectory();
     void defineLayout();

     void writeOptionFile();

     QLabel    *infoLabel;
     QLineEdit *nameProject;

     QRadioButton *OldProjectRadioButton;
     QRadioButton *NewProjectRadioButton;

     QRadioButton *ComputeSpreadRadioButton;  //also for level 3
     QRadioButton *DirectComputeRadioButton;  // also for level 5

     QRadioButton *AnalyticalZButton;
     QRadioButton *LabMeanSigmaButton;
     QRadioButton *LabMeanButton;

     // Target Option Buttons
     QRadioButton *zTargetRadioButton;
     QRadioButton *zTargetRangeRadioButton;

     QGroupBox* secondGroup; // for Computation Method (FF)
                             // for Search Granularity (CC and Mixed)
     QGroupBox* thirdGroup;  // for type of z
     QGroupBox* fourthGroup; // for target and no target
     QStringList optToolNames;

     QStringList optToolDescriptions;
     QString   typeNumber;  // "1" for analytical z
     QString   theLevel;    // "3" for level 3   "5" for level 5
     QString   zTargetNumber;
 //    QString   theTypeRunFile;
     QString   theTypeDatFile;
     QString   theOptionFile;
     QString   theLevelDatFile;
     QString   theComputationMethod;  // Default is "2", direct computation
     QString   noiseNumber;           // Default is "1" with inner noise

     QTableWidget *titleTable;
     QTableWidget *toolsTable;
     QTableWidget *projectsTable;

     ProjectState theProjectState;

};
#endif // HPDOPTTOOLSPage_H
