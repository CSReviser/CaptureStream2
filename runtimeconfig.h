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
#include <QVector>
#include <QMap>
#include <QDate>
#include <array>
#include "guistate.h"
#include "recordingperiod.h"
class Settings;
class GuiState;
class CliOptions;

class RuntimeConfig
{
public:
    RuntimeConfig();

    // ====== 設定適用（上書き順に呼ぶ） ======
    void applySettings(const Settings& s);          // 永続値
    void applyGui(const GuiState& g);               // GUI上書き
    void applyCommandLine(const CliOptions& cli);   // CLI最終上書き
    // 【新規追加】一時的に特定の番組ID(1つまたは複数)のみ有効化した設定を適用する
    void applySettingsWithOverrideIds(const Settings& s, const QStringList& overrideIds);
    
    // ====== Getter（読み取り専用） ======
    bool flag(const QString& key) const;

    QString saveFolder() const;
    QString ffmpegFolder() const;
    QString audioExtension() const;

    QString titleFormatAt(int index) const;
    QString fileNameFormatAt(int index) const;

    QVector<QString> cliProgramIds() const;
    
    // 録音対象期間
    RecordingPeriod recordingPeriod() const;
    int recordingCount() const;

    // ====== Program ======
    enum class Category {
        English,
        Optional,
        Spec
    };

    struct ProgramEntry {
        bool checked = false;
        QString id;
        QString label;
        Category category;
    };

    QVector<ProgramEntry> allPrograms() const;
    QVector<ProgramEntry> checkedPrograms() const;
    QVector<QString> checkedProgramIds() const;
    
    QMap<int, std::array<QDate, 4>> m_quarterStartOverrides;
    
    const QMap<int, std::array<QDate, 4>>&
quarterStartOverrides() const
{
    return m_quarterStartOverrides;
}
    
// ===== 実行時に使う番組データ =====
struct RuntimeProgram {
    QString id;      // 実際に使用する番組ID
    QString label;   // 実際に使用するボタンラベル
    bool checked;    // 実行対象かどうか
};    // ===== 実行時の最終値 =====
    QVector<RuntimeProgram> english;
    QVector<RuntimeProgram> optional;
    QVector<RuntimeProgram> spec;
    std::vector<bool> checkBox;
    
private:
    // ====== 確定済みスナップショット ======
    QString m_saveFolder;
    QString m_ffmpegFolder;
    QString m_audioExtension;

    QVector<QString> m_titleFormat;
    QVector<QString> m_fileNameFormat;

    QMap<QString, bool> m_flags;
    QVector<ProgramEntry> m_programs;
    QVector<QString> m_cliProgramIds;
    
    // 録音対象期間
    RecordingPeriod m_recordingPeriod =
        RecordingPeriodConfig::DEFAULT_PERIOD;

    // 直近の録音回数
    int m_recordingCount =
        RecordingPeriodConfig::DEFAULT_COUNT;
        
};


