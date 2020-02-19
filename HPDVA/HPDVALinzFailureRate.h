// copyright 2019 Variability Associates

#ifndef HPDVALINZFAILURERATE_H
#define HPDVALINZFAILURERATE_H

#include "VariabilityWizard.h"

class HPDVALinzFailureRatePage : public QWizardPage
{
    Q_OBJECT

public:
    HPDVALinzFailureRatePage ( QWidget *parent = nullptr );

    int  nextId() const;
    bool validatePage();
    void initializePage();
    QString getzConstraintString(void){ return zString; }

    QString getZLow()  { return theZLow; } // constraint values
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
     void ExecuteZAndRangeSelected( bool );

private:
     QDir currentDir;
     QDir homeDir;

     QString projectType;
     QString projectName;

     QDateTime projectDate;      // date of a project
     QString projectDateString;  // string form of the date

     QString VAtoolsName;

     QString lowText;  // the text values that were entered
     QString highText;

     QString theZLow;  // target low value
     QString theZHigh; // target high value

     QString zMeanLB, zMeanUB;
     QString zMinLB,  zMinUB;
     QString zMaxLB,  zMaxUB;

     QString typeNumber;

     QStringList FilesToCopy;
     void runFailureAnalysis();

     // Information to the user
     void setCellsNoFlags();  // cells in ButtonTable with no user interaction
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
     void copyFile(QString fileName, QString project);
     void copyFiles(QString project);

     void  displayResult();

     // Window panel definitions
     void defineLayout();

     void writeSingleLineFile(QString fileName, QString theData, QString project);

     // fixed pitch font
     bool  isFixedPitch(const QFont & font);
     QFont getMonospaceFont();

     int     theTypeNumber;   // type of z  constraint

     QString zString;   // for printout of the constraint

     QString theOutFile;
     QString theLinzAnsFile;

     QString theCompiledTools;

     QString theSavedFile;

     QString theVariablesFile;

     QString FailureOptionFile;
     QString FailureLowFile;
     QString FailureHighFile;
     QString FailureZStringFile;

     QString theLinearCpkFile;
     QString theLinearAnsFile;

     QTableWidget *projectInfoTable;
     QTextEdit    *constraintInfo;
     QTableWidget *constraintGridTable;
     QTableWidget *buttonsTable;

     QRadioButton *LowerZBoundRadioButton;
     QRadioButton *UpperZBoundRadioButton;
     QRadioButton *ZRangeRadioButton;
     QRadioButton *ZAndRangeRadioButton;
};

#endif // HPDVALINZFAILURERATE_H
