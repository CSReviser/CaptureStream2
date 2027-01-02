/*
	Copyright (C) 2009–2014 jakago
	Copyright (C) 2018–2027 CSReviser Team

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

#include "recordingrange.h"

#include <QDate>
#include <QtGlobal>

namespace RecordingRangeUtil {

RecordingRange getRecordingRange(
    RecordingPeriod period,
    const QStringList& yearList,
    const QStringList& hdateList,
    int recordingCount)
{
    RecordingRange range;

    // 両リストの共通範囲を使用
    const int itemCount = qMin(yearList.count(), hdateList.count());

    range.start = 0;
    range.end = itemCount;

    if (itemCount <= 0) {
        return range;
    }

    // 直近N回分
    if (period == RecordingPeriod::LatestCount) {
        const int count = qBound(
            RecordingPeriodConfig::MIN_COUNT,
            recordingCount,
            RecordingPeriodConfig::MAX_COUNT
        );

        range.start = qMax(0, itemCount - count);
        return range;
    }

    // 全期間
    if (period == RecordingPeriod::All) {
        return range;
    }

    // PCの実行日を基準にする
    const QDate today = QDate::currentDate();

    int daysFrom = 0;
    int daysTo = 7;

    switch (period) {
    case RecordingPeriod::Last7Days:
        daysFrom = 0;
        daysTo = 7;
        break;

    case RecordingPeriod::Days7To14:
        daysFrom = 7;
        daysTo = 14;
        break;

    case RecordingPeriod::Days14To21:
        daysFrom = 14;
        daysTo = 21;
        break;

    case RecordingPeriod::Days21To28:
        daysFrom = 21;
        daysTo = 28;
        break;

    default:
        return range;
    }

    // 対象日付の範囲 [開始日, 終了日)
    const QDate dateFrom = today.addDays(-daysTo);
    const QDate dateTo = today.addDays(-daysFrom);

    range.start = itemCount;
    range.end = itemCount;

    for (int j = 0; j < itemCount; ++j) {

        const int month = hdateList.at(j).left(2).toInt();
        const int year = yearList.at(j).right(4).toInt();
        const int day = hdateList.at(j).mid(3, 2).toInt();

        const QDate onair(year, month, day);

        // 不正な日付は対象外
        if (!onair.isValid()) {
            continue;
        }

        if (onair >= dateFrom && onair <= dateTo) {

            if (range.start == itemCount) {
                range.start = j;
            }

            range.end = j + 1;
        }
    }

    return range;
}

}
