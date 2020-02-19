// copyright 2019 Variability Associates

#ifndef HPDVACPKRESULTSPAGE_H
#define HPDVACPKRESULTSPAGE_H
#include "VariabilityWizard.h"

class HPDVACpkResultsPage : public QWizardPage
{
    Q_OBJECT

public:
    HPDVACpkResultsPage (QWidget *parent = nullptr);

    int  nextId() const;
    bool validatePage();
    void initializePage();

private:
     QDir currentDir;
     QDir homeDir;

     QString projectType;
     QString projectName;
     QString currentRun;

     QString VAtoolsName;
     QString typeNumber;

     QString FailureZStringFile;  // string for constraint
     QString theLinzAnsFile;

     // Information to the user
     void createProjectInfoTable();

     void createAnalysisResults();

     void createButtonsTable();

     void fillProjectInfoTable();

     void fillAnalysisResults();

     void fillButtonsTable();

     void defineLayout();

     void displayResults();
     void clearFailureRate();

     QString theCpkFile;

     QRadioButton *ComputeFailureRateButton;

     // Window panel definitions
     QTableWidget *projectInfoTable;
     QTableWidget *buttonOptionsTable;
     QTextEdit *AnalysisResults;
};

#endif // HPDVACPKRESULTSPAGE_H
