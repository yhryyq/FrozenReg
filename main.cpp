// copyright 2019 Variability Associates
/****************************************************************************
**
**         Main Program for the Variability Tools
**
****************************************************************************/

#include <QApplication>
#include <QThread>
#include <QSplashScreen>
#include "VariabilityWizard.h"
#include "IntroPage.h"
#include "HPDVA/HPDVAToolsPage.h"
#include "HPDVA/HPDVARandomVariablesPage.h"
#include "HPDVA/HPDVAConstraintVariablesPage.h"
#include "HPDVA/HPDVASensitCheckPage.h"
#include "HPDVA/HPDVATavaAfterSensitResults.h"
#include "HPDVA/HPDVAOldProjectPage.h"
#include "HPDVA/HPDVADensityVariablePage.h"
#include "HPDVA/HPDVAOutputVariablesPage.h"
#include "HPDVA/HPDVAResultsPage.h"
#include "HPDVA/HPDVAPlotsPage.h"
#include "HPDVA/HPDVAOptionsPage.h"
#include "HPDVA/HPDVALinzFailureRate.h"
#include "HPDVA/HPDVAEnterCpkPage.h"
#include "HPDVA/HPDVACpkResultsPage.h"
#include "HPDOpt/HPDOptToolsPage.h"
#include "HPDOpt/HPDOptOptionsPage.h"
#include "HPDOpt/HPDOptVariableSelect.h"
#include "HPDOpt/HPDOptVariableDefine.h"
#include "HPDOpt/HPDOptZMeanResults.h"
#include "HPDOpt/HPDOptVariableDistribution.h"
#include "HPDOpt/HPDOptResultsPage.h"
#include "HPDOpt/HPDOptTargetPage.h"
#include "HPDOpt/HPDOptCases.h"
#include "HPDOpt/HPDOptPlotSetup.h"
#include "HPDOpt/HPDOptPlotData.h"
#include "HPDOpt/HPDOptPlot.h"
#include "HPDOpt/HPDOptOldProject.h"
#include "HPDOW/HPDOWToolsPage.h"
#include "HPDOW/HPDOWOptionsPage.h"
#include "HPDOW/HPDOWModifyWeights.h"
#include "HPDOW/HPDOWPlotData.h"
#include "HPDOW/HPDOWPlotDisplay.h"
#include "HPDOW/HPDOWResultsPage.h"
#include "HPDOW/HPDOWOldProject.h"
#include "HPD_OW_NoWt/HPDOWNoWtToolsPage.h"
#include "HPD_OW_NoWt/HPDOWNoWtOptionsPage.h"
#include "HPD_OW_NoWt/HPDOWNoWtModifyWeights.h"
#include "HPD_OW_NoWt/HPDOWNoWtPlotData.h"
#include "HPD_OW_NoWt/HPDOWNoWtPlotDisplay.h"
#include "HPD_OW_NoWt/HPDOWNoWtResultsPage.h"
#include "HPD_OW_NoWt/HPDOWNoWtOldProject.h"
#include "HPDM/HPDMToolsPage.h"
#include "HPDM/HPDMPlotsPage.h"
#include "HPDM/HPDMzDataSubPage.h"
#include "HPDM/HPDMOldProject.h"

extern IntroPage *IntroPagePtr;
extern HPDVAToolsPage * HPDVAToolsPagePtr;
extern HPDVARandomVariablesPage * HPDVARandomVariablesPagePtr;
extern HPDVAConstraintVariablesPage * HPDVAConstraintVariablesPagePtr;
extern HPDVAOutputVariablesPage * HPDVAOutputVariablesPagePtr;
extern HPDVAOptionsPage * HPDVAOptionsPagePtr;

extern HPDVASensitCheckPage *HPDVASensitCheckPagePtr;
extern HPDVATAVAResultsPage *HPDVATAVAResultsPagePtr;
extern HPDVAOldProjectPage  *HPDVAOldProjectPagePtr;
extern HPDVADensityVariablePage *HPDVADensityVariablePagePtr;
extern HPDVALinzFailureRatePage *HPDVALinzFailureRatePagePtr;
extern HPDVAEnterCpkPage        *HPDVAEnterCpkPagePtr;
extern HPDOptZMeanResults *HPDOptZMeanResultsPtr;

extern HPDVAResultsPage *HPDVAResultsPagePtr;
extern HPDVAPlotsPage *HPDVAPlotsPagePtr;

extern HPDOptToolsPage * HPDOptToolsPagePtr;
extern HPDOptOptionsPage *HPDOptOptionsPagePtr;
extern HPDOptVariableSelect *HPDOptVariableSelectPtr;

extern HPDOptVariableDefine *HPDOptVariableDefinePtr;
extern HPDOptVariableDistribution *HPDOptVariableDistributionPtr;
extern HPDOptResultsPage *HPDOptResultsPagePtr;
extern HPDOptTargetPage *HPDOptTargetPagePtr;
extern HPDOptCases *HPDOptCasesPtr;
extern HPDOptPlotSetup *HPDOptPlotSetupPtr;
extern HPDOptPlotData *HPDOptPlotDataPtr;
extern HPDOptPlot *HPDOptPlotPtr;
extern HPDOptOldProjectPage *HPDOptOldProjectPtr;

extern HPDOWToolsPage * HPDOWToolsPagePtr;
extern HPDOWOptionsPage *HPDOWOptionsPagePtr;
extern HPDOWModifyWeights *HPDOWModifyWeightsPtr;
extern HPDOWPlotData *HPDOWPlotDataPtr;
extern HPDOWPlotDisplay *HPDOWPlotDisplayPtr;
extern HPDOWResults *HPDOWResultsPagePtr;
extern HPDOWOldProjectPage * HPDOWOldProjectPagePtr;
extern HPDOWNoWtToolsPage * HPDOWNoWtToolsPagePtr;
extern HPDOWNoWtOptionsPage *HPDOWNoWtOptionsPagePtr;
extern HPDOWNoWtModifyWeights *HPDOWNoWtModifyWeightsPtr;
extern HPDOWNoWtPlotData *HPDOWNoWtPlotDataPtr;
extern HPDOWNoWtPlotDisplay *HPDOWNoWtPlotDisplayPtr;
extern HPDOWNoWtResults *HPDOWNoWtResultsPagePtr;
extern HPDOWNoWtOldProjectPage * HPDOWNoWtOldProjectPagePtr;
extern HPDVACpkResultsPage *HPDVACpkResultsPagePtr;
extern HPDMToolsPage * HPDMToolsPagePtr;
extern HPDMzDataSubPage *HPDMzDataSubPagePtr;
extern HPDMPlotsPage * HPDMPlotsPagePtr;
extern HPDMOldProject *HPDMOldProjectPtr;
extern VariabilityWizard *HPDVariabilityWizardPtr;

IntroPage *IntroPagePtr;
HPDVAToolsPage * HPDVAToolsPagePtr;
HPDVARandomVariablesPage *HPDVARandomVariablesPagePtr;
HPDVAConstraintVariablesPage *HPDVAConstraintVariablesPagePtr;
HPDVASensitCheckPage *HPDVASensitCheckPagePtr;
HPDVATAVAResultsPage *HPDVATAVAResultsPagePtr;
HPDVAOldProjectPage *HPDVAOldProjectPagePtr;
HPDVADensityVariablePage *HPDVADensityVariablePagePtr;
HPDVAOutputVariablesPage *HPDVAOutputVariablesPagePtr;
HPDVAResultsPage *HPDVAResultsPagePtr;
HPDVAPlotsPage *HPDVAPlotsPagePtr;
HPDVAOptionsPage *HPDVAOptionsPagePtr;
HPDVALinzFailureRatePage *HPDVALinzFailureRatePagePtr;
HPDVAEnterCpkPage * HPDVAEnterCpkPagePtr;
HPDOptZMeanResults *HPDOptZMeanResultsPtr;
HPDOptToolsPage * HPDOptToolsPagePtr;
HPDOptOptionsPage *HPDOptOptionsPagePtr;
HPDOptVariableSelect *HPDOptVariableSelectPtr;
HPDOptVariableDefine *HPDOptVariableDefinePtr;
HPDOptVariableDistribution *HPDOptVariableDistributionPtr;
HPDOptResultsPage *HPDOptResultsPagePtr;
HPDOptTargetPage *HPDOptTargetPagePtr;
HPDOptCases *HPDOptCasesPtr;
HPDOptPlotSetup *HPDOptPlotSetupPtr;
HPDOptPlotData *HPDOptPlotDataPtr;
HPDOptPlot *HPDOptPlotPtr;
HPDOptOldProjectPage *HPDOptOldProjectPtr;
HPDOWToolsPage * HPDOWToolsPagePtr;
HPDOWOptionsPage *HPDOWOptionsPagePtr;
HPDOWModifyWeights *HPDOWModifyWeightsPtr;
HPDOWPlotData *HPDOWPlotDataPtr;
HPDOWPlotDisplay *HPDOWPlotDisplayPtr;
HPDOWResults *HPDOWResultsPagePtr;
HPDOWOldProjectPage * HPDOWOldProjectPagePtr;
HPDOWNoWtToolsPage * HPDOWNoWtToolsPagePtr;
HPDOWNoWtOptionsPage *HPDOWNoWtOptionsPagePtr;
HPDOWNoWtModifyWeights *HPDOWNoWtModifyWeightsPtr;
HPDOWNoWtPlotData *HPDOWNoWtPlotDataPtr;
HPDOWNoWtPlotDisplay *HPDOWNoWtPlotDisplayPtr;
HPDOWNoWtResults *HPDOWNoWtResultsPagePtr;
HPDOWNoWtOldProjectPage * HPDOWNoWtOldProjectPagePtr;
HPDVACpkResultsPage *HPDVACpkResultsPagePtr;
HPDMToolsPage * HPDMToolsPagePtr;
HPDMzDataSubPage *HPDMzDataSubPagePtr;
HPDMPlotsPage * HPDMPlotsPagePtr;
HPDMOldProject *HPDMOldProjectPtr;
VariabilityWizard *HPDVariabilityWizardPtr;

int main(int argc, char *argv[])
{
   const int RESTART_CODE = 1000;

   int result;

/*
    // Display splash screen

    QPixmap pixmap(":/images/tallHalfDome.png","PNG");
    QSplashScreen splash(pixmap);
    splash.show();
    splash.showMessage(QObject::tr("Starting HPD Tools"));
    app.processEvents();
*/
     // Create the wizard application
    do
    {
        Q_INIT_RESOURCE(VariabilityWizard);
        QApplication app(argc, argv);
        VariabilityWizard wizard;
        HPDVariabilityWizardPtr = &wizard;
        wizard.show();
        result = app.exec();
    } while( result == RESTART_CODE);

    return result;

   /*  wizard = new VariabilityWizard();

     wizard->show();

     // Stop the splash screen
     splash.finish(wizard);

     result = app.exec();

    return result;
*/
}

