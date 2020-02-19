// copyright 2018 Variability Associates

#include "VariabilityWizard.h"

#include "HPDOW/HPDOWToolsPage.h"
#include "HPDOW/HPDOWPlotDisplay.h"
#include "HPDOW/HPDOWOldProject.h"

#include <QRegExp>
#include <QSyntaxHighlighter>
#include <QAbstractItemView>

extern HPDOWToolsPage * HPDOWToolsPagePtr;
extern HPDOWPlotDisplay *HPDOWPlotDisplayPtr ;
extern HPDOWOldProjectPage * HPDOWOldProjectPagePtr;

HPDOWPlotDisplay::HPDOWPlotDisplay(QWidget *parent)
    : QWizardPage(parent)
{
    theOWImageFile     = "myoptplot.jpeg";
    homeDir = QDir::homePath();
}

void HPDOWPlotDisplay::defineLayout(){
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

void HPDOWPlotDisplay::initializePage(){
    if (HPDOWToolsPagePtr->getProjectState() ==  HPDOWToolsPagePtr->newProject ){
      projectName = HPDOWToolsPagePtr->getOWProjectName();
    } else {
      projectName = HPDOWOldProjectPagePtr->getOWProjectName();
    }
    createPlotArea();
    setButtonText(QWizard::CancelButton, "Exit");

    defineLayout();
    displayPlot();
}

void HPDOWPlotDisplay::regenPlot()
{
    displayPlot();
}

int HPDOWPlotDisplay::nextId() const
{
    HPDOWPlotDisplayPtr->regenPlot();
    return VariabilityWizard::HPD_OW_Results_Page;
}

void HPDOWPlotDisplay::createPlotArea()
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

void HPDOWPlotDisplay::displayPlot()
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

bool HPDOWPlotDisplay::validatePage(){
    if (HPDOWToolsPagePtr->getProjectState() ==  HPDOWToolsPagePtr->newProject ){
      return true;
    } else {
      return true;  // force backup to results page ?
    }
}
