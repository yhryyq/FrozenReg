// copyright 2019 Variability Associates

#ifndef HPDOPTOLDPROJECT_H
#define HPDOPTOLDPROJECT_H

#include "VariabilityWizard.h"

class HPDOptOldProjectPage : public QWizardPage
{
    Q_OBJECT

public:
    HPDOptOldProjectPage(QWidget *parent = nullptr);
    void resetButtons();
    QString getOptToolsName();
    QString getToolNumber(){return theToolNumber;}
    QString getOptProjectName(){return currentProjectName;}
    QString getTypeNumber(){return typeNumber;}
    QString getZTargetNumber(){return zTargetNumber;}
    QString getComputationMethod(){return computationMethod;}

    QString getOptToolRun(){return currentNumberRuns;}  //selected run
    QString getTargetTypeNumber(){return theTargetType;} // selected run
    QString getTAVAProjectName(){return TAVANames;}
    QString getDisplayNames();
    bool    getLabState(){ return !analytical; }
    QString getZLow(){return ZLow;}
    QString getZHigh(){return ZHigh;}
    QString getLastRun();
    int nextId() const;
    void initializePage();
    bool validatePage();
    bool validateCurrentPage();

 private slots:
    void rowSelected(const QModelIndex &);
    void on_sectionClicked(int);

private:
     QDir currentDir;
     QDir homeDir;
     QString projectType;
     QString currentProjectName;
     QString currentNumberRuns;
     QString OptToolsName;
     QString TAVANames;
     QString currentZType;
     QString typeNumber;
     QString theToolNumber;
     QString zTargetNumber;
     QString computationMethod;
     QString ZLow;
     QString ZHigh;
     QTableWidgetItem *selectedProjectName;
     QTableWidgetItem *selectedNumberRuns;

     int selectedRow ;
     bool analytical;

     QDateTime projectDate;      // date of a project
     QStringList projectTypes;
     QString projectDateString;  // string form of the date
     QString theTargetType;      // 1..4 denotes the type of target
     QModelIndex theIndex;
     QString coefFile;
     QString coef1File;
     QString coef2File;
     QString analyticalFile;
     QString labFile;

     QString TAVANameFile;
     QString targetDataFile;
     QString theRunFile;
     QString theRunNumbersFile;

     bool withTarget;  // for the with target projects
     // Information to the user
     void createTitleTable();
     void fillTitleTable();
     // Table of projects to choose from
     void createProjectsTable();
     // Table of buttons
     void createOperationsTable();
     void fillProjectsTable();
     void findTargetData();

     // Returns list of directories in home directory that are Variability Analysis Directories
     QStringList findDirs(const QStringList &dirs);
     // Displays in the projectsTable, the projects with the specified project type
     void showDirs(const QStringList &dirs);
     // Return the project type for a project directory
     QString findProjectType(const QStringList &dirs, const int i);
     // Return the number of runs in a project directory
     QString findProjectRuns(const QStringList &dirs, const int i);
     // Return the number of random variables for a project

     // Delete the selected project
     void deleteAllFiles();
     void defineLayout();

     QLabel    *infoLabel;

     QRadioButton *ViewResultsRadioButton;
     QRadioButton *DeleteAllRadioButton;

     QStringList projectNames;
     QStringList projectDates;

     QTableWidget *titleTable;
     QTableWidget *projectsTable;
     QTableWidget *operationsTable;
};

#endif // HPDOPTOLDPROJECT_H
