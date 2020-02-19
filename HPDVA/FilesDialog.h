// copyright 2019 Variability Associates

#ifndef FILESDIALOG_H
#define FILESDIALOG_H
#include "VariabilityWizard.h"
#include "HPDVA/HPDVARandomVariablesPage.h"

class FilesDialog : public QDialog {
    Q_OBJECT

public:
    FilesDialog(QWidget *parent, QString filesDir, QString aTitle, QString thefileState);
    QString getFileName(){return theFile;}

private slots:
    void done(int);
    void rowSelected(const QModelIndex &);
    void on_sectionClicked(int);

private:
    QDir currentDir;
    QDir homeDir;
    QDir fileDir;

    bool dataIsValid();

    QString currentFileName;
    QString aFileState;
    QTableWidgetItem *selectedFileName;

    int selectedRow ;

    QDateTime fileDate;      // date of a file

    QString fileDateString;  // string form of the date

    QModelIndex theIndex;

    QString theFile;

    // Information to the user
    void createTitleTable();
    void fillTitleTable();
    // Table of projects to choose from
    void createFilesTable();
    void fillFilesTable(QString thefileState);
    QStringList filterFiles(QStringList files, QString thefileState);

    void reinit();
    void showFiles(const QStringList &files);
    void defineLayout(QString aTitle);

    QLabel    *infoLabel;

    QStringList filestNames;
    QStringList filesDates;

    QDialogButtonBox * buttonBox;    // for the Ok button

    QTableWidget *titleTable;
    QTableWidget *filesTable;
};

#endif // FILESDIALOG_H
