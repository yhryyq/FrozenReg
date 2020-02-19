// copyright 2018 Variability Associates

#include "VariabilityWizard.h"
#include "HPDM/HPDMToolsPage.h"
#include "HPDM/HPDMOldProject.h"
#include "HPDM/HPDMResultsDialog.h"

extern HPDMToolsPage *HPDMToolsPagePtr;
extern HPDMOldProject *HPDMOldProjectPtr;

HPDMResultsDialog::HPDMResultsDialog(QWidget *)
{
    homeDir = QDir::homePath();
    projectName = HPDMToolsPagePtr->getProjectName();

    theMFFile = "";
    createResultsArea();
    createNameTable();
    fillNameTable();

    QVBoxLayout *layout = new QVBoxLayout;

    buttonBox = new QDialogButtonBox(QDialogButtonBox::Ok|QDialogButtonBox::Cancel);
    connect(buttonBox, SIGNAL(accepted()), this, SLOT(accept()));
    connect(buttonBox, SIGNAL(rejected()), this, SLOT(reject()));

    layout->addWidget( theResults, 10 );
    layout->addWidget( nameTable,2 );
    layout->addWidget(buttonBox,1);
    setLayout(layout);
    setMinimumWidth(900); // need to make relative
    displayAns();
}

void HPDMResultsDialog::done(int r) {
    if(QDialog::Accepted == r) // ok was pressed
    {
        if(dataIsValid()) // validate the data
        {
            writeResults(); //copyResultsFile(theMFFile);
           QDialog::done(r);
           return;
        }
        else
        {
           QMessageBox msgBox;
           msgBox.setText("Exiting without saving result.");

           msgBox.setStandardButtons(QMessageBox::Ok );

           int ret = msgBox.exec();
           ret++;  // for compiler warning
            QDialog::done(r);
           return;
         }
    }
    else // cancel, close or exc was pressed
    {
      QDialog::done(r);
      return;
    }
 }

void HPDMResultsDialog::reject()
 {
    int r = 0;
    QMessageBox msgBox;
    msgBox.setText("Exiting without saving result.");
    msgBox.setStandardButtons(QMessageBox::Ok );

    int ret = msgBox.exec();
    ret++;  // for compiler warning
    QDialog::reject();
    QDialog::done(r);
    return;
}

bool HPDMResultsDialog::dataIsValid(){
    return (theMFFile != "");
}

void HPDMResultsDialog::createResultsArea()
{  // For display
    theResults = new QTextEdit(this);
    theResults->setFont(getMonospaceFont());
    theResults->setFontPointSize(9);
}

void HPDMResultsDialog::displayAns(){

    // Read ans from Z000.file in the project
    // and place in the text edit
    QDir dir(homeDir.absoluteFilePath(projectName));

    QFile resultsFile(dir.absoluteFilePath("Z000.file"));

    QFile subprogramNameFile(dir.absoluteFilePath("sense.sub"));

    QFile zFortranFile(dir.absoluteFilePath("R000.tmp"));

    QString aAll;

    aAll = "";
    results = "";

    // Read from R000.tmp to get the z assignment
    if (zFortranFile.open(QIODevice::ReadOnly)){
       QTextStream input(&zFortranFile);
       aAll = input.readAll();
       results = "      " + aAll ;
       zFortranFile.close();
    }
    // Read from sense.sub to get the subprogram file name
    if (subprogramNameFile.open(QIODevice::ReadOnly)){
       QTextStream input(&subprogramNameFile);

       aAll = input.readAll();
       results = results + "   where " + aAll + " is the subprogram \n \n";

       subprogramNameFile.close();
    }

    // Read from Z000.file to get the z fit

    if (resultsFile.open(QIODevice::ReadOnly)){
       QTextStream input(&resultsFile);

       aAll = input.readAll();
       results = results + aAll;

       resultsFile.close();
    }

   theResults->setReadOnly(false);
   theResults->setPlainText(results);
   theResults->setReadOnly(true);
   theResults->setTextInteractionFlags(Qt::NoTextInteraction);
}

void HPDMResultsDialog::writeResults(){
    // copy results  to MF directory
    // with the new name defined in theMFFile
    HPDMToolsPagePtr->writeSingleLineFile(theMFFile, results , "MF/SurrogateModels");
}
/*
void HPDMResultsDialog::copyResults(QString results){
    // copy results  to MF directory
    // with the new name
     QDir dir(homeDir.absoluteFilePath("MF"));
     QString bFileName = bName + "/" + newFileName;


    QFile bFile(dir.absoluteFilePath(theMFFile));

    if (bFile.exists()){
        bFile.remove();
        HPDMToolsPagePtr->writeSingleLineFile(theMFFile, results , "MF");



    QFile bFile(dir.absoluteFilePath(newFileName));

    if (bFile.exists()){
        bFile.remove();
    }
     QFile::copy (aFileName, bFileName );

}
*/
void HPDMResultsDialog::createNameTable(){
    QTableWidgetItem *aLabel  = new QTableWidgetItem("");  // initial values -- set depending
    QTableWidgetItem *theName = new QTableWidgetItem("");                                                                               // on tool and button

    nameTable  = new QTableWidget(2,3);  // nameTable has 2 rows and 3 columns
    nameTable->horizontalHeader()->hide();
    nameTable->verticalHeader()->hide();
    nameTable->setShowGrid(false);
    nameTable->setItem(1,1, aLabel);
    nameTable->setItem(1,2, theName);
}

void HPDMResultsDialog::fillNameTable(){
    QTableWidgetItem *dummyWidgetItem;
    QTableWidgetItem *directions;

     QTableWidgetItem *aLabel;

     QTableWidgetItem *theName;

     QColor color( Qt::cyan );

     for (int i = 0; i <= 1; i++){
         for (int j= 0; j <= 1; j++){
           dummyWidgetItem = new QTableWidgetItem("");
           dummyWidgetItem->setFlags(Qt::NoItemFlags);
           nameTable->setItem(j, i, dummyWidgetItem);
         }
     }
     directions = new QTableWidgetItem(QString(tr("This Formula will be saved in the MF/SurrogateModels directory with the name you give below.")));
     directions->setFlags(Qt::NoItemFlags);
     directions->setTextColor(Qt::black);


     aLabel = new QTableWidgetItem(QString(tr("Formula Filename:  ")));
     aLabel->setFlags(Qt::NoItemFlags);
     aLabel->setTextColor(Qt::black);

     theName = new QTableWidgetItem(QString (tr("< ENTER the New Name here >")));

     theName->setBackgroundColor( color );

     nameTable->setItem(0,2, directions);
     nameTable->setItem(1, 1, aLabel);
     nameTable->setItem(1, 2, theName);

     nameTable->resizeColumnsToContents();

     connect(nameTable, SIGNAL(itemChanged(QTableWidgetItem*)), this, SLOT(projectNameSlot(QTableWidgetItem*)));
}

QFont HPDMResultsDialog::getMonospaceFont(){
    QFont font("monospace");
    if (isFixedPitch(font)) return font;
    font.setStyleHint(QFont::Monospace);
    if (isFixedPitch(font)) return font;
    font.setStyleHint(QFont::TypeWriter);
    if (isFixedPitch(font)) return font;
    font.setFamily("courier");
    if (isFixedPitch(font)) return font;
    return font;
}

bool HPDMResultsDialog::isFixedPitch(const QFont & font) {
    const QFontInfo fi(font);
    qDebug() << fi.family() << fi.fixedPitch();
    return fi.fixedPitch();
}

void HPDMResultsDialog::projectNameSlot(QTableWidgetItem* theItem){
    int theRow, theCol;
    QString aValue;
    theRow = theItem->row();  theCol = theItem->column();
    if ( theRow == 1 && theCol == 2 ){
      aValue = theItem->text();
      theMFFile = aValue;
    }
}
