// copyright 2019 Variability Associates

#ifndef HPDVAENTERCPKPAGE_H
#define HPDVAENTERCPKPAGE_H
#include "VariabilityWizard.h"

class HPDVAEnterCpkPage : public QWizardPage
{
    Q_OBJECT

public:
    HPDVAEnterCpkPage (QWidget *parent = nullptr);
    int  nextId() const;
    bool validatePage();
    void initializePage();

private slots:
    void changeNumberCpks(int);
    void changeCpk(QTableWidgetItem*);

private:
     QDir currentDir;
     QDir homeDir;

     QString theCompiledTools;
     QString projectType;
     QString projectName;
     QString currentRun;
     QString VAtoolsName;
     QString typeNumber;
     QString theCpksExeFile;
     QString theCpksResultFile;

     // Information to the user
     void createProjectInfoTable();
     void createInfoText();
     void createCpksTable();

     void fillProjectInfoTable();
     void fillInfoText();
     void fillCpksTable();

     bool outputCpksFile();

     void defineLayout();

     void runAnalysis();

     void createNumberCpksSpinBox();

     void addOneToCpksTable();
     void deleteCpks(int numberToDelete);
     void refillCpksTable();

     void copyFile(QString fileName, QString project, QString theRunNumber);

     QString theCpksFile;  // file will contain thelines with Cpks delimited by new lines
     QStringList theCpks;  // a list with the Cpkss

     int NumberCpks;       // current number Cpks
                           // set by the spin box
     int MaxNumberCpks;    // for now == 10

     // Window panel definitions
     QTableWidget *projectInfoTable;
     QTextEdit *infoText;
     QTableWidget *cpksTable;
     QSpinBox *NumberCpksSpinBox;
};

#endif // HPDVAENTERCPKPAGE_H
