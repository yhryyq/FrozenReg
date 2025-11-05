// copyright 2019 Variability Associates

#ifndef HPDVAPLOTSPAGE_H
#define HPDVAPLOTSPAGE_H
#include "VariabilityWizard.h"

class HPDVAPlotsPage : public QWizardPage
{
    Q_OBJECT

public:
   HPDVAPlotsPage(QWidget *parent = nullptr);

   int nextId() const;
   void initializePage();
   bool validatePage();

private:

     bool oldState;
     bool executeTava;  // button
     bool highContribState;
     QString theHighContribFile;
     QDir currentDir;
     QDir homeDir;
     QString currentProjectName;
     QString currentNumberRuns;
     QString theVariablesFile;
     QString theRunFile;
     QString theSavedFile;
     QString thePearsonFile;

     QString VAtoolsName;
     QString projectName;

     QString theRunNumber;
     int theReturnPage;
     QString  projectType;
     QString doubleName;  // for Sensit followed by TAVA

     // Information to the user
     void createProjectInfoTable();
     void fillProjectInfoTable();

     // Plot results
     QString getVariableNames();
     void createPlotsArea();
     void displayPlots();
     void copyFile(QString fileName);
     bool saveFile(const QString &fileName);
     bool testAndSave(QString nameToTest, QString aDir, QString projectFile, QString nameToSave, QString warnMsg);
     void readRunNumber();
     void writeSavedFile(QString fileName);
     void defineLayout();

     QString theCumPlotFile;
     QString theDenPlotFile;
     QString theAdjustedDenFile;
     QString theHistogramFile;
     QString theDenFile;

     QLabel *anImage;
     QLabel *anotherImage;

     QStringList projectNames;
     QStringList projectRuns;

     QTableWidget *projectInfoTable;
     QTableWidget *plotsTable;

     QTableWidgetItem *denFileName;
     QTableWidgetItem *someSpace;
     QTableWidgetItem *anotherLabel;
     QTableWidgetItem *copyInfo1;
     QTableWidgetItem *copyInfo2;
};

#endif // HPDVAPLOTSPAGE_H
