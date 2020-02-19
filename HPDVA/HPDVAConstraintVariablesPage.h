// copyright 2019 Variability Associates

#ifndef HPDVACONSTRAINTVARIABLESPAGE_H
#define HPDVACONSTRAINTVARIABLESPAGE_H
#include "VariabilityWizard.h"

class HPDVAConstraintVariablesPage : public QWizardPage
{
    Q_OBJECT

public:
    HPDVAConstraintVariablesPage(QWidget *parent = 0);

    QString     getCurrentVariableName() { return CurrentVariableName; }
    int         getNumberConstraints() { return NumberConstraints; }
    QStringList getVariableComplete() { return VariableComplete; }
    QStringList getConstraintNames() { return theConstraintNames; }
    QStringList getConstraintOps() { return  theConstraintOps; }
    QStringList getConstraintLowerValues() { return  theConstraintLowerValues; }
    QStringList getConstraintUpperValues() { return  theConstraintUpperValues; }

    int nextId() const;
    void initializePage();
    bool validatePage();

private slots:
    void changeNumberConstraints( int );
    void changeConstraint( QTableWidgetItem* );
private:

    bool outputsPageNext;
    bool constraintsPageNext;
    bool randomVariablesPageNext;

    void createSpinBox();

    void createProjectInfoTable();
    void fillProjectInfoTable();

    void createConstraintsTable();
    void fillConstraintsTable();
    void displayOldConstraints();
    void displayMasterConstraints();

    void createWindowTitleTable();
    void fillWindowTitleTable();

    bool outputVariables();
    bool FRate2Check();
    bool valid(QString aValue);
    void defineLayout();
    void resetButtons();

    void deleteConstraints( int numberToDelete );

    QSpinBox *NumberConstraintsSpinBox;

    QTableWidget *projectInfoTable;

    QTableWidget *windowTitleTable;

    QTableWidget *constraintsTable;

    QString  projectType;
    int NumberConstraints;
    QDir  homeDir;
    QString projectName;

    QStringList theConstraintNames;

    QStringList theConstraintOps;

    QStringList theConstraintLowerValues;  // in rows 0, 2, ...
    QStringList theConstraintUpperValues;  // in rows 1, 3, ...

    QStringList VariableComplete;

    QString CurrentVariableName;
    void setCurrentVariable( const QString aCurrentVariableVariableName );

    QString theVariableFile;  // name of the file that contains the top level
                              // random variable names, their type and parameters

    QString yetAnotherVariableFile; // name of the file that contains the top
                                    // level information without commas
    QString anotherVariableFile;
    int MaxNumberConstraints;
    QString tableValue;             // intitial value for constraint value
};

#endif // HPDVACONSTRAINTVARIABLESPAGE_H
