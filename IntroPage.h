// copyright 2019 Variability Associates

#ifndef IntroPage_H
#define IntroPage_H
#include "VariabilityWizard.h"
class IntroPage : public QWizardPage
{
    Q_OBJECT
public:
    IntroPage(QWidget *parent = nullptr);
    typedef enum  {VATools, OptTools, OWTools, OWNoWtTools, MTools} toolCategory;
    toolCategory getToolCategory();  // depends on which radio button pressed
                                     // and for OW/OWNoWt, a message box selection
    int nextId() const;

private slots:
   void OptimizationSelected(bool);
   void OWSelected(bool b);
   void MSelected(bool b);

private:
     bool sameUnits;
     QGridLayout *layout ;  // layouts the screen in a grid
     void defineLayout();   // performs the layout
     void createDiagram();  // defines the image
     void createButtons();  // allocates the buttons

     QGroupBox *buttonBox;  // for suite selection
     QVBoxLayout *vbox;     // layouts the buttons vertically

     QLabel       *topLabel;      // text at the top of the page
     QLabel       *imageDiagram;  // the image is placed in a label
     QLabel       *aBlankLabel;   // provides space between the buttons
     QLabel       *anotherBlankLabel;  // more space between the buttons

     QRadioButton *HPDVARadioButton;  // to execute one of the
                                      // Variability tools such as TAVA
     QRadioButton *HPDOPTRadioButton; // to execute the optimization tool
     QRadioButton *HPDOWRadioButton;  // to execute the ow tool
     QRadioButton *HPDMRadioButton;   // to execute one of the miscellaneous tools
};
#endif // IntroPage_H
