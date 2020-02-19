// copyright 2019 Variability Associates

#include "VariabilityWizard.h"
#include "ClarificationDialog.h"

ClarificationDialog::ClarificationDialog(QWidget *)
{
    imageDiagram = new QLabel;
    imageDiagram->setPixmap( QPixmap(":/images/GUI_B4.jpg"));
    imageDiagram->adjustSize();

    QGridLayout *layout = new QGridLayout;
    buttonBox = new QDialogButtonBox(QDialogButtonBox::Ok);
    connect(buttonBox, SIGNAL(accepted()), this, SLOT(accept()));

    layout->addWidget(imageDiagram,0,0, Qt::AlignCenter);
    layout->addWidget(buttonBox,1,0);
    setLayout(layout);
}




