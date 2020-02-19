// copyright 2017 Variability Associates
#ifndef HPDOWPRINT_H
#define HPDOWPRINT_H

#include "VariabilityWizard.h"

class HPDOWPrint : public QDialog
{
    Q_OBJECT

public:
    HPDOWPrint(QWidget *parent = 0);

    void initializePage();
    int  getPrintState(){return thePrint;}

 private slots:
    void done(int);
    void reject();

private:
    int thePrint;  // 1..4  1 for Whole .. 4 OW plots
    QString projectName;
    QDialogButtonBox * buttonBox;    // for the Ok button and the cancel button
    QGroupBox *firstGroup;

    QGroupBox *createFirstGroup();
    QRadioButton *HPDOPTWhole; // to print the whole report
    QRadioButton *HPDOPT17;   // to print the 17x17 report
    QRadioButton *HPDOPTOW;   // to print the OW plot and the z plot
 //   QRadioButton *HPDOPTz;   // to print the z plot
};

#endif // HPDOWPRINT_H

