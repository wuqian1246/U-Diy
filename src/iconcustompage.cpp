#include "iconcustompage.h"
#include "usbmanager.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QComboBox>
#include <QPushButton>
#include <QLabel>
#include <QFileDialog>
#include <QMessageBox>
#include <QIcon>
#include <QPixmap>
#include <QApplication>

IconCustomPage::IconCustomPage(QWidget *parent)
    : QWidget(parent)
{
    auto *mainLayout = new QVBoxLayout(this);

    auto *driveLayout = new QHBoxLayout();
    m_driveCombo = new QComboBox(this);
    m_driveCombo->setMinimumWidth(200);
    driveLayout->addWidget(new QLabel("目标盘符:", this));
    driveLayout->addWidget(m_driveCombo);
    driveLayout->addStretch();

    auto *iconLayout = new QHBoxLayout();
    m_browseBtn = new QPushButton("浏览...", this);
    m_iconPathLabel = new QLabel("未选择图标文件", this);
    m_iconPathLabel->setStyleSheet("color: #888;");
    iconLayout->addWidget(m_browseBtn);
    iconLayout->addWidget(m_iconPathLabel, 1);

    m_previewLabel = new QLabel(this);
    m_previewLabel->setFixedSize(64, 64);
    m_previewLabel->setAlignment(Qt::AlignCenter);
    m_previewLabel->setStyleSheet("border: 1px solid #ccc; background: #f9f9f9;");

    auto *btnLayout = new QHBoxLayout();
    m_applyBtn = new QPushButton("✓ 应用图标", this);
    m_restoreBtn = new QPushButton("↩ 恢复默认", this);
    m_applyBtn->setEnabled(false);
    btnLayout->addWidget(m_applyBtn);
    btnLayout->addWidget(m_restoreBtn);
    btnLayout->addStretch();

    mainLayout->addLayout(driveLayout);
    mainLayout->addSpacing(16);
    mainLayout->addLayout(iconLayout);
    mainLayout->addSpacing(8);
    mainLayout->addWidget(new QLabel("预览:", this));
    mainLayout->addWidget(m_previewLabel);
    mainLayout->addSpacing(16);
    mainLayout->addLayout(btnLayout);
    mainLayout->addStretch();

    refreshDriveList();

    connect(m_browseBtn, &QPushButton::clicked, this, &IconCustomPage::onBrowse);
    connect(m_applyBtn, &QPushButton::clicked, this, &IconCustomPage::onApply);
    connect(m_restoreBtn, &QPushButton::clicked, this, &IconCustomPage::onRestore);
}

void IconCustomPage::refreshDriveList()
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

void IconCustomPage::onBrowse()
{
    QString path = QFileDialog::getOpenFileName(this, "选择图标文件", QString(),
                                                  "图标文件 (*.ico);;所有文件 (*)");
    if (path.isEmpty()) return;

    m_selectedIconPath = path;
    m_iconPathLabel->setText(path);
    m_iconPathLabel->setStyleSheet("color: #000;");

    QPixmap pix(path);
    if (!pix.isNull()) {
        m_previewLabel->setPixmap(pix.scaled(64, 64, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    }

    m_applyBtn->setEnabled(true);
}

void IconCustomPage::onApply()
{
    QString drive = m_driveCombo->currentText();
    if (drive.isEmpty() || drive == "未检测到 U盘") {
        QMessageBox::warning(this, "提示", "请先插入 U盘并选择盘符");
        return;
    }

    if (m_selectedIconPath.isEmpty()) {
        QMessageBox::warning(this, "提示", "请先选择 .ico 图标文件");
        return;
    }

    if (UsbManager::applyIcon(drive, m_selectedIconPath)) {
        QMessageBox::information(this, "成功",
            "图标已应用！\n重新插拔 U盘后即可看到效果。");
    } else {
        QMessageBox::critical(this, "失败", "应用图标失败，请检查权限后重试");
    }
}

void IconCustomPage::onRestore()
{
    QString drive = m_driveCombo->currentText();
    if (drive.isEmpty() || drive == "未检测到 U盘") {
        QMessageBox::warning(this, "提示", "请先选择 U盘盘符");
        return;
    }

    auto ret = QMessageBox::question(this, "确认", "确定要恢复该 U盘的默认图标吗？",
                                      QMessageBox::Yes | QMessageBox::No);
    if (ret != QMessageBox::Yes) return;

    if (UsbManager::restoreDefault(drive)) {
        QMessageBox::information(this, "成功", "已恢复默认图标");
    } else {
        QMessageBox::critical(this, "失败", "恢复失败，请检查权限");
    }
}
