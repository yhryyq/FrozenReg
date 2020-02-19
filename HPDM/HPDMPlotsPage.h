// copyright 2019 Variability Associates
#ifndef HPDMPLOTSPAGE_H
#define HPDMPLOTSPAGE_H

#include "VariabilityWizard.h"
#include <QPrinter>
class HPDMPlotsPage : public QWizardPage
{
    Q_OBJECT
public:
   HPDMPlotsPage(QWidget *parent = nullptr);

    int nextId() const;
    void initializePage();
    bool validatePage();
private slots:
    void printSelected(int);
    void generatedName( int , int );
private:
     QString densityFiles;
     QDir currentDir;
     QDir homeDir;
     QDir projectDir;
     QDir datDir;
     QDir denDir;
     int theChoice;
     QString theSavedDenFile;
     QString theSavedDatFile;
     QString numbersFile;
     QString DenName;
     bool    filesOK;
     QString MtoolsName;
     QString projectName;

     // Information to the user
     void createProjectInfoTable();
     void fillProjectInfoTable();

     // Plot results
     void createPlotsArea();
     void displayPlots();
     void copyFile(QString fileName);
     bool saveDenFile(const QString &fileName);
     bool saveDatFile(const QString &fileName);
     // print header page
     void printHeader(QPrinter * thePrinter);
     void prepareHeader();
     QString printToDate();
     void defineLayout();
     // print graphs
     void printBoth(QPrinter* thePrinter);
     void printDensity(QPrinter* thePrinter);
     void printCum(QPrinter* thePrinter);
     void unixPrint(QString aPrinterName, QString aName);

     bool checkFile(); // to test if file already exists
     void generateFiles();  // generates txt and den files
     void generateFormulaFile();
     void getZMinMax();  // read zmin and zmax from the den file
     QStringList getNumbers();  // and return all the numbers;
     void getOldChoice();
     void getOldDenName();
     void getOldDatName();
     void getOldFormula();
     void writeSingleLineFile(QString fileName, QString theData, QString project);

     QString theCumPlotFile;
     QString theDenPlotFile;
     QString theAdustedDenFile;
     QString theDenFile;
     QString theDatFile;
     QString DatafileName;
     QString DatafilePrefix;
     QString choiceFile;
     QString denNameFile;
     QString datNameFile;

     QString formula;
     QString coeffs;

     QString zMin;
     QString zMax;

     QString testDenFileName;
     QString testDatFileName;
     QString testTxtFileName;

     QLabel *anImage;
     QLabel *anotherImage;

     QTableWidget *projectInfoTable;
     QTableWidget *plotsTable;

     QTableWidgetItem *denFileName;
     QTableWidgetItem *someSpace;
     QTableWidgetItem *anotherLabel;
     QTableWidgetItem *copyInfo1;
     QTableWidgetItem *copyInfo2;
     QTextEdit *theHeader;
};

#endif // HPDMPLOTSPAGE_H
