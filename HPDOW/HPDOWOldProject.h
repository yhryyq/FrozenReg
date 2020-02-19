// copyright 2018 Variability Associates
#ifndef HPDOWOLDPROJECT_H
#define HPDOWOLDPROJECT_H

#include "VariabilityWizard.h"

class HPDOWOldProjectPage : public QWizardPage
{
    Q_OBJECT

public:
    HPDOWOldProjectPage(QWidget *parent = 0);

    QString getOWProjectName(){return currentProjectName;}
    QStringList getOWOptProjectNames(){return optProjectNames;}

    int  nextId() const;
    void initializePage();
    bool validatePage();
    bool validateCurrentPage();

 private slots:
    void rowSelected(const QModelIndex &);
    void on_sectionClicked(int);

private:
     QDir    currentDir;
     QDir    homeDir;
     QString projectType;
     QString currentProjectName;
     QString currentNumberRuns;
     QStringList optProjectNames;
     QStringList optProjectRuns;

     QTableWidgetItem *selectedProjectName;
     QTableWidgetItem *selectedNumberRuns;

     int selectedRow ;

     QDateTime projectDate;      // date of a project
     QString projectDateString;  // string form of the date

     QModelIndex theIndex;
     QString reportFile;
     QString weightsFile;
     bool otherPage;

     // Information to the user
     void createTitleTable();
     void fillTitleTable();
     // Table of projects to choose from
     void createProjectsTable();
     // Table of buttons
     void createOperationsTable();
     void fillProjectsTable();
     void getOptProjectNames();
     void getOptRuns();

     // Returns list of directories in home directory that are Variability Analysis Directories
     QStringList findDirs(const QStringList &dirs);
     // Displays in the projectsTable, the OW projects
     void showDirs(const QStringList &dirs);
     QStringList getVarNames(QString OWProject, QString aProject);

     // Delete the selected project
     void deleteProject();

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

#endif // HPDOWOLDPROJECT_H
