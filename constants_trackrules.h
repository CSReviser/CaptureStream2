/*
	Copyright (C) 2009-2014 jakago
	Copyright (C) 2018-2026 CSReviser Team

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

#include <QList>
#include <QString>
#include <Qt>

namespace Constants {

// ========================================
// 番組期間コード
// ========================================
namespace TrackPeriod {
    constexpr auto Annual   = "F0";
    constexpr auto HalfYear = "H2";
    constexpr auto Quarter  = "Q3";
}

// ========================================
// トラック番号算出ルール
// ========================================
struct TrackRule {
    QString programId;                 // 番組ID
    QString pgcode;                    // 期間コード
    QList<Qt::DayOfWeek> weekdays;     // 放送曜日
};

// ========================================
// 番組別トラックルール
// ========================================
extern const QList<TrackRule> TRACK_RULES;

// ========================================
// タイトルからレッスン番号を抽出する対象番組ID
// ========================================
extern const QStringList TRACK_NUMBER_FROM_TITLE_PROGRAM_IDS;

} // namespace Constants
