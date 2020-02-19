void HPDVAPrinterDialog::printCoverReport(QPrinter * thePrinter){
    QString projectName = HPDVAResultsPagePtr->getProjectName();
    QString projectSlash = "/" + projectName;
    QDir dir(homeDir.absoluteFilePath(projectName));
    savedPrinter = thePrinter;
    if (myMode == "High"){
      toolRun = "1";
    } else {
      toolRun = = HPDVAResultsPagePtr->getCurrentToolRun();
    }
    QString ansFileName = dir.absoluteFilePath("R000.ans.run"+toolRun);
    zType = HPDVAResultsPagePtr->getzType();
    if (myMode == "High") {
       toolName  = "Sensit, <i><font style=\" font-size:9pt; \">then</font></i> TAVA <font style=\" font-size:9pt; \">with High Contributors next</font>";
    
    QString sensitProjectName = HPDVAResultsPagePtr->getSensitProjectName();
        projectSlash = sensitProjectName + projectSlash;
    } else {
        toolName = HPDVAResultsPagePtr->getProjectType();
        projectSlash = toolName;
    }
    QFileInfo theAnsInfo = QFileInfo(aFileName);
    QDateTime theDateInfo = theAnsInfo.lastModified();
    QString lines;
    QString page0, page0h;
    QString savedDenFile;

    QString printerName;
    QString printerOptions = " -o page-left=72 -o page-right=36 -o page-top=72 -o page-bottom=36 -o PrintoutMode=Draft -o InputSlot=Default -o PageSize=Letter -o PageRegion=Letter -o Duplex=None -o Quality=FromPrintoutMode -o fit-to-page ";
    QFont myFont;

    printerName = thePrinter->printerName();
    myFont = getMonospaceFont();
    myFont.setPointSize(9);

    if ( zType == "1"){
        lines =  tr("z given by a functional representation ");
    }
    if ( zType == "2"){
        lines = tr("z expressed in terms of a Fortran function subprogram or a mix of functions and subprograms ");
    }
    if ( zType == "3"){
        lines =   tr("z given by a datafile of z values ");
    }

    QString p1 =
      "<!DOCTYPE HTML PUBLIC \"-//W3C//DTD HTML 4.0//EN\" \"http://www.w3.org/TR/REC-html40/strict.dtd\">";

    QString p2 = "\n<html><head><meta name=\"qrichtext\" content=\"1\" /></head><body align=\"center\" style=\" font-family:'Sans'; font-size:14pt; font-weight:400; font-style:normal;  margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;  \"> ";

    QString p4 = "<br>HPD_VA Report Cover Page";
    QString p5 = "<p align=\"center\" style=\" font-size:9pt; font-family:'Sans'; \">";

    QString p6 = tr("Project Name: ") + projectSlash;
    QString p7 =  "</p>";

    QString p11 = "<p align=\"center\" style=\" font-size:9pt;\">" + tr("Tool: ") + toolName + "</p>";

    QString p12 = tr("<p align=\"center\" style=\" font-size:9pt; \">Date: ") + theDateInfo.toString("ddd MMMM d, yyyy hh:mm:ss</p>");
    QString p13 = "<p align=\"left\" style=\" font-size:9pt;  \">" + lines + "</p>";

    QString pend =
        "</body></html>";

    QTextDocument *theHeader;

    QString note         = tr("Note: Your density distribution with High Contributors is stored in");
    QString noteContinued = tr("(You may wish to copy this file to your DEN directory with a new name<BR>       for later usage.)");
    QString adjustNote    = tr("      Your ADJUSTED density distribution is stored in");
    QString anglesNote = tr("Some input RVs are angles with Non-Unique Distributions");
    QFile contribAns(dir.absoluteFilePath("CAAns.txt"));

    QString numberSensitRun = HPDVAResultsPagePtr->getCurrentToolRun();

        // display the note about saving the density
        QString denLocation, adjustDenLocation;
        denLocation  = dir.absoluteFilePath("R000.den.run1");
        adjustDenLocation = dir.absoluteFilePath("R000.DENA.run1");
        p13 = p13 + "<p align=\"left\" style=\" font-size:8pt;\">" + note ;
        savedDenFile = nameOfSavedFile(projectName);

        p13 = p13 + "<br>" + "           " + denLocation + "</p>";

        p13 = p13 + "<p align=\"left\" style=\" font-size:8pt;\">" + adjustNote ;

        if( savedDenFile.size() > 0 ){
            p13 = p13 + "<br>        " + adjustDenLocation + "<br>          and in <br>";
            p13 = p13 + "              " + QDir::homePath() + "/DEN/" + savedDenFile + "</p>";
        } else {
             p13 = p13 + "<br>" + "           " + adjustDenLocation + "</p>";
        }

        p13 = p13 + "<p align=\"left\" style=\" font-size:8pt;  -qt-block-indent:50px;\">" + "      " +  noteContinued + "</p>";

        if (contribAns.exists()){
            p13 = p13 + "<p align=\"left\" style=\" font-size:8pt;\">" + anglesNote ;
            p13 = p13 +  "</p>";
        }

        // the rv info
        // from the Sensit project

        if (myMode == "High") {
            page0 = getRVs(sensitProjectName, numberSensitRun);

        // the Fortran statements
        // from the Sensit project
           page0 = page0 + "\n " + getStatements(sensitProjectName, numberSensitRun);
        } else {
           page0 = getRVs(projectName, toolRun);
          page0 = page0 + "\n " + getStatements(projectName, toolRun);
 
        }

           page0h = page0.replace("\n", "<br>");
 
           page0 = "<p align=\"left\" style=\" font-size:8pt; font-family:'Mono'; \">" + page0h + "</p>";

    QString Total = p1+p2+p4+p5+p6+p7+p11+p12 + p13 +
            page0 +
            pend;

    thePrinter->setPageSizeMM(QSizeF(215.9,279.4));
    thePrinter->setFullPage(true);
    const qreal PT_MM = 25.4/72.0;
    thePrinter->setOrientation(QPrinter::Portrait);
    thePrinter->setPageMargins(QMarginsF(0.5,1.0,0,0));

    theHeader = new QTextDocument();
    theHeader->setPageSize(QSizeF(thePrinter->pageRect().size()));

    theHeader->setDocumentMargin(15.0/PT_MM);
    theHeader->setHtml(Total);
    thePrinter->setOrientation(QPrinter::Portrait);
//     thePrinter->setFullPage(true);

   thePrinter->setPageMargins(QMarginsF(0.5,1.0,0,0));
   thePrinter->setOutputFormat(QPrinter::PdfFormat);
   thePrinter->setOutputFileName("Cover.pdf");

   theHeader->print(thePrinter);

   // sends Cover.pdf to printer
   unixPrint(printerOptions, "Cover.pdf");

}
