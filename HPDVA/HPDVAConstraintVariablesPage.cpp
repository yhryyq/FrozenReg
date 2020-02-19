// copyright 2019 Variability Associates

#include <QtGui>
#include "VariabilityWizard.h"
#include "HPDVA/HPDVAToolsPage.h"
#include "HPDVA/HPDVARandomVariablesPage.h"
#include "HPDVA/HPDVAOldProjectPage.h"
#include "HPDVA/HPDVAConstraintVariablesPage.h"
#include "HPDVA/HPDVAResultsPage.h"

extern HPDVAToolsPage * HPDVAToolsPagePtr;
extern HPDVARandomVariablesPage *HPDVARandomVariablesPagePtr;
extern HPDVAOldProjectPage *HPDVAOldProjectPagePtr;
extern HPDVAConstraintVariablesPage *HPDVAConstraintVariablesPagePtr;
extern HPDVAResultsPage *HPDVAResultsPagePtr;

HPDVAConstraintVariablesPage::HPDVAConstraintVariablesPage(QWidget *parent)
    : QWizardPage(parent)
{
    homeDir = QDir::homePath();
    theConstraintNames << "za" << "zb" << "zc" << "zd" << "ze" << "zf" << "zg" << "zh" << "zi" << "zj" ;
    theConstraintOps << " < " << " > ";
    theConstraintLowerValues << " " << " " << " " << " " << " " << " " << " " << " " << " " << " ";
    theConstraintUpperValues << " " << " " << " " << " " << " " << " " << " " << " " << " " << " ";
    VariableComplete  << " " << " " << " " << " " << " " << " " << " " << " " << " " << " " << " ";

    theVariableFile        =  "R000.top";  // file for random variable data
    yetAnotherVariableFile = "R000.ntp";   // same as theVariableFile except for spaces
                                           // instead of commas
    anotherVariableFile    = "R000.ntop";  // same as theVariableFile except with there
                                           // are type 5 density distributions
    NumberConstraints = 0;

    tableValue = QString (tr("< ENTER value here >"));
}

void HPDVAConstraintVariablesPage::initializePage() {
     projectName = HPDVAToolsPagePtr->getVAprojectName();
     projectType = HPDVAToolsPagePtr->getVAtoolsName() ;
     NumberConstraints = 2;  // default value for FRate-2
     if (projectType == "FRate"){
         // for FRate, the maximum number constraints
         // is the number of variables -1
         MaxNumberConstraints = HPDVARandomVariablesPagePtr->getNumberVariables() - 1 ;
         createSpinBox();  // not created for FRate-2
     } else {
         // for FRate-2, maximum number constraints is 2
         MaxNumberConstraints = 2;
     }
     createProjectInfoTable();
     createWindowTitleTable();
     fillWindowTitleTable();
     createConstraintsTable();

     defineLayout();
     if (HPDVAToolsPagePtr->getProjectState() == HPDVAToolsPagePtr->testOldState() ){
         projectName = HPDVAOldProjectPagePtr->getVAprojectName();
     }else{
         projectName = HPDVAToolsPagePtr->getVAprojectName();
     }
     fillConstraintsTable();

     if (HPDVARandomVariablesPagePtr->getMasterState()){
            displayMasterConstraints();  // from a master file
     } else{
         if (HPDVAToolsPagePtr->getProjectState() == HPDVAToolsPagePtr->testNewState() ){
                fillConstraintsTable();
         }
         if (HPDVAToolsPagePtr->getProjectState() == HPDVAToolsPagePtr->testOldState() ||
             HPDVAToolsPagePtr->getProjectState() == HPDVAToolsPagePtr->testrerunState()){

             displayOldConstraints();
         }
     }
    // spin box connect after set
    fillProjectInfoTable();

    connect(constraintsTable, SIGNAL(itemChanged(QTableWidgetItem*)),
           this, SLOT(changeConstraint(QTableWidgetItem*)));
    if (projectType == "FRate"){
       connect(NumberConstraintsSpinBox, SIGNAL(valueChanged(int)), this,
            SLOT(changeNumberConstraints(int)));
    }
}

void HPDVAConstraintVariablesPage::defineLayout() {
    QVBoxLayout *layout = new QVBoxLayout;
    QScreen *screen = QGuiApplication::primaryScreen();
    QRect theDisplayRect = screen->availableGeometry();
    int theDisplayHeight = theDisplayRect.height();
    int theDisplayWidth = theDisplayRect.width();

    int aHeight;
    int aWidth;

    aHeight = (80*theDisplayHeight)/100; //int(0.80*theDisplayHeight);
    aWidth  = (85*theDisplayWidth)/100; //int(0.85*theDisplayWidth);

    layout->addWidget( projectInfoTable, 25 );
    layout->addWidget( windowTitleTable, 25 );
    layout->addWidget( constraintsTable, 400 );

    setLayout(layout);
    setTitle(tr("Define Constraints Page"));

    setMinimumSize(aWidth,aHeight);
    resize(aWidth,aHeight);
}

void HPDVAConstraintVariablesPage::createProjectInfoTable() {
    projectInfoTable = new QTableWidget(2,5);
    projectInfoTable->horizontalHeader()->hide();
    projectInfoTable->verticalHeader()->hide();
    projectInfoTable->setShowGrid(false);
    if (projectType == "FRate"){
            projectInfoTable->setCellWidget(0,4, NumberConstraintsSpinBox);  // row 0, col 4
    } // no spin box for FRate-2
}

void HPDVAConstraintVariablesPage::fillProjectInfoTable() {
    QTableWidgetItem *dummyWidgetItem;
    QTableWidgetItem *ToolSelected   = new QTableWidgetItem(tr("Tool You Selected: "));  // row 0, col 1
                      ToolSelected->setFlags(Qt::NoItemFlags);
                      ToolSelected->setTextColor(Qt::black);
    QTableWidgetItem *aToolItem      = new QTableWidgetItem(projectType);                // row 0, col 2
                      aToolItem->setFlags(Qt::NoItemFlags);
                      aToolItem->setTextColor(Qt::red);
    QTableWidgetItem *projectNameItem   = new QTableWidgetItem(tr("Project Name:  "));   // row 1, col 1
                      projectNameItem->setFlags(Qt::NoItemFlags);
                      projectNameItem->setTextColor(Qt::red);

    QTableWidgetItem *aProjectName      = new QTableWidgetItem(projectName);            // row 1, col 2
                      aProjectName->setFlags(Qt::NoItemFlags);
                      aProjectName->setTextColor(Qt::red);

    QTableWidgetItem *constraintsLabelItem = new QTableWidgetItem(tr("SELECT Number of z's which have constraints:"));        // row 1, col 3
                      constraintsLabelItem->setFlags(Qt::NoItemFlags);
                      constraintsLabelItem->setTextColor(Qt::red);
                      constraintsLabelItem->setBackgroundColor(Qt::cyan);

     for (int i = 0; i <= 4; i++){
          for (int j= 0; j <= 1; j++){
                dummyWidgetItem = new QTableWidgetItem("");
                dummyWidgetItem->setFlags(Qt::NoItemFlags);
                projectInfoTable->setItem(j, i, dummyWidgetItem);
           }
      }
        projectInfoTable->setItem(0, 1, ToolSelected);
        projectInfoTable->setItem(0, 2, aToolItem);
        projectInfoTable->setItem(1, 1, projectNameItem);
        projectInfoTable->setItem(1, 2, aProjectName);
        if (projectType == "FRate"){  // no label for FRate-2
           projectInfoTable->setItem(0, 3, constraintsLabelItem);
        }

        projectInfoTable->resizeColumnsToContents();

    projectInfoTable->resizeColumnsToContents();
}

void HPDVAConstraintVariablesPage::createWindowTitleTable() {
    windowTitleTable = new QTableWidget(2,2);
    windowTitleTable->horizontalHeader()->setDefaultSectionSize(200);
    windowTitleTable->horizontalHeader()->hide();
    windowTitleTable->verticalHeader()->hide();
    windowTitleTable->setShowGrid(false);
}

void HPDVAConstraintVariablesPage::fillWindowTitleTable() {
    QTableWidgetItem *dummyWidgetItem;
    QFont aFont;
    aFont.setItalic(true);
    QTextEdit *enterTextAreaA = new QTextEdit(this);
    QTextEdit *enterTextAreaB = new QTextEdit(this);

    QString s, s1, s2, s3, s4, s5;
    if (projectType == "FRate"){
        s1 = tr("<b><font color=red>ENTER</font>");
        s2 = tr("<font color=blue>  (ONLY)  </font>");
        s3 = tr("<font color=red>ONE value for EACH constraint variable such as&nbsp;&nbsp;za &gt; 100.0</font>");
        s4 = tr("<font color=blue>&nbsp;&nbsp;OR&nbsp;&nbsp;</font>");
        s5 = tr("<font color=red>&nbsp;&nbsp;za &lt; 100.0</font></b>");
        s  = s1+s2+s3+s4+s5;
        enterTextAreaA->resize(700,40);
        enterTextAreaA->setHtml(s);
        enterTextAreaA->setTextInteractionFlags(Qt::NoTextInteraction);

        s1 = tr("<b><font color=red>IF a constraint has</font>");
        s2 = tr("<font color=blue>  NO  </font>");
        s3 = tr("<font color=red>value, LEAVE the ENTER command alone.</font></b>");

        s  = s1+s2+s3;
        enterTextAreaB->resize(700,40);
        enterTextAreaB->setHtml(s);
        enterTextAreaB->setTextInteractionFlags(Qt::NoTextInteraction);

        //column 0
        for (int i = 0; i <= 1; i++){
              dummyWidgetItem = new QTableWidgetItem("");
              dummyWidgetItem->setFlags(Qt::NoItemFlags);
              windowTitleTable->setItem(i, 0, dummyWidgetItem);
        }
        windowTitleTable->setColumnWidth(1,700);
        windowTitleTable->setCellWidget(0,1, enterTextAreaA );
        windowTitleTable->setCellWidget(1,1, enterTextAreaB );

    } else {  //FRate-2
        s1 = tr("<b><font color=red>ENTER</font>");
        s2 = tr("<font color=blue>  (ONLY)  </font>");
        s3 = tr("<font color=red>ONE value for EACH constraint variable such as&nbsp;&nbsp;za &gt; 100.0</font>");
        s4 = tr("<font color=blue>&nbsp;&nbsp;AND&nbsp;&nbsp;</font>");
        s5 = tr("<font color=red>&nbsp;&nbsp;za &lt; 100.0</font></b>");
        s  = s1+s2+s3+s4+s5;
        enterTextAreaA->resize(700,40);
        enterTextAreaA->setHtml(s);
        enterTextAreaA->setTextInteractionFlags(Qt::NoTextInteraction);
        //column 0
        for (int i = 0; i <= 1; i++){

              dummyWidgetItem = new QTableWidgetItem("");
              dummyWidgetItem->setFlags(Qt::NoItemFlags);
              windowTitleTable->setItem(i, 0, dummyWidgetItem);

        }
        windowTitleTable->setColumnWidth(1,700);
        windowTitleTable->setCellWidget(0,1, enterTextAreaA );
        windowTitleTable->removeRow(1);
        windowTitleTable->setFixedHeight(40);
     }
}

void HPDVAConstraintVariablesPage::createConstraintsTable() {
    QStringList labels;

    labels << tr("Constraints") << tr("Constraint Values") ;

    constraintsTable = new QTableWidget;
    constraintsTable->horizontalHeader()->setDefaultSectionSize(90);
    constraintsTable->setColumnCount(2);
    constraintsTable->setHorizontalHeaderLabels(labels);
    constraintsTable->verticalHeader()->hide();
    constraintsTable->setShowGrid(false);
}

void HPDVAConstraintVariablesPage::fillConstraintsTable() {

  //  int row;
    QTableWidgetItem *theValue;
    QTableWidgetItem *theName;

    int aCount = constraintsTable->rowCount();
   // row = 0;

    for (int i = 0; i < aCount; i++)
    {
        constraintsTable->removeRow(0);
    }
    if (projectType == "FRate"){
        NumberConstraints =   NumberConstraintsSpinBox->text().toInt();
    } else {  // FRate-2
        NumberConstraints = 2;
    }

    QColor color( Qt::cyan );
    theValue = new QTableWidgetItem(tableValue);
    theValue->setBackgroundColor( color );

    // initially the names for the number of constraints
    for (int i = 0; i < NumberConstraints ; i++){

        theName = new QTableWidgetItem( theConstraintNames[i] + " < " );
        theName->setFlags(Qt::NoItemFlags);
        theName->setTextColor(Qt::red);
        constraintsTable->insertRow(2*i);

        theValue = new QTableWidgetItem( tableValue );
        theValue->setTextColor( Qt::red );
        theValue->setBackgroundColor( color );

        constraintsTable->setItem(2*i, 0, theName);
        constraintsTable->setItem(2*i, 1, theValue);

        constraintsTable->insertRow(2*i+1);

        theName = new QTableWidgetItem( theConstraintNames[i] + " > ");
        theName->setFlags(Qt::NoItemFlags);
        theName->setTextColor(Qt::red);

        theValue = new QTableWidgetItem( tableValue);
        theValue->setTextColor(Qt::red);
        theValue->setBackgroundColor( color );

        constraintsTable->setItem(2*i+1, 0, theName);
        constraintsTable->setItem(2*i+1, 1, theValue);
    }
    constraintsTable->resizeColumnsToContents ();
}

void  HPDVAConstraintVariablesPage::changeConstraint(QTableWidgetItem* theItem) {
   int row;  int col;
   col = theItem->column();
   row = theItem->row();

   if (col == 1)  // the constraints value
   {
       //even rows for "<" constraint
       if ( row % 2 )
       { theConstraintLowerValues[ row / 2 ]  = theItem->text();}
       else
       { theConstraintUpperValues[ row / 2 ]  = theItem->text();}
   }
}

void HPDVAConstraintVariablesPage::createSpinBox() {
    NumberConstraintsSpinBox = new QSpinBox();

    NumberConstraintsSpinBox->setRange(1, MaxNumberConstraints);
    NumberConstraintsSpinBox->setSingleStep(1);
    NumberConstraintsSpinBox->setValue(1);
    NumberConstraintsSpinBox->setWrapping(true);
}

void HPDVAConstraintVariablesPage::changeNumberConstraints(int n) {
    int oldNumber = NumberConstraints;
    NumberConstraints = n;
    if (oldNumber < NumberConstraints)
    {fillConstraintsTable();}
    if (oldNumber > NumberConstraints)
    {deleteConstraints(oldNumber-NumberConstraints);}
}

void  HPDVAConstraintVariablesPage::deleteConstraints(int numberToDelete) {
    int row = constraintsTable->rowCount();
    for (int i = 0; i < numberToDelete; i++)
    {
        constraintsTable->removeRow(row - 1);
        row = constraintsTable->rowCount();
        constraintsTable->removeRow(row - 1);
    }
}

int HPDVAConstraintVariablesPage::nextId() const {
    HPDVAConstraintVariablesPagePtr->resetButtons();
  //  HPDVAConstraintVariablesPagePtr->fillProjectInfoTable();
    if (HPDVAToolsPagePtr->getProjectState() == HPDVAToolsPagePtr->testOldState() ||
        HPDVAToolsPagePtr->getProjectState() == HPDVAToolsPagePtr->testrerunState()){

        HPDVAConstraintVariablesPagePtr->displayOldConstraints();
    }

    if(HPDVAConstraintVariablesPagePtr->outputsPageNext )
       return VariabilityWizard::HPD_VA_OutputVariables_Page;

    return VariabilityWizard::HPD_VA_ConstraintVariables_Page;
}

bool HPDVAConstraintVariablesPage::validatePage () {
    outputsPageNext = false;
    constraintsPageNext = false;
    CurrentVariableName = QString(" ");
    for (int i = 0; i < NumberConstraints; i++)
    {
            if( VariableComplete[i] == " ")   // Checking that it is not complete
            {
                CurrentVariableName = theConstraintNames[i];
                VariableComplete[i] = "c";  // indicating done
                i = NumberConstraints;
            }
    }
    if (!outputVariables() ) {return false;}
    if (!FRate2Check()) { //FRate-2 must have 2 constraints specified, za and zb
        // display message to user
         QMessageBox::warning(this, "", tr("Must have constraints on \n      za  AND  zb \n Important: Recall Condition for using FRate-2" ));

         return false;
    }
    outputsPageNext = true;
    return true ;
}

bool HPDVAConstraintVariablesPage::outputVariables() {
    int n;
    bool parameterCheck;
    // write to the Variable file  in the project
    // and to the "anotherVariable file"
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile varFile(dir.absoluteFilePath(theVariableFile));
    QFile anotherVarFile(dir.absoluteFilePath(anotherVariableFile));
    QFile yetAnotherVarFile(dir.absoluteFilePath(yetAnotherVariableFile));

    parameterCheck = true;

    if (varFile.open(QIODevice::WriteOnly) &&
            yetAnotherVarFile.open(QIODevice::WriteOnly)  &&
            anotherVarFile.open(QIODevice::ReadOnly) )
    {
      QTextStream output(&varFile);
      QTextStream anotherInput(&anotherVarFile);
      QTextStream yetAnotherOutput(&yetAnotherVarFile);

      QString lines;
      QString aLine;  // output line with commas

      lines = anotherInput.readAll();
      output << lines;

      // if there are constraints, add them to the variable file and the yetAnotherVariable file
      n = NumberConstraints;
      if (n >0){
          // have constraints, write them to the file
          bool okInt;
          bool okDouble;
          for (int i = 0; i < n; i++){
              if ( (theConstraintUpperValues[i] == tableValue &&
                    theConstraintLowerValues[i] == tableValue) ||
                   (theConstraintUpperValues[i] == "" &&
                    theConstraintLowerValues[i] == ""))
              {   parameterCheck = false; }  // one must have a value
              theConstraintUpperValues[i].toInt(&okInt);
              theConstraintUpperValues[i].toDouble(&okDouble);
              if ( okInt || okDouble) {
                  // have an upper value
                  aLine = " " + theConstraintNames[i] + " < " + theConstraintUpperValues[i] + "\n";
                  output << aLine;
                  yetAnotherOutput << aLine;
              } else {
                  //not good value, unless the value is table value or empty
                  if ( !(theConstraintUpperValues[i] == tableValue ||
                         theConstraintUpperValues[i] == "" ||
                         theConstraintUpperValues[i] == " ")){
                      parameterCheck = false;
                  }
              }
              theConstraintLowerValues[i].toInt(&okInt);
              theConstraintLowerValues[i].toDouble(&okDouble);
              if (  okInt || okDouble ) {
                  // have a lower value
                  aLine = " " + theConstraintNames[i] + " > " + theConstraintLowerValues[i] + "\n";
                  output << aLine;
                  yetAnotherOutput << aLine;
              } else {
                  //not good value, unless the value is  table value  or empty
                  if ( !(theConstraintLowerValues[i] == tableValue ||
                         theConstraintLowerValues[i] == "" ||
                         theConstraintLowerValues[i] == " "
                         ) ){
                      parameterCheck = false;
                  }
              }
              if (!parameterCheck){

                      QMessageBox::warning(this, "", tr("Specified values for the Constraint ") +
                                           theConstraintNames[i] + " are not valid. Please correct!");
                      return false;
              }

          }  // end i
      }
      varFile.close();
      yetAnotherVarFile.close();

   } else {
        QMessageBox::warning(this, "", tr("Unable to open files. Please correct!" ));
        return false;
   }// end if open
   return true;
}

void HPDVAConstraintVariablesPage::displayOldConstraints() {

     QDir dir(homeDir.absoluteFilePath(projectName));

     QString fileName;
     QString runNumber = HPDVAResultsPagePtr->getPreviousToolRun();
     NumberConstraints = 0;

     QString constraintName;

     int currentVariableIndex = 0;

     // empty the table
     int aCount = constraintsTable->rowCount();
     for (int i = 0; i < aCount; i++)
     {
         constraintsTable->removeRow(0);
     }

     // read  from the file in the project
     fileName = theVariableFile + ".run" +runNumber;
     QFile varFile(dir.absoluteFilePath(fileName));
     if (varFile.open(QIODevice::ReadOnly))
     {
       QTextStream input(&varFile);
       QString aLine;
       QStringList firstSplit;
       QStringList list;  // just to take off blanks from the variable name

       for (int i=0; i < MaxNumberConstraints; i++){
           theConstraintUpperValues[i]=tableValue;
           theConstraintLowerValues[i]=tableValue;
       }
       while (!input.atEnd()){
          aLine = input.readLine();
          if ((aLine.contains("<")) || (aLine.contains(">"))) {  // test for constraint line
             firstSplit = aLine.split(QRegExp("[<,>]"));
             constraintName = firstSplit[0];
             list = constraintName.split(QRegExp("\\s+"),QString::SkipEmptyParts);
             if (list.size() > 0)
                constraintName= list[0];
             for (int i=0; i < MaxNumberConstraints; i++){
                 if (constraintName == theConstraintNames[i]){
                     CurrentVariableName = constraintName;
                     currentVariableIndex = i;
                 }
             }

             if (aLine.contains("<"))
                 theConstraintUpperValues[currentVariableIndex]= firstSplit[1];
             if (aLine.contains(">"))
                 theConstraintLowerValues[currentVariableIndex]= firstSplit[1];

             VariableComplete[NumberConstraints] = "c";  // indicating done
             NumberConstraints=currentVariableIndex+1;
          }
       }
      varFile.close();
     }
      // display the constraints
   //  int row;

     QTableWidgetItem *theUpperValue;
     QTableWidgetItem *theLowerValue;
     QTableWidgetItem *theName;

 //    row = 0;

     if (projectType == "FRate"){
        NumberConstraintsSpinBox->setValue(NumberConstraints);
     }
     for (int i = 0; i < NumberConstraints ; i++){
         theName = new QTableWidgetItem( theConstraintNames[i] + " < ");
         theName->setFlags(Qt::NoItemFlags);
         theName->setTextColor(Qt::red);
         constraintsTable->insertRow(2*i);
         theUpperValue = new QTableWidgetItem( theConstraintUpperValues[i] );
         theUpperValue->setTextColor(Qt::red);
         constraintsTable->setItem(2*i, 0, theName);
         constraintsTable->setItem(2*i, 1, theUpperValue);
         constraintsTable->insertRow(2*i+1);
         theName = new QTableWidgetItem( theConstraintNames[i] + " > ");
         theName->setFlags(Qt::NoItemFlags);
         theName->setTextColor(Qt::red);
         theLowerValue = new QTableWidgetItem( theConstraintLowerValues[i] );
         theLowerValue->setTextColor(Qt::red);
         constraintsTable->setItem(2*i+1, 0, theName);
         constraintsTable->setItem(2*i+1, 1, theLowerValue);
     }
     constraintsTable->resizeColumnsToContents ();
}

void HPDVAConstraintVariablesPage::displayMasterConstraints() {

     QString masterFile = QDir::homePath() + "/MF/MasterFiles/"
             + HPDVARandomVariablesPagePtr->getMasterFileName();
     int NumberMasterConstraints = 0;
     QString constraintName;
     int currentVariableIndex = 0;
     // read  from the file in the MF directory
     QFile varFile(homeDir.absoluteFilePath(masterFile));
     if (varFile.open(QIODevice::ReadOnly))
     {
       QTextStream input(&varFile);
       QString aLine;
       QStringList firstSplit;
       QStringList list;  // just to take off blanks from the variable name

       for (int i=0; i < MaxNumberConstraints; i++){
           theConstraintUpperValues[i]="";
           theConstraintLowerValues[i]="";
       }
       while (!input.atEnd()){
          aLine = input.readLine();
          if ((aLine.contains("<")) || (aLine.contains(">"))) {  // test for constraint line

             firstSplit = aLine.split(QRegExp("[<,>]"));
             constraintName = firstSplit[0];
             list = constraintName.split(QRegExp("\\s+"),QString::SkipEmptyParts);
             if (list.size() > 0)
                constraintName= list[0];
             for (int i=0; i < MaxNumberConstraints; i++){

                 if (constraintName == theConstraintNames[i]){
                     CurrentVariableName = constraintName;
                     currentVariableIndex = i;
                 }
             }

             if (aLine.contains("<")){
                 theConstraintUpperValues[currentVariableIndex]= firstSplit[1];
                 VariableComplete[NumberMasterConstraints] = "c";  // indicating done
                 NumberMasterConstraints=currentVariableIndex+1;
             }
             if (aLine.contains(">")){
                 theConstraintLowerValues[currentVariableIndex]= firstSplit[1];
                 VariableComplete[NumberMasterConstraints] = "c";  // indicating done
                 NumberMasterConstraints=currentVariableIndex+1;

             }
       //      VariableComplete[NumberMasterConstraints] = "c";  // indicating done
       //      NumberMasterConstraints=currentVariableIndex+1;
          }
       }
      varFile.close();
     }
      // display the constraints

 //    int row;
     if (NumberMasterConstraints > 0){
     QTableWidgetItem *theUpperValue;
     QTableWidgetItem *theLowerValue;
     QTableWidgetItem *theName;

  //   row = 0;
     if (projectType == "FRate"){
        NumberConstraintsSpinBox->setValue(NumberConstraints);
     }
     for (int i = 0; i < NumberConstraints ; i++){
         theName = new QTableWidgetItem( theConstraintNames[i] + " < ");
         theName->setFlags(Qt::NoItemFlags);
         theName->setTextColor(Qt::red);
         constraintsTable->insertRow(2*i);
         theUpperValue = new QTableWidgetItem( theConstraintUpperValues[i] );
         theUpperValue->setTextColor(Qt::red);
         constraintsTable->setItem(2*i, 0, theName);
         constraintsTable->setItem(2*i, 1, theUpperValue);
         constraintsTable->insertRow(2*i+1);
         theName = new QTableWidgetItem( theConstraintNames[i] + " > ");
         theName->setFlags(Qt::NoItemFlags);
         theName->setTextColor(Qt::red);
         theLowerValue = new QTableWidgetItem( theConstraintLowerValues[i] );
         theLowerValue->setTextColor(Qt::red);
         constraintsTable->setItem(2*i+1, 0, theName);
         constraintsTable->setItem(2*i+1, 1, theLowerValue);
     }
     }
     constraintsTable->resizeColumnsToContents ();
}

void HPDVAConstraintVariablesPage::resetButtons() {
    QList<QWizard::WizardButton> buttonlayout;
    buttonlayout << QWizard::Stretch  << QWizard::BackButton
                 << QWizard::NextButton << QWizard::CancelButton ;
    wizard()->setButtonLayout( buttonlayout );
}

bool HPDVAConstraintVariablesPage::FRate2Check() {
        bool result = false;
        if ( projectType == "FRate" ) {
            result = true;  // no check here for FRate
        } else {
            // check there are constraints
             if (NumberConstraints == 2){
                 // have constraints, check that at least one value for each constraint

                     if ( (valid ( theConstraintUpperValues[0] ) ||
                           valid ( theConstraintLowerValues[0] ) )  &&
                          (valid ( theConstraintUpperValues[1] ) ||
                           valid ( theConstraintLowerValues[1] ))) {
                         result = true;   // both must have a valid value
                      } else {
                         result = false;
                      }
             } else {
                 result = false;
             }
       }
        return result;
}

bool HPDVAConstraintVariablesPage::valid(QString aValue) {
    return (aValue != tableValue &&
            aValue != "" &&
            aValue != " ");
}
