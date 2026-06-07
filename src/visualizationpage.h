#ifndef VISUALIZATIONPAGE_H
#define VISUALIZATIONPAGE_H

#include <QWidget>
#include "usbmanager.h"

class QComboBox;
class QPushButton;
class QChartView;
class QLabel;
class QTableWidget;
class QSplitter;

class VisualizationPage : public QWidget
{
    Q_OBJECT

public:
    explicit VisualizationPage(QWidget *parent = nullptr);

private slots:
    void onScan();
    void onSliceClicked(int index);

private:
    void refreshDriveList();
    void populateTable(const QList<FileEntry> &files);

    QComboBox    *m_driveCombo;
    QPushButton  *m_scanBtn;
    QChartView   *m_chartView;
    QLabel       *m_infoLabel;
    QLabel       *m_categoryLabel;
    QTableWidget *m_fileTable;
    ScanResult    m_lastResult;
    QList<int>    m_sliceToCategory;
};

#endif // VISUALIZATIONPAGE_H
