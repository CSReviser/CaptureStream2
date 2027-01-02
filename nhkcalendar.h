/*
	Copyright (C) 2009-2014 jakago
	Copyright (C) 2018-2027 CSReviser Team

	This file is part of CaptureStream2, the recorder to support HLS for 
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

#include "constants.h"
#include <QDate>
#include <QString>

// ========================================
// 正規化済み放送日データ（DTO）
// ========================================
struct NHKBroadcastDate
{
    // ===== 基準 =====
    QDate date;  // 内部用（唯一の真実）

    // ===== 年 =====
    QString year4;   // "2026"
    QString year2;   // "26"

    // ===== 月 =====
    QString month;   // "3"
    QString month2;  // "03"

    // ===== 日 =====
    QString day;     // "26"
    QString day2;    // "26"

    // ===== 表示 =====
    QString display; // "03月26日放送分"

    // ===== 年度 =====
    QString fiscalYear; // "2025"
};

// ========================================
// NHKカレンダー変換ユーティリティ
// ========================================
class NHKCalendar
{
public:
    // ===== エントリポイント =====

    // XML: 年度 + "3月26日放送分"
    static NHKBroadcastDate fromXml(int fiscalYear, const QString& hdate);

    // JSON: aa_contents_id から生成
    static NHKBroadcastDate fromJsonContentId(const QString& contentId);

    // ===== コアロジック =====

    static QDate getBroadcastDate(int fiscalYear, int month, int day);
    static int getFiscalYear(const QDate& date);
    static QDate getFiscalStart(int fiscalYear);
    
    static QDate getFirstWeekday(const QDate& base, int days, Qt::DayOfWeek weekday);
    static QDate getQuarterStart(int fiscalYear, int quarter);
    static QDate getHalfYearStart(int fiscalYear, int half);
    static int getQuarter(const QDate& date);
    static int getHalfYear(const QDate& date);

    static QString updateHdateByProgram(const QString& originalHdate,
                                          const QString& cid,
                                          const QString& program_id);

    static QString updateHdateFromCid(const QString& originalHdate,
                                      const QString& cid,
                                      int cutoffHour = Constants::DAY_CHANGE_TIME );
                                      
    static QString updateHdateFromCidForEarlyBroadcast(const QString& originalHdate,
                                                         const QString& cid,
                                                         int earlyThresholdHour = 20);
    
// ========================================
// 放送日 → トラック番号
// ========================================
/*    static int getTrackNumber(
        const QString& programId,
        const QDate& broadcastDate);  
*/        
// ========================================
// 放送日 → トラック番号
// ========================================
static int getTrackNumber(
    const QString& programId,
    const QDate& broadcastDate,
    const QMap<int, std::array<QDate, 4>>& overrides);
   
        
     // 補正後の年度判定
static int getFiscalYearWithOverride(
    const QDate& date,
    const QMap<int, std::array<QDate, 4>>& overrides);

// 補正後の四半期開始日
static QDate getQuarterStartWithOverride(
    int fiscalYear,
    int quarter,
    const QMap<int, std::array<QDate, 4>>& overrides);

// 補正後の四半期判定
static int getQuarterWithOverride(
    const QDate& date,
    const QMap<int, std::array<QDate, 4>>& overrides);

// 補正後の半期開始日
static QDate getHalfYearStartWithOverride(
    int fiscalYear,
    int half,
    const QMap<int, std::array<QDate, 4>>& overrides);

static int getHalfYearWithOverride(
    const QDate& date,
    const QMap<int, std::array<QDate, 4>>& overrides);
  
static int getTrackNumberFromTitle(
    const QString& programId,
    const QString& title);
                     
private:
    // ===== 内部 =====

    static bool parseMonthDay(const QString& str, int& month, int& day);
    static QDate extractDateFromContentId(const QString& contentId);

    static NHKBroadcastDate build(const QDate& date);
};

