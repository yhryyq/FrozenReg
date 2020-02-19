// copyright 2018 Variability Associates
#include "VariabilityWizard.h"
#include "HPDOpt/HPDOptPrint.h"

HPDOptPrint::HPDOptPrint(QWidget *)
{
   thePrint = 1;
   initializePage();  // because not a page.
}

void HPDOptPrint::initializePage(){

     QVBoxLayout *vbox1 = new QVBoxLayout(this);

     buttonBox = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);

     firstGroup = createFirstGroup();

     vbox1->addWidget(firstGroup, 0, Qt::AlignLeft);

     vbox1->addWidget(buttonBox, 0, Qt::AlignRight);
     setLayout(vbox1);
     thePrint = 1;  // default whole printout

     connect(buttonBox, SIGNAL(accepted()), this, SLOT(accept()));
     connect(buttonBox, SIGNAL(rejected()), this, SLOT(reject()));
}

QGroupBox *HPDOptPrint::createFirstGroup()
{
    QPalette* palette = new QPalette();
    palette->setColor(QPalette::Foreground,Qt::blue);

    HPDOPTWhole = new QRadioButton ("Whole Report");
    HPDOPTAnalysis = new QRadioButton ("Analysis Report");
    HPDOPT17 = new QRadioButton ("17x17 Report");
    HPDOPTOW = new QRadioButton ("OW Plot");
    HPDOPTz = new QRadioButton ("z Plot");

    HPDOPTWhole->setPalette(*palette); // to print the whole report
    HPDOPTAnalysis->setPalette(*palette); // to print the analysis report
    HPDOPT17->setPalette(*palette);    // to print the 17x17 report
    HPDOPTOW->setPalette(*palette);    // to print the OW plot
    HPDOPTz->setPalette(*palette);    // to print the z plot

    QGroupBox *groupBox = new QGroupBox();

    HPDOPTWhole->setChecked(true);

    QVBoxLayout *vbox = new QVBoxLayout(0);
    vbox->addWidget(HPDOPTWhole);
    vbox->addWidget(HPDOPTAnalysis);
    vbox->addWidget(HPDOPT17);
    vbox->addWidget(HPDOPTOW);
    vbox->addWidget(HPDOPTz);

    vbox->addStretch(1);
    groupBox->setLayout(vbox);

    return groupBox;
}

void HPDOptPrint::done(int r)
{
   thePrint = 0;  // set for no print
   if(QDialog::Accepted == r) // ok was pressed
   {
       if (HPDOPTWhole->isChecked())
           thePrint = 1;
       if (HPDOPTAnalysis->isChecked())
           thePrint = 2;
       if (HPDOPT17->isChecked())
           thePrint = 3;
       if (HPDOPTOW->isChecked())
           thePrint = 4;
       if (HPDOPTz->isChecked())
           thePrint = 5;

    } else {
       // cancel or close was pressed
       thePrint = 0;
   }
   QDialog::done(r);
   return;
}

void HPDOptPrint::reject(){
   thePrint = 0;  // set for no print

   QDialog::reject();

}
