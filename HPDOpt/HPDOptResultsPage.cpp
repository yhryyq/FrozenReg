// copyright 2019 Variability Associates

#include "VariabilityWizard.h"
#include "HPDOpt/HPDOptOptionsPage.h"
#include "HPDOpt/HPDOptToolsPage.h"
#include "HPDOpt/HPDOptVariableDefine.h"
#include "HPDOpt/HPDOptResultsPage.h"
#include "HPDOpt/HPDOptOldProject.h"

#include <QRegExp>
#include <QSyntaxHighlighter>
#include <QAbstractItemView>

extern HPDOptOptionsPage    *HPDOptOptionsPagePtr;
extern HPDOptToolsPage      *HPDOptToolsPagePtr;
extern HPDOptResultsPage    *HPDOptResultsPagePtr;
extern HPDOptOldProjectPage *HPDOptOldProjectPtr;

HPDOptResultsPage::HPDOptResultsPage(QWidget *parent)
    : QWizardPage(parent)
{
    homeDir = QDir::homePath();
    theLevel5AnsFile = "tsub8s.filtered"; // FF tool
    theLevel5Ans     = "tsub8s.ans";
    aLevel5AnsFile   = "tsub7_5s.ans";    // CC tool
    theTwoFile       = "two.file";
}

void HPDOptResultsPage::defineLayout() {
    QVBoxLayout *layout = new QVBoxLayout;

    QString theResults;
    QString theScroll;
    QScreen *screen = QGuiApplication::primaryScreen();
    QRect theDisplayRect = screen->availableGeometry();
    int theDisplayHeight = theDisplayRect.height();
    int theDisplayWidth = theDisplayRect.width();

    int aHeight;
    int aWidth;

    aHeight = (80*theDisplayHeight)/100; //int(0.80*theDisplayHeight);
    aWidth  = (85*theDisplayWidth)/100; //int(0.85*theDisplayWidth);

    layout->addWidget(projectInfoTable, 1);
    layout->addWidget(fiveLevelResults, 10);

    setLayout(layout);

    theResults  = tr("<font color=red>Intermediate RESULTS: zTarget not yet picked      </font>");

    theScroll   = QString(QChar::Nbsp) + QString(QChar::Nbsp)  + QString(QChar::Nbsp) + QString(QChar::Nbsp) +tr ("<font color=black font-weight = bold>   ( </font><font color=red font-weight = bold>   BE SURE </font><font color = black size = 1 font-weight = normal > <nbsp/>  </font><font color=black size = 1 font-weight = normal>   to </font><font color=red size = 1 font-weight = normal>   SCROLL </font><font color=black size = 1 font-weight = normal >to see complete results </font><font color=black font-weight = bold>   ) </font>");

    setTitle( theResults + theScroll );

    setMinimumSize(aWidth,aHeight);
    resize(aWidth,aHeight);
}

void HPDOptResultsPage::initializePage() {

    if (HPDOptToolsPagePtr->getProjectState()  == HPDOptToolsPage::newProject){
       projectName = HPDOptToolsPagePtr->getOptProjectName();
       TAVAProjectName = HPDOptOptionsPagePtr->getTAVAProjectName();
       typeNumber = HPDOptToolsPagePtr->getTypeNumber();
    } else {
       projectName = HPDOptOldProjectPtr->getOptProjectName();
       TAVAProjectName = HPDOptOldProjectPtr->getTAVAProjectName();
       typeNumber = HPDOptOldProjectPtr->getTypeNumber();
    }
    OptToolsName = HPDOptToolsPagePtr->getOptToolsName();
    createProjectInfoTable();
    fillProjectInfoTable();
    create5LevelTable();
    defineLayout();
}

void  HPDOptResultsPage::resetButtons() {
    QList<QWizard::WizardButton> buttonlayout;
    buttonlayout << QWizard::Stretch  << QWizard::BackButton
           << QWizard::NextButton << QWizard::CancelButton ;
    wizard()->setButtonLayout(buttonlayout);
}

int HPDOptResultsPage::nextId() const {
    HPDOptResultsPagePtr->resetButtons();  // has back button
    HPDOptResultsPagePtr->fill5LevelTable();
    return VariabilityWizard::HPD_Opt_Target_Page;
}

void HPDOptResultsPage::createProjectInfoTable() {
    projectInfoTable = new QTableWidget(1,6);
    projectInfoTable->horizontalHeader()->hide();
    projectInfoTable->verticalHeader()->hide();
    projectInfoTable->setShowGrid(false);
    projectInfoTable->setMaximumHeight(40);
}

void HPDOptResultsPage::create5LevelTable() {
    QStringList labels;

    QTableWidgetItem *col1 = new QTableWidgetItem(tr("5 Level Analysis Results and Solutions                   "));
    col1->setForeground(Qt::red);

    fiveLevelResults = new QTableWidget(1,2);
    labels << " " << " ";
    fiveLevelResults->horizontalHeader()->setDefaultSectionSize(90);
    fiveLevelResults->setHorizontalHeaderLabels(labels);
    fiveLevelResults->setHorizontalHeaderItem(1,col1);

    fiveLevelResults->verticalHeader()->hide();
    fiveLevelResults->setShowGrid(false);

    fiveLevelResults->setFont(getMonospaceFont());
}

void HPDOptResultsPage::fill5LevelTable() {
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile lev5File( dir.absoluteFilePath(theLevel5AnsFile));
    QFile CClev5File(dir.absoluteFilePath(aLevel5AnsFile));
    int row = 0;
    int numAstLines = 0;
    QString aLine;
    QTableWidgetItem *dummyWidgetItem;
    QTableWidgetItem *someData;
    QFont f;
    f.setUnderline(true);

    row = 0;

    int currentRowCt = fiveLevelResults->rowCount();
    for (int i = currentRowCt - 1; i >= 0; i--){
        fiveLevelResults->removeRow(i);
    }
    numAstLines = 0;

    if (OptToolsName == "FF" && lev5File.exists()){  // The file with the  level 5 results

          if (lev5File.open(QIODevice::ReadOnly))
          {
              QTextStream input(&lev5File);

              aLine = input.readLine(); // discard first line
              while (! (input.atEnd()  || aLine.contains("For 5 level") )){
                  aLine = input.readLine();
                  if (!(aLine.contains ("****") ||
                           aLine.contains ("5 level") || aLine == " " || aLine == "  ")){ // discard asterisx lines
                     fiveLevelResults->insertRow(row);

                     dummyWidgetItem = new QTableWidgetItem("");
                     dummyWidgetItem->setFlags(Qt::NoItemFlags);

                     someData = new QTableWidgetItem(aLine);
                     someData->setFlags(Qt::NoItemFlags);
                     someData->setTextColor(Qt::black);
                     fiveLevelResults->setItem(0,0, dummyWidgetItem);
                     fiveLevelResults->setItem(row,1, someData);
                     if (aLine.contains("ordered")){
                         //replace title
                         aLine = aLine.trimmed();
                         aLine.replace("ordered solutions for small",
                                       "Ordered Solutions for Small");
                         aLine.replace("ordered solutions for large",
                                       "Ordered Solutions for Large");

                         // add two at beginning and end
                         aLine = "  " + aLine + "  ";
                        // add underline
                         fiveLevelResults->item(row,1)->setText(aLine);
                         fiveLevelResults->item(row,1)->setFont(f);
                     }
                     row++;
                  }
               }

               lev5File.close();
           }
     }
    if (OptToolsName == "CC" && CClev5File.exists()){  // The file with the  level 5 results

          if (CClev5File.open(QIODevice::ReadOnly))
          {
              QTextStream input(&CClev5File);

              aLine = input.readLine(); // discard first line
              while (! (input.atEnd()  || aLine.contains("For 5 level") )){
                  aLine = input.readLine();
                  if (aLine.contains ("****")){
                      numAstLines++;
                  }
                  if ((numAstLines < 4) && !(aLine.contains ("****") ||
                           aLine.contains ("5 level") || aLine == " " || aLine == "  ")){ // discard asterisx lines
                                                         // include lines only after 4 asterisk lines
                     fiveLevelResults->insertRow(row);
                     dummyWidgetItem = new QTableWidgetItem("");
                     dummyWidgetItem->setFlags(Qt::NoItemFlags);

                     someData = new QTableWidgetItem(aLine);
                     someData->setFlags(Qt::NoItemFlags);
                     someData->setTextColor(Qt::black);
                     fiveLevelResults->setItem(0,0, dummyWidgetItem);
                     fiveLevelResults->setItem(row,1, someData);
                     if (aLine.contains("ordered")){
                         //replace title
                         aLine = aLine.trimmed();
                         aLine.replace("ordered solutions for small",
                                       "Ordered Points for Small");
                         aLine.replace("ordered solutions for large",
                                       "Ordered Points for Large");

                         // add two at beginning and end
                         aLine = "  " + aLine + "  ";
                        // add underline
                         fiveLevelResults->item(row,1)->setText(aLine);
                         fiveLevelResults->item(row,1)->setFont(f);
                     }
                     row++;
                  }
               }

               lev5File.close();
           }
     }
    // no select on column 0
    currentRowCt = fiveLevelResults->rowCount();
    for (int i = currentRowCt - 1; i >= 0; i--){
         dummyWidgetItem = new QTableWidgetItem("");
         dummyWidgetItem->setFlags(Qt::NoItemFlags);
          fiveLevelResults->setItem(i,0,dummyWidgetItem);
    }
    fiveLevelResults->resizeColumnToContents(1);
    fiveLevelResults->resizeRowsToContents();
}

bool HPDOptResultsPage::validatePage() {
     return true;
}

bool HPDOptResultsPage::isFixedPitch(const QFont & font) {
    const QFontInfo fi(font);
    qDebug() << fi.family() << fi.fixedPitch();
    return fi.fixedPitch();
}

QFont HPDOptResultsPage::getMonospaceFont() {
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

void HPDOptResultsPage::fillProjectInfoTable() {
    QLabel *toolInfo;
    QLabel *projectInfo;
    QLabel *TAVAProjectInfo;

    QTableWidgetItem *blankInfo1;
    QTableWidgetItem *blankInfo2;
    QString toolInfoDescription;
    QString projectInfoDescription;
    QString TAVAProjectInfoDescription;
    QString blanks;
    QString twoNames;

    QString Spaces = QString(QChar::Nbsp) +
               QString(QChar::Nbsp) +
               QString(QChar::Nbsp) +
               QString(QChar::Nbsp);
    QTableWidgetItem *dummyWidgetItem;

    for (int i = 0; i <= 5; i++){
         dummyWidgetItem = new QTableWidgetItem("");
         dummyWidgetItem->setFlags(Qt::NoItemFlags);
         projectInfoTable->setItem(0, i, dummyWidgetItem);
    }

    twoNames = getDisplayNames();
    OptToolsName = HPDOptToolsPagePtr->getOptToolsName();

    projectInfoDescription = QString(tr("Project Name:")) + Spaces +
                             " <font color=red>" + projectName + "</font>";

    blanks = QString("    ");

    projectInfo = new QLabel(projectInfoDescription);
    projectInfo->setTextInteractionFlags(Qt::NoTextInteraction);

    toolInfoDescription = QString(tr("Path Selected:   ")) + Spaces + "<font color=red>" +
            OptToolsName + "</font>";

    toolInfo= new QLabel(toolInfoDescription);
    toolInfo->setTextInteractionFlags(Qt::NoTextInteraction);

    if ( typeNumber == "2" ) {
        TAVAProjectInfoDescription = QString(tr("Datafile Names:  <font color=red>")) + Spaces + twoNames + "</font>";
    }

    if ( typeNumber == "3" ) {
        TAVAProjectInfoDescription = QString(tr("Datafile Name:  <font color=red>")) + Spaces + twoNames + "</font>";
    }

    if (OptToolsName == "FF" || typeNumber == "1") {
        TAVAProjectInfoDescription = QString(tr("TAVA Project Name:  <font color=red>")) + Spaces + twoNames + "</font>";
    }

    TAVAProjectInfo = new QLabel(TAVAProjectInfoDescription);
    TAVAProjectInfo->setTextInteractionFlags(Qt::NoTextInteraction);

    blankInfo1 = new QTableWidgetItem(blanks);
    blankInfo1->setFlags(Qt::NoItemFlags);
    blankInfo2 = new QTableWidgetItem(blanks);
    blankInfo2->setFlags(Qt::NoItemFlags);

    projectInfoTable->setCellWidget(0,1,toolInfo);
    projectInfoTable->setItem(0,2,blankInfo1);
    projectInfoTable->setCellWidget(0, 3, projectInfo);
    projectInfoTable->setItem(0, 4, blankInfo2);
    projectInfoTable->setCellWidget(0, 5, TAVAProjectInfo);

    projectInfoTable->resizeColumnsToContents();
}

QString HPDOptResultsPage::getDisplayNames() {
   QStringList theNames;
   QString Spaces = QString( QChar::Nbsp ) +
                    QString( QChar::Nbsp ) +
                    QString( QChar::Nbsp ) +
                    QString( QChar::Nbsp );
   QString displayNames;
   // read the names from the file in the project
   QDir dir( homeDir.absoluteFilePath( projectName ) );
   QFile varFile( dir.absoluteFilePath( theTwoFile ) );

   theNames.clear();

   if ( varFile.open( QIODevice::ReadOnly ) ) {
     QTextStream input( &varFile );
     QString aLine;
     QStringList firstSplit;

     aLine = input.readLine();
     firstSplit = aLine.split( QRegExp("\\s+"), QString::SkipEmptyParts );

     if (firstSplit.size()==2){
         displayNames = firstSplit[0] + Spaces + firstSplit[1];
     } else {
         displayNames = firstSplit[0];
     }
     varFile.close();
   }
   return displayNames;
}
