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


#include "constants_trackrules.h"
#include "constants_programs.h"

namespace Constants {

// ========================================
// 番組別トラック番号算出ルール
// ========================================
const QList<TrackRule> TRACK_RULES = {

    // ------------------------------------
    // 小学生の基礎英語
    // ------------------------------------
    {
        PROGRAM_ID_BASIC0,
        TrackPeriod::Annual,
        {
            Qt::Monday,
            Qt::Tuesday,
            Qt::Wednesday,
            Qt::Thursday,
            Qt::Friday
        }
    },

    // ------------------------------------
    // 基礎英語 【レベル１】
    // ------------------------------------
    {
        PROGRAM_ID_BASIC1,
        TrackPeriod::Annual,
        {
            Qt::Monday,
            Qt::Tuesday,
            Qt::Wednesday,
            Qt::Thursday,
            Qt::Friday
        }
    },

    // ------------------------------------
    // 基礎英語 【レベル２】
    // ------------------------------------
    {
        PROGRAM_ID_BASIC2,
        TrackPeriod::Annual,
        {
            Qt::Monday,
            Qt::Tuesday,
            Qt::Wednesday,
            Qt::Thursday,
            Qt::Friday
        }
    },
    
    
    // ------------------------------------
    // まいにちフランス語 入門編
    // ------------------------------------
    {
        PROGRAM_ID_FRENCH_LOW,
        TrackPeriod::HalfYear,
        {
            Qt::Monday,
            Qt::Wednesday
            Qt::Wednesday,
        }
    },

};

} // namespace Constants
