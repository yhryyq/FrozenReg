// copyright 2019 Variability Associates

#ifndef HPDOPTRESULTSPAGE_H
#define HPDOPTRESULTSPAGE_H

#include "VariabilityWizard.h"

class HPDOptResultsPage : public QWizardPage
{
    Q_OBJECT

public:
    HPDOptResultsPage( QWidget *parent = nullptr );

    int  nextId() const;
    bool validatePage();
    void initializePage();

private:

     QDir currentDir;
     QDir homeDir;

     QString projectName;
     QString TAVAProjectName;
     QString typeNumber;
     QString theTwoFile;
     // Information to the user
     void createProjectInfoTable();
     void fillProjectInfoTable();
     void resetButtons();
     // Analysis results

     //   5 level info
     void create5LevelTable();
     void fill5LevelTable();

     // Window panel definitions
     void defineLayout();

     // fixed pitch font
     bool  isFixedPitch(const QFont & font);
     QFont getMonospaceFont();

     QString theLevel5AnsFile;
     QString aLevelAnsFile;
     QString aLevel5AnsFile;
     QString theLevel5Ans;
     QString OptToolsName;
     QString getDisplayNames();
     QTableWidget *projectInfoTable;
     QTableWidget *fiveLevelResults;
     QTableWidget *LevelResults;
};

#endif // HPDOPTRESULTSPAGE_H
