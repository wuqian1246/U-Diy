#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

class QTabWidget;
class VisualizationPage;
class IconCustomPage;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

private:
    QTabWidget *m_tabWidget;
    VisualizationPage *m_visPage;
    IconCustomPage *m_iconPage;
};

#endif // MAINWINDOW_H
