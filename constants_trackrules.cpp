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
            Qt::Wednesday,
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
    // ラジオ英会話
    // ------------------------------------
    {
        PROGRAM_ID_KAIWA,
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
    // 英会話タイムトライアル
    // ------------------------------------
    {
        PROGRAM_ID_TIMETRIAL,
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
    // エンジョイ・シンプル・イングリッシュ
    // ------------------------------------
    {
        PROGRAM_ID_ENJOY,
        TrackPeriod::HalfYear,
        {
            Qt::Monday,
            Qt::Tuesday,
            Qt::Wednesday,
            Qt::Thursday,
            Qt::Friday
        }
    },

    // ------------------------------------
    // ラジオビジネス英語
    // ------------------------------------
    {
        PROGRAM_ID_BUSINESS,
        TrackPeriod::HalfYear,
        {
            Qt::Monday,
            Qt::Tuesday,
            Qt::Wednesday,
            Qt::Thursday,
            Qt::Friday
        }
    },
 
    // ------------------------------------
    // ニュースで学ぶ「現代英語」
    // ------------------------------------
    {
        PROGRAM_ID_GENDAI,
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
    // まいにちフランス語
    // ------------------------------------
    {
        PROGRAM_ID_FRENCH,
        TrackPeriod::HalfYear,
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
            Qt::Tuesday,
            Qt::Wednesday
        }
    },
  
    // ------------------------------------
    // まいにちフランス語 応用編
    // ------------------------------------
    {
        PROGRAM_ID_FRENCH_UP,
        TrackPeriod::HalfYear,
        {
            Qt::Thursday,
            Qt::Friday
        }
    },
   
    // ------------------------------------
    // まいにちドイツ語
    // ------------------------------------
    {
        PROGRAM_ID_GERMAN,
        TrackPeriod::HalfYear,
        {
            Qt::Monday,
            Qt::Tuesday,
            Qt::Wednesday,
            Qt::Thursday,
            Qt::Friday
        }
    },
    
    // ------------------------------------
    // まいにちドイツ語 入門編
    // ------------------------------------
    {
        PROGRAM_ID_GERMAN_LOW,
        TrackPeriod::HalfYear,
        {
            Qt::Monday,
            Qt::Tuesday,
            Qt::Wednesday
        }
    },
  
    // ------------------------------------
    // まいにちドイツ語 応用編
    // ------------------------------------
    {
        PROGRAM_ID_GERMAN_UP,
        TrackPeriod::Quarter,
        {
            Qt::Thursday,
            Qt::Friday
        }
    },
    
    // ------------------------------------
    // まいにちスペイン語
    // ------------------------------------
    {
        PROGRAM_ID_SPANIS,
        TrackPeriod::HalfYear,
        {
            Qt::Monday,
            Qt::Tuesday,
            Qt::Wednesday,
            Qt::Thursday,
            Qt::Friday
        }
    },
    
    // ------------------------------------
    // まいにちスペイン語 入門編
    // ------------------------------------
    {
        PROGRAM_ID_SPANIS_LOW,
        TrackPeriod::HalfYear,
        {
            Qt::Monday,
            Qt::Tuesday,
            Qt::Wednesday
        }
    },
  
    // ------------------------------------
    // まいにちスペイン語 応用編
    // ------------------------------------
    {
        PROGRAM_ID_SPANIS_UP,
        TrackPeriod::HalfYear,
        {
            Qt::Thursday,
            Qt::Friday
        }
    },
    
    // ------------------------------------
    // まいにちイタリア語
    // ------------------------------------
    {
        PROGRAM_ID_ITALIAN,
        TrackPeriod::Quarter,
        {
            Qt::Monday,
            Qt::Tuesday,
            Qt::Wednesday,
            Qt::Thursday,
            Qt::Friday
        }
    },
    
    // ------------------------------------
    // まいにちイタリア語 入門編
    // ------------------------------------
    {
        PROGRAM_ID_ITALIAN_LOW,
        TrackPeriod::Quarter,
        {
            Qt::Monday,
            Qt::Tuesday,
            Qt::Wednesday
        }
    },
  
    // ------------------------------------
    // まいにちイタリア語 応用編
    // ------------------------------------
    {
        PROGRAM_ID_ITALIAN_UP,
        TrackPeriod::Quarter,
        {
            Qt::Thursday,
            Qt::Friday
        }
    },
     
    // ------------------------------------
    // まいにちロシア語
    // ------------------------------------
    {
        PROGRAM_ID_RUSSIAN,
        TrackPeriod::HalfYear,
        {
            Qt::Monday,
            Qt::Tuesday,
            Qt::Wednesday,
            Qt::Thursday,
            Qt::Friday
        }
    },
    
    // ------------------------------------
    // まいにちロシア語 入門編
    // ------------------------------------
    {
        PROGRAM_ID_RUSSIAN_LOW,
        TrackPeriod::HalfYear,
        {
            Qt::Monday,
            Qt::Tuesday,
            Qt::Wednesday
        }
    },
  
    // ------------------------------------
    // まいにちロシア語 応用編
    // ------------------------------------
    {
        PROGRAM_ID_RUSSIAN_UP,
        TrackPeriod::HalfYear,
        {
            Qt::Thursday,
            Qt::Friday
        }
    },
     
    // ------------------------------------
    // まいにち中国語
    // ------------------------------------
    {
        PROGRAM_ID_CHINESE,
        TrackPeriod::HalfYear,
        {
            Qt::Monday,
            Qt::Tuesday,
            Qt::Wednesday,
            Qt::Thursday,
            Qt::Friday
        }
    },
     
    // ------------------------------------
    // まいにちハングル講座
    // ------------------------------------
    {
        PROGRAM_ID_HANGEUL,
        TrackPeriod::HalfYear,
        {
            Qt::Monday,
            Qt::Tuesday,
            Qt::Wednesday,
            Qt::Thursday,
            Qt::Friday
        }
    },
     
    // ------------------------------------
    // ポルトガル語
    // ------------------------------------
    {
        PROGRAM_ID_PORTUGUESE,
        TrackPeriod::HalfYear,
        {
            Qt::Sunday
        }
    },

};

// タイトルからレッスン番号を抽出する対象番組ID
const QStringList TRACK_NUMBER_FROM_TITLE_PROGRAM_IDS = {
    // 例
    PROGRAM_ID_BASIC0,
    PROGRAM_ID_BASIC1,
    PROGRAM_ID_BASIC2,
    PROGRAM_ID_KAIWA,
    PROGRAM_ID_FRENCH_UP,
    PROGRAM_ID_FRENCH_LOW,
    PROGRAM_ID_GERMAN_UP,
    PROGRAM_ID_GERMAN_LOW,
    PROGRAM_ID_SPANIS_UP,
    PROGRAM_ID_SPANIS_LOW,
    PROGRAM_ID_ITALIAN_UP,
    PROGRAM_ID_ITALIAN_LOW,
    PROGRAM_ID_RUSSIAN_UP,
    PROGRAM_ID_RUSSIAN_LOW,
    PROGRAM_ID_HANGEUL,
    PROGRAM_ID_PORTUGUESE,

};

} // namespace Constants
