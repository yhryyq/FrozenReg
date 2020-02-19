// copyright 2018 Variability Associates

#include "VariabilityWizard.h"
#include "HPDOpt/HPDOptPrinterDialog.h"
#include "HPDOpt/HPDOptPlot.h"
#include "HPDOpt/HPDOptPlotSetup.h"
#include "HPDOpt/HPDOptResultsPage.h"
#include "HPDOpt/HPDOptCases.h"
#include "HPDOpt/HPDOptToolsPage.h"
#include "HPDOpt/HPDOptZMeanResults.h"

#include <QDialog>
#include <QScrollBar>
#include <QPrinter> //Paint device that paints on a printer
#include <QPrinterInfo> //Gives access to information about existing printers

extern HPDOptResultsPage    *HPDOptResultsPagePtr;
extern HPDOptToolsPage      *HPDOptToolsPagePtr;
extern HPDOptCases          *HPDOptCasesPtr;
extern HPDOptPlotSetup      *HPDOptPlotSetupPtr;
extern HPDOptPlot           *HPDOptPlotPtr;
extern HPDOptZMeanResults   *HPDOptZMeanResultsPtr;

HPDOptPrinterDialog::HPDOptPrinterDialog(QWidget *)
{
    FullReportButton      = new QRadioButton("Whole Report");
    CoverPageButton       = new QRadioButton("Cover Page");
    AnalysisReportButton  = new QRadioButton("Analysis Report");
    SeventeenReportButton = new QRadioButton("17 x 17 Report");
    OWPlotButton          = new QRadioButton("OW Plot(s)");
    zPlotButton           = new QRadioButton("z Plot");

    QGridLayout *layout = new QGridLayout;

    buttonBox = new QDialogButtonBox(QDialogButtonBox::Cancel | QDialogButtonBox::Ok);
    connect(buttonBox, SIGNAL(accepted()), this, SLOT(accept()));
    connect(buttonBox, SIGNAL(rejected()), this, SLOT(reject()));

    // always have FullReportButton
    layout->addWidget(FullReportButton,0,0, Qt::AlignLeft);
    layout->addWidget(CoverPageButton,1,0, Qt::AlignLeft);

    layout->addWidget(AnalysisReportButton,2,0, Qt::AlignLeft);
    layout->addWidget(SeventeenReportButton,3,0, Qt::AlignLeft);
    layout->addWidget(OWPlotButton,4,0, Qt::AlignLeft);
    layout->addWidget(zPlotButton,5,0, Qt::AlignLeft);

    FullReportButton->setChecked(true); // default so something printed
    printState = 1;
    layout->addWidget(buttonBox,7,3,1,1,Qt::AlignLeft);  // ok in row 7
    setLayout(layout);
}

void HPDOptPrinterDialog::accept(){

    done(QDialog::Accepted);
}

void HPDOptPrinterDialog::reject(){

    QDialog::done(QDialog::Rejected);

}

void HPDOptPrinterDialog::done( int r ) {
    if( QDialog::Accepted == r ) {// ok was pressed
        if ( CoverPageButton->isChecked() ) {
            printState = 7;
        }
        if ( AnalysisReportButton->isChecked() ) {
            printState = 2;
        }
        if ( SeventeenReportButton->isChecked() ){
             printState = 3;         
        }
        if ( OWPlotButton->isChecked() ){
                printState = 4;
        }
         if ( zPlotButton->isChecked() ){
                printState = 5;
         }
         if ( FullReportButton->isChecked() ){
                printState = 1;
           }
         QDialog::done(QDialog::Accepted);
         return;
     } else {
          return;  // just return for now

     }
 }

