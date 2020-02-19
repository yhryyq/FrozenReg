// copyright 2018 Variability Associates

#include "VariabilityWizard.h"
#include "HPDVA/HPDVADensityDialog.h"
#include "HPDVA/HPDVARandomVariablesPage.h"

extern HPDVARandomVariablesPage *HPDVARandomVariablesPagePtr;
HPDVADensityDialog::HPDVADensityDialog( QWidget * ) {
    homeDir = QDir::homePath();
    projectName = HPDVARandomVariablesPagePtr->getProjectName();
    theFdenNames  << "Custom" << "Weibull" << "Name x" << "Log Normal" ;

    directions     = new QLabel( tr( "Choose one of the density function types.  " ) );
    moreDirections = new QLabel( tr( "(After choosing, set the parameters for the function type.)" ) );

    customBool  = true;
    weibullBool = false;
    nameXBool   = false;
    logNormBool = false;

    createButtons();
    createParmLabels();
    createParmValues();
    defineLayout();
}

void HPDVADensityDialog::accept() {
    int r = QDialog::Accepted;

    if( dataIsValid() ) { // validate the data
        QDialog::done( r );
        return;
     }
}

void HPDVADensityDialog::done( int r ) {
    if(QDialog::Accepted == r){  // ok was pressed
       if( dataIsValid() ) { // validate the data
           QDialog::done( r );
           return;
       } else {
           QMessageBox msgBox;
           msgBox.setText( tr( "Parameter is not valid." ) );
           msgBox.setInformativeText( tr( "Please check the parameters" ) );
           msgBox.setStandardButtons( QMessageBox::Ok );

           int ret = msgBox.exec();
           ret++;  // for compiler warning
           return;
        }
    } else { // cancel, close or exc was pressed
      QDialog::done( r );
      return;
    }
 }

bool HPDVADensityDialog::dataIsValid() {
    // First check that the entry is a number
    if ( !checkEntry() ) return false;
    // if entry ok, generate the fden function when not custom
    if ( !customBool ){
        generateFden();
    }
    return true;
}

void HPDVADensityDialog::createButtons(){

    buttonBox = new QDialogButtonBox( Qt::Vertical );

    QRadioButton *custom  = new QRadioButton( tr( "Custom Density Function" ) );
    custom->setAutoFillBackground(true);

    QRadioButton *weibull = new QRadioButton( tr( "Weibull" ) );
    weibull->setAutoFillBackground(true);

    QRadioButton *nameX   = new QRadioButton( tr( "Name x" ) );
    nameX->setAutoFillBackground(true);

    QRadioButton *logNormal = new QRadioButton( tr( "Log Normal" ) );
    logNormal->setAutoFillBackground(true);

    custom->setChecked( true );

    buttonBox->addButton( custom,    QDialogButtonBox::ActionRole );
    buttonBox->addButton( weibull,   QDialogButtonBox::ActionRole );
    buttonBox->addButton( nameX ,    QDialogButtonBox::ActionRole );
    buttonBox->addButton( logNormal, QDialogButtonBox::ActionRole );

    anOKButton = new QPushButton( "OK",this );

    connect( custom,     SIGNAL( clicked( bool ) ), this, SLOT( customSelected( bool) ) );

    connect( weibull,    SIGNAL( clicked( bool ) ), this, SLOT( weibullSelected( bool) ) );

    connect( nameX,      SIGNAL( clicked( bool ) ), this, SLOT( nameXSelected( bool) ) );

    connect( logNormal,  SIGNAL( clicked( bool ) ), this, SLOT( logNormalSelected( bool) ) );

    connect( anOKButton, SIGNAL( clicked( bool ) ), this, SLOT( OKSelected( bool ) ) );
}

void HPDVADensityDialog::defineLayout(){
    layout = new QGridLayout();
    layout->addWidget( directions, 0, 0, 1, 4, Qt::AlignCenter );
    layout->addWidget( moreDirections, 1, 0, 1, 4, Qt::AlignCenter );
    layout->addWidget( buttonBox, 2, 0, Qt::AlignLeft);

    //Parameter Labels
    layout->addWidget( groupParmsBox, 2, 1, Qt::AlignLeft );
    //Parameter Values
    layout->addWidget( groupParmValuesBox, 2, 2, Qt::AlignLeft );

    layout->addWidget( anOKButton, 4, 3, Qt::AlignRight );
    setLayout( layout );
}

void HPDVADensityDialog::createParmLabels(){
    aParm  = new QLabel( "" );
    aBlank = new QLabel( "" );
    bParm  = new QLabel( "" );
    bBlank = new QLabel( "" );
    cParm  = new QLabel( "" );

    groupParmsBox = new QGroupBox();
    parmsBox = new QVBoxLayout;

    aParm->setFixedHeight( 25 ); // to line up
    aParm->setAlignment( Qt::AlignVCenter );
    parmsBox->addWidget( aParm );

    bParm->setFixedHeight( 25 );
    bParm->setAlignment( Qt::AlignVCenter );
    parmsBox->addWidget( bParm );

    cParm->setFixedHeight( 25 );
    cParm->setAlignment( Qt::AlignVCenter );
    parmsBox->addWidget( cParm );

    groupParmsBox->setLayout( parmsBox );
}

void HPDVADensityDialog::createParmValues() {

    aLineEdit  = new QLineEdit( "", this );
    bLineEdit  = new QLineEdit( "", this );
    cLineEdit  = new QLineEdit( "", this );

    aLineEdit->setVisible( false );
    bLineEdit->setVisible( false );
    cLineEdit->setVisible( false );

    groupParmValuesBox = new QGroupBox();

    parmValuesBox = new QVBoxLayout;
       aLineEdit->setFixedHeight( 25 );
       bLineEdit->setFixedHeight( 25 );
       cLineEdit->setFixedHeight( 25 );

       // to line up
    parmValuesBox->addWidget( aLineEdit );
    parmValuesBox->addWidget( bLineEdit );
    parmValuesBox->addWidget( cLineEdit );
 //   parmValuesBox->addStretch(1);
    groupParmValuesBox->setLayout( parmValuesBox );
}

void HPDVADensityDialog::customSelected( bool select ) {
     if (select){
        customBool  = true;
        weibullBool = false;
        nameXBool   = false;
        logNormBool = false;
        clearParmLabels();
     }
}
void HPDVADensityDialog::weibullSelected( bool select ) {
    if ( select ){
       customBool  = false;
       weibullBool = true;
       nameXBool   = false;
       logNormBool = false;
       setParameters( 2 );
    }
}

void HPDVADensityDialog::nameXSelected( bool select ) {
    if ( select ){
       customBool  = false;
       weibullBool = false;
       nameXBool   = true;
       logNormBool = false;
       setParameters( 3 );
    }
}
void HPDVADensityDialog::logNormalSelected( bool select ) {
    if ( select ){
       customBool  = false;
       weibullBool = false;
       nameXBool   = false;
       logNormBool = true;
       setParameters( 2 );
    }
}

void HPDVADensityDialog::setParameters( int aNum ) {
    switch ( aNum ){
    case 1:
    case 2:
        if ( weibullBool ){
            aParm->setText("Lamda ="); aLineEdit->setText("1.0");
            bParm->setText("Kappa ="); bLineEdit->setText("1.0");
            cParm->setText("C");       cLineEdit->setText("1.0");
            aLineEdit->setVisible(true);
            bLineEdit->setVisible(true);
            cLineEdit->setVisible(false);
            cParm->setVisible(false);
        }
        if (logNormBool){
            aParm->setText("Mu =");    aLineEdit->setText("1.0");
            bParm->setText("Sigma ="); bLineEdit->setText("0.1");
            cParm->setText("C");       cLineEdit->setText("1.0");
            aLineEdit->setVisible(true);
            bLineEdit->setVisible(true);
            cLineEdit->setVisible(false);
            cParm->setVisible(false);
        }
        break;
    case 3:
        if (nameXBool){
            aParm->setText("A ="); aLineEdit->setText("1.0");
            bParm->setText("B ="); bLineEdit->setText("1.0");
            cParm->setText("C ="); cLineEdit->setText("1.0");
            aLineEdit->setVisible(true);
            bLineEdit->setVisible(true);
            cLineEdit->setVisible(true);
            cParm->setVisible(true);
        }
        break;
    }
}

void HPDVADensityDialog::clearParmLabels() {
    aParm->setText( "A" );
    bParm->setText( "B" );
    cParm->setText( "C" );
    aLineEdit->setText( "1.0" );
    bLineEdit->setText( "1.0" );
    cLineEdit->setText( "1.0" );
    aLineEdit->setVisible( false );
    bLineEdit->setVisible( false );
    cLineEdit->setVisible( false );
}

bool HPDVADensityDialog::checkEntry(){
    bool testaParmOK = true;
    bool testbParmOK = true;
    bool testcParmOK = true;
    if ( customBool ){
        return true;  // no checks
    }
    if ( weibullBool || logNormBool || nameXBool ) { // checking a and b
       aLineEdit->text().toDouble( &testaParmOK );
       bLineEdit->text().toDouble( &testbParmOK );
    }
    if ( nameXBool ){  // and checking c for nameX
       cLineEdit->text().toDouble( &testcParmOK );
    }
    if (!( testaParmOK &&  testbParmOK &&  testcParmOK ) ) {
        QMessageBox::warning( this, "",
        tr( "Specified parameters for the distribution are not valid. Please correct!" ) );
        return false;
    }
    return true;
}

void  HPDVADensityDialog::generateFden() {

    QString aLine;
    QString theCode;
    QString theFortranInfo;
    QString theVariableName = HPDVARandomVariablesPagePtr->getCurrentVariableName();
    QString theFileName = theVariableName + "k.f";

    // write to the density function file in the project
    QDir dir( homeDir.absoluteFilePath( projectName ) );
    QFile denFile( dir.absoluteFilePath( theFileName ) );

    if ( denFile.open( QIODevice::WriteOnly ) ) {
      QTextStream output(&denFile);

      theCode = tr( "       real function fden(x) " );

      aLine = theCode + "\n";
      output<< aLine;

      theFortranInfo = tr( "ccccc  Fortran Code for fden(x) that represents the  ");
      if (weibullBool) {
          theFortranInfo = theFortranInfo + "Weibull density";
      }
      if (logNormBool) {
          theFortranInfo = theFortranInfo + "log Normal density";
      }
      aLine = theFortranInfo  + "\n";
      output<< aLine;
      theFortranInfo =  tr( "ccccc  as a function of x " );
      aLine = theFortranInfo  + "\n";
      output<< aLine;
      if (weibullBool) {
          theFortranInfo = tr( "ccccc  a is lamda, b is kappa " );
      }
      if (logNormBool){
          theFortranInfo = tr( "ccccc  a is mu, b is sigma " );
      }

      aLine = theFortranInfo  + "\n";
      output<< aLine;

      theCode = "       a = " + aLineEdit->text();
      aLine = theCode  + "\n";
      output<< aLine;

      theCode = "       b = " + bLineEdit->text();
      aLine = theCode  + "\n";
      output<< aLine;

      if ( weibullBool ) {
         theCode = "       c = b - 1.0";
         aLine = theCode  + "\n";
         output<< aLine;
         theCode =  "       fden=(b/a)*(x/a)**c*exp(-(x/a)**b)";
         aLine = theCode  + "\n";
         output<< aLine;
       }

      if ( logNormBool ){
         theCode = "       c = 0.39894228";
         aLine = theCode  + "\n";
         output<< aLine;
         theCode = "       d = (log(x)-a)/b";
         aLine = theCode  + "\n";
         output<< aLine;
         theCode = "       fden = (c/(b*x))*exp(-d*d/2.0)";
         aLine = theCode  + "\n";
         output<< aLine;
      }

      theCode = tr( "       return " );
      aLine = theCode + "\n";
      output<< aLine;
      theCode = tr( "       end " );
      aLine = theCode + "\n";
      output<< aLine;
      denFile.close();
    }
}

void  HPDVADensityDialog::OKSelected( bool ) {
    if( dataIsValid() ) { // validate the data
       QDialog::done( QDialog::Accepted );
       return;
    }
 }
