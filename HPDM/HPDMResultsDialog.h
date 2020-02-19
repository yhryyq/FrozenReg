// copyright 2017 Variability Associates
#ifndef HPDMRESULTSDIALOG_H
#define HPDMRESULTSDIALOG_H
#include "VariabilityWizard.h"
class HPDMResultsDialog : public QDialog
{
    Q_OBJECT

public:
    HPDMResultsDialog(QWidget *parent = 0);

private slots:
    void done(int);
    void projectNameSlot(QTableWidgetItem*);
    void reject();

private:
    QDir homeDir;
    QString projectName;
    QString windowTitle;
    QTextEdit *theResults;
    QDialogButtonBox * buttonBox;    // for the Ok button
    bool dataIsValid();

    QString theAnsFile;
    QString theMFFile;

    QString results;
    QLabel    *infoLabel;

    QLineEdit *nameFormulaFile;

    QTableWidget *nameTable;
    bool isFixedPitch(const QFont & font);

    QFont getMonospaceFont();

    void createNameTable();
    void fillNameTable();
    void copyResultsFile(QString newFileName); // to MF directory
    void createResultsArea();
    void writeResults();
    void displayAns(); // in the textEdit
};
#endif // HPDMRESULTSDIALOG_H

