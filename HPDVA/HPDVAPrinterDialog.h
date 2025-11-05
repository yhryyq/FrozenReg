// copyright 2019 Variability Associates
#ifndef HPDVAPRINTERDIALOG_H
#define HPDVAPRINTERDIALOG_H
#include "VariabilityWizard.h"
class HPDVAPrinterDialog : public QDialog
{
    Q_OBJECT

public:
    HPDVAPrinterDialog(QWidget *parent = nullptr, QString mode = "NotHigh", bool fileSelected = false, QPrinter* aPrinter = nullptr);
    QString myMode;
    void printCoverReport();
    void printCAReport();  // handles the printer for the
                           // contribution analysis report
    void printSensitResultsReport();
    void printResultWithPlotsReport();
    void printLinzResultsReport();
    void printLinearResultsReport();
    void printTavaInputs(QString aProject);  // prints the RV's and statements

private slots:
    void done(int);
    void accept();
    void reject();

private:
    QDir homeDir;
    QString projectName;
    QString aprintName;  //parameter from dialog initially
    QPrinter *savedPrinter;
    QString theCurrentRun;
    QDialogButtonBox * buttonBox;    // for the Ok button
    bool mySelect;    // true if print to file selected
    QString fileDir;  // directory  under HPDReports to write files for print to file
    bool dataIsValid();
    QRadioButton * FullReportButton;
    QRadioButton * CoverReportButton;
    QRadioButton * CAButton;
    QRadioButton * ResultsButton;
    QRadioButton * OnePageButton;
    QRadioButton * TwoPagesButton;
    QRadioButton * ThreePagesButton;
  //  QRadioButton * SensitResultsButton;

    QString zType;
    QStringList RV, PerCentContribution, Sensitivity;
    QString   zMin, zMax, zSpread;
    QString   zMean, zSigma, z3rdMom, z4thMom;

    QPrinter *thePrinter;
    QLabel   *ResultsLabel;

    void createDensityPlotArea();
    void createCumPlotArea();
    void displayDensity(QString denLocation);
    void displayCum(QString cumLocation);
    void printHCResult();
    QString printToDate();  // for cover page html
    QString printFailureRate();  // cover page for failure rate
    void printFRate(QPrinter * thePrinter);

    QString getSensitComment();

     QString LinearNote();
     QString LinearCalculated();
     QString LinzNote();
     QString LinzCalculated();
     QString readMMTOptionFile();
     QString getLinzConstraint();
     QString getLinzFailure();
     QString getScrFile(QString aProject, QString aRun);
     QString densityNote( QString note );
     QString histNote( QString note );
     QString pearNote( QString note );
     QString printOrig();
     void    printOrigCAReport();
     //     void printLinearResultsReport();
     QString getLinearConstraint();
     QString getLinearFailure();

     bool allNormal;  // for Linz
     QString theMMTOption; // for MMT
     // Label for the density plot
     QLabel *denImage;
     // Label for the cumulative plot
     QLabel *cumImage;

     QString getLinearResultLines(); // take results at start of R000.ans
     QString getConstraints(QString aProject, QString aRun); // string from R000.tp3.run#
     QString getLinzResultLines(); // take results at start of R000.ans
     QString getResults(QString aProject, QString aRun);  // string from R000.ans.run#
     QString getCpkResults(QString aProject, QString aRun);  // string from LinCpk.res.run#
     void unixPrint( QString aPrinterName, QString aFileName ); // for lp of a pdf file
     QString printCA();     // generates print string for contribution anal.
                            // when there are non-unique distributions
     int  executeCommand (QString aCommand, QString project);


     QString printSensit();   // generates print string from sensit results
 //    void printTavaInputs();  // prints the RV's and statements
     void printResultWithDensityReport();
 //    void printResultWithPlotsReport();
     void printBoth();       // prints outden and outcum
     void printDensity();    // prints outden.ps or outden.jpeg
     void printCum();        // prints outcum.ps or outcum.jpeg
     void printHighCover();  // Sensit then Tava with high contributors cover page
     void printHPDVACover();  // Tava, Sensit, MMT, Linz
     void printTavaCover();  // Tava cover page
     void printSensitCAReport();
     // fixed pitch font
     bool  isFixedPitch(const QFont & font);
     QFont getMonospaceFont();
     void createTitleTable();
     void fillTitleTable();
     void createTAVATitleTable();
     void createMMTTitleTable();
     void createHCTitleTable();
     void fillTAVATitleTable();
     void fillMMTTitleTable();

     void fillHCTitleTable();
     void fillHCInfoTable();

    QString readMMTSamples();
    QString readVariables();
    QString nameOfSavedFile();
    void createInfoTable();
    void createHCInfoTable();
    void fillInfoTable();

    void createTAVAInfoTable();
    void fillTAVAInfoTable();
    void createMMTInfoTable();
    void fillMMTInfoTable();

    void createParentTable();
    void fillParentTable();

    void createImageTable();
    void fillImageTable();

    void createPrintTable();
    void fillPrintTable();
//    void printCoverReport();
    void printHCResultsReport();

    void printResultsReport();
    QString getStatements(QString aProject, QString aRun);
    QString getRVs(QString aProject, QString aRun);
    QString getFuncs(QString aProject, QString aRun); //type 5 definitions

    QString nameOfSavedFile(QString projectName);
    void inputResults(QString aProject);
    QString getThirdLine(QString results);  // for title table in high contributors
    QString getFifthLine(QString results); // for title table in high contributors
    QString getContribution(QString results);  // for title table in high contributors
    QString getzMin(QString results);
    QString getzMax(QString results);
    QString getzSpread(QString results);
    QString projectType;
    int numberVariables;
    QString thePrinterName;
    QTableWidget *titleTable;
    QTableWidget *printTable;
    QTableWidget *parentTable;
    QTableWidget *imageTable;
    QTableWidget *infoTable;

};
#endif // HPDVAPRINTERDIALOG_H
