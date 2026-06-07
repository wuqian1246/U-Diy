#ifndef ICONCUSTOMPAGE_H
#define ICONCUSTOMPAGE_H

#include <QWidget>

class QComboBox;
class QPushButton;
class QLabel;

class IconCustomPage : public QWidget
{
    Q_OBJECT

public:
    explicit IconCustomPage(QWidget *parent = nullptr);

private slots:
    void onBrowse();
    void onApply();
    void onRestore();

private:
    void refreshDriveList();

    QComboBox   *m_driveCombo;
    QPushButton *m_browseBtn;
    QPushButton *m_applyBtn;
    QPushButton *m_restoreBtn;
    QLabel      *m_iconPathLabel;
    QLabel      *m_previewLabel;
    QString      m_selectedIconPath;
};

#endif // ICONCUSTOMPAGE_H
