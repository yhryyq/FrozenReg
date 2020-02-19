// copyright 2019 Variability Associates

#ifndef MYTABLEWIDGETITEM_H
#define MYTABLEWIDGETITEM_H
#include "VariabilityWizard.h"
class MyTableWidgetItem : public QTableWidgetItem {
    public:
    // less than operator for TableWidgetItem that contains text
    // to compare numeric value of the text
        bool operator <(const QTableWidgetItem &other) const
        {
            return text().toDouble() < other.text().toDouble();
        }
};
#endif // MYTABLEWIDGETITEM_H
