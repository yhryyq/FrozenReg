// copyright 2017 Variability Associates

#ifndef HPDMSTATISTICSDIALOG_H
#define HPDMSTATISTICSDIALOG_H
#include "VariabilityWizard.h"

class HPDMStatisticsDialog : public QDialog
{
    Q_OBJECT

public:

    HPDMStatisticsDialog(QWidget *parent = 0, QString aProjectName = "");
    void initializePage();
 //   QString getMomentString(){return theMoments;}
 //   bool getCheck(){return theMomentsCheck;}
 private slots:
    void done(int);

private:

    QString projectName;
    QDialogButtonBox * buttonBox;    // for the Ok button

    QTableWidget *statisticsTable;

    QTextEdit *statisticsLabels;
    QStringList statisticNames;
    QString theMoments;
    bool    theMomentsCheck;

    bool dataIsValid();
    void fillStatistics();
    void createStatisticsTable();
    void fillStatisticsTable();
    bool prepareMoments();
};

#endif // HPDMSTATISTICSDIALOG_H
