// copyright 2020 Variability Associates
#include <QtGui>

#include "VariabilityWizard.h"
#include "IntroPage.h"
#include "HPDVA/HPDVAToolsPage.h"
#include "HPDVA/HPDVARandomVariablesPage.h"
#include "HPDVA/HPDVADensityVariablePage.h"
#include "HPDVA/HPDVAConstraintVariablesPage.h"
#include "HPDVA/HPDVAOutputVariablesPage.h"
#include "HPDVA/HPDVASensitCheckPage.h"
#include "HPDVA/HPDVATavaAfterSensitResults.h"
#include "HPDVA/HPDVAOldProjectPage.h"
#include "HPDVA/HPDVAResultsPage.h"
#include "HPDVA/HPDVAPlotsPage.h"
#include "HPDVA/HPDVAOptionsPage.h"
#include "HPDVA/HPDVALinzFailureRate.h"
#include "HPDVA/HPDVAEnterCpkPage.h"
#include "HPDVA/HPDVACpkResultsPage.h"
#include "ClarificationDialog.h"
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
#include "HPD_OW_NoWt/HPDOWNoWtToolsPage.h"
#include "HPD_OW_NoWt/HPDOWNoWtModifyWeights.h"
#include "HPD_OW_NoWt/HPDOWNoWtOptionsPage.h"
#include "HPD_OW_NoWt/HPDOWNoWtResultsPage.h"
#include "HPD_OW_NoWt/HPDOWNoWtPlotData.h"
#include "HPD_OW_NoWt/HPDOWNoWtPlotDisplay.h"
#include "HPD_OW_NoWt/HPDOWNoWtOldProject.h"
#include "HPDOW/HPDOWToolsPage.h"
#include "HPDOW/HPDOWModifyWeights.h"
#include "HPDOW/HPDOWOptionsPage.h"
#include "HPDOW/HPDOWResultsPage.h"
#include "HPDOW/HPDOWPlotData.h"
#include "HPDOW/HPDOWPlotDisplay.h"
#include "HPDOW/HPDOWOldProject.h"
#include "HPDM/HPDMToolsPage.h"
#include "HPDM/HPDMPlotsPage.h"
#include "HPDM/HPDMzDataSubPage.h"
#include "HPDM/HPDMOldProject.h"

extern IntroPage * IntroPagePtr;
extern HPDVAToolsPage * HPDVAToolsPagePtr;
extern HPDVARandomVariablesPage *HPDVARandomVariablesPagePtr;
extern HPDVAConstraintVariablesPage *HPDVAConstraintVariablesPagePtr;
extern HPDVASensitCheckPage *HPDVASensitCheckPagePtr;
extern HPDVATAVAResultsPage *HPDVATAVAResultsPagePtr;
extern HPDVAOldProjectPage *HPDVAOldProjectPagePtr;
extern HPDVADensityVariablePage *HPDVADensityVariablePagePtr;
extern HPDVAOutputVariablesPage *HPDVAOutputVariablesPagePtr;
extern HPDVAResultsPage *HPDVAResultsPagePtr;
extern HPDVAPlotsPage *HPDVAPlotsPagePtr;
extern HPDVAOptionsPage *HPDVAOptionsPagePtr;
extern HPDVALinzFailureRatePage *HPDVALinzFailureRatePagePtr;
extern HPDVAEnterCpkPage *HPDVAEnterCpkPagePtr;
extern HPDVACpkResultsPage *HPDVACpkResultsPagePtr;
extern HPDOptOptionsPage *HPDOptOptionsPagePtr;
extern HPDOptVariableSelect *HPDOptVariableSelectPtr;
extern HPDOptVariableDefine *HPDOptVariableDefinePtr;
extern HPDOptZMeanResults *HPDOptZMeanResultsPtr;
extern HPDOptVariableDistribution *HPDOptVariableDistributionPtr;
extern HPDOptToolsPage * HPDOptToolsPagePtr;
extern HPDOptResultsPage *HPDOptResultsPagePtr;
extern HPDOptTargetPage *HPDOptTargetPagePtr;
extern HPDOptCases *HPDOptCasesPtr;
extern HPDOptPlotSetup *HPDOptPlotSetupPtr;
extern HPDOptPlotData *HPDOptPlotDataPtr;
extern HPDOptPlot *HPDOptPlotPtr;
extern HPDOptOldProjectPage *HPDOptOldProjectPtr;
extern HPDOWToolsPage *HPDOWToolsPagePtr;
extern HPDOWOptionsPage *HPDOWOptionsPagePtr;
extern HPDOWModifyWeights *HPDOWModifyWeightsPtr;
extern HPDOWPlotData *HPDOWPlotDataPtr;
extern HPDOWPlotDisplay *HPDOWPlotDisplayPtr;
extern HPDOWResults *HPDOWResultsPagePtr;
extern HPDOWOldProjectPage *HPDOWOldProjectPagePtr;
extern HPDOWNoWtToolsPage *HPDOWNoWtToolsPagePtr;
extern HPDOWNoWtOptionsPage *HPDOWNoWtOptionsPagePtr;
extern HPDOWNoWtModifyWeights *HPDOWNoWtModifyWeightsPtr;
extern HPDOWNoWtPlotData *HPDOWNoWtPlotDataPtr;
extern HPDOWNoWtPlotDisplay *HPDOWNoWtPlotDisplayPtr;
extern HPDOWNoWtResults *HPDOWNoWtResultsPagePtr;
extern HPDOWNoWtOldProjectPage *HPDOWNoWtOldProjectPagePtr;
extern HPDMToolsPage * HPDMToolsPagePtr;
extern HPDMPlotsPage * HPDMPlotsPagePtr;
extern HPDMzDataSubPage * HPDMzDataSubPagePtr;
extern HPDMOldProject * HPDMOldProjectPtr;

VariabilityWizard::VariabilityWizard(QWidget *parent)
    : QWizard(parent)
{
    homeDir = QDir::homePath();
    setOption ( IndependentPages );
    // install a handler for the cancel button
    disconnect( button( QWizard::CancelButton ), SIGNAL( clicked() ), this, SLOT( reject() ) );
    connect( button( QWizard::CancelButton ), SIGNAL( clicked() ), this, SLOT( cancelEvent() ) );

    IntroPagePtr = new IntroPage(this);
    setPage(Intro_Page,  IntroPagePtr);

    HPDOptToolsPagePtr = new HPDOptToolsPage(this);
    setPage(HPD_Opt_Tools_Page, HPDOptToolsPagePtr);

    HPDOptOptionsPagePtr = new HPDOptOptionsPage(this);
    setPage(HPD_Opt_Options_Page, HPDOptOptionsPagePtr);

    HPDOptVariableSelectPtr = new HPDOptVariableSelect(this);
    setPage(HPD_Opt_VariableSelect_Page , HPDOptVariableSelectPtr);

    HPDOptVariableDefinePtr = new HPDOptVariableDefine(this);
    setPage(HPD_Opt_VariableDefinition_Page , HPDOptVariableDefinePtr);

    HPDOptZMeanResultsPtr = new HPDOptZMeanResults(this);
    setPage(HPD_Opt_ZMeanResults_Page , HPDOptZMeanResultsPtr);

    HPDOptVariableDistributionPtr = new HPDOptVariableDistribution(this);
    setPage(HPD_Opt_VariableDistribution_Page , HPDOptVariableDistributionPtr);

    HPDOptResultsPagePtr = new HPDOptResultsPage(this);
    setPage(HPD_Opt_Results_Page , HPDOptResultsPagePtr);

    HPDOptTargetPagePtr = new HPDOptTargetPage(this);
    setPage(HPD_Opt_Target_Page , HPDOptTargetPagePtr);

    HPDOptCasesPtr = new HPDOptCases(this);
    setPage(HPD_Opt_Cases_Page , HPDOptCasesPtr);

    HPDOptPlotSetupPtr = new HPDOptPlotSetup(this);
    setPage(HPD_Opt_Plot_Setup_Page , HPDOptPlotSetupPtr );

    HPDOptPlotDataPtr  = new HPDOptPlotData(this);
    setPage(HPD_Opt_Plot_Data_Page, HPDOptPlotDataPtr );

    HPDOptPlotPtr  = new HPDOptPlot(this);
    setPage(HPD_Opt_Plot_Page, HPDOptPlotPtr );

    HPDVAToolsPagePtr = new HPDVAToolsPage(this);
    setPage(HPD_VA_Page,  HPDVAToolsPagePtr);

    HPDVAOptionsPagePtr = new HPDVAOptionsPage(this);
    setPage(HPD_VA_Options_Page,  HPDVAOptionsPagePtr);

    HPDVARandomVariablesPagePtr = new HPDVARandomVariablesPage(this);
    setPage(HPD_VA_RandomVariables_Page, HPDVARandomVariablesPagePtr);

    HPDVADensityVariablePagePtr = new HPDVADensityVariablePage(this);
    setPage(HPD_VA_DensityVariable_Page, HPDVADensityVariablePagePtr);

    HPDVAConstraintVariablesPagePtr = new HPDVAConstraintVariablesPage(this);
    setPage(HPD_VA_ConstraintVariables_Page,  HPDVAConstraintVariablesPagePtr);

    HPDVAOutputVariablesPagePtr = new HPDVAOutputVariablesPage(this);
    setPage(HPD_VA_OutputVariables_Page,  HPDVAOutputVariablesPagePtr);

    HPDVASensitCheckPagePtr = new  HPDVASensitCheckPage(this);
    setPage(HPD_VA_SensitCheck_Page, HPDVASensitCheckPagePtr);

    HPDVATAVAResultsPagePtr = new HPDVATAVAResultsPage(this);
    setPage(HPD_VA_TAVAResults_Page, HPDVATAVAResultsPagePtr);

    HPDVAOldProjectPagePtr = new HPDVAOldProjectPage(this);
    setPage(HPD_VA_OldProject_Page,  HPDVAOldProjectPagePtr);

    HPDVAResultsPagePtr = new HPDVAResultsPage(this);
    setPage(HPD_VA_Results_Page,  HPDVAResultsPagePtr);

    HPDVAPlotsPagePtr = new HPDVAPlotsPage(this);
    setPage(HPD_VA_Plots_Page,  HPDVAPlotsPagePtr);

    HPDVALinzFailureRatePagePtr = new HPDVALinzFailureRatePage(this);
    setPage(HPD_VA_Linz_Failure_Rate_Page, HPDVALinzFailureRatePagePtr);

    HPDVAEnterCpkPagePtr = new HPDVAEnterCpkPage(this);
    setPage(HPD_VA_Enter_Cpk_Page, HPDVAEnterCpkPagePtr);

    HPDVACpkResultsPagePtr = new HPDVACpkResultsPage(this);
    setPage(HPD_VA_Cpk_Results_Page, HPDVACpkResultsPagePtr);

    HPDOptOldProjectPtr = new HPDOptOldProjectPage(this);
    setPage(HPD_Opt_OldProject_Page,  HPDOptOldProjectPtr);

    HPDOWToolsPagePtr = new HPDOWToolsPage(this);
    setPage(HPD_OW_Tools_Page,  HPDOWToolsPagePtr);

    HPDOWOptionsPagePtr = new HPDOWOptionsPage(this);
    setPage(HPD_OW_Options_Page,  HPDOWOptionsPagePtr);

    HPDOWModifyWeightsPtr = new HPDOWModifyWeights(this);
    setPage(HPD_OW_Modify_Weights_Page,  HPDOWModifyWeightsPtr);

    HPDOWPlotDataPtr = new HPDOWPlotData(this);
    setPage(HPD_OW_Plot_Data_Page, HPDOWPlotDataPtr);

    HPDOWPlotDisplayPtr = new HPDOWPlotDisplay(this);
    setPage(HPD_OW_Plot_Display_Page, HPDOWPlotDisplayPtr);

    HPDOWResultsPagePtr = new HPDOWResults(this);
    setPage(HPD_OW_Results_Page,  HPDOWResultsPagePtr);

    HPDOWOldProjectPagePtr = new HPDOWOldProjectPage(this);
    setPage(HPD_OW_OldProject_Page,  HPDOWOldProjectPagePtr);

    HPDOWNoWtToolsPagePtr = new HPDOWNoWtToolsPage(this);
    setPage(HPD_OW_NoWt_Tools_Page,  HPDOWNoWtToolsPagePtr);

    HPDOWNoWtOptionsPagePtr = new HPDOWNoWtOptionsPage(this);
    setPage(HPD_OW_NoWt_Options_Page,  HPDOWNoWtOptionsPagePtr);

    HPDOWNoWtModifyWeightsPtr = new HPDOWNoWtModifyWeights(this);
    setPage(HPD_OW_NoWt_Modify_Weights_Page,  HPDOWNoWtModifyWeightsPtr);

    HPDOWNoWtPlotDataPtr = new HPDOWNoWtPlotData(this);
    setPage(HPD_OW_NoWt_Plot_Data_Page, HPDOWNoWtPlotDataPtr);

    HPDOWNoWtPlotDisplayPtr = new HPDOWNoWtPlotDisplay(this);
    setPage(HPD_OW_NoWt_Plot_Display_Page, HPDOWNoWtPlotDisplayPtr);

    HPDOWNoWtResultsPagePtr = new HPDOWNoWtResults(this);
    setPage(HPD_OW_NoWt_Results_Page,  HPDOWNoWtResultsPagePtr);

    HPDOWNoWtOldProjectPagePtr = new HPDOWNoWtOldProjectPage(this);
    setPage(HPD_OW_NoWt_OldProject_Page,  HPDOWNoWtOldProjectPagePtr);

    HPDMToolsPagePtr = new HPDMToolsPage(this);
    setPage(HPD_M_Tools_Page,  HPDMToolsPagePtr);

    HPDMPlotsPagePtr = new HPDMPlotsPage(this);
    setPage(HPD_M_Plots_Page,  HPDMPlotsPagePtr);

    HPDMOldProjectPtr = new HPDMOldProject(this);
    setPage(HPD_M_OldProject_Page,  HPDMOldProjectPtr);

    HPDMzDataSubPagePtr = new HPDMzDataSubPage(this);
    setPage(HPD_M_zData_Sub_Page,  HPDMzDataSubPagePtr);

    setStartId(Intro_Page);

    setWizardStyle(ModernStyle);
    
    setOption(HaveHelpButton, true);

    connect(this, SIGNAL(helpRequested()), this, SLOT(showHelp()));

    setWindowTitle(tr("HPD Software Suites"));
}

void VariabilityWizard::showHelp()
{
    static QString lastHelpMessage;

    QString message;

    switch (currentId()) {
    case Intro_Page:
    {
        ClarificationDialog dialog(this);
        dialog.setWindowTitle(tr("HPD Software Suites Clarification"));
        dialog.exec();
        return;
    }

    case HPD_VA_Page:
        message = tr("The decision you make here will affect which page you "
                     "get to see next.");
        break;
    default:
        message = tr("This help is likely not to be of any help.");
    }

    if (lastHelpMessage == message)
        message = tr("Sorry, I already gave what help I could. "
                     "Maybe you should try asking a human?");

    QMessageBox::information(this, tr("Variability Wizard Help"), message);

    lastHelpMessage = message;
}

bool VariabilityWizard::validateCurrentPage()
{

    // Code for HPD_Opt Edit Distributions  from ZMeanResults to make new run
    // Code for HPD_Opt Edit Variable Definition to make new run
    // with target

    if(currentPage() == page( VariabilityWizard::HPD_Opt_ZMeanResults_Page )){
        bool a;
        a = currentPage()->validatePage();

        if ( hasVisitedPage(HPD_Opt_VariableDefinition_Page)){

             if( ! a  ){

             // go back to the Variable Definition page

               while( currentPage() != page( HPD_Opt_VariableDefinition_Page ) )
               {
                      back();
               }
               return( false ); // to cause staying on Definition page

           } else {
               return (true);  // now on the page
           }

        } else {
           return a;   // not yet visited
      }

    }

    if(currentPage() == page( VariabilityWizard::HPD_VA_Linz_Failure_Rate_Page )){
        bool a;
        a = currentPage()->validatePage();

        if ( hasVisitedPage(HPD_VA_Results_Page)){

             // go back to the results page

              while( currentPage() != page( HPD_VA_Results_Page ) )
              {
                      back();
              }
               return( false );

       } else {
            return a;   // not yet visited
       }

    }


    if(currentPage() == page( VariabilityWizard::HPD_Opt_VariableDistribution_Page )){
        bool a;
        a = currentPage()->validatePage();

        if ( hasVisitedPage(HPD_Opt_ZMeanResults_Page)){

              //   if( ! a  ){

                     // go back to the results page

                         while( currentPage() != page( HPD_Opt_ZMeanResults_Page ) )
                         {
                                 back();
                         }
                         return( a );

                 } else {
                         return a;   // not yet visited
                     }

          }
         // Code for HPD_Opt Edit Distributions to make new run

              if(currentPage() == page( VariabilityWizard::HPD_Opt_Cases_Page )){
                  bool a = currentPage()->validatePage();
                  if ( hasVisitedPage(HPD_Opt_VariableDefinition_Page))
              {
                      if( ! a )
                      {
                              while( currentPage() != page( HPD_Opt_VariableDefinition_Page ) )
                              {
                                      back();
                              }
                              return( false );
                      }
                      else {
                          return (true);
                      }

              } else {
                      return true;   // not yet visited
                  }
               }

              // For print report button clicked and then Next clicked on ZMean results  page
              if(currentPage() == page( VariabilityWizard::HPD_Opt_ZMeanResults_Page ))

               {
                  if (hasVisitedPage(HPD_Opt_ZMeanResults_Page)){

                       if( currentPage()->validatePage()  )


                       return( true );
               }
              }

              // Code for HPD_Opt Edit  to make new run

              if(currentPage() == page( VariabilityWizard::HPD_Opt_ZMeanResults_Page ) ){
                  if( hasVisitedPage(HPD_Opt_VariableDefinition_Page))
              {
                   if( ! currentPage()->validatePage()  )
                   {
                                        // if the Edit  button is set go on to go back, otherwise stay on page
                                     //   if (! HPDOptCasesPtr->getEditDistributionsState() ){
                                       //     return false;
                                       // }
                      // go back to the variable definition page

                         while( currentPage() != page( HPD_Opt_VariableDefinition_Page ) )
                         {
                                 back();
                         }
                         return( false );
                        //                    return (true);
                    }
                        else {
                                 return (true);
                           }

                            } else {
                      return true;
                  }
              }

         // For edit target button on Opt Cases  page
         if(currentPage() == page( VariabilityWizard::HPD_Opt_Cases_Page ))
            // && hasVisitedPage(HPD_Opt_Target_Page))
          {
             if (hasVisitedPage(HPD_Opt_Target_Page)){

                  if( ! currentPage()->validatePage()  )
                  {
                      // if the Edit Target button is set go on to go back, otherwise stay on page
                      if (! HPDOptCasesPtr->getEditTargetState() ){
                          return false;
                      }
                      // go back to the pick target page

                          while( currentPage() != page( HPD_Opt_Target_Page ) )
                          {
                                  back();
                          }
                          return( false );
                  }
                  else {
                      return (true);
                  }

          }
         }

         // if old project, need to go from target page to
         // intermediate results again
         if( currentPage() == page( VariabilityWizard::HPD_Opt_Target_Page )){
                 bool a = currentPage()->validatePage();
                 if (!a) {
                     // no button picked
                     return false;
                 }
                 if( hasVisitedPage(HPD_Opt_Cases_Page)){
                     while( currentPage() != page( HPD_Opt_Cases_Page ) )
                     {
                             back();
                     }
                     return( false );

                 } else {
                    return a;  // not visited
                 }
         }


         // For Edit button clicked and then Next clicked on Plot  page
         if ( currentPage() == page( VariabilityWizard::HPD_Opt_Plot_Page ) ) {

             if ( hasVisitedPage(HPD_Opt_Cases_Page ) ) {

                  if ( ! currentPage()->validatePage()  ) {

                      // go back to the Variable Define cases page

                      while ( currentPage() != page( HPD_Opt_VariableDefinition_Page ) ) {
                              back();
                      }
                      setOption(QWizard::HaveCustomButton1, false);
                      QList<QWizard::WizardButton> buttonlayout;
                      buttonlayout << QWizard::Stretch  << QWizard::BackButton << QWizard::NextButton << QWizard::CancelButton ;

                      setButtonLayout(buttonlayout);
                      return( false );
                  } else {
                      return (true);
                 }
             }
         }
    // Code for Edit Random Variables to make new run

        if(currentPage() == page( VariabilityWizard::HPD_VA_Results_Page ) && hasVisitedPage(HPD_VA_RandomVariables_Page))
        {
                if( ! currentPage()->validatePage() )
                {
                    // if the execute High constributors button is set
                    // and the validation is false, just return false to
                    // stay on the results page
                    if (HPDVAResultsPagePtr->getTAVAExecuteButtonState() ){
                        return false;
                    }
                    // if the print button is set and the validation is false, just return false to
                    // stay on the results page
                    if (HPDVAResultsPagePtr->getPrintButtonState() ){  // to stay on page when print to folder error
                        return false;
                    }
                    while( currentPage() != page( HPD_VA_RandomVariables_Page ) ) {
                           back();
                    }
                    return( false );
                }   else {
             //       return( false );
                    return (true);
                }
           //     return( true );
        }


        if(currentPage() == page( VariabilityWizard::HPD_VA_Plots_Page ) )
        {
            if (currentPage()->validatePage()){
                back();
                return true;
            } else {
                return false;
            }
        }


        // go back from Linz Failure Rate to the results page when next is selected


        if(currentPage() == page( VariabilityWizard::HPD_VA_Linz_Failure_Rate_Page ) )
        {
            if (currentPage()->validatePage()){

                while( currentPage() != page( HPD_VA_Results_Page ) )
                {
                        back();
                }
                return true;
            } else {
                return false;
            }
        }

        // go back from Cpk results page to results page when next is selected
        if(currentPage() == page( VariabilityWizard::HPD_VA_Cpk_Results_Page ) ){
            bool a;
            a = currentPage()->validatePage();
            // when a is false will go to Linz Fail
            // when a is true will go to VA Results
            if (a){  //failure rate button not set, just go back
            if ( hasVisitedPage(HPD_VA_Results_Page)){

                 // go back to the results page

                  while( currentPage() != page( HPD_VA_Results_Page ) )
                  {
                          back();
                  }
                   return( false );

             } else {
                   return true;   // not yet visited
             }  // end if has visited

           } else {
                // failure rate button set go forward to
                // compute failure rate
                return true;
            }  // end if test on a

        }

        // Code for HPD_OW Edit

         if(currentPage() == page( VariabilityWizard::HPD_OW_Results_Page ) ){
                    bool a;
                    a = currentPage()->validatePage();  // to allow print
                    if( hasVisitedPage(HPD_OW_Modify_Weights_Page))
                    {
                     if( ! a )  ////currentPage()->validatePage()  )
                     {
                        // if the Edit Weights button is set go on to go back,
                        // go back to the modify weights page

                           while( currentPage() != page( HPD_OW_Modify_Weights_Page ) )
                           {
                                   back();
                           }
                           return( false );

                         } else {
                            return (true);
                         }

                   } else {
                           return true;   // not yet visited
                       }

                    }
         // Code for HPD_OW_NoWt Edit

         if(currentPage() == page( VariabilityWizard::HPD_OW_NoWt_Results_Page ) ){
                     bool a;
                     a = currentPage()->validatePage();  // to allow print
                     if( hasVisitedPage(HPD_OW_NoWt_Modify_Weights_Page))
                     {
                      if( ! a )  ////currentPage()->validatePage()  )
                      {
                         // if the Edit Weights button is set go on to go back,
                         // go back to the modify weights page

                            while( currentPage() != page( HPD_OW_NoWt_Modify_Weights_Page ) )
                            {
                                    back();
                            }
                            return( false );

                          } else {
                             return (true);
                          }

                    } else {
                            return true;   // not yet visited
                        }

                     }

                // Code for HPD_OW old project to go back to results page from the plot display
                       if(currentPage() == page( VariabilityWizard::HPD_OW_Plot_Display_Page ) ){
                           bool a;
                           a = currentPage()->validatePage();  // to allow print

                           if( hasVisitedPage(HPD_OW_Results_Page))
                       {
                            if( ! a )
                            {
                               // if in an old project and on the plot page
                               // go back to the results page

                                  while( currentPage() != page( HPD_OW_Results_Page ) )
                                  {
                                          back();
                                  }
                                  return( false );
                                 //                    return (true);
                             }
                                 else {
                                          return (true);
                                    }

                                     } else {
                               return a;
                           }

                       }

                       // Code for HPD_OW_NoWt old project to go back to results page from the plot display
                        if(currentPage() == page( VariabilityWizard::HPD_OW_NoWt_Plot_Display_Page ) ){
                                   bool a;
                                   a = currentPage()->validatePage();  // to allow print

                                  if( hasVisitedPage(HPD_OW_NoWt_Results_Page))
                              {
                                   if( ! a  )
                                   {
                                       // if in an old project and on the plot page
                                      // go back to the results page

                                         while( currentPage() != page( HPD_OW_NoWt_Results_Page ) )
                                         {
                                                 back();
                                         }
                                         return( false );
                                     }else {
                                                 return (a);
                                           }

                                            } else {
                                      return a;
                                  }

                              }

        // if old project, need to go from modify weights page to
          // plot page  again
        if(currentPage() == page( VariabilityWizard::HPD_OW_Modify_Weights_Page )){
           bool a;
           a = currentPage()->validatePage();  // to allow print

           if( hasVisitedPage(HPD_OW_Plot_Data_Page )){

               if (!a){

                  while( currentPage() != page( HPD_OW_Plot_Data_Page ) )
                  {
                       back();
                  }
                  return( false );

                } else {
                   while( currentPage() != page( HPD_OW_Plot_Data_Page ) )
                   {
                        back();
                   }
                   return( false );
                //   return (true);
                }
              //   return( a );
          } else {
                  return a;   // not yet visited
              }

           }
        // if old project, need to go from modify weights page to
          // plot page  again
        if(currentPage() == page( VariabilityWizard::HPD_OW_NoWt_Modify_Weights_Page )){
           bool a;
           a = currentPage()->validatePage();  // to allow print

           if( hasVisitedPage(HPD_OW_NoWt_Plot_Data_Page )){

               if (!a){

                  while( currentPage() != page( HPD_OW_NoWt_Plot_Data_Page ) )
                  {
                       back();
                  }
                  return( false );

                } else {
                   while( currentPage() != page( HPD_OW_NoWt_Plot_Data_Page ) )
                   {
                        back();
                   }
                   return( false );
                //   return (true);
                }
              //   return( a );
          } else {
                  return a;   // not yet visited
              }

           }
        // Code for HPD_OW Edit

               if(currentPage() == page( VariabilityWizard::HPD_OW_Results_Page ) ){
                   bool a;
                   a = currentPage()->validatePage();  // to allow print
                   if( hasVisitedPage(HPD_OW_Modify_Weights_Page))
               {
                    if( ! a )  ////currentPage()->validatePage()  )
                    {
                                // if the Edit Weights button is set go on to go back,
                       // go back to the modify weights page

                          while( currentPage() != page( HPD_OW_Modify_Weights_Page ) )
                          {
                                  back();
                          }
                          return( false );
                         //                    return (true);
                     }
                         else {
                                  return (true);
                            }

                             } else {
                        return( true );
                   }

               }

               // Code for HPD_OW old project to go back to results page from the plot display
                      if(currentPage() == page( VariabilityWizard::HPD_OW_Plot_Display_Page ) ){
                          if( hasVisitedPage(HPD_OW_Results_Page))
                      {
                           if( ! currentPage()->validatePage()  )
                           {
                               // if in an old project and on the plot page
                              // go back to the results page

                                 while( currentPage() != page( HPD_OW_Results_Page ) )
                                 {
                                         back();
                                 }
                                 return( false );
                                //                    return (true);
                            }
                                else {
                                         return (true);
                                   }

                                    } else {
                              return true;
                          }

                      }

                      // Code for HPD_OW_NoWt old project to go back to results page from the plot display
                             if(currentPage() == page( VariabilityWizard::HPD_OW_NoWt_Plot_Display_Page ) ){
                                 if( hasVisitedPage(HPD_OW_NoWt_Results_Page))
                             {
                                  if( ! currentPage()->validatePage()  )
                                  {
                                      // if in an old project and on the plot page
                                     // go back to the results page

                                        while( currentPage() != page( HPD_OW_NoWt_Results_Page ) )
                                        {
                                                back();
                                        }
                                        return( false );
                                       //                    return (true);
                                   }
                                       else {
                                                return (true);
                                          }

                                           } else {
                                     return true;
                                 }

                             }

        // if old project in VA tools, need to go from output variables to
        // results again
        if(currentPage() == page( VariabilityWizard::HPD_VA_OutputVariables_Page )
                && hasVisitedPage(HPD_VA_Results_Page))
        {
            bool a;
                a = currentPage()->validatePage();
                if (a){
                        while( currentPage() != page( HPD_VA_Results_Page ) )
                        {
                                back();
                        }
                        return( false );
       } else {
                    return (false);
                }

        }
        // if old project, need to go from plotData  to
         // plotDisplay again
         if(currentPage() == page( VariabilityWizard::HPD_OW_Plot_Data_Page )
                 && hasVisitedPage(HPD_OW_Plot_Display_Page))
         {
             bool a;
                 a = currentPage()->validatePage();
                 if (a){
                         while( currentPage() != page( HPD_OW_Plot_Display_Page ) )
                         {
                                 back();
                         }
                         return( false );
        } else {
                     return (false);
                 }

         }
         // if old project, need to go from plotData  to
          // plotDisplay again
          if(currentPage() == page( VariabilityWizard::HPD_OW_NoWt_Plot_Data_Page )
                  && hasVisitedPage(HPD_OW_NoWt_Plot_Display_Page))
          {
              bool a;
                  a = currentPage()->validatePage();
                  if (a){
                          while( currentPage() != page( HPD_OW_NoWt_Plot_Display_Page ) )
                          {
                                  back();
                          }
                          return( false );
         } else {
                      return (false);
                  }

          }
        return( currentPage()->validatePage() );
}


void VariabilityWizard::cancelEvent()
{
   ExecuteCleanup();
}

void  VariabilityWizard::ExecuteCleanup(){
    // if new project and one of the early pages, delete project and exit
    if (VACleanUpPages()){
        projectName = HPDVAToolsPagePtr->getVAprojectName();
        deleteAllFiles();
        reject();
    }

    if (VAHCCleanUpPages()){
        projectName = HPDVASensitCheckPagePtr->getProjectName();
        deleteAllFiles();
        reject();
    }

    if (VACleanUpLastRun()){

        if (HPDVAToolsPagePtr->getProjectState() != HPDVAToolsPagePtr->testOldState() ){
               projectName = HPDVAToolsPagePtr->getVAprojectName();
        } else {
               projectName = HPDVAOldProjectPagePtr->getVAprojectName();
        }
        deleteOneRun();
        reject();
    }

    if (OptCleanUpPages()){
        projectName = HPDOptToolsPagePtr->getNameField();
        if (projectName != "")
            deleteAllFiles();
        reject();
    }

    if (OWCleanUpPages()){
        if( !(plotOWexists() )){
         projectName = HPDOWToolsPagePtr->getOWProjectName();
         deleteAllFiles();
        }
        reject();
    }

    if ( NoWtOWCleanUpPages() ){
        if( !(plotOWexists() )){
         projectName = HPDOWNoWtToolsPagePtr->getOWProjectName();
         deleteAllFiles();
        }
        reject();
    }

    if (OptCleanUpLastRun()){
         if (HPDOptToolsPagePtr->getProjectState() == HPDOptToolsPagePtr->testNewState() ){
                projectName = HPDOptToolsPagePtr->getNameField();
         } else {
                projectName = HPDOptOldProjectPtr->getOptProjectName();
         }
            deleteOneRun();
            reject();
    }
/*  No longer cancel
    if (MCleanUpPages()){
         projectName = HPDMToolsPagePtr->getProjectName();
         deleteAllFiles();

    }
    */
    reject();  // otherwise just exit from page -- maybe warning?
}

bool VariabilityWizard::plotOWexists(){
       QString projectDirName = homeDir.absoluteFilePath(projectName);
        QString homePath = QDir::homePath();
        QDir home     = QDir::home();
        homeDir.cd(projectDirName);
        homePath = QDir::homePath();
        home     = QDir::home();

        return QFile::exists("plotOW.g");
 }

bool VariabilityWizard::VAHCCleanUpPages(){
    bool result;
    result = false;
    result = currentPage() == page( HPD_VA_SensitCheck_Page  );

    return result;
}

bool VariabilityWizard::VACleanUpPages(){
    bool result;
    result = false;

    if (HPDVAToolsPagePtr->getProjectState() == HPDVAToolsPagePtr->testNewState() )
    {    result =
           (currentPage() == page( HPD_VA_Page ) ||
            currentPage() == page( HPD_VA_Options_Page ));
    }
    return result;
}

bool VariabilityWizard::OptCleanUpPages(){
    bool result;
    result = false;

// For these pages, the project directory is deleted
    result =
           ( currentPage() == page( HPD_Opt_Tools_Page) ||
             currentPage() == page( HPD_Opt_Options_Page ) ||
             currentPage() == page( HPD_Opt_VariableSelect_Page)  );

    return result;
}

bool VariabilityWizard::VACleanUpLastRun(){
    bool result;

    // for these pages, the last run is deleted
    result =
           (
                currentPage() == page( HPD_VA_RandomVariables_Page )  ||
                currentPage() == page( HPD_VA_ConstraintVariables_Page ) ||
                currentPage() == page( HPD_VA_OutputVariables_Page )  ||
                currentPage() == page( HPD_VA_DensityVariable_Page ));

    return result;
}

bool VariabilityWizard::OptCleanUpLastRun(){
    bool result;
  //  result = false;

    // for these pages, the last run is deleted
    result =
           (
             currentPage() == page( HPD_Opt_VariableDefinition_Page ) ||
             currentPage() == page( HPD_Opt_VariableDistribution_Page )  ||
             currentPage() == page( HPD_Opt_Results_Page ) ||
             currentPage() == page( HPD_Opt_Target_Page ));

        // because the Cases pages is used for the intermediate results for
        // the with target projects, the result is set true for the
        // Cases page when zNumber is true
        if ( currentPage() == page(HPD_Opt_Cases_Page )){
            if (HPDOptCasesPtr->getzNumber() == "2")
                result = true;
        }

    return result;
}

bool VariabilityWizard::OWCleanUpPages(){
    bool result;
    result = false;

    if (HPDOWToolsPagePtr->getProjectState() == HPDOWToolsPagePtr->testNewState() )
    {   result =
           ( currentPage() == page( HPD_OW_Tools_Page ) ||
             currentPage() == page( HPD_OW_Options_Page ) ||
             currentPage() == page( HPD_OW_Modify_Weights_Page) ||
             currentPage() == page( HPD_OW_Plot_Data_Page ));
    }
    return result;
}
/*
bool VariabilityWizard::MCleanUpPages(){
    bool result;
    result = false;

    result =
           ( currentPage() == page( HPD_M_zData_Sub_Page)  );

    return result;
}
*/
bool VariabilityWizard::NoWtOWCleanUpPages(){
    bool result;
    result = false;

    if (HPDOWNoWtToolsPagePtr->getProjectState() == HPDOWNoWtToolsPagePtr->testNewState() )
    {   result =
           ( currentPage() == page( HPD_OW_NoWt_Tools_Page ) ||
             currentPage() == page( HPD_OW_NoWt_Options_Page ) ||
             currentPage() == page( HPD_OW_NoWt_Modify_Weights_Page ) ||
             currentPage() == page( HPD_OW_NoWt_Plot_Data_Page ));
    }
    return result;
}

void  VariabilityWizard::deleteAllFiles(){

    QDir dir(homeDir.absoluteFilePath(projectName));
    QFileInfoList list = dir.entryInfoList();
    QFileInfo fileInfo;
    QString fileName;
    for (int i = 0; i < list.size(); ++i) {
         fileInfo = list.at(i);
         fileName = fileInfo.fileName();
         if (fileInfo.isDir()){
             QDir dir2(homeDir.absoluteFilePath(projectName+"/" + fileName));
                QFileInfoList list2 = dir2.entryInfoList();
                QFileInfo fileInfo2;
                QString fileName2;
                for (int i = 0; i < list2.size(); ++i) {
                     fileInfo2 = list2.at(i);
                     fileName2 = fileInfo2.fileName();

                       QFile::remove(fileInfo2.filePath());
                }
                dir.rmdir(dir2.absolutePath());

         }
         QFile::remove(fileInfo.filePath());
    }
    dir.rmdir(dir.absolutePath());
}

void VariabilityWizard::deleteOneRun(){

    readRunList();

    QDir dir(homeDir.absoluteFilePath(projectName));
    QFileInfoList theFileList = dir.entryInfoList();
    QFileInfo fileInfo;
    QString fileName;

    // test the number of runs for the selected project
    // if only one run or no runs, delete everything
    // delete the project directory
    // and all the files in the directory
    // then exit to allow a new project
    if (theRunList.count() <= 1){
        deleteAllFiles();
    } else {

            // delete current run
            QString   nameFilter;

            nameFilter = ".run" + theLastRun;
            for (int i=0; i< theFileList.size(); i++){
                fileInfo = theFileList.at(i);
                fileName = fileInfo.fileName();
                if (fileName.contains(nameFilter)){
                     QFile::remove(fileInfo.filePath());
                }
            }
            // delete the run from the run list
            int anIndex = theRunList.indexOf(theLastRun);
            theRunList.removeAt(anIndex);

            int aCount = theRunList.count();
            // save run count
            QFile aFile(dir.absoluteFilePath("R000.run"));

            aFile.open(QIODevice::WriteOnly);
            QTextStream output(&aFile);

            output << aCount;
            aFile.close();

            // save the run list
            QString theList = theRunList.join(" ");
            QFile bFile(dir.absoluteFilePath("R000.runs"));

            bFile.open(QIODevice::WriteOnly);
            QTextStream outputb(&bFile);

            outputb << theList;
            bFile.close();

           }
}

void  VariabilityWizard::readRunList(){
    QString aLine;

    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile aListFile(dir.absoluteFilePath("R000.runs"));

    // if the run file exists, find the last run
    if (aListFile.exists()){
        if (aListFile.open(QIODevice::ReadOnly))
        {
         QTextStream input(&aListFile);

         aLine = input.readLine();

         theRunList = aLine.split(" ");
         aListFile.close();
        }
        theLastRun = theRunList.last();
   } else {
        theLastRun = "";
    }
}
