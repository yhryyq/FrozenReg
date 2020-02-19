// copyright 2019 Variability Associates

#ifndef HPDVADENSITYVARIABLEPAGE_H
#define HPDVADENSITYVARIABLEPAGE_H

#include "VariabilityWizard.h"

class HPDVADensityVariablePage : public QWizardPage
{
    Q_OBJECT

public:
    HPDVADensityVariablePage(QWidget *parent = nullptr);
    void initializePage();
    int nextId() const;
    bool validatePage();

private:
    void createFortanCode();
    bool fortranErrorMsg(); // displays syntax error
    void generateFden();    // generates the function fden(x)
                            // for the variable
    void createProjectInfoTable();
    void fillProjectInfoTable();

    void createWindowTitleTable();
    void fillWindowTitleTable();

    void createExampleTable();
    void fillExampleTable();
    void fillCodeField();  // puts the Fortran code from past or new project
    int compileFden();     // checks syntax error in the generated Fortran file

    void generateFdenHeading();  // generate an .f file with the min max info

    void defineLayout();

    QDir    homeDir;
    QString projectName;
    QString projectType;

    QLabel *infoLabel;
    QLineEdit *nameProject;
    QString theVariableName;
    int     currentVariableIndex;
    QStringList fdenVariables;
    QStringList fdenMins;
    QStringList fdenMaxs;
    QTableWidget *windowTitleTable;
    QTableWidget *exampleTable;
    QTextEdit *FortranCodeInfo;
    QTableWidget *typesTable;
    QTableWidget *projectInfoTable;
};

#endif // HPDVADENSITYVARIABLEPAGE_H
