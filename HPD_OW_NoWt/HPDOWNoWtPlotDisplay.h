// copyright 2018 Variability Associates

#ifndef HPDOWNOWTPLOTDISPLAY_H
#define HPDOWNOWTPLOTDISPLAY_H

#include "VariabilityWizard.h"

class HPDOWNoWtPlotDisplay : public QWizardPage
{
    Q_OBJECT

public:
   HPDOWNoWtPlotDisplay(QWidget *parent = 0);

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
#endif // HPDOWNOWTPLOTDISPLAY_H
