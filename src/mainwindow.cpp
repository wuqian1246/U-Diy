#include "mainwindow.h"
#include "visualizationpage.h"
#include "iconcustompage.h"

#include <QTabWidget>
#include <QVBoxLayout>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("U-Diy 工具箱");
    setMinimumSize(800, 640);
    resize(960, 720);

    m_tabWidget = new QTabWidget(this);
    m_visPage = new VisualizationPage(this);
    m_iconPage = new IconCustomPage(this);

    m_tabWidget->addTab(m_visPage, "📊 可视化");
    m_tabWidget->addTab(m_iconPage, "🎨 图标定制");

    setCentralWidget(m_tabWidget);
}
