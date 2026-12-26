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
#pragma once
#include <QString>
#include <QSettings>
#include <QPoint>
#include <QSize>
#include <QMap>
#include <QVector>
#include <QByteArray>
#include <QStandardPaths>
#include <array>
#include <QDate>
#include "constants.h"
#include "recordingperiod.h"

class Settings
{
public:
    static Settings& instance();
    
    QString m_iniFilePath;
    void initializeIniFilePath();
    QString iniFilePath() const;

    bool isPortableMode() const
    {
        return m_isPortableMode;
    }

    void load();
    void save();

    // ===== MainWindow / MessageWindow =====
    void loadMainWindow();
    void saveMainWindow(const QByteArray &geometry,
                             const QPoint &pos,
                             const QSize &size);

    void loadMessageWindow();
    void saveMessageWindow(const QByteArray &geometry,
                                 const QPoint &pos,
                                 const QSize &size);

    // ===== 基本設定 =====
    QString audioExtension;
    QString ffmpegFolder;
    QString saveFolder;
    
    // 最新バージョン
    QString latestVersion() const;
    void setLatestVersion(const QString &version);

    // ===== ProgramDefinition の値（checked / id / label）=====
    // keyChecked → checked
    QMap<QString, bool> checked;

    // keyId → id
    QMap<QString, QString> ids;

    // keyLabel → label
    QMap<QString, QString> labels;

    // ===== optional / spec のプリセット =====
    QVector<QString> optionals;
    QVector<QString> specials;

    // ===== geometry =====
    QByteArray mainWindowGeometry;
    QPoint mainWindowPos;
    QSize  mainWindowSize;
    QByteArray messageWindowGeometry;
    QPoint messageWindowPos;
    QSize  messageWindowSize;

    // ===== Appearance =====
    QString theme() const;
    void setTheme(const QString &theme);

    bool useExternalStyleSheet() const;
    void setUseExternalStyleSheet(bool enabled);

    bool useExternalIcons() const;
    void setUseExternalIcons(bool enabled);


    // ===== CustomizeDialog =====
    QVector<QString> titleFormat;
    QVector<QString> fileNameFormat;

    static QString getTitleFormat(int index);
    static QString getFileNameFormat(int index);

    static void setTitleFormatValue(int index, const QString &value);
    static void setFileNameFormatValue(int index, const QString &value);

    // ===== CheckBox features =====
    static bool tagSpaceFlag();
    static bool nameSpaceFlag();
    static bool multiGuiFlag();
    static bool kozaSeparationFlag();

    static void setTagSpaceFlag(bool flag);
    static void setNameSpaceFlag(bool flag);
    static void setMultiGuiFlag(bool flag);
    static void setKozaSeparationFlag(bool flag);
    
    static bool deleteSettingsFile();
    
    // 年度別Q開始日補正
    std::array<QDate, 4> quarterStartOverrides(int fiscalYear) const;

    bool setQuarterStartOverrides( int fiscalYear, const std::array<QDate, 4>& dates);  
    QMap<int, std::array<QDate, 4>> quarterStartOverrides() const;
 
      // 録音対象期間の設定
    RecordingPeriod getRecordingPeriod() const;
    void setRecordingPeriod(RecordingPeriod period);

    // 直近の録音回数の設定
    int getRecordingCount() const;
    void setRecordingCount(int count);
    
private:
    Settings();
    
    Settings(const Settings&) = delete;
    Settings& operator=(const Settings&) = delete;

    void initDefaultSaveFolder();          // OS別初期値設定
    void validateSaveFolder();             // 妥当性チェック
    void initDefaultFfmpegFolder();
     
    static bool settingsDeleted;
    bool m_isPortableMode = false; 
    
    QString m_latestVersion;
    
    // ===== Appearance =====
    QString m_theme;
    bool m_useExternalStyleSheet;
    bool m_useExternalIcons;
       
    // 内部ヘルパー
    void loadProgramDefinition(const Constants::ProgramDefinition &p, QSettings &ini);
    void saveProgramDefinition(const Constants::ProgramDefinition &p, QSettings &ini);
    
   void cleanupQuarterStartOverrides();
   
   
    // 録音対象期間
    RecordingPeriod recordingPeriod =
        RecordingPeriodConfig::DEFAULT_PERIOD;

    // 直近の録音回数
    int recordingCount =
        RecordingPeriodConfig::DEFAULT_COUNT;

};


