// copyright 2019 Variability Associates
// defines all the pages in this application
#ifndef VariabilityWizard_H
#define VariabilityWizard_H
#include <QApplication>
#include <QtGlobal>
#include <QWizard>
#include <QtGui>
#include <QGridLayout>
#include <QVBoxLayout>
#include <QTextEdit>
#include <QLineEdit>
#include <QCheckBox>
#include <QRadioButton>
#include <QToolButton>
#include <QLabel>
#include <QGroupBox>
#include <QMessageBox>
#include <QTableWidget>
#include <QHeaderView>
#include <QComboBox>
#include <QSpinBox>
#include <QPrinter>
#include <QPrintDialog>
#include <QDialogButtonBox>
#include <QPushButton>
QT_BEGIN_NAMESPACE
 class QAction;
 class QActionGroup;
 class QLabel;
 class QMenu;
 class QGroupBox;
 class QRadioButton;
 class QTableWidget;
 class QTableWidgetItem;
 class QLineEdit;
 class QDialogButtonBox;
 class QSpinBox;
 class QComboBox;
 class QPalette;
QT_END_NAMESPACE

 class VariabilityWizard : public QWizard
 {
     Q_OBJECT

 public:
     enum {Intro_Page,  // Allows tool selection:  HPD_VA, HPD_OPT, HPD_OW, HPD_M
           HPD_Opt_Tools_Page,  // Allows tool selection:  D_OPT, C_OPT, S_OPT
           HPD_Opt_Options_Page, // Allows zTarget/zRange selection and definition of a TAVA project
 ////          HPD_Opt_ZSigma_Page,  // for Lab data, selection of TAVA project for z sigma
           HPD_Opt_VariableSelect_Page, // For Design Variable Selection
           HPD_Opt_VariableDefinition_Page, // For Design Variable, to define low and high values
           HPD_Opt_ZMeanResults_Page,  // For zTarget cases
           HPD_Opt_VariableDistribution_Page, // For Design Variables low, medium and high distribution data
           HPD_Opt_Results_Page, // Displays level 3 and level 5 results
           HPD_Opt_Target_Page,  // Allows specifying z target range
           HPD_Opt_Cases_Page,   // Displays cases meeting z target
           HPD_Opt_Plot_Setup_Page,  // User selects plot variables and plot order
           HPD_Opt_Plot_Data_Page,  // Displays cases to select when more than
                                    // 2 design variables
           HPD_Opt_Plot_Page,       // Displays the operating window and z plot
           HPD_Opt_OldProject_Page, // For selection of an existing project

           HPD_OW_Tools_Page,       // Define new or old project for OW tool
           HPD_OW_Modify_Weights_Page, // Define the weights for a project
           HPD_OW_Options_Page,     // For selection of optimization projects for OW tool
           HPD_OW_Plot_Data_Page,   // For display of common points and selection of case to plot
           HPD_OW_Plot_Display_Page, // For display of Operating Window
           HPD_OW_Results_Page,     // For display of case information for most robust points
           HPD_OW_OldProject_Page, // For operation selection on an existing project

           HPD_OW_NoWt_Tools_Page,       // Define new or old project for OW tool
           HPD_OW_NoWt_Modify_Weights_Page, // Define the weights for a project
           HPD_OW_NoWt_Options_Page,     // For selection of optimization projects for OW tool
           HPD_OW_NoWt_Plot_Data_Page,   // For display of common points and selection of case to plot
           HPD_OW_NoWt_Plot_Display_Page, // For display of Operating Window
           HPD_OW_NoWt_Results_Page,     // For display of case information for most robust points
           HPD_OW_NoWt_OldProject_Page, // For operation selection on an existing project

           HPD_VA_Page, // Allows tools from one of 7 tools to select, old or new project and project name if new
           HPD_VA_Options_Page,  // Select options for z
           HPD_VA_OldProject_Page,        // For operation selection on an existing project (edit, print, delete)
           HPD_VA_RandomVariables_Page,   // For definition of Random Variables
           HPD_VA_DensityVariable_Page,   // For definition of a "Any Other Density
           HPD_VA_ConstraintVariables_Page, // For definition of the constraints on the output variables
           HPD_VA_OutputVariables_Page,     // For definition of the output variables
           HPD_VA_Results_Page,             // Show results from analysis of a project
           HPD_VA_SensitCheck_Page,         // For definition of sensit variables if TAVA with a previous sensit run
           HPD_VA_TAVAResults_Page,         // For TAVA after Sensit
           HPD_VA_Plots_Page,               // Show plots from analysis of a project
           HPD_VA_Linz_Failure_Rate_Page,   // For Failure Rate after Linz
           HPD_VA_Enter_Cpk_Page,           // For entry of Cpks in Linear
           HPD_VA_Cpk_Results_Page,         // For display of results after entry of Cpks
           HPD_M_Tools_Page,                // Allows selection of one of the miscellaneous tools
           HPD_M_Plots_Page,                // Displays density and cum data from a miscellaneous tool
           HPD_M_zData_Sub_Page,            // From the data entry of low, medium and high values
                                            // allows generation of a z data file
           HPD_M_OldProject_Page
          };

     VariabilityWizard(QWidget *parent = nullptr);

     bool validateCurrentPage();

  //   void deleteAndRestart();
 private:
     QDir    homeDir;
     QString projectName;
     void readRunList();
     void ExecuteCleanup();
     void deleteAllFiles();
     void deleteOneRun();
     bool VACleanUpPages();
     bool VACleanUpLastRun();
     bool VAHCCleanUpPages();
     bool OptCleanUpPages();
     bool OptCleanUpLastRun();
     bool OWCleanUpPages();
     bool NoWtOWCleanUpPages();
 //    bool MCleanUpPages();
     bool plotOWexists();
     QStringList theRunList;
     QString theLastRun;
 private slots:
     void showHelp();
     void cancelEvent();
 };

#endif // VariabilityWizard_H
