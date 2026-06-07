#include "usbmanager.h"

#include <QStorageInfo>
#include <QDirIterator>
#include <QFileInfo>
#include <QFile>
#include <QTextStream>
#include <QDebug>

QStringList UsbManager::getRemovableDrives()
{
    QStringList result;
    for (const QStorageInfo &info : QStorageInfo::mountedVolumes()) {
        if (info.isValid() && info.isReady()
            && info.fileSystemType() != "NTFS"
            && info.fileSystemType() != "FAT"
            && info.fileSystemType() != "FAT32"
            && info.fileSystemType() != "exFAT") {
            continue;
        }
        if (info.isValid() && info.isReady() && !info.rootPath().startsWith("C:")) {
            result.append(info.rootPath());
        }
    }
    if (result.isEmpty()) {
        for (const QStorageInfo &info : QStorageInfo::mountedVolumes()) {
            if (info.isValid() && info.isReady() && !info.rootPath().startsWith("C:")) {
                result.append(info.rootPath());
            }
        }
    }
    return result;
}

static const QStringList IMG_EXTS  = {"jpg","jpeg","png","gif","bmp","webp","svg","ico"};
static const QStringList VID_EXTS  = {"mp4","avi","mkv","mov","wmv","flv","rmvb"};
static const QStringList AUD_EXTS  = {"mp3","wav","flac","aac","ogg","wma"};
static const QStringList DOC_EXTS  = {"pdf","doc","docx","xls","xlsx","ppt","pptx","txt","md","csv"};
static const QStringList ARC_EXTS  = {"zip","rar","7z","tar","gz","bz2"};

QString UsbManager::classifyByExtension(const QString &ext)
{
    QString e = ext.toLower();
    if (IMG_EXTS.contains(e)) return "图片";
    if (VID_EXTS.contains(e)) return "视频";
    if (AUD_EXTS.contains(e)) return "音频";
    if (DOC_EXTS.contains(e)) return "文档";
    if (ARC_EXTS.contains(e)) return "压缩包";
    return "其他";
}

ScanResult UsbManager::scanFiles(const QString &drive)
{
    ScanResult result;
    result.drivePath = drive;

    QMap<QString, FileCategoryStat> catMap;
    QMap<QString, QList<FileEntry>> fileMap;
    QStringList allCats = {"图片","视频","音频","文档","压缩包","其他"};
    for (const auto &c : allCats) {
        catMap[c] = {c, 0, 0, 0.0};
        fileMap[c] = {};
    }

    QDirIterator it(drive, QDir::Files, QDirIterator::Subdirectories);
    while (it.hasNext()) {
        it.next();
        QFileInfo fi = it.fileInfo();
        QString ext = fi.suffix();
        QString cat = classifyByExtension(ext);
        catMap[cat].fileCount++;
        catMap[cat].totalSize += fi.size();
        result.totalFiles++;
        result.totalSize += fi.size();

        FileEntry entry;
        entry.name = fi.fileName();
        entry.fullPath = fi.absoluteFilePath();
        entry.size = fi.size();
        entry.category = cat;
        fileMap[cat].append(entry);
    }

    for (auto &c : catMap) {
        if (result.totalSize > 0)
            c.percentage = 100.0 * c.totalSize / result.totalSize;
        result.categories.append(c);
    }
    result.filesByCategory = fileMap;

    return result;
}

bool UsbManager::applyIcon(const QString &drive, const QString &icoPath)
{
    QFileInfo fi(icoPath);
    if (!fi.exists()) return false;

    QString dest = drive + "/U-Diy.ico";
    if (QFile::exists(dest)) QFile::remove(dest);
    if (!QFile::copy(icoPath, dest)) return false;

    QString infPath = drive + "/autorun.inf";
    QFile inf(infPath);
    if (!inf.open(QIODevice::WriteOnly | QIODevice::Text)) return false;

    QTextStream out(&inf);
    out << "[Autorun]\r\n";
    out << "Icon=U-Diy.ico\r\n";
    inf.close();

    return true;
}

bool UsbManager::restoreDefault(const QString &drive)
{
    bool ok = true;
    QString infPath = drive + "/autorun.inf";
    if (QFile::exists(infPath)) {
        if (!QFile::remove(infPath)) ok = false;
    }
    QString icoPath = drive + "/U-Diy.ico";
    if (QFile::exists(icoPath)) {
        if (!QFile::remove(icoPath)) ok = false;
    }
    return ok;
}
