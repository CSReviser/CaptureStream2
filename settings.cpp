/*
	Copyright (C) 2009–2014 jakago
	Copyright (C) 2018–2026 CSReviser Team

	This file is part of CaptureStream2, a recorder that supports HLS for 
	NHK radio language courses.
	CaptureStream2 is a modified version of CaptureStream, originally 
	developed by jakago.

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, either version 2 of the License, or
	(at your option) any later version.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/gpl-2.0.html>.
*/

#include "settings.h"
#include "ffmpegcapabilities.h"
#include "utility.h"
#include "nhkcalendar.h"
#include <QSettings>
#include <QDir>
#include <QProcess>
#include <QFileInfo>
#include <QCoreApplication>

Settings::Settings()
{
    optionals.resize(Constants::getOptionalCount());
    specials.resize(Constants::getSpecCount());
    titleFormat.resize(Constants::getItemCount());
    fileNameFormat.resize(Constants::getItemCount());

    // ===== Appearance =====
    m_theme = QString::fromUtf8(
        Constants::DEFAULT_Appearance.theme);

    m_useExternalStyleSheet =
        Constants::DEFAULT_Appearance.useExternalStyleSheet;

    m_useExternalIcons =
        Constants::DEFAULT_Appearance.useExternalIcons;  
}

Settings& Settings::instance()
{
    static Settings inst;
    return inst;
}

void Settings::load()
{
    QSettings ini(iniFilePath(), QSettings::IniFormat);
    
    // ===== MainWindow =====
    ini.beginGroup(Constants::SETTING_GROUP_MainWindow);

    // English / Optional / Spec / Feature をすべて読み込む
    // English
    for (int i = 0; i < Constants::getEnglishCount(); ++i) {
        loadProgramDefinition(Constants::EnglishPrograms[i], ini);
    }
    // Optional
    for (int i = 0; i < Constants::getOptionalCount(); ++i) {
        loadProgramDefinition(Constants::OptionalPrograms[i], ini);
    }
    // Spec
    for (int i = 0; i < Constants::getSpecCount(); ++i) {
        loadProgramDefinition(Constants::SpecPrograms[i], ini);
    }
    // Feature
    for (int i = 0; i < Constants::getFeatureCount(); ++i) {
        loadProgramDefinition(Constants::FeatureSettings[i], ini);
    }


    // audioExtension
    audioExtension = ini.value(Constants::KEY_AudioExtension,
                               Constants::DEFAULT_AudioExtension).toString();

    // saveFolder（null 許容）
    {
        QVariant v = ini.value(Constants::KEY_SaveFolder);
        saveFolder = v.isValid() ? v.toString() : QString();
    }

    // ffmpegFolder（null 許容）
    {
        QVariant v = ini.value(Constants::KEY_FfmpegFolder);
        ffmpegFolder = v.isValid() ? v.toString() : QString();
    }

    mainWindowGeometry = ini.value("geometry").toByteArray();
    mainWindowPos = ini.value("pos", QPoint()).toPoint();
    mainWindowSize = ini.value("size", QSize()).toSize();

    ini.endGroup();
 
     // ===== 初期値設定（未設定の場合のみ） =====
    initDefaultSaveFolder();

    // ===== 妥当性チェック（存在しないフォルダなら空にする） =====
    validateSaveFolder();
       
    // ===== 初回起動時の OS 別初期化 =====
//    initDefaultFfmpegFolder();

    // 妥当性確認（壊れたパスなら空にする）
//    if (!FfmpegCapabilities::isValidFfmpegFolder(ffmpegFolder)) {
//       ffmpegFolder.clear();
//    }

    // ===== MessageWindow =====
    ini.beginGroup(Constants::SETTING_GROUP_MessageWindow);
    messageWindowGeometry = ini.value("geometry").toByteArray();
    messageWindowPos = ini.value("pos", QPoint()).toPoint();
    messageWindowSize = ini.value("size", QSize()).toSize();
    ini.endGroup();

    // ===== ScrambleDialog =====
    ini.beginGroup(Constants::SETTING_GROUP_ScrambleDialog);
    for (int i = 0; i < Constants::getOptionalCount(); ++i)
        optionals[i] = ini.value(QString("optional%1").arg(i + 1), "").toString();
    ini.endGroup();

    // ===== Settingsdialog =====
    ini.beginGroup(Constants::SETTING_GROUP_Settingsdialog);
    for (int i = 0; i < Constants::getSpecCount(); ++i)
        specials[i] = ini.value(QString("special%1").arg(i + 1), "").toString();
    ini.endGroup();

    // ===== CustomizeDialog =====
    ini.beginGroup(Constants::SETTING_GROUP_CustomizeDialog);
    for (int i = 0; i < Constants::ITEM_COUNT; ++i) {
        const auto &t = Constants::TITLE_ITEMS[i];
        titleFormat[i] = ini.value(t.key, t.defaultValue).toString();

        const auto &f = Constants::FILENAME_ITEMS[i];
        fileNameFormat[i] = ini.value(f.key, f.defaultValue).toString();
    }
    ini.endGroup();
    
    // ===== Appearance =====
    ini.beginGroup(Constants::SETTING_GROUP_Appearance);

    setTheme(
        ini.value(
            Constants::KEY_Theme,
            Constants::DEFAULT_Appearance.theme
        ).toString()
    );

    m_useExternalStyleSheet = ini.value(
        Constants::KEY_UseExternalStyleSheet,
        Constants::DEFAULT_Appearance.useExternalStyleSheet
    ).toBool();

    m_useExternalIcons = ini.value(
        Constants::KEY_UseExternalIcons,
        Constants::DEFAULT_Appearance.useExternalIcons
    ).toBool();

    ini.endGroup();
    
    // ===== Recording =====
    ini.beginGroup("Recording");

    // 録音対象期間
    int period = ini.value(
        Constants::KEY_RECORDING_PERIOD,
        static_cast<int>(RecordingPeriodConfig::DEFAULT_PERIOD)
    ).toInt();

    if (period < static_cast<int>(RecordingPeriod::LatestCount) ||
        period > static_cast<int>(RecordingPeriod::All)) {
        period = static_cast<int>(RecordingPeriodConfig::DEFAULT_PERIOD);
    }

    recordingPeriod = static_cast<RecordingPeriod>(period);

    // 直近の録音回数
    recordingCount = ini.value(
        Constants::KEY_RECORDING_COUNT,
        RecordingPeriodConfig::DEFAULT_COUNT
    ).toInt();

    recordingCount = qBound(
        RecordingPeriodConfig::MIN_COUNT,
        recordingCount,
        RecordingPeriodConfig::MAX_COUNT
    );

    ini.endGroup();

    // ===== Latest Version =====    
    m_latestVersion = ini.value(Constants::KEY_LATEST_VERSION).toString();

}

void Settings::save()
{
    if (settingsDeleted)
        return;
        
    // 不要になった年度別Q開始日補正情報を整理
    cleanupQuarterStartOverrides();
        
    QSettings ini(iniFilePath(), QSettings::IniFormat);

    ini.beginGroup(Constants::SETTING_GROUP_MainWindow);

    // English / Optional / Spec / Feature をすべて保存
    // English
    for (int i = 0; i < Constants::getEnglishCount(); ++i) {
        saveProgramDefinition(Constants::EnglishPrograms[i], ini);
    }

    // Optional
    for (int i = 0; i < Constants::getOptionalCount(); ++i) {
        saveProgramDefinition(Constants::OptionalPrograms[i], ini);
    }

    // Spec
    for (int i = 0; i < Constants::getSpecCount(); ++i) {
        saveProgramDefinition(Constants::SpecPrograms[i], ini);
    }

    // Feature
    for (int i = 0; i < Constants::getFeatureCount(); ++i) {
        saveProgramDefinition(Constants::FeatureSettings[i], ini);
    }

    ini.setValue(Constants::KEY_AudioExtension, audioExtension);

    if (saveFolder.isNull()) ini.remove(Constants::KEY_SaveFolder);
    else ini.setValue(Constants::KEY_SaveFolder, saveFolder);

    if (ffmpegFolder.isNull()) ini.remove(Constants::KEY_FfmpegFolder);
    else ini.setValue(Constants::KEY_FfmpegFolder, ffmpegFolder);

    ini.setValue("geometry", mainWindowGeometry);
    if (!mainWindowPos.isNull())
        ini.setValue("pos", mainWindowPos);
    else
        ini.remove("pos");

    if (mainWindowSize.isValid())
        ini.setValue("size", mainWindowSize);
    else
        ini.remove("size");

    ini.endGroup();

    // ===== MessageWindow =====
    ini.beginGroup(Constants::SETTING_GROUP_MessageWindow);
    ini.setValue("geometry", messageWindowGeometry);
    if (!messageWindowPos.isNull())
        ini.setValue("pos", messageWindowPos);
    else
        ini.remove("pos");
    if (messageWindowSize.isValid())
        ini.setValue("size", messageWindowSize);
    else
        ini.remove("size");
    ini.endGroup();

    // ===== ScrambleDialog =====
    ini.beginGroup(Constants::SETTING_GROUP_ScrambleDialog);
    for (int i = 0; i < Constants::getOptionalCount(); ++i)
        ini.setValue(QString("optional%1").arg(i + 1), optionals[i]);
    ini.endGroup();

    // ===== Settingsdialog =====
    ini.beginGroup(Constants::SETTING_GROUP_Settingsdialog);
    for (int i = 0; i < Constants::getSpecCount(); ++i)
        ini.setValue(QString("special%1").arg(i + 1), specials[i]);
    ini.endGroup();

    // ===== CustomizeDialog =====
    ini.beginGroup(Constants::SETTING_GROUP_CustomizeDialog);
    for (int i = 0; i < Constants::ITEM_COUNT; ++i) {
        const auto &t = Constants::TITLE_ITEMS[i];
        ini.setValue(t.key, titleFormat[i]);

        const auto &f = Constants::FILENAME_ITEMS[i];
        ini.setValue(f.key, fileNameFormat[i]);
    }
    
    ini.endGroup();
    
     // ===== Recording =====
    ini.beginGroup("Recording");


if (recordingPeriod <= RecordingPeriod::Last7Days || recordingPeriod <= RecordingPeriod::All ){	
    ini.setValue(
        Constants::KEY_RECORDING_PERIOD,
        static_cast<int>(recordingPeriod)
    );
}
    ini.setValue(
        Constants::KEY_RECORDING_COUNT,
        recordingCount
    );

    ini.endGroup();   
    
    // ===== Appearance =====
    ini.beginGroup(Constants::SETTING_GROUP_Appearance);

    ini.setValue(Constants::KEY_Theme, m_theme);
    ini.setValue(Constants::KEY_UseExternalStyleSheet,
                 m_useExternalStyleSheet);
    ini.setValue(Constants::KEY_UseExternalIcons,
                 m_useExternalIcons);

    ini.endGroup();
    
    // ===== Latest Version =====
    if (m_latestVersion.isEmpty()) {
        ini.remove(Constants::KEY_LATEST_VERSION);
    } else {
        ini.setValue(Constants::KEY_LATEST_VERSION, m_latestVersion);
    }
}

/* ============================================================
 * ProgramDefinition 読み込み
 * ============================================================ */
void Settings::loadProgramDefinition(const Constants::ProgramDefinition &p, QSettings &ini)
{
    // checked
    checked[p.keyChecked] =
        ini.value(p.keyChecked, p.checkedDefault).toBool();

    // id
    if (p.hasId) {
        if (p.saveId) {
            ids[p.keyId] = ini.value(p.keyId, p.idDefault).toString();
        } else {
            ids[p.keyId] =  QString::fromUtf8(p.idDefault);
        }
    }

    // label
    if (p.hasLabel) {
        if (p.saveLabel) {
//          labels[p.keyLabel] = ini.value(p.keyLabel, p.labelDefault).toString();
            QString raw  = ini.value(p.keyLabel, p.labelDefault).toString();
            // 旧版 ini の混入対策：UI 状態（✓）を除去
            raw.remove( QString::fromUtf8("✓ ") );
            raw.remove( QString::fromUtf8("✓") );
            raw.remove(QChar(0x2713)); // ✓

            labels[p.keyLabel] = raw;
        } else {
            labels[p.keyLabel] = QString::fromUtf8(p.labelDefault);
        }
    }
}

/* ============================================================
 * ProgramDefinition 保存
 * ============================================================ */
void Settings::saveProgramDefinition(const Constants::ProgramDefinition &p, QSettings &ini)
{
    // checked
    ini.setValue(p.keyChecked, checked[p.keyChecked]);

    // id
    if (p.saveId)
        ini.setValue(p.keyId, ids[p.keyId]);

    // label
    if (p.saveLabel)
        ini.setValue(p.keyLabel, labels[p.keyLabel]);
}

/* ============================================================
 *  CustomizeDialog API
 * ============================================================ */
QString Settings::getTitleFormat(int index)
{
    return instance().titleFormat[index];
}

QString Settings::getFileNameFormat(int index)
{
    return instance().fileNameFormat[index];
}

void Settings::setTitleFormatValue(int index, const QString &value)
{
    instance().titleFormat[index] = value;
}

void Settings::setFileNameFormatValue(int index, const QString &value)
{
    instance().fileNameFormat[index] = value;
}

/* ============================================================
 *  CheckBox features
 * ============================================================ */
bool Settings::tagSpaceFlag()
{
    return instance().checked[Constants::KEY_TAG_SPACE];
}

bool Settings::nameSpaceFlag()
{
    return instance().checked[Constants::KEY_NAME_SPACE];
}

bool Settings::multiGuiFlag()
{
    return instance().checked[Constants::KEY_MULTI_GUI];
}

bool Settings::kozaSeparationFlag()
{
    return instance().checked[Constants::KEY_KOZA_SEPARATION];
}

void Settings::setTagSpaceFlag(bool flag)
{
    instance().checked[Constants::KEY_TAG_SPACE] = flag;
}

void Settings::setNameSpaceFlag(bool flag)
{
    instance().checked[Constants::KEY_NAME_SPACE] = flag;
}

void Settings::setMultiGuiFlag(bool flag)
{
    instance().checked[Constants::KEY_MULTI_GUI] = flag;
}

void Settings::setKozaSeparationFlag(bool flag)
{
    instance().checked[Constants::KEY_KOZA_SEPARATION] = flag;
}

void Settings::loadMainWindow()
{
    QSettings ini(iniFilePath(), QSettings::IniFormat);
    ini.beginGroup(Constants::SETTING_GROUP_MainWindow);
    mainWindowGeometry = ini.value("geometry").toByteArray();
    ini.endGroup();
}

void Settings::saveMainWindow(const QByteArray &geometry,
                             const QPoint &pos,
                             const QSize &size)
{
    if (settingsDeleted)
        return;

    mainWindowGeometry = geometry;
    mainWindowPos = pos;
    mainWindowSize = size;
    
    QSettings ini(iniFilePath(), QSettings::IniFormat);
    ini.beginGroup(Constants::SETTING_GROUP_MainWindow);
    
    ini.setValue("geometry", geometry);
    ini.setValue("pos", pos);
    ini.setValue("size", size);
    
    ini.endGroup();
}

void Settings::loadMessageWindow()
{
    QSettings ini(iniFilePath(), QSettings::IniFormat);
    ini.beginGroup(Constants::SETTING_GROUP_MessageWindow);
    messageWindowGeometry = ini.value("geometry").toByteArray();
    ini.endGroup();
}

void Settings::saveMessageWindow(const QByteArray &geometry,
                                 const QPoint &pos,
                                 const QSize &size)
{
    if (settingsDeleted)
        return;
        
    messageWindowGeometry = geometry;
    messageWindowPos = pos;
    messageWindowSize = size;
    
    QSettings ini(iniFilePath(), QSettings::IniFormat);
    ini.beginGroup(Constants::SETTING_GROUP_MessageWindow);

    ini.setValue("geometry", geometry);
    ini.setValue("pos", pos);
    ini.setValue("size", size);
    
    ini.endGroup();
}

void Settings::initDefaultSaveFolder()
{
    if (!saveFolder.isEmpty())
        return;  // すでに設定済みなら何もしない

    if (!Settings::instance().isPortableMode())
     			 saveFolder.clear();
    else
     			 saveFolder = Utility::applicationFolderPath();
/*
#ifdef Q_OS_WIN
    saveFolder = QCoreApplication::applicationDirPath();
#elif defined(Q_OS_MACOS)
//    saveFolder = QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation);
    saveFolder.clear();
#elif defined(Q_OS_LINUX)
    saveFolder = QCoreApplication::applicationDirPath();
#else
    saveFolder = QDir::homePath();
#endif
*/
    // 最後は必ず末尾にセパレータを付ける
    if (!saveFolder.endsWith(QDir::separator()))
        saveFolder += QDir::separator();
}

void Settings::validateSaveFolder()
{
    if (saveFolder.isEmpty())
        return;

    QDir dir(saveFolder);

    // フォルダが存在しない場合は空にする
    if (!dir.exists()) {
        saveFolder.clear();
        return;
    }

    // 書き込み可能かどうかの最低限チェック
    QFileInfo testFile(dir.filePath(".__cs2_test__"));
    QFile f(testFile.absoluteFilePath());

    if (f.open(QIODevice::WriteOnly)) {
        f.close();
        f.remove();  // テストファイル削除
    } else {
        // 書き込み不可 → 空にする
        saveFolder.clear();
    }
}

QString iniFileName()
{
    return Utility::applicationBaseName() + ".ini";
}

void Settings::initDefaultFfmpegFolder()
{
    if (!ffmpegFolder.isEmpty())
        return;  // すでに設定済み

    // OS別に自動探索
    QString detected = FfmpegCapabilities::autoDetectFfmpeg();
    if (!detected.isEmpty()) {
        ffmpegFolder = detected;
        return;
    }

    // 見つからなければ空のまま（MainWindow がダイアログを出す）
    ffmpegFolder.clear();
}

void Settings::initializeIniFilePath()
{
    if (!m_iniFilePath.isEmpty())
        return;

    QString appDir;
    appDir = Utility::applicationFolderPath();
    
    const QString appPath = Utility::applicationFolderPath();

    // アプリケーション側に保存できるか判定
    const bool portable =
        Utility::isValidSaveDir(appPath) &&
        !Utility::isSystemReservedDir(appPath);
     m_isPortableMode = portable;       
    // まずアプリケーション配置先を確認
    if (!Utility::isSystemReservedDir(appDir) && Utility::isDirWritable(appDir)) {
        m_iniFilePath =
            QDir(appDir).filePath(iniFileName());
///           QDir(appDir).filePath(Constants::IniFileName);
        return;
    }

    // 書き込み不可なら OS 標準の設定フォルダ
    QString configDir =
        QStandardPaths::writableLocation(
            QStandardPaths::ConfigLocation);

    // フォルダが存在しない場合は作成
    if (!QDir().mkpath(configDir)) {
        qWarning() << "Cannot create config directory:"
                   << configDir;
        return;
    }

    if (Utility::isDirWritable(configDir)) {
        m_iniFilePath =
            QDir(configDir).filePath(iniFileName());
//            QDir(configDir).filePath(Constants::IniFileName); 
        return;
    }

    qWarning() << "Cannot find writable settings directory";
}

QString Settings::iniFilePath() const
{
    return m_iniFilePath;
}


bool Settings::settingsDeleted = false;

bool Settings::deleteSettingsFile()
{
    QString path = instance().iniFilePath();

    if (QFile::exists(path))
        QFile::remove(path);

    settingsDeleted = true;
    return true;
}

// ===== Appearance =====

QString Settings::theme() const
{
    return m_theme;
}

void Settings::setTheme(const QString &theme)
{
    if (Utility::isBuiltInTheme(theme)) {
        m_theme = theme;
    } else {
        m_theme = QString::fromUtf8(
            Constants::DEFAULT_Appearance.theme);
    }
}

bool Settings::useExternalStyleSheet() const
{
    return m_useExternalStyleSheet;
}

void Settings::setUseExternalStyleSheet(bool enabled)
{
    m_useExternalStyleSheet = enabled;
}

bool Settings::useExternalIcons() const
{
    return m_useExternalIcons;
}

void Settings::setUseExternalIcons(bool enabled)
{
    m_useExternalIcons = enabled;
}

/* ============================================================
 *  Latest Version
 * ============================================================ */

QString Settings::latestVersion() const
{
    return m_latestVersion;
}

void Settings::setLatestVersion(const QString &version)
{
    if (settingsDeleted)
        return;

    if (m_latestVersion == version)
        return;

    m_latestVersion = version;

    QSettings ini(iniFilePath(), QSettings::IniFormat);

    if (version.isEmpty()) {
        ini.remove(Constants::KEY_LATEST_VERSION);
    } else {
        ini.setValue(Constants::KEY_LATEST_VERSION, version);
    }

    ini.sync();
}

std::array<QDate, 4>
Settings::quarterStartOverrides(int fiscalYear) const
{
    std::array<QDate, 4> dates{};

    QSettings settings(m_iniFilePath, QSettings::IniFormat);

    settings.beginGroup("QuarterStartOverrides");

    for (int q = 1; q <= 4; ++q) {
        const QString key =
            QString("%1/Q%2").arg(fiscalYear).arg(q);

        const QDate date = QDate::fromString(
            settings.value(key).toString(),
            Qt::ISODate);

        if (date.isValid() &&
            date.dayOfWeek() == Qt::Monday) {
            dates[q - 1] = date;
        }
    }

    settings.endGroup();

    return dates;
}

bool Settings::setQuarterStartOverrides(
    int fiscalYear,
    const std::array<QDate, 4>& dates)
{
    if (fiscalYear <= 0) {
        return false;
    }

    QSettings settings(m_iniFilePath, QSettings::IniFormat);

    settings.beginGroup("QuarterStartOverrides");

    for (int q = 1; q <= 4; ++q) {
        const QDate& date = dates[q - 1];

        const QString key =
            QString("%1/Q%2").arg(fiscalYear).arg(q);

        if (!date.isValid()) {
            settings.remove(key);
            continue;
        }

        if (date.dayOfWeek() != Qt::Monday) {
            settings.endGroup();
            return false;
        }

        settings.setValue(key, date.toString(Qt::ISODate));
    }

    settings.endGroup();

    settings.sync();

    return settings.status() == QSettings::NoError;
}

QMap<int, std::array<QDate, 4>>
Settings::quarterStartOverrides() const
{
    QMap<int, std::array<QDate, 4>> result;

    QSettings ini(m_iniFilePath, QSettings::IniFormat);

    ini.beginGroup("QuarterStartOverrides");

    const QStringList keys = ini.childKeys();

    for (const QString& key : keys) {

        // 例: 2026/Q1
        const QStringList parts = key.split('/');

        if (parts.size() != 2) {
            continue;
        }

        bool ok = false;
        const int fiscalYear = parts[0].toInt(&ok);

        if (!ok || fiscalYear <= 0) {
            continue;
        }

        const QString quarterText = parts[1];

        if (quarterText.size() != 2 ||
            quarterText[0] != QLatin1Char('Q')) {
            continue;
        }

        const int quarter =
            quarterText.mid(1).toInt(&ok);

        if (!ok || quarter < 1 || quarter > 4) {
            continue;
        }

        const QDate date = QDate::fromString(
            ini.value(key).toString(),
            Qt::ISODate);

        if (!date.isValid() ||
            date.dayOfWeek() != Qt::Monday) {
            continue;
        }

        if (!result.contains(fiscalYear)) {
            result.insert(fiscalYear, {});
        }

        result[fiscalYear][quarter - 1] = date;
    }

    ini.endGroup();

    return result;
}

void Settings::cleanupQuarterStartOverrides()
{
    const int currentFiscalYear =
        NHKCalendar::getFiscalYear(QDate::currentDate());

    const int oldestFiscalYear =
        currentFiscalYear - 1;

    QSettings settings(m_iniFilePath, QSettings::IniFormat);

    settings.beginGroup("QuarterStartOverrides");

    const QStringList groups = settings.childGroups();

    for (const QString& group : groups) {

        bool ok = false;
        const int fiscalYear = group.toInt(&ok);

        if (!ok || fiscalYear <= 0) {
            continue;
        }

        if (fiscalYear < oldestFiscalYear) {
            settings.remove(group);
        }
    }

    settings.endGroup();

    settings.sync();
}

// =====================================================
// 録音対象期間
// =====================================================

RecordingPeriod Settings::getRecordingPeriod() const
{
    return recordingPeriod;
}

void Settings::setRecordingPeriod(RecordingPeriod period)
{
    recordingPeriod = period;
}

// =====================================================
// 直近の録音回数
// =====================================================

int Settings::getRecordingCount() const
{
    return recordingCount;
}

void Settings::setRecordingCount(int count)
{
    recordingCount = qBound(
        RecordingPeriodConfig::MIN_COUNT,
        count,
        RecordingPeriodConfig::MAX_COUNT
    );
}
