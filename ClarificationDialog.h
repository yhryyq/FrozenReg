// copyright 2019 Variability Associates

#ifndef CLARIFICATIONDIALOG_H
#define CLARIFICATIONDIALOG_H
#include "VariabilityWizard.h"

class ClarificationDialog : public QDialog
{
    Q_OBJECT
public:
    ClarificationDialog(QWidget *parent = nullptr);
private:
    QLabel           *imageDiagram;  // for the image
    QDialogButtonBox * buttonBox;    // for the Ok button
};
#endif // CLARIFICATIONDIALOG_H
