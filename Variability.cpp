/****************************************************************************
**

**
****************************************************************************/

#include "QtUiTools/QtUiTools"
#include <QtGui>
#include "Variability.h"
#include "DeleteDialog.h"
#include "RandomVariables.h"

extern NewProject  *newproject;
extern RandomVariables *randomvariables;
//
Variability::Variability(QWidget *parent)
    : QWidget(parent)
{
    formWidget = loadUiFile();

//! [1]
    ui_AddButton     = qFindChild<QPushButton*>(this, "AddButton");
    ui_AnalyzeButton = qFindChild<QPushButton*>(this, "AnalyzeButton");
    ui_PrintButton   = qFindChild<QPushButton*>(this, "PrintButton");
    ui_EditButton    = qFindChild<QPushButton*>(this, "EditButton");
    ui_DeleteButton  = qFindChild<QPushButton*>(this, "DeleteButton");
    ui_ExitButton    = qFindChild<QPushButton*>(this, "ExitButton");

    ui_WelcomeText   = qFindChild<QTextEdit*>(this, "WelcomeText");

    ui_ProjectsTable = qFindChild<QTableWidget*>(this, "ProjectsTable");

    QMetaObject::connectSlotsByName(this);

    loadTextFile();

    setWindowTitle(tr("Variablity Analyzer"));
    projectTypes << "?" << "Failure Rate" << "Sensitivity" << "MMT" << "?" << "?" << "TAVA" << "Sensitivity+TAVA";
    currentDir = QDir::homePath();
    homeDir = QDir::homePath();
    currentProjectName = "";
    createProjectsTable();
    isFirstTime = true;
    selectedProjectName = NULL;
    selectedNumberRuns  = NULL;
}

QWidget* Variability::loadUiFile()
{
    QFile uifile;
    uifile.setFileName(":/forms/Variability.ui");
    uifile.open(QFile::ReadOnly);
    formWidget = loader.load(&uifile, this);
    uifile.close();
    return formWidget;
}

// set the information in the welcome text window from the file VariabilityWelcome.txt
void Variability::loadTextFile()
{
    QFile inputFile(":/forms/VariabilityWelcome.txt");
    inputFile.open(QIODevice::ReadOnly);
    QTextStream in(&inputFile);
    QString line = in.readAll();
    inputFile.close();
    ui_WelcomeText->append(line);
    ui_WelcomeText->setTextInteractionFlags(Qt::NoTextInteraction);
}

void Variability::on_AddButton_clicked()
{

       newproject = new NewProject(this) ;  // enter the dialog to define a new project
       this->show();  //shows parent and child

}


void Variability::on_AnalyzeButton_clicked()
{

        QMessageBox::information(this, tr("Analyze button clicked"),
                "Will bring up analyze dialog for the selected project .");

}

void Variability::on_PrintButton_clicked()
{
    int row =  ui_ProjectsTable->currentRow();
    if (row >= 0){
    selectedProjectName =  ui_ProjectsTable->item(row, 0);
    selectedNumberRuns  =  ui_ProjectsTable->item(row, 2);
    selectedRow         =  row;
    currentProjectName = selectedProjectName->text();
    // user has selected an existing project
    // Does the project have at least one answer file ".ans" ?
    if (!answerExists(selectedProjectName)){
            QMessageBox::information(this, tr("Print Button Clicked"),
                                           tr("Project w/o result.\n"
                                               "Please analyze first."),
                                            QMessageBox::Ok );

    } else if (selectedNumberRuns->text() == "1" || selectedNumberRuns->text() == ""){
  //      PrintProject *printa = new PrintProject(this,"one run text");  // print the only run
      printDialog = new PrintDialog(this) ;  // select the run to print, and then print it
   //    this->show();  //shows parent and child
   } else {
      printDialog = new PrintDialog(this) ;  // select the run to print, and then print it

   //   this->show();  //shows parent and child
   }


   } else {
        // No project was selected before print was selected
        QMessageBox::information(this, tr("Print Button Clicked"),
                                       tr("Select a project name.\n"
                                           "Then click the Print button"),
                                        QMessageBox::Ok );
    }


}

void Variability::on_EditButton_clicked()
{
    currentProjectName = "";
    int row =  ui_ProjectsTable->currentRow();
    if (row >= 0){
    selectedProjectName =  ui_ProjectsTable->item(row, 0);
    currentProjectName = selectedProjectName->text();
    }
    if (currentProjectName == ""){
        // No project was selected before edit was selected
        QMessageBox::information(this, tr("Edit Button Clicked"),
                                       tr("Select a project name.\n"
                                           "Then click the Edit button"),
                                        QMessageBox::Ok );
    } else {

    randomvariables = new RandomVariables(this) ;  // enter the dialog to edit random variables
    this->show();  //shows parent and child
}

}

void Variability::on_DeleteButton_clicked()
{
    int row =  ui_ProjectsTable->currentRow();
    if (row >= 0){
    selectedProjectName =  ui_ProjectsTable->item(row, 0);
    selectedNumberRuns  =  ui_ProjectsTable->item(row, 2);
    selectedRow         =  row;
    currentProjectName = selectedProjectName->text();
    int messageReturn=3;

        // user has selected an existing project
        // Does the project have multiple runs ?
        if (selectedNumberRuns->text() == ""){
            messageReturn = QMessageBox::information(this, tr("Delete Button Clicked"),
                                           tr("Project w/o multiples.\n"
                                               "Want to delete the project?"),
                                            QMessageBox::Ok|QMessageBox::Cancel );
          switch (messageReturn) {
          case QMessageBox::Cancel:
              // Cancel was clicked
              break;
          case QMessageBox::Ok:
              // Ok was clicked
              // delete the project
              deleteAllFiles();
              // update the projects table
              // remove the row for the project -- updates the view
              ui_ProjectsTable->removeRow(selectedRow);
              break;
          default:
              // should never be reached
              break;
          } // end switch
        } else if (selectedNumberRuns->text() == "1"){
            messageReturn = QMessageBox::information(this, tr("Delete Button Clicked"),
                                           tr("Project with only one run.\n"
                                               "Want to delete the project?"),
                                            QMessageBox::Ok|QMessageBox::Cancel );

            switch (messageReturn) {
            case QMessageBox::Cancel:
                // Cancel was clicked
                break;
            case QMessageBox::Ok:
                // Ok was clicked
                // delete the project
                deleteAllFiles();
                // update the projects table
                // remove the row for the project -- updates the view
                ui_ProjectsTable->removeRow(selectedRow);
                break;
            default:
                // should never be reached
                break;
            }// end switch
            } else {
              deleteDialog = new DeleteDialog(this) ;
              this->show();  //shows parent and child
           }  //end if

} else {
      // No project was selected before deletion was selected
      QMessageBox::information(this, tr("Delete Button Clicked"),
                                     tr("Select a project name.\n"
                                        "Then click the delete button"),
                                        QMessageBox::Ok );
    }
}

void Variability::on_ExitButton_clicked()
{
     // exits the application
     exit(0);
}


void Variability::createProjectsTable()
{

    ui_ProjectsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
  //  QTableWidgetItem *ProjectHeader = new QTableWidgetItem("Project");
 //   ui_ProjectsTable->setHorizontalHeaderItem(0,ProjectHeader);

 //   QStringList labels;
    labels<<"Project"<<"Type"<<"Runs"<<"";
    ui_ProjectsTable->setHorizontalHeaderLabels(labels);
    ui_ProjectsTable->horizontalHeader()->setResizeMode(0, QHeaderView::Stretch);
    ui_ProjectsTable->verticalHeader()->hide();
    ui_ProjectsTable->setShowGrid(false);


    fillProjectsTable();
}

void Variability::fillProjectsTable()
{
//    homeDir = QDir::homePath();
    QStringList dirs;
    QString dirName = "*";

    dirs = homeDir.entryList(QStringList(dirName),
                                 QDir::Dirs | QDir::NoDotAndDotDot);

    dirs = findDirs(dirs);  // eliminates directories w/o R000.pe1
    showDirs(dirs);
}

QStringList Variability::findDirs(const QStringList &dirs)
{

    QStringList foundDirs;

    for (int i = 0; i < dirs.size(); ++i) {

        QDir dir(homeDir.absoluteFilePath(dirs[i]));
        QFile file(dir.absoluteFilePath("R000.pe1"));
// Does directory have a file named R000.pe1?  If so, it is a Variablilty Analysis Project
        if ( file.exists()){

            foundDirs << dirs[i];
        }

    }
    return foundDirs;
}

void Variability::showDirs(const QStringList &dirs)
{
    QString aName;
    QFileInfo fileInfo;
    int row;

    for (int i = 0; i < dirs.size(); ++i) {
        QDir dir(homeDir.absoluteFilePath(dirs[i]));

        QTableWidgetItem *dirNameItem = new QTableWidgetItem(dirs[i]);
        QString projectType = findProjectType(dirs,i);
        QTableWidgetItem *dirTypeItem = new QTableWidgetItem(projectType);

        QString projectRuns = findProjectRuns(dirs,i);

        QTableWidgetItem *dirRunsItem = new QTableWidgetItem(projectRuns);

        QTableWidgetItem *dirDatesItem = new QTableWidgetItem();

        aName = dir.dirName();
        row = ui_ProjectsTable->rowCount();
        ui_ProjectsTable->insertRow(row);
        ui_ProjectsTable->setItem(row, 0, dirNameItem);
        ui_ProjectsTable->setItem(row, 1, dirTypeItem);
        ui_ProjectsTable->setItem(row, 2, dirRunsItem);
        // treat this as the date for the run
        fileInfo = QFileInfo(homeDir.absoluteFilePath(dirs[i]));
        projectDate = fileInfo.lastModified();
        projectDateString = fileInfo.lastModified().toString("MMMM d yyyy");

        dirDatesItem->setData(0, projectDate);
        ui_ProjectsTable->setItem(row, 3,  dirDatesItem);

    }
    //  for (int i=0; i<ui_ProjectsTable->columnCount(); i++){
     // ui_ProjectsTable->resizeColumnToContents(0);
  //}

    ui_ProjectsTable->sortByColumn(3,Qt::DescendingOrder);
    ui_ProjectsTable->removeColumn(3);
    ui_ProjectsTable->resizeColumnToContents(0);
    ui_ProjectsTable->resizeColumnToContents(1);

}


QString Variability::findProjectType(const QStringList &dirs, const int i)
{
    QDir dir(homeDir.absoluteFilePath(dirs[i]));
    QFile inputFile(dir.absoluteFilePath("R000.pe1"));
    QFile inputFile2(dir.absoluteFilePath("R000.sense"));
    inputFile.open(QIODevice::ReadOnly);

    QTextStream in(&inputFile);
    int first, second, third, fourth, fifth;

          in >> first;
          in >> second;
          in >> third;  // seems to be the project type
          in >> fourth;
          in >> fifth;

    inputFile.close();
    // but Sensit has a TAVA number in pe1
    if (third == 6){
        // check if this is a Sensit project

        if (inputFile2.exists())
        {
            // sensit or sensit+tava
            inputFile2.open(QIODevice::ReadOnly);

            int senseNumber;
             QTextStream in2(&inputFile2);
            in2 >> senseNumber;
            switch (senseNumber){
            case 1: //only sensit
                   third = 2;
                   break;
            case 2:  // sensit + tava
                   third = 7;
                   break;
            default: // sensit
                   third = 2;
                   break;
            }// switch
            inputFile2.close();

        } // Sensit

    }
    return projectTypes[third];

}

QString Variability::findProjectRuns(const QStringList &dirs, const int i)
{
    QDir dir(homeDir.absoluteFilePath(dirs[i]));
    QFile inputFile(dir.absoluteFilePath("R000.run"));
    inputFile.open(QIODevice::ReadOnly);
    QTextStream in(&inputFile);
    QString runs;

    in >> runs;  // the number of project runs

    inputFile.close();

    return runs;

}

// return a 1 if there is a file name in the project ending in ".ans"
int Variability::answerExists(QTableWidgetItem* selectedProjectName){
    int result = 0;
    QDir dir(homeDir.absoluteFilePath(selectedProjectName->text()));
    QFileInfoList list = dir.entryInfoList();
    QFileInfo fileInfo;
    QString fileName;
    for (int i = 0; i < list.size(); ++i) {
         fileInfo = list.at(i);
         fileName = fileInfo.fileName();
         if (fileName.endsWith(".ans"))
             result = 1;
    }
    return result;
}


// Deletes a project -- the directory and all files in the directory
void Variability::deleteAllFiles(){
    QDir dir(homeDir.absoluteFilePath(selectedProjectName->text()));
    QFileInfoList list = dir.entryInfoList();
    QFileInfo fileInfo;
    QString fileName;
    for (int i = 0; i < list.size(); ++i) {
         fileInfo = list.at(i);
         fileName = fileInfo.fileName();
          QFile::remove(fileInfo.filePath());
    }
    dir.rmdir(dir.absolutePath());
}

void  Variability:: removeARow(){

     ui_ProjectsTable->removeRow(selectedRow);

}
