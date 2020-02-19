// copyright 2018 Variability Associates

#ifndef HPDOWPLOTDISPLAY_H
#define HPDOWPLOTDISPLAY_H

#include "VariabilityWizard.h"

class HPDOWPlotDisplay : public QWizardPage
{
    Q_OBJECT

public:
   HPDOWPlotDisplay(QWidget *parent = 0);

   int nextId() const;
   void initializePage();
   bool validatePage();

private:
    QDir currentDir;
    QDir homeDir;
    QString currentProjectName;
    QString theOWImageFile ;
    QString projectName;
    // Plot results
    void createPlotArea();
    void displayPlot();
    void regenPlot();
    void defineLayout();

    QTableWidget *projectInfoTable;
    QTableWidget *plotTable;

    QLabel *aImage;
};
#endif // HPDOWPLOTDISPLAY_H
