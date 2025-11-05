
CONFIG += -static
QMAKE_LFLAGS += -static-libgcc -static-libstdc++

QT += widgets
QT += printsupport
INCLUDE += /usr/include
HEADERS		= VariabilityWizard.h \
    HPDVA/FilesDialog.h \
                  IntroPage.h         \
                  HPDVA/HPDVAToolsPage.h \
    HPDVA/HPDVARandomVariablesPage.h \
    HPDVA/HPDVADensityVariablePage.h \
    HPDVA/HPDVAConstraintVariablesPage.h \
    HPDVA/HPDVAOutputVariablesPage.h \
    HPDVA/HPDVASensitCheckPage.h \
    HPDVA/HPDVAOldProjectPage.h \
    HPDVA/HPDVAResultsPage.h \
    HPDVA/HPDVAPlotsPage.h \
    HPDVA/HPDVAOptionsPage.h \
    HPDVA/HPDVATavaAfterSensitResults.h \
    ClarificationDialog.h \
    HPDOpt/HPDOptToolsPage.h \
    HPDOpt/HPDOptVariableSelect.h \
    HPDOpt/HPDOptVariableDefine.h \
    HPDOpt/HPDOptVariableDistribution.h \
    HPDOpt/HPDOptOptionsPage.h \
    HPDOpt/HPDOptResultsPage.h \
    HPDOpt/HPDOptTargetPage.h \
    HPDOpt/HPDOptCases.h \
    HPDOpt/HPDOptPlotSetup.h \
    HPDOpt/HPDOptPlotData.h \
    HPDOpt/HPDOptPlot.h \
    HPDOpt/HPDOptZMeanResults.h \
    HPDOpt/HPDOptOldProject.h \
    HPDOW/HPDOWToolsPage.h \
    HPDOW/HPDOWOptionsPage.h \
    HPDOW/HPDOWResultsPage.h \
    HPDOW/HPDOWPlotData.h \
    HPDOW/HPDOWPlotDisplay.h \
    HPDOW/HPDOWModifyWeights.h \
    HPDOW/HPDOWOldProject.h \
    HPDVA/HPDVALinzFailureRate.h \
    HPDVA/HPDVAEnterCpkPage.h \
    HPDVA/HPDVACpkResultsPage.h \
    HPDM/HPDMzDataSubPage.h \
    HPDM/HPDMPlotsPage.h \
    HPDM/HPDMToolsPage.h \
    HPDM/HPDMOldProject.h \
    HPDM/HPDMStatisticsDialog.h \
    HPDOpt/MyTableWidgetItem.h \
    HPDOpt/Opt2.h \
    HPDOpt/HPDOptPrint.h \
    HPDVA/HPDVADensityDialog.h \
    HPDVA/HPDVAFRateDialog.h \
    HPDM/HPDMResultsDialog.h \
    HPDVA/HPDVAVariableDialog.h \
    HPDVA/HPDVAPrinterDialog.h \
    HPDOW/HPDOWPrint.h \
    HPDOpt/HPDOptPrinterDialog.h \
    HPD_OW_NoWt/HPDOWNoWtToolsPage.h \
    HPD_OW_NoWt/HPDOWNoWtResultsPage.h \
    HPD_OW_NoWt/HPDOWNoWtPrint.h \
    HPD_OW_NoWt/HPDOWNoWtPlotDisplay.h \
    HPD_OW_NoWt/HPDOWNoWtPlotData.h \
    HPD_OW_NoWt/HPDOWNoWtOptionsPage.h \
    HPD_OW_NoWt/HPDOWNoWtOldProject.h \
    HPD_OW_NoWt/HPDOWNoWtModifyWeights.h
RESOURCES	= VariabilityWizard.qrc
SOURCES		= main.cpp            \
    HPDVA/FilesDialog.cpp \
                  IntroPage.cpp       \
                 HPDVA/HPDVAToolsPage.cpp \
    VariabilityWizard.cpp \
    HPDVA/HPDVARandomVariablesPage.cpp \
    HPDVA/HPDVADensityVariablePage.cpp \
    HPDVA/HPDVAConstraintVariablesPage.cpp \
    HPDVA/HPDVAOutputVariablesPage.cpp \
    HPDVA/HPDVASensitCheckPage.cpp \
    HPDVA/HPDVAOldProjectPage.cpp \
    HPDVA/HPDVAResultsPage.cpp \
    HPDVA/HPDVAPlotsPage.cpp \
    HPDVA/HPDVAOptionsPage.cpp \
    HPDVA/HPDVATavaAfterSensitResults.cpp \
    ClarificationDialog.cpp \
    HPDOpt/HPDOptVariableDistribution.cpp \
    HPDOpt/HPDOptVariableSelect.cpp \
    HPDOpt/HPDOptVariableDefine.cpp \
    HPDOpt/HPDOptToolsPage.cpp \
    HPDOpt/HPDOptOptionsPage.cpp \
    HPDOpt/HPDOptResultsPage.cpp \
    HPDOpt/HPDOptTargetPage.cpp \
    HPDOpt/HPDOptCases.cpp \
    HPDOpt/HPDOptPlotSetup.cpp \
    HPDOpt/HPDOptPlotData.cpp \
    HPDOpt/HPDOptPlot.cpp \
    HPDOpt/HPDOptZMeanResults.cpp \
    HPDOpt/HPDOptOldProject.cpp \
    HPDOW/HPDOWToolsPage.cpp \
    HPDOW/HPDOWOptionsPage.cpp \
    HPDOW/HPDOWResultsPage.cpp \
    HPDOW/HPDOWPlotData.cpp \
    HPDOW/HPDOWPlotDisplay.cpp \
    HPDOW/HPDOWModifyWeights.cpp \
    HPDOW/HPDOWOldProject.cpp \
    HPDVA/HPDVALinzFailureRate.cpp \
    HPDVA/HPDVAEnterCpkPage.cpp \
    HPDVA/HPDVACpkResultsPage.cpp \
    HPDM/HPDMzDataSubPage.cpp \
    HPDM/HPDMPlotsPage.cpp \
    HPDM/HPDMToolsPage.cpp \
    HPDM/HPDMOldProject.cpp \
    HPDM/HPDMStatisticsDialog.cpp \
    HPDOpt/Opt2.c \
    HPDOpt/Compare.c \
    HPDOpt/Common.c \
    HPDOpt/AddPoint2.c \
    HPDOpt/AddPoint1.c \
    HPDOpt/Weight2.c \
    HPDOpt/Weight1.c \
    HPDOpt/HPDOptPrint.cpp \
    HPDVA/HPDVADensityDialog.cpp \
    HPDVA/HPDVAFRateDialog.cpp \
    HPDM/HPDMResultsDialog.cpp \
    HPDVA/HPDVAVariableDialog.cpp \
    HPDVA/HPDVAPrinterDialog.cpp \
    HPDOW/HPDOWprint.cpp \
    HPDOpt/HPDOptPrinterDialog.cpp \
    HPD_OW_NoWt/HPDOWNoWtToolsPage.cpp \
    HPD_OW_NoWt/HPDOWNoWtResultsPage.cpp \
    HPD_OW_NoWt/HPDOWNoWtprint.cpp \
    HPD_OW_NoWt/HPDOWNoWtPlotDisplay.cpp \
    HPD_OW_NoWt/HPDOWNoWtPlotData.cpp \
    HPD_OW_NoWt/HPDOWNoWtOptionsPage.cpp \
    HPD_OW_NoWt/HPDOWNoWtOldProject.cpp \
    HPD_OW_NoWt/HPDOWNoWtModifyWeights.cpp
# install
target.path = $$[PWD]/VariabilityWizard
sources.files = $$SOURCES $$HEADERS $$RESOURCES $$FORMS *.pro images *.qrc
sources.path = $$[PWD]/VariabilityWizard
INSTALLS += target sources

# OTHER_FILES += \
OTHER_FILES =  FRInfo/FRateInfo.htm

