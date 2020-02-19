// copyright 2019 Variability Associates

#include "VariabilityWizard.h"
#include "FilesDialog.h"

FilesDialog::FilesDialog(QWidget *parent , QString filesDir , QString theTitle, QString thefileState ){

    currentDir = QDir::homePath();
    homeDir = QDir::homePath();

    fileDir = QDir(QDir::homePath()+filesDir);

    currentFileName  = "";
    theFile          = "";
    aFileState       = thefileState;
    createTitleTable();
    createFilesTable();

    buttonBox = new QDialogButtonBox(QDialogButtonBox::Ok);
    connect(buttonBox, SIGNAL(accepted()), this, SLOT(accept()));

    defineLayout(theTitle);

    fillTitleTable();
    fillFilesTable(thefileState);
    // show files in order of most recent
    filesTable->sortByColumn(3,Qt::DescendingOrder);
    filesTable->selectRow(0);
    if ( filesTable->rowCount() != 0 ){
         currentFileName = filesTable->item(0,1)->text();
    }
}

void FilesDialog::defineLayout(QString aTitle){
    QVBoxLayout *layout = new QVBoxLayout;

    layout->addWidget(titleTable, 1);
    layout->addWidget(filesTable,4);
    layout->addWidget(buttonBox, 1);
    setLayout(layout);
    setWindowTitle(aTitle);
    setMinimumSize(1200, 600);
}

void FilesDialog::reinit(){

    fillTitleTable();
    fillFilesTable(aFileState);
    // show master files in order of most recent
    filesTable->sortByColumn(3,Qt::DescendingOrder);
    filesTable->selectRow(0);
    if ( filesTable->rowCount() != 0 ){
       currentFileName = filesTable->item(0,1)->text();
    }
    filesTable->resizeColumnsToContents();
}

void FilesDialog::createTitleTable(){
    titleTable = new QTableWidget(2,2);  // Table with 2 rows and 2 columns
    titleTable->horizontalHeader()->hide();
    titleTable->verticalHeader()->hide();
    titleTable->setShowGrid(false);
}

void FilesDialog::fillTitleTable(){
    QFont aFont;
    aFont.setBold(true);
    aFont.setItalic(true);
    QTableWidgetItem *dummyWidgetItem; // for no select
    dummyWidgetItem = new QTableWidgetItem("");
    dummyWidgetItem->setFlags(Qt::NoItemFlags);
    titleTable->setItem(0,0, dummyWidgetItem);
    dummyWidgetItem = new QTableWidgetItem("");
    dummyWidgetItem->setFlags(Qt::NoItemFlags);
    titleTable->setItem(1,0, dummyWidgetItem);
    QString existingMasterText = tr("Listed below are Files Names:  ");

    QTableWidgetItem *titleDescriptionItem;

    titleDescriptionItem = new QTableWidgetItem;
    titleDescriptionItem->setFlags(Qt::NoItemFlags);  // clear all flags
    titleDescriptionItem->setTextColor(Qt::red);
    titleDescriptionItem->setBackgroundColor(Qt::cyan);
    titleDescriptionItem->setText(tr("CHOOSE a File name.  Then SELECT OK to import into the project."));

    titleTable->setItem(1,1, titleDescriptionItem );
    titleTable->resizeColumnToContents(1);
}

void FilesDialog::createFilesTable(){
    filesTable = new QTableWidget;  // one row per file
    filesTable->horizontalHeader()->setDefaultSectionSize(90);
    filesTable->setColumnCount(5);
    filesTable->horizontalHeader()->setDefaultAlignment(Qt::AlignLeft);
    filesTable->verticalHeader()->hide();
    filesTable->setShowGrid(false);
    connect(filesTable, SIGNAL(pressed (const QModelIndex &)), this, SLOT(rowSelected(const QModelIndex &)));
    connect(filesTable->horizontalHeader(), SIGNAL(sectionClicked(int)), this, SLOT(on_sectionClicked(int)));
}

void FilesDialog::fillFilesTable(QString thefileState){
    QStringList files;
    QString fileName = "*";

    files = fileDir.entryList(QDir::AllEntries|QDir::NoDotAndDotDot);

    //  filter files depending on the format
    // partial files do not have integers in second line
    files = filterFiles(files, thefileState);
    showFiles(files);
    filesTable->setSelectionBehavior(QAbstractItemView::SelectRows);
}

QStringList FilesDialog::filterFiles(QStringList files, QString thefileState){
    QStringList newList;  // the filtered list

    if (thefileState == "all"){
        // just return the input list
        return files;
    }

    for (int j = 0; j< files.length(); j++){

        QFile inputFile(fileDir.absoluteFilePath(files[j]));

        inputFile.open(QIODevice::ReadOnly);

        QTextStream in(&inputFile);
        QString first, second;

        first = in.readLine();  // will be an integer denoting the number of variables
        second = in.readLine(); // if a full format, the line will contain integers
                                // but a partial format will contain '.'

        if (second.contains('.')){
             if (thefileState == "partial"){
                 newList << files[j];
             }
        }else {
             if (thefileState == "full"){
                 newList << files[j];
              }
        }
        inputFile.close();
   }
   return newList;
}

// Display File Names
void FilesDialog::showFiles(const QStringList &files){
    QString aName;
    QFileInfo fileInfo;
    QStringList labels;
    QTableWidgetItem *DirectionItem;
    int row;

    filesTable->clear();

    labels << tr(" ") << tr("Name") << "" << tr("Date") ;
    filesTable->setHorizontalHeaderLabels(labels);
    DirectionItem = new QTableWidgetItem(tr("CLICK on \'Name\' to show files in alphabetical order. CLICK on \'Date\' to show most recent files first."));
    DirectionItem->setFlags(Qt::NoItemFlags);
    DirectionItem->setTextColor(Qt::red);
    DirectionItem->setBackgroundColor(Qt::cyan);
    filesTable->setHorizontalHeaderItem(4,DirectionItem);

    for (int i = 0; i < files.size(); ++i) {
        QDir dir(fileDir.absoluteFilePath(files[i]));
        QTableWidgetItem *fileNameItem = new QTableWidgetItem(files[i]);
        QTableWidgetItem *fileDatesItem = new QTableWidgetItem();

        aName = files[i];
        row =  filesTable->rowCount();
        filesTable->insertRow(row);
        filesTable->setItem(row, 1, fileNameItem);

        fileNameItem->setFlags(fileNameItem->flags() & ~Qt::ItemIsEditable);

        // treat this as the date
           fileInfo = QFileInfo(fileDir.absoluteFilePath(files[i]));
           fileDate = fileInfo.lastModified();
           fileDateString = fileInfo.lastModified().toString("MMMM d yyyy");

           fileDatesItem->setData(0, fileDate);
           filesTable->setItem(row, 3,  fileDatesItem);
           fileDatesItem->setFlags(fileDatesItem->flags() & ~Qt::ItemIsEditable);
    }

    // show projects in order of most recent

    filesTable->resizeColumnsToContents();
}

void  FilesDialog::rowSelected(const QModelIndex &theIndex){
    int theItem = theIndex.row();
    QString aValue = filesTable->item ( theItem, 1 )->text();
    currentFileName = aValue;
}

void FilesDialog::on_sectionClicked(int theCol){

    if ( theCol == 1){  // sort by name

        // show projects in alphabetic order
        filesTable->sortByColumn(1,Qt::AscendingOrder);

        filesTable->selectRow(0);
        currentFileName = filesTable->item(0,1)->text();
    }
    if ( theCol == 3 ){ // sort by date/time

        // show projects in order of most recent
        filesTable->sortByColumn(3,Qt::DescendingOrder);
        filesTable->selectRow(0);
        currentFileName = filesTable->item(0,1)->text();
    }
}

void FilesDialog::done(int r) {
    if(QDialog::Accepted == r) // ok was pressed
    {
        if(dataIsValid()) // validate the data
        {
          // QDialog::done(r);
         //   return;
        }
        else
        {
            theFile = "";
         //   return;
        }
    }
    else // cancel, close or exc was pressed
    {
     // QDialog::done(r);
      theFile = "";
    //  return;
    }
     QDialog::done(r);
    return;
 }

bool FilesDialog::dataIsValid(){
    int theRow;
    if ( filesTable->rowCount() != 0 ){
       currentFileName = filesTable->item(0,1)->text();
     } else {
        QMessageBox::warning(this, "", "There are no Files to Select!");
        return false;
    }

    theRow = filesTable->currentRow();
    currentFileName = filesTable->item(theRow,1)->text();
    theFile = currentFileName;
    return true;
}
