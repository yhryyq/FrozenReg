// copyright 2020 Variability Associates

#include "VariabilityWizard.h"
#include "HPDVA/HPDVAToolsPage.h"
#include "HPDVA/HPDVARandomVariablesPage.h"
#include "HPDVA/HPDVAOutputVariablesPage.h"
#include "HPDVA/HPDVAOldProjectPage.h"
#include "HPDVA/HPDVAResultsPage.h"
#include "HPDVA/HPDVATavaAfterSensitResults.h"
#include "HPDVA/HPDVAPlotsPage.h"
#include <QRegExp>
#include <QSyntaxHighlighter>
#include <QAbstractItemView>

extern HPDVAToolsPage * HPDVAToolsPagePtr;
extern HPDVARandomVariablesPage *HPDVARandomVariablesPagePtr;
extern HPDVAOutputVariablesPage *HPDVAOutputVariablesPagePtr;
extern HPDVAResultsPage *HPDVAResultsPagePtr;
extern HPDVAPlotsPage *HPDVAPlotsPagePtr;
extern HPDVAOldProjectPage *HPDVAOldProjectPagePtr;
extern HPDVATAVAResultsPage *HPDVATAVAResultsPagePtr;

HPDVAPlotsPage::HPDVAPlotsPage(QWidget *parent)
    : QWizardPage(parent)
{
    homeDir           = QDir::homePath();
    theCumPlotFile    = "outcum.jpeg";
    theDenPlotFile    = "outden.jpeg";
    theDenFile        = "R000.den";
    theVariablesFile  = "R000.var";   // names of random variables
    theRunFile        = "R000.run";
    theSavedFile      = "SavedName.txt";
    theAdjustedDenFile = "R000.DENA";
    theHighContribFile = "highContrib.txt";
    thePearsonFile     = "pearsonformula.txt";
    theHistogramFile   = "Hist.den";

    createProjectInfoTable();
    createPlotsArea();
    defineLayout();
}

void HPDVAPlotsPage::defineLayout(){
    QScreen *screen = QGuiApplication::primaryScreen();
    QRect theDisplayRect = screen->availableGeometry();
    int theDisplayHeight = theDisplayRect.height();
    int theDisplayWidth = theDisplayRect.width();

    int aHeight;
    int aWidth;

    aHeight = (80*theDisplayHeight)/100; //int(0.80*theDisplayHeight);
    aWidth  = (85*theDisplayWidth)/100; //int(0.85*theDisplayWidth);

    QVBoxLayout *layout = new QVBoxLayout;

    layout->addWidget(projectInfoTable, 2);
    layout->addWidget(plotsTable, 5);

    setLayout(layout);

    setTitle(tr("Analysis Plots"));

    setMinimumSize(aWidth,aHeight);
    resize(aWidth,aHeight);
}

void HPDVAPlotsPage::initializePage() {
    QTableWidgetItem *dummyWidgetItem;
    QString  theVariablesNames;
    QString inputProjectType;

    inputProjectType = HPDVAToolsPagePtr->getVAtoolsName() ;
    theReturnPage = VariabilityWizard::HPD_VA_Results_Page;
    oldState = HPDVAToolsPagePtr->getProjectState() == HPDVAToolsPagePtr->testOldState();
    executeTava = false;
    highContribState = false;
    projectType = inputProjectType;
    theRunNumber = "1";
    // set project name
    if ( oldState ){
        projectName = HPDVAOldProjectPagePtr->getVAprojectName();

        // it is a high Contributor if highContribFile exists
        QDir dir(homeDir.absoluteFilePath(projectName));

        QFile hcRunFile(dir.absoluteFilePath(theHighContribFile));
        if (hcRunFile.exists()){
            highContribState = true;
            projectName = HPDVATAVAResultsPagePtr->getTAVAProjectName();
            doubleName  = HPDVATAVAResultsPagePtr->getDoubleName();
            // change to execute TAVA
            executeTava = true;
            projectType = "TAVA";
            theRunNumber = "1";
            theReturnPage = VariabilityWizard::HPD_VA_TAVAResults_Page;
        } else {
            theRunNumber = HPDVAResultsPagePtr->getCurrentToolRun();
        }
    } else {
        // new project
        projectName = HPDVAToolsPagePtr->getVAprojectName();
        QDir dir(homeDir.absoluteFilePath(projectName));

        QFile hcRunFile(dir.absoluteFilePath(theHighContribFile));

        if (hcRunFile.exists()){
            highContribState = true;
        }

        if ((inputProjectType == "Sensit") || highContribState ){
             // change to execute TAVA
             projectType = "TAVA";
             projectName = HPDVAResultsPagePtr->getTAVAProjectName();
             highContribState = true;
             projectName = HPDVATAVAResultsPagePtr->getTAVAProjectName();
             doubleName  = HPDVATAVAResultsPagePtr->getDoubleName();
             theReturnPage = VariabilityWizard::HPD_VA_TAVAResults_Page;
             theRunNumber = "1";
        } else {
            theRunNumber = HPDVAResultsPagePtr->getCurrentToolRun();
      }
   }

   for (int i = 0; i <= 7; i++){
        for (int j= 0; j <= 2; j++){
          dummyWidgetItem = new QTableWidgetItem("");
          dummyWidgetItem->setFlags(Qt::NoItemFlags);
          projectInfoTable->setItem(j, i, dummyWidgetItem);
        }
   }

    theVariablesNames = getVariableNames();

    denFileName  = new QTableWidgetItem(tr("ENTER New Name Here"));

    denFileName->setTextColor(Qt::red);
    denFileName->setBackgroundColor(Qt::cyan);

    projectInfoTable->setItem(1,6,denFileName);
    projectInfoTable->item(1,6)->setFlags(Qt::ItemIsSelectable | Qt::ItemIsEditable | Qt::ItemIsEnabled );
    someSpace = new QTableWidgetItem("     ");
    someSpace->setFlags(Qt::NoItemFlags);

    anotherLabel = new QTableWidgetItem(tr("CLICK Next to Save, Edit, Print, ...")); // row 2, col 6

    anotherLabel->setTextColor(Qt::red);
    // making the information not selectable
    anotherLabel->setFlags(Qt::NoItemFlags);
    // add some spaces before column 6
    projectInfoTable->setItem(0,5, someSpace);

    projectInfoTable->setItem(2,6, anotherLabel);
    copyInfo1 = new QTableWidgetItem(tr("Your density distribution, renamed OR not, is stored in the DEN directory."));  // row 0, col 6
    copyInfo1->setFlags(Qt::NoItemFlags);
    copyInfo1->setTextColor(Qt::black);
    QTableWidgetItem *ToolSelected   = new QTableWidgetItem(tr("Tool You Selected: "));    // row 0, col 1
                      ToolSelected->setFlags(Qt::NoItemFlags);
                      ToolSelected->setTextColor(Qt::black);
    QTableWidgetItem *aToolItem      = new QTableWidgetItem(projectType);                // row 0, col 2
                      aToolItem->setFlags(Qt::NoItemFlags);
                      aToolItem->setTextColor(Qt::red);

    QTableWidgetItem *projectRunItem = new QTableWidgetItem( tr("Run Number:  "));       // row 1, col 1
                      projectRunItem->setFlags(Qt::NoItemFlags);
                      projectRunItem->setTextColor(Qt::black);

    QTableWidgetItem *projectNameItem   = new QTableWidgetItem(tr("Project Name:  "));   // row 0, col 3
                      projectNameItem->setFlags(Qt::NoItemFlags);
                      projectNameItem->setTextColor(Qt::black);

    QTableWidgetItem *aProjectName      = new QTableWidgetItem(projectName);             // row 0, col 4
                      aProjectName->setFlags(Qt::NoItemFlags);
                      aProjectName->setTextColor(Qt::red);

    QTableWidgetItem *variablesNameItem = new QTableWidgetItem(tr("RV Names: "));        // row 1, col 3
                      variablesNameItem->setFlags(Qt::NoItemFlags);
                      variablesNameItem->setTextColor(Qt::black);

    QTableWidgetItem *aVariablesList    = new QTableWidgetItem(theVariablesNames);       // row 1, col 4
                      aVariablesList->setFlags(Qt::NoItemFlags);
                      aVariablesList->setTextColor(Qt::red);

    projectInfoTable->setItem(0, 1, ToolSelected);
    projectInfoTable->setItem(0, 2, aToolItem);

    projectInfoTable->setItem(1, 1, projectRunItem);

    projectInfoTable->setItem(0, 3, projectNameItem);
    projectInfoTable->setItem(0, 4, aProjectName);
    if ( highContribState ){
        projectInfoTable->item(0,4)->setText(doubleName);
    }

    projectInfoTable->setItem(1, 3, variablesNameItem);
    projectInfoTable->setItem(1, 4, aVariablesList);

    projectInfoTable->setItem(0, 6, copyInfo1);

    projectInfoTable->resizeColumnsToContents();
    QList<QWizard::WizardButton> buttonlayout;
    buttonlayout << QWizard::Stretch  << QWizard::NextButton
          << QWizard::CancelButton ;
    wizard()->setButtonLayout(buttonlayout);
    setButtonText(QWizard::CancelButton, "Exit");
    displayPlots();
}

int HPDVAPlotsPage::nextId() const {
    HPDVAPlotsPagePtr->displayPlots();
    return theReturnPage;
}

void HPDVAPlotsPage::createProjectInfoTable() {
     projectInfoTable = new QTableWidget(4,8);
     projectInfoTable->horizontalHeader()->setDefaultSectionSize(90);
     projectInfoTable->horizontalHeader()->hide();
     projectInfoTable->verticalHeader()->hide();
     projectInfoTable->setShowGrid(false);
     projectInfoTable->setMaximumHeight(100);
}

void HPDVAPlotsPage::createPlotsArea() {
    plotsTable = new QTableWidget(2,1);
    anImage = new QLabel();
    anotherImage = new QLabel();

    anImage->setBackgroundRole(QPalette::Base);
    anImage->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);
    anImage->setScaledContents(true);

    anotherImage->setBackgroundRole(QPalette::Base);
    anotherImage->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);
    anotherImage->setScaledContents(true);

    plotsTable->horizontalHeader()->setDefaultSectionSize(90);
    plotsTable->horizontalHeader()->hide();
    plotsTable->verticalHeader()->hide();
    plotsTable->setCellWidget(0,0, anImage);
    plotsTable->setCellWidget(1,0, anotherImage);
    plotsTable->setShowGrid(false);
    plotsTable->setVerticalScrollMode(QAbstractItemView::ScrollPerPixel);
}

void HPDVAPlotsPage::displayPlots() {
    QDir dir(homeDir.absoluteFilePath(projectName));

    bool doNotDisplay = false;  // when true do not display cum
                                // set true for Linz-2
    // plots in outcum.jpeg and outden.jpeg
    double scaleFactor;

    QFont font("Monospace");
    font.setStyleHint(QFont::TypeWriter);

    QTableWidgetItem *aProjectRun;

    QString inputProjectType;
    inputProjectType = HPDVAToolsPagePtr->getVAtoolsName() ;

    if ( highContribState ){
        theRunNumber = "1";
        projectName  = HPDVATAVAResultsPagePtr->getTAVAProjectName();
        projectType  = "TAVA";
        doubleName   = HPDVATAVAResultsPagePtr->getDoubleName();
    } else {
        theRunNumber = HPDVAResultsPagePtr->getCurrentToolRun();
        projectName  = HPDVAResultsPagePtr->getProjectName();
        projectType  = HPDVAToolsPagePtr->getVAtoolsName();
    }
    aProjectRun    = new QTableWidgetItem( theRunNumber );    // row 1, col 2
    aProjectRun->setFlags(Qt::NoItemFlags);
    aProjectRun->setTextColor(Qt::red);
    projectInfoTable->setItem(1, 2, aProjectRun);

    QFile aFile(dir.absoluteFilePath(theDenPlotFile + ".run" + theRunNumber));
    QFile bFile( dir.absoluteFilePath(theCumPlotFile + ".run" + theRunNumber));

    if (aFile.exists()){  // display the density plot
        // set the information to save the file
        setTitle ("Analysis Plots");
        projectInfoTable->item(1,6)->setText(tr("ENTER Optional New Name Here"));
        projectInfoTable->item(0,6)->setText(tr("Your density distribution, renamed OR not, is stored in the DEN directory."));
        projectInfoTable->item(0,6)->setTextColor(Qt::black);

    //    projectInfoTable->item(1,6)->setText(tr("a new name to be saved in your DEN directory."));
        projectInfoTable->item(1,6)->setBackgroundColor(Qt::cyan);

        projectInfoTable->item(2,6)->setText(tr("CLICK Next to Save, Edit, Print, ..."));
        projectInfoTable->item(2,6)->setTextColor(Qt::red);
        QString fileName = dir.absoluteFilePath(theDenPlotFile + ".run" + theRunNumber);
        QImage image(fileName);
        if (image.isNull()) {
             QMessageBox::information(this, tr("Image Viewer"),
                                            tr("Cannot load %1.").arg(fileName));
             return;
        }
        anImage->setPixmap(QPixmap::fromImage(image));
        scaleFactor = 1.0;

        anImage->adjustSize();
        anImage->resize(scaleFactor * anImage->pixmap()->size());

        plotsTable->resizeColumnsToContents();
        plotsTable->resizeRowsToContents();
    } else {
        setTitle ("Analysis Plot");
        projectInfoTable->item(2,6)->setText(" ");
        projectInfoTable->item(0,6)->setText(" ");
        projectInfoTable->item(1,6)->setText(" ");
        projectInfoTable->item(2,6)->setBackgroundColor(Qt::white);
        anImage->clear();
        plotsTable->resizeColumnsToContents();
        plotsTable->resizeRowsToContents();
    }
    // do not display the cum for Linz-2, just display the density
    if (projectType == "Linz"){
        doNotDisplay = !(HPDVAResultsPagePtr->getAllNormal());
    }

    if (bFile.exists() && !doNotDisplay){  // display the cum file

        QString fileName = dir.absoluteFilePath(theCumPlotFile + ".run" + theRunNumber);
        QImage image(fileName);
        if (image.isNull()) {
            QMessageBox::information(this, tr("Image Viewer"),
                                           tr("Cannot load %1.").arg(fileName));
            return;
        }
        anotherImage->setPixmap(QPixmap::fromImage(image));
        //    scaleFactor = 1.0;
        scaleFactor = 0.5;

        anotherImage->resize(scaleFactor * anotherImage->pixmap()->size());
        anotherImage->adjustSize();

        plotsTable->resizeColumnsToContents();
        plotsTable->resizeRowsToContents();
     }
  }

bool HPDVAPlotsPage::validatePage() {
    // get the density file name
    QString nameToTest = projectInfoTable->item(1,6)->text();
    // test for entry in name field for density file save
    // and if MMT also save the histogram and the pearson fit
    if (nameToTest == " " || nameToTest == "" ) {
        return true;
    }
    return saveFile( nameToTest );
}

bool HPDVAPlotsPage::testAndSave(QString nameToTest, QString aDir, QString projectFile, QString nameToSave, QString warnMsg){
    QString theFile;
    QString fileToCopy= QDir::homePath() + "/" + projectName + "/" + projectFile;
    // first test for an entry
    if ((nameToTest == "") || (nameToTest == " ") || (nameToTest == tr("ENTER Optional New Name Here"))) {
        // when any of these cases, use the project name for the DEN directory
        if (aDir == "DEN"){
            nameToTest = projectName;
            if (nameToSave.endsWith(".DENA")){
                nameToSave = QDir::homePath() + "/" + aDir + "/" + projectName + ".run" + theRunNumber + ".DENA" ;
            }
            if (nameToSave.endsWith(".den") ){
                if (nameToSave.endsWith("Hist.den")){
                    nameToSave = QDir::homePath() + "/" + aDir + "/" + projectName + "Hist.run" + theRunNumber + ".den" ;
                } else {
                    nameToSave = QDir::homePath() + "/" + aDir + "/" + projectName + ".run" + theRunNumber + ".den" ;
                }
            }

         }
        if (aDir == "FCN"){
            nameToTest = projectName;
            nameToSave = QDir::homePath() + "/" + aDir + "/" + projectName + ".run" + theRunNumber + ".txt" ;
        }

        theFile = nameToSave;
        QFile savedFile(theFile);
        // if these files exist, remove to update
        {
            QFile aFile(theFile);

            if (aFile.exists()){
                aFile.remove();  // to update the file
            }

        }

    } else {
        theFile = QDir::homePath()  + "/" + aDir + "/"  + nameToSave;

        // in this case, if the files exist, warn to chose another name
        QFile savedFile(theFile);
        if (savedFile.exists()){
            // error out to stay on page
            //user needs to enter a different name
            QMessageBox::warning(this, "", warnMsg);
            return false;
        }
        nameToSave = theFile;
    }
    // write the file
    QFile copyOK(fileToCopy + ".run" + theRunNumber);
    copyOK.copy(nameToSave);  // write if test ok

    return true;
}


// saves the density file in the DEN directory with a new name
// normally it is R000.den that is saved, but in the case of a
// Tava after Sensit, it is also the R000.DENA file that is saved.
bool HPDVAPlotsPage::saveFile( const QString &fileName ) {
    QDir  projectDir( homeDir.absoluteFilePath( projectName ));
    QFile denFile(projectDir.absoluteFilePath(theDenFile +  ".run" + theRunNumber));

    QFile adjustedDenFile(projectDir.absoluteFilePath(theAdjustedDenFile +  ".run" + theRunNumber));

    QString theFile = QDir::homePath() + "/DEN/" + fileName;
    QString thePrunedFile = projectName + ".den";
 //   QString theHisogramFile =
 //   QString theFormulaFile =       newName  = QDir::homePath() + "/FCN/" + nameToTest + ".txt.run" + theRunNumber;

    QString theAdjustedFile = QDir::homePath() + "/DEN/" + fileName;

    QString nameToTest = fileName;
    QString warnForDen = tr("There is already a saved density file with this name. \nPlease enter another name !");
    QString warnForFormula = tr("There is already a saved formula file with this name. \nPlease enter another name !");
    //
    if (projectType != "MMT"){
         QString nameToSave = nameToTest  + ".den" ;
    //    QString nameToSave = nameToTest  + ".run" + theRunNumber + ".den" ;
     //    theFile = QDir::homePath() + "/" + aDir + "/" + nameToTest + ".run" + theRunNumber + ".den" ;
        if (!testAndSave(nameToTest, "DEN", theDenFile, nameToSave, warnForDen)) return false; // error out if duplicate name
        // now for the adjusted density
        nameToSave = nameToTest + ".DENA";
        if (adjustedDenFile.exists()){
            if (!testAndSave(nameToTest, "DEN", theAdjustedDenFile, nameToSave, warnForDen)) return false;
        }

    } else {
       // MMT uses pruned file, a pearson fit file, a histogram file
       QString newName;
       QString anotherNewName;
       QFile formulaFile(projectDir.absoluteFilePath( "pearsonformula.txt.run" + theRunNumber));
       QFile newHistFile(projectDir.absoluteFilePath( "Hist.den.run" + theRunNumber));
       QFile prunedFile(projectDir.absoluteFilePath( projectName + ".den.run" + theRunNumber));
       // DEN
       newName = nameToTest + ".den";
       if (!testAndSave(nameToTest, "DEN", thePrunedFile, newName, warnForDen)) return false;
       // now for the histogram
       newName = nameToTest + "Hist.den";
       if (!testAndSave(nameToTest, "DEN", theHistogramFile, newName, warnForDen)) return false;
       // FCN
       newName = nameToTest + ".txt";
       if (!testAndSave(nameToTest, "FCN" , thePearsonFile, newName,  warnForFormula)) return false;
    }
   /*
    // first test for an entry
    if ((nameToTest == "") || (nameToTest == " ") || (nameToTest == tr("ENTER Optional New Name Here"))) {
        // when any of these cases, use the project name
        nameToTest = projectName;
        theFile = QDir::homePath() + "/DEN/" + nameToTest + ".run" + theRunNumber + ".den" ;
        theAdjustedFile = QDir::homePath() + "/DEN/" + nameToTest + ".run" + theRunNumber  + ".DENA";
        QFile savedFile(theFile);
        // if these files exist, remove to update
        {
            QFile aFile(theFile);
            QFile bFile(theAdjustedFile);
            if (aFile.exists()){
                aFile.remove();  // to update the file
            }
            if (bFile.exists()){
                bFile.remove();  // to update the file
            }

        }

    } else {
        theFile = QDir::homePath() + "/DEN/" + nameToTest + ".den";
        theAdjustedFile = QDir::homePath() + "/DEN/" + nameToTest + ".DENA"  ;
        // in this case, if the files exist, warn to chose another name
        QFile savedFile(theFile);
        if (savedFile.exists()){
            // error out to stay on page
            //user needs to enter a different name
            QMessageBox::warning(this, "", "There is already a saved density file with this name. \nPlease enter another name !");
            return false;
        }

    }

    QFile savedFile(theFile);
    // test that a file does not exist with that name

////    if (savedFile.exists()){
////        // error out to stay on page
        //user needs to enter a different name
////        QMessageBox::warning(this, "", "There is already a saved density file with this name. \nPlease enter another name !");
////        return false;
///    }
    // save file or files in DEN directory


    if ( projectType != "MMT" ) {
         denFile.copy(theFile);  // MMT uses pruned file
    }

    if (adjustedDenFile.exists()){

            QFile aFile(theAdjustedFile);
      //      if (aFile.exists()){
     //           aFile.remove();  // to update the file
    //        }

        adjustedDenFile.copy(theAdjustedFile);
    }

    // save the Histogram and the Pearson System fit when MMT
    // also save the pruned density
    if ( projectType == "MMT" ) {
        QString newName;
        QString anotherNewName;
        QFile formulaFile(projectDir.absoluteFilePath( "pearsonformula.txt.run" + theRunNumber));
        QFile newHistFile(projectDir.absoluteFilePath( "Hist.den.run" + theRunNumber));
        QFile prunedFile(projectDir.absoluteFilePath( projectName + ".den.run" + theRunNumber));
        newName  = QDir::homePath() + "/FCN/" + nameToTest + ".txt.run" + theRunNumber;
        anotherNewName = QDir::homePath() + "/DEN/" + nameToTest + ".den.run" + theRunNumber;
        // test if the project has a formula file to copy to the FCN directory
        if (formulaFile.exists()){
            if ( nameToTest == projectName ) {
                newName = QDir::homePath() + "/FCN/" + nameToTest + ".run" + theRunNumber + ".txt";
                // if that name exists in the FCN directory, remove before copy
                {
                   QFile testCopy(newName);
                   if (testCopy.exists()) testCopy.remove();  // to update
                   formulaFile.copy( newName );
                }
            } else {
                // but if the file exists when the user supplies a name, error out
                newName = QDir::homePath() + "/FCN/" + nameToTest  + ".txt";
                 QFile testCopy(newName);
                 if (testCopy.exists()) {
                     // error out to stay on page
                        //user needs to enter a different name
                       QMessageBox::warning(this, "", "There is already a saved formula file with this name. \nPlease enter another name !");
                      return false;
                 } else {
                     formulaFile.copy( newName );
                 }

            }


        if (newHistFile.exists()){
           if ( nameToTest == projectName ) {
               newName  = QDir::homePath() + "/DEN/" + nameToTest + "Hist.run" + theRunNumber + ".den";
           } else {
               newName = QDir::homePath() + "/DEN/" + nameToTest + "Hist.den" ;
            }

           // if that name exists in the FCN directory, remove before copy
           {
              QFile testCopy(newName);
              if (testCopy.exists()) testCopy.remove();
           }
            newHistFile.copy( newName );
       }

        // test if the project has a pruned density file to copy to the DEN directory
       if (prunedFile.exists()){
           if ( nameToTest == projectName ) {
               newName  = QDir::homePath() + "/DEN/" + nameToTest + ".run" + theRunNumber + ".den";

           } else {
               newName = QDir::homePath() + "/DEN/" + nameToTest + ".den" ;
            }

           // if that name exists in the FCN directory, remove before copy
           {
              QFile testCopy(newName);
              if (testCopy.exists()) testCopy.remove();
           }
            prunedFile.copy( newName );
       }
}
*/
    // also write the filename to SavedFile.txt when the nameToTest != projectName
    if ( nameToTest != projectName && nameToTest != tr("ENTER Optional New Name Here")) {
        writeSavedFile( nameToTest );
    }
    return true;
}

QString HPDVAPlotsPage::getVariableNames() {

    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile variables(dir.absoluteFilePath(theVariablesFile + ".run" + theRunNumber));

    QString theNames = "";
    // display names of random variables
    if (variables.exists()) {
        if (variables.open(QIODevice::ReadOnly)) {
            QTextStream input(&variables);
            while ( !input.atEnd() ) {
               QString line = input.readLine();

               theNames = theNames + line;
            }
            variables.close();
        }
    }
    return theNames;
}

void HPDVAPlotsPage::writeSavedFile( QString fileName ) {
    // write to the file in the project
    QDir dir(homeDir.absoluteFilePath( projectName ));
    QFile aFile(dir.absoluteFilePath( theSavedFile ));

    aFile.open(QIODevice::WriteOnly);
    QTextStream output( &aFile );
    output << fileName;
    aFile.close();
}
