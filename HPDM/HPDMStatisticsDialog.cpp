// copyright 2017 Variability Associates

#include "VariabilityWizard.h"
#include "HPDM/HPDMStatisticsDialog.h"
#include "HPDM/HPDMToolsPage.h"

extern HPDMToolsPage * HPDMToolsPagePtr;
HPDMStatisticsDialog::HPDMStatisticsDialog(QWidget *, QString aProjectName)
{
   projectName      = aProjectName;

   statisticNames << tr("mean") << tr("sigma") << tr("skewness") << tr("kurtosis") <<
                     tr("zmin") << tr("zmax");
   initializePage();
}

void HPDMStatisticsDialog::initializePage(){

     QVBoxLayout *vbox1 = new QVBoxLayout(this);

     buttonBox = new QDialogButtonBox(QDialogButtonBox::Ok);

     createStatisticsTable();

     fillStatisticsTable();

     vbox1->addWidget(statisticsTable, 0, Qt::AlignLeft);

     vbox1->addWidget(buttonBox, 0, Qt::AlignRight);
     setLayout(vbox1);

     connect(buttonBox, SIGNAL(accepted()), this, SLOT(accept()));
}

void HPDMStatisticsDialog::createStatisticsTable()
{
     statisticsTable = new QTableWidget(6,2);  // Table with 6 rows and 2 columns
     statisticsTable->horizontalHeader()->hide();
     statisticsTable->verticalHeader()->hide();
     statisticsTable->setShowGrid(false);
}

 void HPDMStatisticsDialog::fillStatisticsTable()
 {
     QColor color( Qt::cyan );

     QTableWidgetItem *meanDescriptionItem = new QTableWidgetItem(tr("mean"));
     meanDescriptionItem->setFlags(Qt::NoItemFlags);
     meanDescriptionItem->setTextColor(Qt::black);
     QTableWidgetItem *meanValueItem = new QTableWidgetItem(tr("ENTER Value"));

     QTableWidgetItem *sigmaDescriptionTtem = new QTableWidgetItem(tr("sigma"));
     sigmaDescriptionTtem->setFlags(Qt::NoItemFlags);
     sigmaDescriptionTtem->setTextColor(Qt::black);

     QTableWidgetItem *sigmaValueItem = new QTableWidgetItem(tr("ENTER Value"));

     QTableWidgetItem *skewDescriptionItem = new QTableWidgetItem(tr("skewness"));
     skewDescriptionItem->setFlags(Qt::NoItemFlags);
     skewDescriptionItem->setTextColor(Qt::black);

     QTableWidgetItem *skewValueItem = new QTableWidgetItem(tr("ENTER Value"));

     QTableWidgetItem *kurDescriptionTtem = new QTableWidgetItem(tr("kurtosis"));
     kurDescriptionTtem->setFlags(Qt::NoItemFlags);
     kurDescriptionTtem->setTextColor(Qt::black);

     QTableWidgetItem *kurValueItem = new QTableWidgetItem(tr("ENTER Value"));

     QTableWidgetItem *zminDescriptionItem = new QTableWidgetItem(tr("zmin"));
     zminDescriptionItem->setFlags(Qt::NoItemFlags);
     zminDescriptionItem->setTextColor(Qt::black);

     QTableWidgetItem *zminValueItem = new QTableWidgetItem(tr("ENTER Value"));

     QTableWidgetItem *zmaxDescriptionTtem = new QTableWidgetItem(tr("zmax"));
     zmaxDescriptionTtem->setFlags(Qt::NoItemFlags);
     zmaxDescriptionTtem->setTextColor(Qt::black);

     QTableWidgetItem *zmaxValueItem = new QTableWidgetItem(tr("ENTER Value"));

     meanValueItem->setBackgroundColor( color );
     sigmaValueItem->setBackgroundColor( color );
     skewValueItem->setBackgroundColor( color );
     kurValueItem->setBackgroundColor( color );
     zminValueItem->setBackgroundColor( color );
     zmaxValueItem->setBackgroundColor( color );

     statisticsTable->setItem(0,0,meanDescriptionItem );
     statisticsTable->setItem(0,1,meanValueItem );
     statisticsTable->setRowHeight(0,20);
     statisticsTable->setItem(1,0,sigmaDescriptionTtem );
     statisticsTable->setItem(1,1,sigmaValueItem );
     statisticsTable->setRowHeight(1,20);
     statisticsTable->setItem(2,0,skewDescriptionItem );
     statisticsTable->setItem(2,1,skewValueItem );
     statisticsTable->setRowHeight(2,20);
     statisticsTable->setItem(3,0,kurDescriptionTtem );
     statisticsTable->setItem(3,1,kurValueItem );
     statisticsTable->setRowHeight(3,20);
     statisticsTable->setItem(4,0,zminDescriptionItem );
     statisticsTable->setItem(4,1,zminValueItem );
     statisticsTable->setItem(5,0,zmaxDescriptionTtem );
     statisticsTable->setItem(5,1,zmaxValueItem );
     statisticsTable->setRowHeight(5,20);
     statisticsTable->resizeColumnsToContents();
 }

void HPDMStatisticsDialog::done(int r)
{
   if(QDialog::Accepted == r) // ok was pressed
   {
       if(dataIsValid()) // validate the data
       {
          QDialog::done(r);
          return;
       }
       else
       {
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

bool HPDMStatisticsDialog::dataIsValid(){
//  add checks here

   if (!prepareMoments()){
       HPDMToolsPagePtr->setMomentCheck(false);
       HPDMToolsPagePtr->setMomentString(theMoments);
       return false;
   }

   HPDMToolsPagePtr->setMomentCheck(true);
    HPDMToolsPagePtr->setMomentString(theMoments);
   return true;
}

bool HPDMStatisticsDialog:: prepareMoments(){
    QString errorMsg;
     theMoments = "";
     QString aText;
     bool ok;
     QMessageBox msgBox;
     theMomentsCheck = true;
     for (int i=0; i < 6; i++){
         aText = statisticsTable->item(i,1)->text();
         aText.toDouble(&ok);
         if (!ok){
             theMomentsCheck = false;
             errorMsg =  tr("The value for " ) +
                     statisticsTable->item(i,0)->text() +
                     tr(" is incorrect.  Please correct!");
             msgBox.setText(errorMsg);
             msgBox.setStandardButtons(QMessageBox::Ok );

             msgBox.exec();
             return false;
         }

         theMoments = theMoments + aText + "\n";
     }
     return true;
}

