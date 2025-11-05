// copyright 2019 Variability Associates

#ifndef HPDVAOLDPROJECTPAGE_H
#define HPDVAOLDPROJECTPAGE_H

#include "VariabilityWizard.h"

class HPDVAOldProjectPage : public QWizardPage
{
    Q_OBJECT

public:
    HPDVAOldProjectPage( QWidget *parent = nullptr );

    QString getVAtoolsName();
    QString getToolNumber(){ return theToolNumber; }
    QString getVAprojectName(){ return currentProjectName; }
    QString getVAtoolRun(){ return currentNumberRuns; }  //selected run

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
     QString currentRunNumber;
     QString currentZType;
     QString theToolNumber;

     QTableWidgetItem *selectedProjectName;
     QTableWidgetItem *selectedNumberRuns;
     int selectedRow ;

     QDateTime projectDate;      // date of a project
     QStringList projectTypes;   // 4 types "1" .. "4" mean respectively: expression, expression + subprogram, data file, formula type
     QString projectDateString;  // string form of the date

     QModelIndex theIndex;       // for qt's table view

     QString theOutFile;         // Fortran formatted file contains the information on random variables
     QString theAnsFile;         // Fortran program result from one execution of R000.exe
     QString theStatementFile;
     QString theConstraintsFile;
     QString theSenseFile;

     QString theRunFile;
     QString theVariablesFile;
     QString theSelectedContribFile;
     QString theZOptionFile;
     QString MMTNumfile;
     QString theRunNumbersFile;
     QString currentSamples;

     // Information to the user
     void createTitleTable();
     void fillTitleTable();
     // Table of projects to choose from
     void createProjectsTable();
     // Table of buttons
     void createOperationsTable();
     void fillProjectsTable();
     // Sets the value of toolSense for High Contributors
     void getToolSense();
     void reinit();

     // Returns list of directories in home directory that are Variability Analysis Directories
     QStringList findDirs(const QStringList &dirs);
     // Displays in the projectsTable, the projects with the specified project type
     void showDirs(const QStringList &dirs, const QString projectType);
     // Return the project type for a project directory
     QString findProjectType(const QStringList &dirs, const int i);
     // Return the number of runs in a project directory
     QString findProjectRuns(const QStringList &dirs, const int i);
     // Return the number of random variables for a project

     // Delete the selected project
     void deleteAllFiles();
     // Deletes all files in the directory aDir, for files whose names start with
     // aStart and end with anEnd
     void deleteCategory(QDir aDir, QString aStart, QString anEnd);

     void defineLayout();
     QString toolSense; // for high contributor test
     QLabel    *infoLabel;

     QRadioButton *ViewResultsRadioButton;
     QRadioButton *DeleteAllRadioButton;

     QStringList projectNames;
     QStringList projectRuns;
     QStringList projectDates;

     QTableWidget *titleTable;
     QTableWidget *projectsTable;
     QTableWidget *operationsTable;
};

#endif // HPDVAOLDPROJECTPAGE_H
