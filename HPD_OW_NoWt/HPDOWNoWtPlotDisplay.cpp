// copyright 2019 Variability Associates

#include "VariabilityWizard.h"

#include "HPD_OW_NoWt/HPDOWNoWtToolsPage.h"
#include "HPD_OW_NoWt/HPDOWNoWtPlotDisplay.h"
#include "HPD_OW_NoWt/HPDOWNoWtOldProject.h"

#include <QRegExp>
#include <QSyntaxHighlighter>
#include <QAbstractItemView>

extern HPDOWNoWtToolsPage * HPDOWNoWtToolsPagePtr;
extern HPDOWNoWtPlotDisplay *HPDOWNoWtPlotDisplayPtr ;
extern HPDOWNoWtOldProjectPage * HPDOWNoWtOldProjectPagePtr;

HPDOWNoWtPlotDisplay::HPDOWNoWtPlotDisplay(QWidget *parent)
    : QWizardPage(parent)
{
    theOWImageFile     = "myoptplot.jpeg";
    homeDir = QDir::homePath();
}

void HPDOWNoWtPlotDisplay::defineLayout(){
    QVBoxLayout *layout = new QVBoxLayout;
    QScreen *screen = QGuiApplication::primaryScreen();
    QRect theDisplayRect = screen->availableGeometry();
    int theDisplayHeight = theDisplayRect.height();
    int theDisplayWidth = theDisplayRect.width();

    int aHeight;
    int aWidth;

    aHeight = (80*theDisplayHeight)/100; //int(0.80*theDisplayHeight);
    aWidth  = (85*theDisplayWidth)/100; //int(0.85*theDisplayWidth);

    QString theResults;
    theResults  = tr("<font color=red>RESULTS (p. 1): OW Plot </font>");
    layout->addWidget(plotTable, 5);
    setLayout(layout);
    setTitle(theResults);
    setMinimumSize(aWidth,aHeight);
    resize(aWidth,aHeight);
}

void HPDOWNoWtPlotDisplay::initializePage(){
    HPDOWNoWtPlotDisplayPtr = this;
    if (HPDOWNoWtToolsPagePtr->getProjectState() ==  HPDOWNoWtToolsPagePtr->newProject ){
      projectName = HPDOWNoWtToolsPagePtr->getOWProjectName();
    } else {
      projectName = HPDOWNoWtOldProjectPagePtr->getOWProjectName();
    }
    createPlotArea();
    setButtonText(QWizard::CancelButton, "Exit");

    defineLayout();
    displayPlot();
}

void HPDOWNoWtPlotDisplay::regenPlot()
{
    displayPlot();
}

int HPDOWNoWtPlotDisplay::nextId() const
{
    HPDOWNoWtPlotDisplayPtr->regenPlot();
    return VariabilityWizard::HPD_OW_NoWt_Results_Page;
}

void HPDOWNoWtPlotDisplay::createPlotArea()
{
    plotTable = new QTableWidget(1,1);
    aImage = new QLabel();
    aImage->setBackgroundRole(QPalette::Base);
    aImage->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);
    aImage->setScaledContents(true);

    plotTable->horizontalHeader()->setDefaultSectionSize(90);
    plotTable->horizontalHeader()->hide();
    plotTable->verticalHeader()->hide();
    plotTable->setCellWidget(0,0, aImage);
    plotTable->setShowGrid(false);
    plotTable->setVerticalScrollMode(QAbstractItemView::ScrollPerPixel);
}

void HPDOWNoWtPlotDisplay::displayPlot()
{
  // plot in myoptplot.jpeg
    double scaleFactor;
    QFont font("Monospace");
    font.setStyleHint(QFont::TypeWriter);

    QDir dir(homeDir.absoluteFilePath(projectName));

    QFile aFile(dir.absoluteFilePath(theOWImageFile));

    if (aFile.exists()){  // display the ow plot

        QString fileName = dir.absoluteFilePath(theOWImageFile);
        QImage image(fileName);
        if (image.isNull()) {
             QMessageBox::information(this, tr("Image Viewer"),
                                            tr("Cannot load %1.").arg(fileName));
             return;
        }
        aImage->setPixmap(QPixmap::fromImage(image));
        scaleFactor = 1.0;
        aImage->adjustSize();
        aImage->resize(scaleFactor * aImage->pixmap()->size());
    }
    plotTable->resizeColumnsToContents();
    plotTable->resizeRowsToContents();
  }

bool HPDOWNoWtPlotDisplay::validatePage(){
    if (HPDOWNoWtToolsPagePtr->getProjectState() ==  HPDOWNoWtToolsPagePtr->newProject ){
      return true;
    } else {
      return true;  // force backup to results page ??
    }
}
