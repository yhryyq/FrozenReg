// copyright 2019 Variability Associates

#ifndef HPDOPTPRINT_H
#define HPDOPTPRINT_H

#include "VariabilityWizard.h"

class HPDOptPrint : public QDialog
{
    Q_OBJECT

public:
    HPDOptPrint(QWidget *parent = nullptr);

    void initializePage();
    int  getPrintState(){return thePrint;}

 private slots:
    void done(int);
    void reject();

private:
    int thePrint;  // 1..5  1 for Whole .. 5 z plot
    QString projectName;
    QDialogButtonBox * buttonBox;    // for the Ok button and the cancel button
    QGroupBox *firstGroup;
    QGroupBox *createFirstGroup();

    void createPrintArea();
    bool myPrintDialog();  // standard dialog
    bool defaultPrintDialog();  // options to print dialog
    void unixPrint(QString aPrinterName, QString printerOptions, QString aName);
    void PrintToFileSelected();

    QRadioButton *HPDOPTWhole; // to print the whole report
    QRadioButton *HPDOPTAnalysis;  // to print the analysis report
    QRadioButton *HPDOPT17;   // to print the 17x17 report
    QRadioButton *HPDOPTOW;   // to print the OW plot
    QRadioButton *HPDOPTz;   // to print the z plot
};

#endif // HPDOPTPRINT_H
