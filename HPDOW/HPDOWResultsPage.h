// copyright 2020 Variability Associates

#ifndef HPDOWRESULTSPAGE_H
#define HPDOWRESULTSPAGE_H
#include "VariabilityWizard.h"

class HPDOWResults : public QWizardPage
{
    Q_OBJECT

public:
    HPDOWResults( QWidget *parent = nullptr );

    int  nextId() const;
    bool validatePage();
    void initializePage();
    bool getEditWeightState();  // for wizard to test the button
    void printResults( QTextEdit  *MyAnalysisResults );
private:

     QDir currentDir;
     QDir homeDir;

     QString projectName;
     QStringList optProjectNames;

     QString theDataFile;
     int NumberVariables;
     QString VariableNamesFile;
     // Buttons to edit weights, find most robust points, print, view plots, delete project
     void createButtonOptions();
     void fillButtonOptions();
     // Analysis results
     //   Case Summary
     void createCaseSummary();
     void fillCaseSummary();

     //  Most Robust Points
     void findMostRobust();

     void reinitTables();
     // Window panel definitions
     void defineLayout();

     void deleteProject();

     QString getCommon();  // number common points from OWRP

     // Determine the number of design variables from the optimization project
     int getNumberVariables(QStringList optProjectNames);
     // to form text
     void printReport();
     bool theFileExists(QString aProjectName, QString fileName);
     QString getRpt(QString rpt);  // for Rpt1 and Rpt2
     QFont getMonospaceFont();
     bool isFixedPitch(const QFont & font);
     void  printOWresults(QString aProjectName, QTextEdit *AnalysisResults, int NumberVariables, QString rptName);
//     void  printOWresults(QTextEdit *AnalysisResults);
     static bool  comparePts2(const QString &s1, const QString &s2);
     static bool  comparePts3(const QString &s1, const QString &s2);
     static bool  comparePts4(const QString &s1, const QString &s2);
     static bool  comparePts5(const QString &s1, const QString &s2);
     static bool  comparePts6(const QString &s1, const QString &s2);

     QString sortCases (QString aProjectName, QString fileName, int NumberVariables);
     QRadioButton *EditWeightsRadioButton;
     QRadioButton *ChooseLevelsRadioButton;

     QRadioButton *PrintRadioButton;
     QRadioButton *DeleteRadioButton;

     QString theCaseSummaryFile;
     QString theCaseDetailsFile;

     QTextEdit *caseSummaryResults;

     QTableWidget *buttonOptionsTable;

     QTextEdit    *AnalysisResults;
};

#endif // HPDOWRESULTSPAGE_H
