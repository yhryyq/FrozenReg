// copyright 2019 Variability Associates
#ifndef FRATEDIALOG_H
#define FRATEDIALOG_H
#include "VariabilityWizard.h"

class HPDVAFRateDialog : public QDialog
{
    Q_OBJECT
public:
    HPDVAFRateDialog( QWidget *parent = nullptr );
private:
    QLabel           * imageDiagram;  // for the image
    QDialogButtonBox * buttonBox;    // for the Ok button
};
#endif // FRATEDIALOG_H
