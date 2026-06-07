#include "visualizationpage.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QComboBox>
#include <QPushButton>
#include <QLabel>
#include <QTableWidget>
#include <QHeaderView>

#include <QMessageBox>
#include <QApplication>
#include <QPixmap>
#include <QFileIconProvider>

#include <QtCharts/QChartView>
#include <QtCharts/QPieSeries>
#include <QtCharts/QPieSlice>
#include <QtCharts/QChart>
#include <QtCharts/QLegendMarker>

static const QStringList IMG_EXTS = {"jpg","jpeg","png","gif","bmp","webp","svg","ico"};

VisualizationPage::VisualizationPage(QWidget *parent)
    : QWidget(parent)
{
    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(4);

    auto *topLayout = new QHBoxLayout();
    m_driveCombo = new QComboBox(this);
    m_driveCombo->setMinimumWidth(200);
    m_scanBtn = new QPushButton("扫描", this);

    topLayout->addWidget(new QLabel("选择盘符:", this));
    topLayout->addWidget(m_driveCombo);
    topLayout->addWidget(m_scanBtn);
    topLayout->addStretch();

    m_chartView = new QChartView(this);
    m_chartView->setRenderHint(QPainter::Antialiasing);
    m_chartView->setMinimumHeight(300);

    m_categoryLabel = new QLabel("点击饼图或图例查看文件列表", this);
    m_categoryLabel->setAlignment(Qt::AlignCenter);

    m_fileTable = new QTableWidget(0, 3, this);
    m_fileTable->setHorizontalHeaderLabels({"预览", "文件名", "大小"});
    m_fileTable->horizontalHeader()->setStretchLastSection(true);
    m_fileTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Fixed);
    m_fileTable->setColumnWidth(0, 56);
    m_fileTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    m_fileTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_fileTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_fileTable->verticalHeader()->setDefaultSectionSize(48);
    m_fileTable->verticalHeader()->hide();

    m_infoLabel = new QLabel("请选择 U盘并点击「扫描」", this);
    m_infoLabel->setAlignment(Qt::AlignCenter);

    mainLayout->addLayout(topLayout);
    mainLayout->addWidget(m_chartView, 4);
    mainLayout->addWidget(m_categoryLabel);
    mainLayout->addWidget(m_fileTable, 3);
    mainLayout->addWidget(m_infoLabel);

    refreshDriveList();
    connect(m_scanBtn, &QPushButton::clicked, this, &VisualizationPage::onScan);
}

void VisualizationPage::refreshDriveList()
{
    m_driveCombo->clear();
    QStringList drives = UsbManager::getRemovableDrives();
    if (drives.isEmpty()) {
        m_driveCombo->addItem("未检测到 U盘");
    } else {
        for (const auto &d : drives)
            m_driveCombo->addItem(d);
    }
}

void VisualizationPage::onScan()
{
    QString drive = m_driveCombo->currentText();
    if (drive.isEmpty() || drive == "未检测到 U盘") {
        QMessageBox::warning(this, "提示", "请先插入 U盘并选择盘符");
        return;
    }

    m_scanBtn->setEnabled(false);
    m_scanBtn->setText("扫描中...");
    QApplication::processEvents();

    m_lastResult = UsbManager::scanFiles(drive);

    auto *series = new QPieSeries();
    static QList<QColor> colors = {
        QColor("#4CAF50"), QColor("#2196F3"), QColor("#FF9800"),
        QColor("#9C27B0"), QColor("#F44336"), QColor("#9E9E9E")
    };

    m_sliceToCategory.clear();
    for (int ci = 0; ci < m_lastResult.categories.size(); ++ci) {
        const auto &cat = m_lastResult.categories.at(ci);
        if (cat.fileCount == 0) continue;
        auto *slice = series->append(cat.category, cat.totalSize);
        int colorIdx = m_sliceToCategory.size() % colors.size();
        slice->setColor(colors[colorIdx]);
        slice->setLabelVisible(true);
        slice->setLabel(QString("%1 %2% (%3个)")
                            .arg(cat.category)
                            .arg(cat.percentage, 0, 'f', 2)
                            .arg(cat.fileCount));
        slice->setLabelColor(Qt::white);
        slice->setBorderWidth(0);
        m_sliceToCategory.append(ci);
    }

    if (m_sliceToCategory.isEmpty()) {
        QMessageBox::information(this, "提示", "U盘为空");
        m_scanBtn->setEnabled(true);
        m_scanBtn->setText("扫描");
        return;
    }

    auto *chart = new QChart();
    chart->addSeries(series);
    chart->setTitle("文件类型分布");
    chart->setAnimationOptions(QChart::SeriesAnimations);
    chart->legend()->setAlignment(Qt::AlignBottom);
    chart->legend()->setFont(QFont("Microsoft YaHei", 9));
    chart->legend()->setMarkerShape(QLegend::MarkerShapeCircle);
    chart->setMargins(QMargins(0, 0, 0, 0));

    m_chartView->setChart(chart);

    for (int i = 0; i < m_sliceToCategory.size(); ++i) {
        QPieSlice *slice = series->slices().at(i);
        int catIdx = m_sliceToCategory.at(i);
        connect(slice, &QPieSlice::clicked, this, [this, catIdx]() {
            onSliceClicked(catIdx);
        });
    }

    auto markers = chart->legend()->markers(series);
    for (int i = 0; i < markers.size(); ++i) {
        QLegendMarker *marker = markers.at(i);
        int catIdx = m_sliceToCategory.at(i);
        connect(marker, &QLegendMarker::clicked, this, [this, catIdx]() {
            onSliceClicked(catIdx);
        });
    }

    QString summary = QString("总文件: %1  |  扫描路径: %2")
                          .arg(m_lastResult.totalFiles)
                          .arg(drive);
    m_infoLabel->setText(summary);
    m_categoryLabel->setText("点击饼图扇区查看文件列表");
    m_fileTable->setRowCount(0);

    m_scanBtn->setEnabled(true);
    m_scanBtn->setText("扫描");
}

void VisualizationPage::onSliceClicked(int index)
{
    if (index < 0 || index >= m_lastResult.categories.size()) return;

    const auto &cat = m_lastResult.categories.at(index);
    m_categoryLabel->setText(QString("📂 %1  (%2 个文件)")
                                 .arg(cat.category)
                                 .arg(cat.fileCount));

    const auto &files = m_lastResult.filesByCategory.value(cat.category);
    populateTable(files);
}

void VisualizationPage::populateTable(const QList<FileEntry> &files)
{
    m_fileTable->setRowCount(0);
    m_fileTable->setRowCount(files.size());

    QFileIconProvider iconProvider;

    for (int i = 0; i < files.size(); ++i) {
        const auto &f = files[i];
        QFileInfo fi(f.fullPath);
        QString ext = fi.suffix().toLower();

        m_fileTable->setItem(i, 1, new QTableWidgetItem(f.name));
        m_fileTable->setItem(i, 2, new QTableWidgetItem(
            QString("%1 MB").arg(f.size / 1048576.0, 0, 'f', 2)));

        if (IMG_EXTS.contains(ext)) {
            QPixmap thumb(f.fullPath);
            if (!thumb.isNull()) {
                auto *iconItem = new QTableWidgetItem();
                iconItem->setData(Qt::DecorationRole,
                    thumb.scaled(48, 48, Qt::KeepAspectRatio, Qt::SmoothTransformation));
                m_fileTable->setItem(i, 0, iconItem);
            }
        } else {
            QIcon icon = iconProvider.icon(fi);
            auto *iconItem = new QTableWidgetItem();
            iconItem->setData(Qt::DecorationRole,
                icon.pixmap(32, 32));
            m_fileTable->setItem(i, 0, iconItem);
        }

        m_fileTable->setRowHeight(i, 48);
    }
}
