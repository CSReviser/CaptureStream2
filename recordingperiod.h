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
#ifndef RECORDINGPERIOD_H
#define RECORDINGPERIOD_H

// 録音対象期間
enum class RecordingPeriod {
    LatestCount = 0,  // 直近N回分
    Last7Days,        // 直近1週間
    Days7To14,        // 1～2週間前
    Days14To21,       // 2～3週間前
    Days21To28,       // 3～4週間前
    All               // 全期間
};

namespace RecordingPeriodConfig {

    // デフォルト設定
    constexpr RecordingPeriod DEFAULT_PERIOD =
        RecordingPeriod::Last7Days;

    constexpr int DEFAULT_COUNT = 1;

    // 録音回数の指定範囲
    constexpr int MIN_COUNT = 1;
    constexpr int MAX_COUNT = 10;

}

#endif // RECORDINGPERIOD_H
