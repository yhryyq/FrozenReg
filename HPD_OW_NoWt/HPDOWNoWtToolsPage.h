// copyright 2018 Variability Associates

#ifndef HPDOWNOWTTOOLSPage_H
#define HPDOWNOWTTOOLSPage_H

#include "VariabilityWizard.h"

class HPDOWNoWtToolsPage : public QWizardPage
{
    Q_OBJECT
public:
    HPDOWNoWtToolsPage(QWidget *parent = 0);

    QString getOWToolsName(){return OWToolsName;}
    QString getOWProjectName() {return OWProjectName;}

//    void writeSingleLineFile(QString fileName, QString theData, QString project);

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
    void oldProjectSelected(bool);
    void newProjectSelected(bool);

private:
     QVBoxLayout *layout ;
     QModelIndex theIndex;
     QString OWToolsName;
     QString OWProjectName;

     // Information to the user
     void createTitleTable();
     void fillTitleTable();

     // Table to choose old or new project
     void createProjectsTable();
     void fillProjectsTable();
     // define the project name
     void fillProjectNameTable();
     void createFirstGroup();  // has the project name
     bool createProjectDirectory();  // makes a new directory with
                                     // the project name for a new project
     void defineLayout();

     QLabel    *infoLabel;
     QLineEdit *nameProject;  // allows edit of project name

     QRadioButton *OldProjectRadioButton;
     QRadioButton *NewProjectRadioButton;

     QGroupBox* firstGroup;  // for new and old project

     QString OWToolName;  // used for the window title

     QTableWidget *titleTable;  // for display of the window title
     QTableWidget *projectsTable;   // for display of the project name
     ProjectState theProjectState;  // tracks old or new project state
                                    // for other windows
};
#endif // HPDOWNOWTTOOLSPage_H
