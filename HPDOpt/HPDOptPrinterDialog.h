// copyright 2019 Variability Associates

#ifndef HPDOPTPRINTERDIALOG_H
#define HPDOPTPRINTERDIALOG_H

#include "VariabilityWizard.h"
class HPDOptPrinterDialog : public QDialog
{
    Q_OBJECT

public:
    HPDOptPrinterDialog( QWidget *parent = nullptr );
    QString myMode;
    int getPrintState(){ return printState; }

private slots:
    void done(int);
    void accept();
    void reject();

private:
    QDir homeDir;
    QDialogButtonBox * buttonBox;    // for the Ok button
    int  printState;   // which report to print
    QRadioButton *CoverPageButton;
    QRadioButton *FullReportButton;
    QRadioButton *AnalysisReportButton;
    QRadioButton *SeventeenReportButton;
    QRadioButton *OWPlotButton;
    QRadioButton *zPlotButton;

    QPrinter *thePrinter;
};

#endif // HPDOPTPRINTERDIALOG_H
