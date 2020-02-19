// copyright 2019 Variability Associates
#ifndef HPDVAToolsPage_H
#define HPDVAToolsPage_H

#include "VariabilityWizard.h"

class HPDVAToolsPage : public QWizardPage
{
    Q_OBJECT
public:
    HPDVAToolsPage(QWidget *parent = nullptr);
    bool getSensitBeforeState(){return sensitBeforeState;}
    QString getVAtoolsName();
    QString getVAprojectName();
    QString getSensitProjectName();
    int     getVAtoolRuns();
    QString getToolSpread(){return theSpread;}
    QString getToolSense() {return theSense;}
    QString getToolNumber() {return theToolNumber;}

    void    writeSingleLineFile(QString fileName, QString theData, QString project);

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

 private:
     QVBoxLayout *layout ;
     void setNumberSensitRuns();
     QDir  homeDir;
     QModelIndex theIndex;
     QString VAtoolsName;
     QString VAprojectName;
     QString VASensitProjectName;
     QString sensitProjectName;
     QString theOptionFile;

     bool sensitBeforeState;

     // Information to the user
     void createTitleTable();
     void fillTitleTable();
     // Table of tools to choose from
     void createToolsTable();
     void fillToolsTable();
     // Table to choose old or new project
     void createProjectsTable();
     void fillProjectsTable();
     // Table to define the project name
     void createProjectNameTable();
     void fillProjectNameTable();
     void removeSensitProjectName();
     // Write MMT option file
     void writeMMTOption();
     // Write Sensit option file
     void writeSensitOption();
     // Display / Clear MMT radio buttons
     void setMMTRadioButtons();
     void clearMMTRadioButtons();
     // Display / Clear Tava radio buttons
     void setTAVARadioButtons();
     void clearTAVARadioButtons();
     // Creates directory in user's home for the project using the project name
     bool createProjectDirectory();
     void defineLayout();
     // Displays pop-up of information for FRate and FRate-2
     void FRateSelected();

     QLabel    *infoLabel;
     QLineEdit *nameProject;
     QLineEdit *nameSensitProject;

     QRadioButton *OldProjectRadioButton;
     QRadioButton *NewProjectRadioButton;

     QRadioButton *MMTContinousRadioButton;
     QRadioButton *MMTSimulationRadioButton;

     QRadioButton *NoSensitBeforeRadioButton;
     QRadioButton *SensitBeforeRadioButton;

     int        numberSensitRuns;
     QString    theSpread;  // Normally set to "1"
     QString    theKopt;    // used for FRate  and FRate 2 where it is "1"
     QString    theSense;   // Normally set to "0" except for Sensit where it is set
                            // to a "1" or to a "2" (for when TAVA is run using Sensit)

     QString     theToolNumber;  // used to generate the first Permanent File

     QString     theMMTOptionFile;
     QString     theSensitOptionfile;

     QStringList toolNames;
     QStringList toolDescriptions;

     QString     toolSummary;

     QTableWidget *titleTable;
     QTableWidget *toolsTable;
     QTableWidget *projectsTable;
     QTableWidget *nameTable;

     QGroupBox* firstGroup;   // for new and old
     QGroupBox *createFirstGroup();

     QGroupBox* secondGroup;  // for MMT
     QGroupBox *createMMTGroup();

     QGroupBox* thirdGroup;   // for TAVA
     QGroupBox *createTAVAGroup();

     ProjectState theProjectState;
};
#endif // HPDVAToolsPage_H
