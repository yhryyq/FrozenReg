// copyright 2018 Variability Associates
#ifndef HPDVAVARIABLEDIALOG_H
#define HPDVAVARIABLEDIALOG_H
#include "VariabilityWizard.h"
class HPDVAVariableDialog : public QDialog
{
    Q_OBJECT

public:
    HPDVAVariableDialog(QWidget *parent = 0);

private slots:
    void done(int);

private:
    QDir homeDir;
    QLabel   *directions;
    QLabel   *moreDirections;
    QCheckBox *variableCheck;
    QDialogButtonBox * buttonBox;    // for the Ok button
    QList <QCheckBox *> checkList;
    bool dataIsValid();
    bool firstTime;
    bool firstTimeSpread;
    bool firstCross;
    int numberVariables;
    int numberContribs;
    QStringList variableNames;
    QString theVariableNames;
    QString projectType;
    QString projectName;
    QStringList theAngles;
    QString theAngleFile;
    QString theContribFile;
    QString theCAAnsFile;
    QString theTextFile;
    QString theSpreadsFile;
    QString theSimpleSpreadsFile;
    QString theSimpleAnsFile;
    QList <double> contribValues;
    QList <double> spreadValues;
    QStringList FilesToCopy;

    QStringList factorA;  // (factorA, factorB) for cross terms
    QStringList factorB;
    QList <double> spreads; //cross term spreads
    QList <int> counts;     // count that this cross term occurs

    QPoint p;
    void writeOut();
    void writeAns(QString text, QString fileName);
    void initContribs();
    void extractContribs(QString aFileName);
    void extractSpreads(QString aFileName);
    bool extractCrossTerms(QString aFileName);
    void doRuns();
    void reformData(QStringList theSplit);
    void copyData();
    void copyFile(QString fileName, QString project);
    void writeAnswers();
//    void displayAns();
    void writeSpreads();
    void saveTheOutFile();
    void restoreTheOutFile();
    void copyForRun();
    int  executeCommand (QString aCommand, QString project);
};
#endif // HPDVAVARIABLEDIALOG_H
