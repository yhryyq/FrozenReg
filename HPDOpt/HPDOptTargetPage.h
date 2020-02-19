// copyright 2019 Variability Associates

#ifndef HPDOPTTARGETPAGE_H
#define HPDOPTTARGETPAGE_H
#include "VariabilityWizard.h"

class HPDOptTargetPage : public QWizardPage
{
    Q_OBJECT

public:
    HPDOptTargetPage ( QWidget *parent = nullptr );

    int  nextId() const;
    bool validatePage();
    void initializePage();
    QString getzTargetString(void){ return zTargetString; }

    QString getZMeanLB(){ return zMeanLB; }
    QString getZMeanUB(){ return zMeanUB; }

    QString getZLow()  { return theZLow; } // target values
    QString getZHigh() { return theZHigh; }

    QString getZLowText() {return lowText;}
    QString getZHighText() {return highText;}

    QString getzMinLB(){ return zMinLB; }
    QString getzMinUB(){ return zMinUB; }

    QString getzMaxLB(){ return zMaxLB; }
    QString getzMaxUB(){ return zMaxUB; }

private slots:
     void ExecuteLowerZSelected( bool );
     void ExecuteUpperZSelected( bool );
     void ExecuteZRangeSelected( bool );
     void ExecuteZMeanRangeSelected( bool );

private:
     QDir currentDir;
     QDir homeDir;

     QString projectType;
     QString projectName;

     QDateTime projectDate;      // date of a project
     QString projectDateString;  // string form of the date
     QString OptToolsName;

     QString lowText;  // the text values that were entered
     QString highText;

     QString theZLow;  // target low value
     QString theZHigh; // target high value

     QString zMeanLB, zMeanUB;
     QString zMinLB,  zMinUB;
     QString zMaxLB,  zMaxUB;

     bool withTarget;
     bool usingTava;
     bool analytical;
     bool withLab;
     bool withInner;

     QString typeNumber;
     QString theRunNumber;
     void resetButtons();
     // run analysis of cases
     void runCaseAnalysis();
     // Information to the user
     void createProjectInfoTable();
     void createInfo();
     void createGridTable();
     void createButtonsTable();

     void fillProjectInfoTable();
     void fillInfoTable();
     void fillGridTable();
     void fillButtonsTable();
     void reinit();
     void refillButtonsTable();
     void refillNoTarget();  // get values from last run
     void clearButtons();
    // void resetButtons();
     void setZMeanBounds();

     void copyFile( QString fileName, QString project, QString aRunNumber );
     void copyOutputs( QString project, QString aRunNumber );

     QString getCCZLow();
     QString getCCZHigh();

     // Window panel definitions
     void defineLayout();

     void writeSingleLineFile( QString fileName, QString theData, QString project );

     // fixed pitch font
     bool  isFixedPitch( const QFont & font );
     QFont getMonospaceFont();

     QString theLevel5AnsFile;
     QString theDataFile;
     int     theTypeNumber;   // type of z target constraint
     QString theTargetType;   // string form of z target constraint type
     QString zTargetString;   // for printout of the target
     QString TAVAProjectName;
     QString theOutFile;
     QString theAnsFile;
     QString theBoundFile;  // target ranges for CC no target
     QString theZRangeFile;   // target range for CC with target
     QString theCompiledTools;
     QString theSavedFile;
     QString theVariablesFile;
     QString theOptionFile;

     QTableWidget *projectInfoTable;
     QTextEdit    *targetInfo;
     QTableWidget *targetGridTable;
     QTableWidget *buttonsTable;

     QRadioButton *LowerZBoundRadioButton;
     QRadioButton *UpperZBoundRadioButton;
     QRadioButton *ZRangeRadioButton;
     QRadioButton *ZMeanRangeRadioButton;
};

#endif // HPDOPTTARGETPAGE_H
