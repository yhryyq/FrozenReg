// copyright 2019 Variability Associates

#include "VariabilityWizard.h"
#include "HPDVAFRateDialog.h"

HPDVAFRateDialog::HPDVAFRateDialog( QWidget * ) {
    QString path;
    imageDiagram = new QLabel;
    path = QCoreApplication::applicationDirPath() + "/images/HPDGuiSat4.jpg";
    imageDiagram->setPixmap( QPixmap( path ) );
    imageDiagram->resize( 800,600 );

    QGridLayout *layout = new QGridLayout;
    buttonBox = new QDialogButtonBox( QDialogButtonBox::Ok );
    connect( buttonBox, SIGNAL( accepted() ), this, SLOT( accept() ));

    layout->addWidget( imageDiagram, 0, 0, Qt::AlignCenter );
    layout->addWidget( buttonBox, 1, 0 );
    setLayout( layout );
}
