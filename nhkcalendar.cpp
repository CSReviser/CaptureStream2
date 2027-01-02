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

#include "nhkcalendar.h"
#include "constants_trackrules.h"
#include <QRegularExpression>
#include <QDebug>

// ========================================
// XML → NHKBroadcastDate
// ========================================
NHKBroadcastDate NHKCalendar::fromXml(int fiscalYear, const QString& hdate)
{
    int m = 0, d = 0;

    if (!parseMonthDay(hdate, m, d)) {
        return {};
    }

    QDate date = getBroadcastDate(fiscalYear, m, d);
    if (!date.isValid()) {
        return {};
    }

    return build(date);
}

// ========================================
// JSON → NHKBroadcastDate
// aa_contents_id 使用
// ========================================
NHKBroadcastDate NHKCalendar::fromJsonContentId(const QString& contentId)
{
    QDate date = extractDateFromContentId(contentId);

    if (!date.isValid()) {
        return {};
    }

    return build(date);
}

// ========================================
// 年度 + 月日 → 暦日
// ========================================
QDate NHKCalendar::getBroadcastDate(int fiscalYear, int month, int day)
{
    QDate fiscalStart = getFiscalStart(fiscalYear);

    QDate candidate(fiscalYear, month, day);

    if (candidate < fiscalStart) {
        candidate = QDate(fiscalYear + 1, month, day);
    }

    return candidate;
}

// ========================================
// 年度開始日（3/29〜4/4の月曜）
// ========================================
QDate NHKCalendar::getFiscalStart(int fiscalYear)
{
    QDate base(fiscalYear, 3, 29);

    for (int i = 0; i < 7; ++i) {
        QDate d = base.addDays(i);
        if (d.dayOfWeek() == Qt::Monday) {
            return d;
        }
    }

    return {};
}

// ========================================
// QDate → 年度
// ========================================
int NHKCalendar::getFiscalYear(const QDate& date)
{
    int y = date.year();
    QDate start = getFiscalStart(y);

    if (date >= start) {
        return y;
    } else {
        return y - 1;
    }
}

// ========================================
// QDate → 四半期（1～4）
// ========================================
int NHKCalendar::getQuarter(
    const QDate& date)
{
    if (!date.isValid()) {
        return 0;
    }

    const int fiscalYear = getFiscalYear(date);

    for (int q = 4; q >= 1; --q) {
        const QDate start =
            getQuarterStart(fiscalYear, q);

        if (date >= start) {
            return q;
        }
    }

    return 0;
}

// ========================================
// QDate → 半期（1=前期、2=後期）
// ========================================
int NHKCalendar::getHalfYear(
    const QDate& date)
{
    const int quarter = getQuarter(date);

    if (quarter == 0) {
        return 0;
    }

    return (quarter <= 2) ? 1 : 2;
}

// ========================================
// 指定日から指定日数以内の指定曜日を取得
// ========================================
QDate NHKCalendar::getFirstWeekday(
    const QDate& base,
    int days,
    Qt::DayOfWeek weekday)
{
    if (!base.isValid() || days <= 0) {
        return {};
    }

    for (int i = 0; i < days; ++i) {
        QDate d = base.addDays(i);

        if (d.dayOfWeek() == weekday) {
            return d;
        }
    }

    return {};
}

// ========================================
// 四半期開始日
// ========================================
QDate NHKCalendar::getQuarterStart(
    int fiscalYear,
    int quarter)
{
    switch (quarter) {
    case 1:
        return getFirstWeekday(
            QDate(fiscalYear, 3, 29),
            7,
            Qt::Monday);

    case 2:
        return getFirstWeekday(
            QDate(fiscalYear, 6, 29),
            7,
            Qt::Monday);

    case 3:
        return getFirstWeekday(
            QDate(fiscalYear, 9, 28),
            7,
            Qt::Monday);

    case 4:
        return getFirstWeekday(
            QDate(fiscalYear + 1, 1, 1),
            7,
            Qt::Monday);

    default:
        return {};
    }
}


// ========================================
// 半期開始日
// half: 1 = 前期、2 = 後期
// ========================================
QDate NHKCalendar::getHalfYearStart(
    int fiscalYear,
    int half)
{
    switch (half) {
    case 1:
        return getQuarterStart(fiscalYear, 1);

    case 2:
        return getQuarterStart(fiscalYear, 3);

    default:
        return {};
    }
}

// ========================================
// "3月26日放送分" → month/day
// ========================================
bool NHKCalendar::parseMonthDay(const QString& str, int& month, int& day)
{
    QRegularExpression re("(\\d{1,2})月(\\d{1,2})日");
    auto match = re.match(str);

    if (!match.hasMatch()) {
        return false;
    }

    month = match.captured(1).toInt();
    day   = match.captured(2).toInt();

    return true;
}

// ========================================
// contentId から YYYY-MM-DD 抽出
// ========================================
QDate NHKCalendar::extractDateFromContentId(const QString& contentId)
{
    QRegularExpression re(R"((\d{4}-\d{2}-\d{2}))");
    auto match = re.match(contentId);

    if (!match.hasMatch()) {
        return {};
    }

    QString dateStr = match.captured(1);
    return QDate::fromString(dateStr, "yyyy-MM-dd");
}

// ========================================
// QDate → 完全構造体生成（最重要）
// ========================================
NHKBroadcastDate NHKCalendar::build(const QDate& date)
{
    NHKBroadcastDate r;

    r.date = date;

    int y = date.year();
    int m = date.month();
    int d = date.day();

    // ===== 年 =====
    r.year4 = QString::number(y);
    r.year2 = QString("%1").arg(y % 100, 2, 10, QChar('0'));

    // ===== 月 =====
    r.month  = QString::number(m);
    r.month2 = QString("%1").arg(m, 2, 10, QChar('0'));

    // ===== 日 =====
    r.day  = QString::number(d);
    r.day2 = QString("%1").arg(d, 2, 10, QChar('0'));

    // ===== 表示 =====
    r.display = QString("%1月%2日放送分")
        .arg(r.month2)
        .arg(r.day2);

    // ===== 年度 =====
    r.fiscalYear = QString::number(getFiscalYear(date));

    return r;
}

// 番組IDに応じてどちらの補正関数を呼ぶかを決定する関数
QString NHKCalendar::updateHdateByProgram(const QString& originalHdate,
                                          const QString& cid,
                                          const QString& program_id)
{

    if (Constants::MIDNIGHT_PROGRAM.contains(program_id))
           	 return NHKCalendar::updateHdateFromCid(originalHdate, cid   );  // 第3引数でカットオフ変更可
    if (Constants::EARYBROADCAST_PROGRAM.contains(program_id))
           	 return NHKCalendar::updateHdateFromCidForEarlyBroadcast(originalHdate, cid   );  // 第3引数でカットオフ変更可
    return originalHdate;
}

// ヘルパー関数（クラス外 or 静的メンバでOK）
QString NHKCalendar::updateHdateFromCid(const QString& originalHdate,
                                          const QString& cid,
                                          int cutoffHour)
{
    // cid 末尾の開始日時を取り出す
    const QString timePart = cid.section(u';', -1).section(u'_', 0, 0);
    QDateTime dt = QDateTime::fromString(timePart, Qt::ISODate);
    if (!dt.isValid()) {
        return originalHdate;
    }

    // 放送編成上の日付に変換（デフォルト午前5時未満は前日扱い）
    QDate broadcastDate = dt.date();
    if (dt.time().hour() < cutoffHour) {
        broadcastDate = broadcastDate.addDays(-1);
    }

    // 曜日
    static const char* wd[] = { "", "月", "火", "水", "木", "金", "土", "日" };
    const QString weekday = QString::fromUtf8(wd[broadcastDate.dayOfWeek()]);

    // 新しい月日部分
    const QString newDatePart = QStringLiteral("%1月%2日(%3)")
                                    .arg(broadcastDate.month())
                                    .arg(broadcastDate.day())
                                    .arg(weekday);

    // 元の hdate の先頭部分だけ置換
    static const QRegularExpression re(QStringLiteral(R"(^\d+月\d+日\([日月火水木金土]\))"));
    QString result = originalHdate;
    result.replace(re, newDatePart);
    return result;
}

// 前倒し放送用の補正関数（本来深夜帯の番組が0時前に放送された場合）
QString NHKCalendar::updateHdateFromCidForEarlyBroadcast(const QString& originalHdate,
                                                         const QString& cid,
                                                         int earlyThresholdHour)
{
    const QString timePart = cid.section(u';', -1).section(u'_', 0, 0);
    QDateTime dt = QDateTime::fromString(timePart, Qt::ISODate);
    if (!dt.isValid()) {
        return originalHdate;
    }

    QDate broadcastDate = dt.date();
    const int hour = dt.time().hour();

    // 本来深夜帯の番組が earlyThresholdHour 以降（〜23時台）に放送された場合
    // → 編成上の日付は翌日扱い
    if (hour >= earlyThresholdHour) {
        broadcastDate = broadcastDate.addDays(+1);
    }

    static const char* wd[] = { "", "月", "火", "水", "木", "金", "土", "日" };
    const QString weekday = QString::fromUtf8(wd[broadcastDate.dayOfWeek()]);

    const QString newDatePart = QStringLiteral("%1月%2日(%3)")
                                    .arg(broadcastDate.month())
                                    .arg(broadcastDate.day())
                                    .arg(weekday);

    static const QRegularExpression re(QStringLiteral(R"(^\d+月\d+日\([日月火水木金土]\))"));
    QString result = originalHdate;
    result.replace(re, newDatePart);
    return result;
}
/*
// ========================================
// 放送日 → トラック番号
// ========================================
int NHKCalendar::getTrackNumber(
    const QString& programId,
    const QDate& broadcastDate)
{
    if (programId.isEmpty() ||
        !broadcastDate.isValid()) {
        return 0;
    }

    // =========================
    // 番組ルール検索
    // =========================
    const Constants::TrackRule* rule = nullptr;

    for (const auto& r : Constants::TRACK_RULES) {
        if (r.programId == programId) {
            rule = &r;
            break;
        }
    }

    if (!rule || rule->weekdays.isEmpty()) {
        return 0;
    }

    // =========================
    // 年度取得
    // =========================
    const int fiscalYear = getFiscalYear(broadcastDate);

    // =========================
    // 期間開始日取得
    // =========================
    QDate periodStart;

    if (rule->pgcode ==
        QString::fromLatin1(Constants::TrackPeriod::Annual)) {

        // 年度
        periodStart = getFiscalStart(fiscalYear);

    } else if (rule->pgcode ==
               QString::fromLatin1(Constants::TrackPeriod::HalfYear)) {

        // 半期
        const int half = getHalfYear(broadcastDate);

        if (half == 0) {
            return 0;
        }

        periodStart = getHalfYearStart(fiscalYear, half);

    } else if (rule->pgcode ==
               QString::fromLatin1(Constants::TrackPeriod::Quarter)) {

        // 四半期
        const int quarter = getQuarter(broadcastDate);

        if (quarter == 0) {
            return 0;
        }

        periodStart = getQuarterStart(fiscalYear, quarter);

    } else {
        return 0;
    }

    if (!periodStart.isValid() ||
        broadcastDate < periodStart) {
        return 0;
    }

    // =========================
    // 放送曜日確認
    // =========================
    const auto broadcastWeekday =
        static_cast<Qt::DayOfWeek>(
            broadcastDate.dayOfWeek());

    if (!rule->weekdays.contains(broadcastWeekday)) {
        return 0;
    }

    // =========================
    // トラック番号算出
    // =========================
    int trackNumber = 0;

    for (QDate date = periodStart;
         date <= broadcastDate;
         date = date.addDays(1)) {

        const auto weekday =
            static_cast<Qt::DayOfWeek>(
                date.dayOfWeek());

        if (rule->weekdays.contains(weekday)) {
            ++trackNumber;
        }
    }

    return trackNumber;
}
*/
// ========================================
// 放送日 → トラック番号（補正対応）
// ========================================
int NHKCalendar::getTrackNumber(
    const QString& programId,
    const QDate& broadcastDate,
    const QMap<int, std::array<QDate, 4>>& overrides)
{
    if (programId.isEmpty() ||
        !broadcastDate.isValid()) {
        return 0;
    }

    // =========================
    // 番組ルール検索
    // =========================
    const Constants::TrackRule* rule = nullptr;

    for (const auto& r : Constants::TRACK_RULES) {
        if (r.programId == programId) {
            rule = &r;
            break;
        }
    }

    if (!rule || rule->weekdays.isEmpty()) {
        return 0;
    }

    // =========================
    // 補正後の年度取得
    // =========================
    const int fiscalYear =
        getFiscalYearWithOverride(broadcastDate, overrides);

    if (fiscalYear <= 0) {
        return 0;
    }

    // =========================
    // 期間開始日取得
    // =========================
    QDate periodStart;

    if (rule->pgcode ==
        QString::fromLatin1(Constants::TrackPeriod::Annual)) {

        // 年度：補正後Q1開始日
        periodStart =
            getQuarterStartWithOverride(
                fiscalYear, 1, overrides);

    } else if (rule->pgcode ==
               QString::fromLatin1(Constants::TrackPeriod::HalfYear)) {

        // 半期：補正後の前期・後期を判定
        const int half =
            getHalfYearWithOverride(broadcastDate, overrides);

        if (half == 0) {
            return 0;
        }

        periodStart =
            getHalfYearStartWithOverride(
                fiscalYear, half, overrides);

    } else if (rule->pgcode ==
               QString::fromLatin1(Constants::TrackPeriod::Quarter)) {

        // 四半期：補正後のQ1～Q4を判定
        const int quarter =
            getQuarterWithOverride(broadcastDate, overrides);

        if (quarter == 0) {
            return 0;
        }

        periodStart =
            getQuarterStartWithOverride(
                fiscalYear, quarter, overrides);

    } else {
        return 0;
    }

    // =========================
    // 期間開始日確認
    // =========================
    if (!periodStart.isValid() ||
        broadcastDate < periodStart) {
        return 0;
    }

    // =========================
    // 放送曜日確認
    // =========================
    const auto broadcastWeekday =
        static_cast<Qt::DayOfWeek>(
            broadcastDate.dayOfWeek());

    if (!rule->weekdays.contains(broadcastWeekday)) {
        return 0;
    }

    // =========================
    // トラック番号算出
    // =========================
    int trackNumber = 0;

    for (QDate date = periodStart;
         date <= broadcastDate;
         date = date.addDays(1)) {

        const auto weekday =
            static_cast<Qt::DayOfWeek>(
                date.dayOfWeek());

        if (rule->weekdays.contains(weekday)) {
            ++trackNumber;
        }
    }

    return trackNumber;
}

QDate NHKCalendar::getQuarterStartWithOverride(
    int fiscalYear,
    int quarter,
    const QMap<int, std::array<QDate, 4>>& overrides)
{
    if (quarter < 1 || quarter > 4) {
        return QDate();
    }

    const auto it = overrides.constFind(fiscalYear);

    if (it != overrides.cend()) {
        const QDate overrideDate = (*it)[quarter - 1];

        if (overrideDate.isValid() &&
            overrideDate.dayOfWeek() == Qt::Monday) {
            return overrideDate;
        }
    }

    return getQuarterStart(fiscalYear, quarter);
}

int NHKCalendar::getFiscalYearWithOverride(
    const QDate& date,
    const QMap<int, std::array<QDate, 4>>& overrides)
{
    if (!date.isValid()) {
        return 0;
    }

    // 通常の年度を基準に、前後の年度を調べる
    const int baseYear = getFiscalYear(date);

    for (int year = baseYear - 2;
         year <= baseYear + 2;
         ++year) {

        const QDate currentStart =
            getQuarterStartWithOverride(
                year, 1, overrides);

        const QDate nextStart =
            getQuarterStartWithOverride(
                year + 1, 1, overrides);

        if (!currentStart.isValid() ||
            !nextStart.isValid()) {
            continue;
        }

        if (date >= currentStart &&
            date < nextStart) {
            return year;
        }
    }

    return 0;
}

int NHKCalendar::getQuarterWithOverride(
    const QDate& date,
    const QMap<int, std::array<QDate, 4>>& overrides)
{
    if (!date.isValid()) {
        return 0;
    }

    const int fiscalYear =
        getFiscalYearWithOverride(date, overrides);

    if (fiscalYear <= 0) {
        return 0;
    }

    std::array<QDate, 4> starts;

    for (int q = 1; q <= 4; ++q) {
        starts[q - 1] =
            getQuarterStartWithOverride(
                fiscalYear, q, overrides);

        if (!starts[q - 1].isValid()) {
            return 0;
        }
    }

    // 開始日の順序確認
    for (int i = 1; i < 4; ++i) {
        if (starts[i] <= starts[i - 1]) {
            return 0;
        }
    }

    // 四半期判定
    for (int i = 3; i >= 0; --i) {
        if (date >= starts[i]) {
            return i + 1;
        }
    }

    return 0;
}

QDate NHKCalendar::getHalfYearStartWithOverride(
    int fiscalYear,
    int half,
    const QMap<int, std::array<QDate, 4>>& overrides)
{
    if (half == 1) {
        return getQuarterStartWithOverride(
            fiscalYear, 1, overrides);
    }

    if (half == 2) {
        return getQuarterStartWithOverride(
            fiscalYear, 3, overrides);
    }

    return QDate();
}

int NHKCalendar::getHalfYearWithOverride(
    const QDate& date,
    const QMap<int, std::array<QDate, 4>>& overrides)
{
    if (!date.isValid()) {
        return 0;
    }

    const int fiscalYear =
        getFiscalYearWithOverride(date, overrides);

    if (fiscalYear <= 0) {
        return 0;
    }

    const QDate halfYearStart =
        getHalfYearStartWithOverride(
            fiscalYear, 2, overrides);

    if (!halfYearStart.isValid()) {
        return 0;
    }

    return date < halfYearStart ? 1 : 2;
}

int NHKCalendar::getTrackNumberFromTitle(
    const QString& programId,
    const QString& title)
{
    // 対象番組か確認
    if (!Constants::TRACK_NUMBER_FROM_TITLE_PROGRAM_IDS
             .contains(programId)) {
        return 0;
    }

    // 半角・全角括弧内の数字を抽出
    static const QRegularExpression re(
        QStringLiteral(
            R"([\(（][\s\x{3000}]*([\-－−―‐‑]?[0-9０-９]+)[\s\x{3000}]*[\)）])"
        )
    );

    QRegularExpressionMatchIterator it = re.globalMatch(title);

    QRegularExpressionMatch lastMatch;

    while (it.hasNext()) {
        lastMatch = it.next();
    }

    if (!lastMatch.hasMatch()) {
        return 0;
    }

    // 全角数字・マイナス符号を正規化
    QString normalized;

    const QString raw = lastMatch.captured(1);
    normalized.reserve(raw.size());

    for (const QChar ch : raw) {
        const ushort code = ch.unicode();

        if (code == 0x002D || code == 0xFF0D ||
            code == 0x2212 || code == 0x2015 ||
            code == 0x2010 || code == 0x2011) {

            normalized.append(u'-');

        } else if (code >= 0xFF10 && code <= 0xFF19) {

            normalized.append(
                QChar(u'0' + (code - 0xFF10))
            );

        } else {
            normalized.append(ch);
        }
    }

    bool ok = false;

    const int value = normalized.toInt(&ok);

    return ok ? value : 0;
}

