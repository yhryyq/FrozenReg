// copyright 2017 Variability Associates
#ifndef HPDMOLDPROJECT_H
#define HPDMOLDPROJECT_H

#include "VariabilityWizard.h"

class HPDMOldProject : public QWizardPage
{
    Q_OBJECT

public:
    HPDMOldProject(QWidget *parent = 0);

    QString getMtoolsName();
    QString getToolNumber(){return theToolNumber;}
    QString getProjectName(){return currentProjectName;}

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
     QString projectName;  // for the tool 6 project
     QString currentProjectName;
     QString theToolNumber;

     QTableWidgetItem *selectedProjectName;
     int selectedRow ;

     QDateTime projectDate;      // date of a project
     QStringList projectTypes;
     QString projectDateString;  // string form of the date
     QStringList MProjectNames;
     QModelIndex theIndex;

     QString theOutFile;
     QString theAnsFile;
     QString theStatementFile;
     QString theConstraintsFile;
     QString theFortranFile;
     QString theVariablesFile;
     QString theSelectedContribFile;
     QString theZOptionFile;
     QString MMTNumfile;
     QString theRunNumbersFile;
     QString currentSamples;
     QString theOptDataFile;
     QString theChoiceFile;
     QString toolNumberFile;
     // Information to the user
     void createTitleTable();
     void fillTitleTable();
   //  void doDialog();
     void fillSensitTitle();
     // Table of projects to choose from
     void createProjectsTable();
     // Table of buttons
     void createOperationsTable();
     void fillProjectsTable();
     void fillSensitProjects();
     // Returns list of directories in home directory that are Mtool Directories
     QStringList findDirs(const QStringList &dirs);
     // Returns list of directories in home directory that are VA Directories
     QStringList findSensitDirs(const QStringList &dirs);

     // Displays in the projectsTable, the projects with the specified project type
     void showDirs(const QStringList &dirs);

     // Return the project type for a project directory
     QString findProjectType(const QStringList &dirs, const int i);
     // Delete the selected project
     void deleteProject();
     void deleteAllFiles();
     void defineLayout();
     void compileAndLink();
     int  executeCommand (QString aCommand, QString project) ;
     void executeFit();
     void copyData(QString fromFile, QString toFile);
     void copyFiles();
     QLabel    *infoLabel;

     QString windowTitle;

     QRadioButton *ViewResultsRadioButton;
     QRadioButton *DeleteAllRadioButton;

     QStringList projectNames;
     QStringList projectDates;

     QTableWidget *titleTable;
     QTableWidget *projectsTable;
     QTableWidget *operationsTable;
};

#endif // HPDMOLDPROJECT_H
