// copyright 2019 Variability Associates
#include "VariabilityWizard.h"
#include "HPDOW/HPDOWPrint.h"

HPDOWPrint::HPDOWPrint(QWidget *)
{
   thePrint = 1;
   initializePage();  // because not a page. It is a dialog.
}

void HPDOWPrint::initializePage(){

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

QGroupBox *HPDOWPrint::createFirstGroup()
{
    QPalette* palette = new QPalette();
    palette->setColor(QPalette::Foreground,Qt::blue);

    HPDOPTWhole = new QRadioButton ("Whole Report");
    HPDOPT17 = new QRadioButton ("17x17 Report");
    HPDOPTOW = new QRadioButton ("OW Plot");
    HPDOPTWhole->setPalette(*palette); // to print the whole report
    HPDOPT17->setPalette(*palette);    // to print the 17x17 report
    HPDOPTOW->setPalette(*palette);    // to print the OW plots

    QGroupBox *groupBox = new QGroupBox();

    HPDOPTWhole->setChecked(true);

    QVBoxLayout *vbox = new QVBoxLayout(nullptr);
    vbox->addWidget(HPDOPTWhole);
 //   vbox->addWidget(HPDOPT17);
    vbox->addWidget(HPDOPTOW);

    vbox->addStretch(1);
    groupBox->setLayout(vbox);

    return groupBox;
}

void HPDOWPrint::done(int r)
{
   thePrint = 0;  // set for no print
   if(QDialog::Accepted == r) // ok was pressed
   {
       if (HPDOPTWhole->isChecked())
           thePrint = 1;
       if (HPDOPT17->isChecked())
           thePrint = 3;
       if (HPDOPTOW->isChecked())
           thePrint = 4;

    } else {
       // cancel or close was pressed
       thePrint = 0;
   }
   QDialog::done(r);
   return;
}

void HPDOWPrint::reject(){
   thePrint = 0;  // set for no print
   QDialog::reject();
}
