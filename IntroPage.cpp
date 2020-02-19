// copyright 2019 Variability Associates

// first page seen by user
// has buttons to select HPD suite
// has popups to describe the suite when selected

#include "VariabilityWizard.h"
#include "IntroPage.h"
extern IntroPage *IntroPagePtr;

IntroPage::IntroPage(QWidget *parent)
    : QWizardPage(parent)
{
    parent->move(50,50);
    setTitle(tr("\n\n\n           HPD Software Suites               "));
    topLabel = new QLabel(tr("<b><font color = red>CHOOSE </font>a Suite to execute any of its Paths</b>"));
    topLabel->setWordWrap(false);  // ensures the topLabel appears on one line

    createDiagram();  // sets the image for the diagram in a label
    createButtons();  // sets the text in the desired format for each button
    defineLayout();   // places each element in the page in a grid layout

    setButtonText(QWizard::HelpButton, tr("Clarification"));  // resets the default
                                                              // text for the Help button
    setButtonText(QWizard::CancelButton, tr("Exit")); // resets the default
                                                      // text for the Cancel button
}

int IntroPage::nextId() const
{
    if (HPDVARadioButton->isChecked())
        return VariabilityWizard::HPD_VA_Page;
    if (HPDOPTRadioButton->isChecked()) 
        return VariabilityWizard::HPD_Opt_Tools_Page;
    if (HPDOWRadioButton->isChecked()){
        //same units- yes  to select between weights and no weights
        if (sameUnits){
           return VariabilityWizard::HPD_OW_Tools_Page;
        } else {
            // same units - no
           return VariabilityWizard::HPD_OW_NoWt_Tools_Page;
        }
    }
    if (HPDMRadioButton->isChecked())
        return VariabilityWizard::HPD_M_Tools_Page;
    return VariabilityWizard::HPD_VA_Page;
}

IntroPage::toolCategory IntroPage::getToolCategory(){
    if (HPDVARadioButton->isChecked())
        return VATools;
    if (HPDOPTRadioButton->isChecked())
        return OptTools;
    if (HPDMRadioButton->isChecked())
        return MTools;

    if (HPDOWRadioButton->isChecked()){
        if (sameUnits){
           return OWTools;
        } else {
           return OWNoWtTools;
        }
    }
 ////   return OWTools;

  ////  if (HPDMRadioButton->isChecked())
  ////      return MTools;
    return VATools;
}

void IntroPage::defineLayout(){
    layout = new QGridLayout;
    layout->addWidget(topLabel,0,5,1,Qt::AlignCenter);
    layout->addWidget(buttonBox,1,12,1,Qt::AlignCenter);
    setLayout(layout);
}

void IntroPage::createDiagram()
{
    setPixmap(QWizard::WatermarkPixmap, QPixmap(":/images/GUI_A6.jpg"));
}

void IntroPage::createButtons()
{
     buttonBox = new QGroupBox();

     HPDVARadioButton   = new QRadioButton(tr("HPD_VA "));
     HPDVARadioButton->setAutoFillBackground(true);
     HPDVARadioButton->setStyleSheet("background-color: rgb(255, 255, 255); color: rgb(255,0, 0); position: absolute; top: 100px; left:100px;");

     HPDOPTRadioButton  = new QRadioButton(tr("HPD_Opt "));
     HPDOPTRadioButton->setAutoFillBackground(true);
     HPDOPTRadioButton->setStyleSheet("background-color: rgb(255, 255, 255); color: rgb(255,0, 0)");

     HPDMRadioButton = new QRadioButton(tr("HPD_M "));
     HPDMRadioButton->setAutoFillBackground(true);
     HPDMRadioButton->setStyleSheet("background-color: rgb(255, 255, 255); color: rgb(255,0, 0)");

     HPDOWRadioButton  = new QRadioButton(tr("HPD_OW "));
     HPDOWRadioButton->setAutoFillBackground(true);
     HPDOWRadioButton->setStyleSheet("background-color: rgb(255, 255, 255); color: rgb(255,0, 0)");

     aBlankLabel = new QLabel(" ");
     anotherBlankLabel = new QLabel(" ");

     HPDVARadioButton->setChecked(true);

     vbox = new QVBoxLayout;

     vbox->addWidget(HPDVARadioButton);
     vbox->addWidget(HPDOPTRadioButton);
     vbox->addWidget(HPDMRadioButton);
     vbox->addWidget(aBlankLabel);
     vbox->addWidget(anotherBlankLabel);
     vbox->addWidget(HPDOWRadioButton);
     vbox->addStretch(1);
     buttonBox->setStyleSheet("margin-top:0px;border:0px;padding: 0 0px;");

     buttonBox->setLayout(vbox);
     buttonBox->setFlat(true);
     connect(HPDOPTRadioButton, SIGNAL(clicked(bool)), this, SLOT(OptimizationSelected(bool)));
     connect(HPDOWRadioButton,  SIGNAL(clicked(bool)), this, SLOT(OWSelected(bool)));
     connect(HPDMRadioButton,  SIGNAL(clicked(bool)), this, SLOT(MSelected(bool)));
}

void IntroPage::OptimizationSelected(bool b){
    QString okText = tr("<FONT SIZE=1>Ok</FONT>");
    QString lineA;
    QString lineB;
    QString lineC;
    QString lineD;

    QString bullet = QString(" %1  ").arg(QChar(0x2022));

    lineA = tr("<P><FONT SIZE=1>An HPD_Opt run requires FIRST </FONT></P>");
    lineB = "<P><FONT SIZE=3 >" + bullet + tr("</FONT><FONT SIZE=1 > running a </FONT><FONT SIZE=1 COLOR=RED>\"DUMMY\"</FONT><FONT SIZE=1> HPD_VA/TAVA run </FONT></P>");
    lineC = tr("<P><CENTER><FONT SIZE=1>OR </FONT></CENTER></P>");
    lineD = "<P><FONT SIZE=3 >" + bullet + tr("</FONT><FONT SIZE=1 >providing </FONT><FONT SIZE=1 COLOR=RED>\"Datafile\"</FONT><FONT SIZE=1> Name(s) </FONT></P>");

    // pop up warning
    if (b){
       QPoint p = this->mapToGlobal(this->pos());

       QMessageBox *msg = new QMessageBox(this);
       msg->setWindowTitle(tr("HPD_Opt Selected"));
       msg->setText(lineA + lineB + lineC + lineD);
       msg->setIcon(QMessageBox::NoIcon);
       msg->setButtonText(0,okText);
       msg->move(p.x()+120,p.y()+120);
       msg->exec();
    }
}

void IntroPage::OWSelected(bool b){
    int ret;
    QString topText = tr("<P><FONT SIZE=1>This program is for finding the common OW for 2 or more z's. <br>It requires FIRST running at least two HPD_Opt runs.</FONT></P>");
    QString botText = tr("<P><FONT SIZE=1>Do these z's have the same units? </FONT></P>");
    // pop up question
    sameUnits = false;
    if (b){

       QPoint p = this->mapToGlobal(this->pos());

       QMessageBox *msg = new QMessageBox(this);
       msg->setWindowTitle(tr("HPD_OW Selected"));
       msg->setText(topText+botText);
       msg->setIcon(QMessageBox::Question);
       msg->setStandardButtons(QMessageBox::Yes | QMessageBox::No );
       msg->setDefaultButton(QMessageBox::No);
       msg->move(p.x()+120,p.y()+120);
       ret = msg->exec();
       switch (ret) {
         case QMessageBox::Yes:
             // Yes was clicked
           sameUnits = true;
             break;
         case QMessageBox::No:
             // No was clicked
           sameUnits=false;
             break;
         default:
             // should never be reached
           sameUnits=false;
             break;
       }
    }
}

void IntroPage::MSelected(bool b){
    QString okText = tr("<FONT SIZE=1>Ok</FONT>");
    // pop up warning
    if (b){
       QPoint p = this->mapToGlobal(this->pos());

       QMessageBox *msg = new QMessageBox(this);
       msg->setWindowTitle(tr("HPD_M Selected"));
       msg->setText("<P><FONT SIZE=1>This program is for miscellaneous tools. </FONT></P>");
       msg->setIcon(QMessageBox::NoIcon);
       msg->setButtonText(0,okText);
       msg->move(p.x()+120,p.y()+120);
       msg->exec();
    }
}
