// copyright 2017 Variability Associates
#ifndef HPDOWOPTIONSPAGE_H
#define HPDOWOPTIONSPAGE_H
#include "VariabilityWizard.h"

class HPDOWOptionsPage : public QWizardPage
{
    Q_OBJECT

public:
    HPDOWOptionsPage(QWidget *parent = 0);

    void copyFile(QString inputName, QString outputName);

 //   QString getXName(QString aProject, QStringList theNames);  //  variable name in user form for x axis for the project
 //   QString getYName(QString aProject, QStringList theNames);
    QStringList getFixedNames();
    int getNumberDesignVariables();
    QStringList getProjectNames();
//    QStringList getVarNames(QString aProject);  // variable names for a project
//    QList<bool> getPointsOrdered(){ return pointsOrdered;}
    QString getExternalXName(QString aProject);  //  variable name  in x0n form for x axis for the project
    QString getExternalYName(QString aProject);
    QStringList getXList(){return xList;}
    QStringList getYList(){return yList;}
    int nextId() const;
    void initializePage();
    bool validatePage();
    bool validateCurrentPage();

private slots:
    void on_sectionClicked(int);

private:
     QDir currentDir;

     QDir homeDir;
     QString OWProjectName;
     QString projectType;
     QString currentProjectName;
     QString currentNumberRuns;
     QStringList selectedNames;
     QStringList externalNames;

     QString currentZType;
     QString typeNumber;
     QString theToolNumber;
     QString zTargetNumber;

     QString ZLow, ZHigh;
     QTableWidgetItem *selectedProjectName;

     int selectedRow ;
     int numberDesignVariables;
     bool withTarget;
     bool analytical;

     QDateTime projectDate;      // date of a project
     QStringList projectTypes;
     QString projectDateString;  // string form of the date

     QModelIndex theIndex;

     QString analyticalFile;
     QString labFile;

     QString OptNameFile;

     QString varFileA, varFileB, varFileC;
     QStringList FilesToCopy;
//     QStringList X25Files;
     QStringList xList, yList;
     QString xName, yName;
     QString externalXName, externalYName;
     QList<bool> pointsOrdered;
//     QString visualFile;
     QString theNs;
     QStringList V2Element0;
     QStringList V2Element1;

     // Information to the user
     void createTitleTable();
     void fillTitleTable();
     // Table of projects to choose from
     void createProjectsTable();
     //  Fill the projects table with optimization projects that have no target specified
     void fillProjectsTable();
     void findzTargetNumber(const QStringList &dirs, const int i);

     // Returns list of directories in home directory that are Optimization Directories
     QStringList findDirs(const QStringList &dirs);
     // Displays in the projectsTable, the projects for OW projects
     void showDirs(const QStringList &dirs);
     // Return the project type for a project directory
     QString findProjectType(const QStringList &dirs, const int i);
     // Return the number of runs for a project
     QString findProjectRuns(const QStringList &dirs, const int i);

 //    void prepareXYLists(QString aProject);
//     bool testXYLists();
 //    void setX25Files();
     void defineLayout();

     QLabel    *infoLabel;

     QStringList projectNames;
     QStringList fixedNames;
     QStringList externalFixedNames;
     QStringList projectDates;

     QTableWidget *titleTable;
     QTableWidget *projectsTable;
};

#endif // HPDOWOPTIONSPAGE_H
