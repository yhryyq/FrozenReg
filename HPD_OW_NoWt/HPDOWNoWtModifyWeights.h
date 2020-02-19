// copyright 2018 Variability Associates
#ifndef HPDOWNOWTMODIFYWEIGHTS_H
#define HPDOWNOWTMODIFYWEIGHTS_H
#include "VariabilityWizard.h"

class HPDOWNoWtModifyWeights : public QWizardPage
{
    Q_OBJECT

public:
    HPDOWNoWtModifyWeights(QWidget *parent = 0);
    QStringList getProjectRuns(){return projectRuns;}
    int getNumberDesignVariables();
    QStringList getFixedNames();
    QString getL1Digit(int j);
    QString getL2Digits(int j);
    bool getSpreadState(){ return spreadState; } // true if spread projects
    QStringList getVarNames(QString OWProject, QString aProject);
    QString getXName(QStringList theXs, QStringList theOptSelects, QString aProject, QStringList theNames);  //  variable name in user form for x axis for the project
    QString getYName(QStringList theYs, QStringList theOptSelects, QString aProject, QStringList theNames);
    //  variable name  in x0n form for x axis for the project
    QString getExternalXName(QStringList theXs, QStringList theOptSelects, QString aProject);
    QString getExternalYName(QStringList theYs, QStringList theOptSelects, QString aProject);
    bool getSigmaChecked(){return sigmaChecked;}  // true for sigma plot
    QStringList getXList(){ return xList;}
    QStringList getYList(){ return yList;}
    QStringList getNumberPointsList(){ return numberPointsList; }
    int nextId() const;
    void initializePage();
    bool validatePage();
    bool validateCurrentPage();
private:
     bool otherPage;
     bool spreadState;
     QDir currentDir;
     QDir homeDir;
     QString OWProjectName;
     QStringList theWeights;
     QString weightsFile;
     QString runsFile;
     QStringList projectVariables;
     QString analyticalFile;
     QString labFile;
     QString targetDataFile;
     QString V2DataFile;
     QString VSDataFile;
     QString Pt2DataFile;
     QString theRunFile;      // has the number of runs
     QString theRunListFile;  // has the list of runs
     QString theCurrentRun;
     QString thePreviousRun;
     QStringList projectRuns;
     QStringList theRunList;
     QStringList computationMethods;
     QStringList selectedNames;
     QList<int>   optionsList;
     QList<float> zLowsList;
     QList<float> zHighsList;
     QStringList X25Files;
     QStringList Y25Files;

     QString aSelectedProject;
     QString newProjectDirName;
     QString origOptProject;

     QList<QStringList> V2List;
     QStringList V2SubList;
     QStringList fixedNames;
     QStringList externalFixedNames;
     QStringList numberPointsList;
     QStringList fileNameList;
     QStringList externalNames;
     QList<bool> pointsOrdered;
     void defineLayout();
     bool createSigmaFileNameList();
     bool createSpreadFileNameList();
     // x25s.ans for a selected project name
     bool x25sFilesExist(QString aName);
     void copyFile(QString inputName, QString outputName);
     void findCommonPoints();
     QString createCommonPoints(QString commonPointsFile, QString pointsFileName);
     // Table of projects to set weights from
     void createWeightsTable();
     void fillWeightsTable();
     QStringList getExternalFixedNames();
     void xyswitch(QString fileName);
     QStringList getOWProjectWeights();
     QStringList getOWOptProjectRuns();
     void readRunList(QString projectName);

     void setSpreadState();
     void createOWPlotInfoTable();
     void fillOWPlotInfoTable();
     void setComputationMethodNumber(QString aProjectName);
     void setTargetLists(QString aProjectName, QString aRunNumber );
     void setV2List(QString aProjectName, QString aRunNumber);
     void setX25Files(QString aRunNumber);
     void setY25Files(QString aRunNumber);
     void createDirectionsTable();
     void fillDirectionsTable();
 //    void formResults();
     void formResultsSimple();  // writing OWRP file
     int AddPoint1(int option, float a, float b);  // made same as in Opt
     int AddPoint2(int option, float a, float b);  // made same as in Opt
     void printReport();
     void writeSingleLineFile(QString fileName, QString theData, QString project);
     void Compare( int k );

     int comm2;  // set by result of Cprptexe
     int comm3[5];
     int *l1, *l2;
     QString l1Digits, l2Digits;
     int *comm;
     int l0;

    void generatePlot();
    void fixForGrace( QString plotName, int numb );
    void generateDisplayPlot();
    void addString( QString aFile, QString aString );
    void addFile( QString aFileName, QString resultFileName );

    void massort(int n,int k, QString filename);
    void hpsort(unsigned long n,float *ra, int *id);
  //   void preparePointsOrdered(QString aProject, QString aRunNumber);
     void prepareXYLists(QString aProject, QString run);
     bool testXYLists();
     bool checkOtherSelected(QString fileName);

     QStringList getVarNames(QString aProject);  // variable names for a project, not run number dependent
     QString getXName(QString aProject, QStringList theNames);  //  variable name in user form for x axis for the project
     QString getYName(QString aProject, QStringList theNames);


     QLabel    *infoLabel;

     QStringList projectNames;
     QStringList projectWeights;

     QString varFileA, varFileB, varFileC;
     QStringList xList, yList;
     QString xName, yName;
     QString externalXName, externalYName;


     QRadioButton *sigmaRadioButton;
     QRadioButton *spreadRadioButton;

     QTableWidget *weightsTable;
     QTableWidget *directionsTable;
     QTableWidget *OWPlotInfoTable;
     QComboBox    *runsComboBox ;
     QList <QComboBox *> boxList;
     bool sigmaChecked;
     bool spreadChecked;
};

#endif // HPDOWNOWTMODIFYWEIGHTS_H
