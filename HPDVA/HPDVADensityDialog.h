// copyright 2019 Variability Associates

#ifndef HPDVADENSITYDIALOG_H
#define HPDVADENSITYDIALOG_H

#include "VariabilityWizard.h"

class HPDVADensityDialog : public QDialog
{
    Q_OBJECT

public:
    HPDVADensityDialog( QWidget *parent = nullptr );

 private slots:
    void customSelected( bool );
    void weibullSelected( bool );
    void nameXSelected( bool );
    void logNormalSelected( bool );
    void done(int);
    void accept ();
    void OKSelected( bool );
private:
    QDir         homeDir;
    QString      projectName;
    QLabel      *directions;
    QLabel      *moreDirections;
    QGridLayout *layout;
    QGroupBox   *groupParmsBox;
    QGroupBox   *groupParmValuesBox;
    QVBoxLayout *parmsBox;
    QVBoxLayout *parmValuesBox;
    QDialogButtonBox * buttonBox;
    QDialogButtonBox * okBox;
    QLabel *aParm;
    QLabel *bParm;
    QLabel *cParm;
    QLabel *aBlank;
    QLabel *bBlank;
    QLabel *aParmValue;
    QLabel *bParmValue;
    QLabel *cParmValue;
    QLineEdit *aLineEdit;
    QLineEdit *bLineEdit;
    QLineEdit *cLineEdit;
    QPushButton *anOKButton;

    bool customBool;
    bool weibullBool;
    bool nameXBool;
    bool logNormBool;

    void createParmLabels();
    void createParmValues();
    void setParameters( int aNum );

    bool checkEntry();    // checks user input
                          // currently that they are legal nos.
    bool dataIsValid();   // executes when OK button clicked
    void generateFden();  // generates Fortran code

    void createButtons();
    void clearParmLabels();
    void defineLayout();

    QStringList theFdenNames;
};

#endif // HPDVADENSITYDIALOG_H
