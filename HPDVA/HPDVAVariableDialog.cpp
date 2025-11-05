// copyright 2018 Variability Associates

#include "VariabilityWizard.h"
#include "HPDVA/HPDVAVariableDialog.h"
#include "HPDVA/HPDVAResultsPage.h"

extern HPDVAResultsPage *HPDVAResultsPagePtr;
HPDVAVariableDialog::HPDVAVariableDialog(QWidget *)
{
    homeDir = QDir::homePath();
    projectName = HPDVAResultsPagePtr->getProjectName();
    theVariableNames  =  HPDVAResultsPagePtr->getVariableNames();
    variableNames   = theVariableNames.split(QRegExp("\\s+"),QString::SkipEmptyParts);
    projectType     = HPDVAResultsPagePtr->getProjectType();
    numberVariables = variableNames.size();
    theAngleFile    = "AngleVariables.txt";
    theContribFile  = "Contribs.txt";
    theCAAnsFile    = "CAAns.txt";
    theTextFile     = "TextAns.txt";
    theSpreadsFile  = "Spreads.txt";
    theSimpleSpreadsFile = "CrossSimple.txt"; // CrossTerms without extra html
                                              // and with variable names
    theSimpleAnsFile = "CASimple.txt";  // Answer File without the extra html for spacing
    FilesToCopy << theCAAnsFile <<
                   theTextFile << theSpreadsFile << theSimpleAnsFile << theSimpleSpreadsFile;

    int numberColumns = 1 + numberVariables/5;  // display 5 variables per column
    int count = 1;

    directions = new QLabel(tr("Identify up to 3 N-U RVs. \n     (If more see instructions.)"));
    moreDirections = new QLabel(tr("\n(After clicking \"OK,\" wait for new results to appear.)"));

    for (int i = 0; i < numberVariables; i++){
         checkList << new QCheckBox(variableNames[i]);
    }

    QGridLayout *layout = new QGridLayout;

    buttonBox = new QDialogButtonBox(QDialogButtonBox::Ok);
    connect(buttonBox, SIGNAL(accepted()), this, SLOT(accept()));

    layout->addWidget(directions,0,0,1,4, Qt::AlignCenter);  // directions span 4 columns
    for (int j = 0; j < numberColumns; j++){
    // column 0, for first 5 variables in rows 1..5
    // column 1, for second 5 variables in rows 1..5
    // ...

    for (int i = 0; (i < 5  && count <= numberVariables); i++){
        layout->addWidget(checkList[count-1],i+1,j, Qt::AlignLeft);
        count++;
    }
    }
    layout->addWidget(moreDirections,6,0,1,4,Qt::AlignCenter);
    layout->addWidget(buttonBox,7,3,1,1,Qt::AlignLeft);  // ok in row 7
    setLayout(layout);
}

void HPDVAVariableDialog::done(int r)
    {
    if(QDialog::Accepted == r) // ok was pressed
    {
        if(dataIsValid()) // validate the data
        {  writeOut();
           QDialog::done(r);
           return;
        }
        else
        {
           QMessageBox msgBox;
           msgBox.setText("Up to three variables can be chosen.");
           msgBox.setInformativeText("Please check at least one and up to three variables");
           msgBox.setStandardButtons(QMessageBox::Ok );
           p =  msgBox.mapToGlobal(msgBox.pos());

           int ret = msgBox.exec();
           ret++;  // for compiler warning
           return;
         }
    }
    else // cancel, close or exc was pressed
    {
      QDialog::done(r);
      return;
    }
 }

bool HPDVAVariableDialog::dataIsValid(){
    int count = 0;
    numberContribs = 1;
    theAngles.clear();
    for (int i = 0;  i < numberVariables; i++){
        if (checkList[i]->isChecked()){
            count++;
            numberContribs = 6 * numberContribs;
            theAngles << variableNames[i];
        }
    }
    // initialize the  contribs file
    // with number of Variables and total number of contribs
    if (count < 1 || count > 3)  return false;  // error out
    initContribs();
    doRuns();
    writeAnswers();
//    displayAns();   // RV, %contrib and average spread
    writeSpreads(); // cross terms and average spread
    return true;
}

void HPDVAVariableDialog::writeOut(){

    QString projectName = HPDVAResultsPagePtr->getProjectName();
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile angleFile(dir.absoluteFilePath(theAngleFile));

    if (angleFile.open(QIODevice::WriteOnly)) {
          QTextStream output(&angleFile);
          QString aLine;

          for (int i = 0; i < theAngles.size(); i++){
              aLine = theAngles[i] + "\n";
              output << aLine;
          }
          angleFile.close();
     }
    copyForRun();  // add the other files with the run number
}

void HPDVAVariableDialog::initContribs(){

    QString projectName = HPDVAResultsPagePtr->getProjectName();
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile contribFile(dir.absoluteFilePath(theContribFile));
    firstTime = true;
    firstTimeSpread = true;
    firstCross = true;
    if (contribFile.open(QIODevice::WriteOnly)) {
          QTextStream output(&contribFile);
          QString aLine;
          for (int i = 0; i < theAngles.size(); i++){
              aLine = QString::number(numberVariables) + " " +
                      QString::number(numberContribs) + "\n";
              output << aLine;
          }
          contribFile.close();
     }
}

void HPDVAVariableDialog::extractContribs(QString aFileName){

    QString projectName = HPDVAResultsPagePtr->getProjectName();
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile ansFile(dir.absoluteFilePath(aFileName));
    QStringList aSplit;
    bool ok;
    bool done = false;

     if (ansFile.open(QIODevice::ReadOnly)) {
          QString aLine, bLine;
          // first search for a line with "---"
          while (!done  && !(ansFile.atEnd()) ){
              aLine = ansFile.readLine();
              done = aLine.contains("---");
          }
          // then extract the contributions
          for (int i = 0; i < numberVariables; i++){
              aLine = ansFile.readLine();
              bLine = ansFile.readLine();  // to discard
              aSplit  = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);

              if (firstTime){
                  contribValues << aSplit[1].toDouble(&ok);
              } else {
                  contribValues[i] = contribValues[i] + aSplit[1].toDouble(&ok);
              }
          }
          ansFile.close();
     }
     firstTime =false;
}

void HPDVAVariableDialog::extractSpreads(QString aFileName){

    QString projectName = HPDVAResultsPagePtr->getProjectName();
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile ansFile(dir.absoluteFilePath(aFileName));
    QStringList aSplit;
    bool ok;
    bool done = false;

     if (ansFile.open(QIODevice::ReadOnly)) {

          QString aLine;
          // first search for a line with "Spreads due to SINGLE"
          while (!done  && !(ansFile.atEnd()) ){
              aLine = ansFile.readLine();
              done = aLine.contains("Spreads due to SINGLE");
          }
          done = false;
          // then skip a line
          aLine = ansFile.readLine();

          // then extract the spreads
          for (int i = 0; i < numberVariables; i++){
              aLine = ansFile.readLine();

              aSplit  = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);

              if (firstTimeSpread){
                  spreadValues << aSplit[1].toDouble(&ok);
              } else {
                  spreadValues[i] = spreadValues[i] + aSplit[1].toDouble(&ok);
              }
          }
          ansFile.close();
     }
     firstTimeSpread =false;
}

bool HPDVAVariableDialog::extractCrossTerms(QString aFileName){

    QString projectName = HPDVAResultsPagePtr->getProjectName();
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile ansFile(dir.absoluteFilePath(aFileName));
    QStringList aSplit;
    bool ok;
    bool done = false;
    bool crossExists = false;
    bool factorFound;

    if (ansFile.open(QIODevice::ReadOnly)) {

          QString aLine;
          // first search for a line with "Spreads due to CROSSED"
          while (!done  && !(ansFile.atEnd()) ){
              aLine = ansFile.readLine();
              done = aLine.contains("Spreads due to CROSSED");
          }
          done = false;
          // then skip a line
          aLine = ansFile.readLine();
          // check if there is existance of at least one cross term
          aLine = ansFile.readLine();
          if (aLine.contains("None")) {
              ansFile.close();
              crossExists = false;
              return crossExists;
          }
          crossExists = true;
          // skip two more lines
          aLine = ansFile.readLine();
          aLine = ansFile.readLine();
          // then extract the spreads
          done = false;
          while (!done  && !(ansFile.atEnd()) ){

              aLine = ansFile.readLine();
              done = aLine.contains("---") || aLine.size() < 10;
              if (!done){
                aLine.replace(',', " ");
                aLine.replace('(', " ");
                aLine.replace(')', " ");

                aSplit  = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
        //
                if (aSplit.size() == 3){
                if (firstCross){
                    factorA << aSplit[0];
                    factorB << aSplit[1];
                    spreads << aSplit[2].toDouble(&ok);
                    counts  << 1;
                    crossExists = true;
                } else {
                    factorFound = false;
                    for (int i = 0; i < factorA.size(); i++){
                      // search for a factorA, factorB in the list

                        if (factorA[i] == aSplit[0]  && factorB[i] == aSplit[1]){
                            factorFound = true;
                          // add to the spreads
                            spreads[i] = spreads[i] + aSplit[2].toDouble(&ok);
                            counts[i] = counts[i] + 1;
                        }// end if

                    } // end for
                    if (!factorFound){
                        // add to the lists
                        factorA << aSplit[0];
                        factorB << aSplit[1];
                        spreads << aSplit[2].toDouble(&ok);
                        counts  << 1;
                        crossExists = true;
                    }
                }  // end if first cross
                } // end if 3
              } // end if !done
          }
          ansFile.close();
     }  // if open
     firstCross =false;
     return crossExists;
}

void HPDVAVariableDialog::doRuns(){
    QString thePiTools  = QCoreApplication::applicationDirPath() + "/HPDVA/Fortran/";
    QString projectName = HPDVAResultsPagePtr->getProjectName();
    QString aCommand;
    QString thePies = thePiTools + "pidata" +
                      QString::number(theAngles.size()) + ".dat";
    QString aLine;
    QStringList aSplit;
    QFile piFile(thePies);

    int len;
    double sum;
    int  runCount;
    saveTheOutFile();
    piFile.open(QIODevice::ReadOnly);
    runCount = 1;
    while (!piFile.atEnd()){
        aLine = piFile.readLine();
        aSplit  = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);
        reformData(aSplit);

        // copy the newData to R000.dat
        copyData();

       // run sensit
        if (projectType == "Linz"){
            //  R000.exe tmp.dat R000.var
           aCommand = "./R000.exe tmp.dat R000.var";
           len = executeCommand(aCommand, projectName);

} else {
        //  R000s.exe tmp.dat R000.var
       aCommand = "./R000s.exe tmp.dat R000.var";
       len = executeCommand(aCommand, projectName);

   //     system("./R000s.exe tmp.dat R000.var");
}
        if (projectType == "Linz"){
            extractContribs("R000.ans");
            if (extractCrossTerms("R000.ans"))
                extractSpreads("R000.ans");

        }else{

        extractContribs("tmp.out");
        if (extractCrossTerms("tmp.out"))
            extractSpreads("tmp.out");
}
        runCount++;
    }
    // average the values
    for (int i=0; i < numberVariables; i++){
        contribValues[i] = contribValues[i]/numberContribs;
        if (spreadValues.size()>0)
        spreadValues[i]  = spreadValues[i]/numberContribs;
    }
    if (spreads.size()>0)
    for (int i=0; i < spreads.size(); i++){
        spreads[i] = spreads[i]/counts[i];
    }
    // Normalize the results
    sum = 0.0;
    for (int i=0; i < numberVariables; i++){
        sum = sum + contribValues[i];
    }
    for (int i=0; i < numberVariables; i++){
        contribValues[i] = 100.0 * contribValues[i]/ sum;
    }
    len++;  // for compile time warning
    // restore theOutFile, R000.out
    restoreTheOutFile();

}

void HPDVAVariableDialog::writeAnswers(){
    QString theName;
    QString theContrib, theSpread;
    QString theText, theOutAns, theSimpleAns;
    QString theBlanks;

    int noBlanks, noBlanks2;
    QString extraBlanks;
    QString moreBlanks;
    QString directionsSensit = tr("\n(After clicking \"OK,\" when you then click \"Print Full Report,\" the Printout will show BOTH the Averaged CA Results AND those from this particular Sensit Run.   \nALSO, it will show CROSS term effects of importance.)");
    QString directionsTAVA = tr("\nAfter clicking \"OK,\" when you then click \"Print Full Report,\" the Printout of the Contrib. Analysis part of the results will show BOTH the Averaged CA Results AND those from this particular TAVA Run   \n(also, that page will show CROSS term effects of importance).");
    QString directionsMMT = tr("\n(After clicking \"OK,\" when you then click \"Print Full Report,\" the Printout will show BOTH the Averaged CA Results AND those from this particular MMT Run.   \nALSO, it will show CROSS term effects of importance.)");
    QString directionsLinz = tr("\n(After clicking \"OK,\" when you then click \"Print Full Report,\" the Printout will show BOTH the Averaged CA Results AND those from this particular Linz Run.   \nALSO, it will show CROSS term effects of importance.)");

    QString directions;
    QString htmlBlanks, htmlBlanks2;
    theText = "";
    theOutAns = "";
    theSimpleAns = "";
    if (projectType == "Sensit"){
        directions = directionsSensit;
    }
    if (projectType == "TAVA"){
        directions = directionsTAVA;
    }
    if (projectType == "MMT"){
        directions = directionsMMT;
    }
    if (projectType == "Linz"){
        directions = directionsLinz;
    }
    for (int i=0; i < numberVariables; i++){

        theName = variableNames[i];

        theContrib = QString::number(contribValues[i],'f',1);
        if (spreadValues.size()>0){
        theSpread  = QString::number(spreadValues[i], 'e' ,3);
        } else {
            theSpread = "";
        }
        noBlanks =  15 - theName.size() - theContrib.size();
        noBlanks2 = 18 - theSpread.size();
        theBlanks =  theBlanks.fill(' ', noBlanks);
        moreBlanks = moreBlanks.fill(' ',6);
        htmlBlanks = ""; htmlBlanks2 = "";
        for (int i=0; i < noBlanks; i++){
            htmlBlanks = htmlBlanks + "&nbsp;";
        }
        if (theSpread != "")
        for (int i=0; i < noBlanks2; i++){
            htmlBlanks2 = htmlBlanks2 + "&nbsp;";
        }
        if (theContrib.size() == 3){
            extraBlanks = "   ";
        }else{
            extraBlanks = "";
        }
        theText = theText +  theName +  theBlanks + "\t" + extraBlanks + theContrib +
                 "\n";
        theOutAns = theOutAns + "<p align=\"center\" style=\" font-size:10pt;\">" + theName +  "&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;"  +
                htmlBlanks +  theContrib + htmlBlanks2 + theSpread + "  </p>";
        theSimpleAns = theSimpleAns + theName + "     " + theContrib + "     " +
                theSpread + "\n" ;
   }

    writeAns(theOutAns, theCAAnsFile);

    theText = theText + directions;

    writeAns(theText, theTextFile);

    writeAns(theSimpleAns, theSimpleAnsFile);
}

void HPDVAVariableDialog::writeAns(QString text, QString fileName){

    QString projectName = HPDVAResultsPagePtr->getProjectName();
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile ansFile(dir.absoluteFilePath(fileName));

    if (ansFile.open(QIODevice::WriteOnly)) {
          QTextStream output(&ansFile);
          output<<text;
          ansFile.close();
   }
}

void HPDVAVariableDialog::reformData(QStringList theSplit){

    QString projectName = HPDVAResultsPagePtr->getProjectName();
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile dataFile(dir.absoluteFilePath("R000.dat"));
    QFile newDataFile(dir.absoluteFilePath("newData.dat"));

    int count=0;

     if (dataFile.open(QIODevice::ReadOnly) && newDataFile.open(QIODevice::WriteOnly)) {
          QString aLine, bLine;
          QStringList aSplit;
          QTextStream output(&newDataFile);
          // first copy first line
          aLine = dataFile.readLine();
          output << aLine ;
          for (int i = 0; i < numberVariables; i++){
              aLine = dataFile.readLine();

          // Then read each line from the data file and replace with pi data if
          // the variable is an angle
          if (checkList[i]->isChecked()){
              // the ith variable is an angle
              // replace the min, max with data from the Split
              aSplit  = aLine.split(QRegExp("\\s+"),QString::SkipEmptyParts);

              switch (theSplit.size()){

              case 2: // one angle variable
                  //min is theSplit[0] and aSplit[1]
                  aSplit[1] = theSplit[0];
                  aSplit[2] = theSplit[1];
                  break;
              case 4: // two angle variables
                  if (count == 0){
                      // the first angle
                      aSplit[1] = theSplit[0];
                      aSplit[2] = theSplit[1];
                  } else {
                      // the second angle
                      aSplit[1] = theSplit[2];
                      aSplit[2] = theSplit[3];
                  }
                  break;
              case 6: // three angle variables
                  if (count == 0){
                      // the first angle
                      aSplit[1] = theSplit[0];
                      aSplit[2] = theSplit[1];
                  }
                  if (count == 1){
                      // the second angle
                      aSplit[1] = theSplit[2];
                      aSplit[2] = theSplit[3];
                  }
                  if (count == 2){
                      // the second angle
                      aSplit[1] = theSplit[4];
                      aSplit[2] = theSplit[5];
                  }
                  break;
              default:
                  // error
                  break;
              }
              // put back together the line
              bLine = aSplit.join(" ");
              output << bLine +"\n";
              count ++;
          } else {
              // just copy
              output << aLine ;
          }
      }
          dataFile.close();
          newDataFile.close();
   }
}

void HPDVAVariableDialog::copyData(){

    QString projectName = HPDVAResultsPagePtr->getProjectName();
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile dataFile(dir.absoluteFilePath("R000.dat"));
    QFile newDataFile(dir.absoluteFilePath("newData.dat"));

    if (newDataFile.exists()){
        dataFile.remove();
        newDataFile.copy("R000.dat");
    }
 }

void HPDVAVariableDialog::copyFile(QString fileName, QString project){
    // copy file to one suffixed with the run number

    QString newName;

    QString theRunNumber = HPDVAResultsPagePtr->getCurrentToolRun();

    QDir dir(homeDir.absoluteFilePath(project));

    QFile aFile(dir.absoluteFilePath(fileName));

    newName = fileName + ".run" + theRunNumber;

    QFile bFile(dir.absoluteFilePath(newName));

    if (bFile.exists()){
        bFile.remove();
    }
        aFile.copy(fileName, newName);
}

void HPDVAVariableDialog::writeSpreads(){
    QString projectName = HPDVAResultsPagePtr->getProjectName();
    QDir dir(homeDir.absoluteFilePath(projectName));
    QFile spreadsFile(dir.absoluteFilePath(theSpreadsFile));
    QFile simpleSpreadsFile(dir.absoluteFilePath(theSimpleSpreadsFile));
    QString theFactors, theSpread, theCount;
    QString theOutAns;
    QString simpleOutAns;
    QString theBlanks;

    int noBlanks, noBlanks2;

    QString htmlBlanks, htmlBlanks2;

    theOutAns = "<p align=\"center\" style=\" font-size:10pt;\">";
    if (spreads.size() > 0){
    for (int i=0; i < spreads.size(); i++){

        theFactors = "(" + factorA[i] + "," +
                           factorB[i] + ")";

        theSpread  = QString::number(spreads[i], 'e' ,3);

        theCount   = QString::number(counts[i]);
        noBlanks =  18 - theFactors.size();
        noBlanks2 = 20 - theSpread.size();
        theBlanks =  theBlanks.fill(' ', noBlanks);
        htmlBlanks = ""; htmlBlanks2 = "";
        for (int j=0; j < noBlanks; j++){
            htmlBlanks = htmlBlanks + "&nbsp;";
        }
        for (int j=0; j < noBlanks2; j++){
            htmlBlanks2 = htmlBlanks2 + "&nbsp;";
        }
        theOutAns = theOutAns + theFactors   +
                      htmlBlanks +  theSpread + htmlBlanks2 + theCount  + "  &nbsp;<br>";
        simpleOutAns = simpleOutAns + theFactors + " " + theSpread + " " + theCount + "\n";
   }
    } else {
        theOutAns = "None that are significant";
        simpleOutAns = theOutAns;
    }
    theOutAns = theOutAns + "</p>";
    simpleOutAns = simpleOutAns + "\n";
    if (spreadsFile.open(QIODevice::WriteOnly)) {
          QTextStream output(&spreadsFile);
          output<<theOutAns;
          spreadsFile.close();
   }
    if (simpleSpreadsFile.open(QIODevice::WriteOnly)) {
          QTextStream output(&simpleSpreadsFile);
          output<<simpleOutAns;
          simpleSpreadsFile.close();
   }

}

// copy to files with run nos.
void HPDVAVariableDialog::copyForRun(){
    for (int i = 0 ; i < FilesToCopy.size(); i++) {
        copyFile(FilesToCopy[i], projectName);
     }
}

int  HPDVAVariableDialog::executeCommand (QString aCommand, QString project) {

    QString theScriptName = "tempscript.sh";

    char command[256];
    int len;
    QByteArray ba;
    const char * str;

   QString aName = homeDir.absoluteFilePath(project);
   QDir::setCurrent(aName);
   QFile scriptFile(theScriptName);
   QString aLine;
   QString theCommand;

   // create a script file to execute the command
   if (scriptFile.open(QIODevice::WriteOnly))
   {
       QTextStream output(&scriptFile);

  //     theCommand =  "#! /bin/tcsh ";
   //    aLine =  theCommand + "\n";
   //    output<< aLine;

       theCommand =  "#!/bin/bash ";
       aLine = theCommand + "\n";
       output<< aLine;
       theCommand = "source /opt/intel/bin/compilervars.sh intel64";
       aLine = theCommand + "\n";
       output<< aLine;

       aLine = aCommand + "\n";
       output << aLine;
       scriptFile.close();
   }

   // make the file executeable
   theCommand = "/bin/chmod 777 " + theScriptName;

   ba = theCommand.toLatin1();
   str = ba.data();

   sprintf(command, "%s", str);

   len = system(command);

   theCommand = aName +"/tempscript.sh";

   ba = theCommand.toLatin1();
   str = ba.data();
   len = strlen(str);

   sprintf(command, "%s", str);
   len = system(command);

  return len;
}

void HPDVAVariableDialog::saveTheOutFile(){
    // save R000.out to R000.out.sav


    QString newName, fileName;

    fileName = "R000.out";

    QDir dir(homeDir.absoluteFilePath(projectName));

    QFile aFile(dir.absoluteFilePath("R000.out"));

    newName = "R000.out.sav";


    QFile bFile(dir.absoluteFilePath(newName));

    if (bFile.exists()){
        bFile.remove();
    }
        aFile.copy(fileName, newName);
}

void HPDVAVariableDialog::restoreTheOutFile(){
    // restore R000.out.sav to R000.out

    QString newName, fileName;

    fileName = "R000.out.sav";

    newName = "R000.out";

    QDir dir(homeDir.absoluteFilePath(projectName));

    QFile aFile(dir.absoluteFilePath("R000.out.sav"));

    QFile bFile(dir.absoluteFilePath(newName));

    if (bFile.exists()){
        bFile.remove();
    }
        aFile.copy(fileName, newName);
}
