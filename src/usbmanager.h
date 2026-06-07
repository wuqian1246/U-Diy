#ifndef USBMANAGER_H
#define USBMANAGER_H

#include <QStringList>
#include <QMap>
#include <QList>

struct FileEntry {
    QString name;
    QString fullPath;
    qint64  size = 0;
    QString category;
};

struct FileCategoryStat {
    QString category;
    qint64  totalSize   = 0;
    int     fileCount   = 0;
    double  percentage  = 0.0;
};

struct ScanResult {
    QList<FileCategoryStat> categories;
    QMap<QString, QList<FileEntry>> filesByCategory;
    int     totalFiles = 0;
    qint64  totalSize  = 0;
    QString drivePath;
};

class UsbManager
{
public:
    static QStringList getRemovableDrives();
    static ScanResult  scanFiles(const QString &drive);
    static bool        applyIcon(const QString &drive, const QString &icoPath);
    static bool        restoreDefault(const QString &drive);

private:
    static QString classifyByExtension(const QString &ext);
};

#endif // USBMANAGER_H
