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

#include "constants_flags.h"

namespace Constants {

/* ============================================================
 * Feature（チェックボックス）
 * ------------------------------------------------------------
 * ini に保存される、UIと連動する設定。
 * ========================================================== */
const ProgramDefinition FeatureSettings[] = {
    { ProgramDefinition::Kind::Feature,
      KEY_SKIP, true,
      nullptr, nullptr, false, false,
      "skip_keyLabel", "既存のファイルはスキップ", false, true,
      "toolButton_skip" },

    { ProgramDefinition::Kind::Feature,
      "this_week", true,
      nullptr, nullptr, false, false,
      nullptr, nullptr, false, false,
      "checkBox_this_week" },

    { ProgramDefinition::Kind::Feature,
      KEY_THUMBNAIL, true,
      nullptr, nullptr, false, false,
      nullptr, nullptr, false, false,
      "checkBox_thumbnail" },

    { ProgramDefinition::Kind::Feature,
      KEY_KOZA_SEPARATION, true,
      nullptr, nullptr, false, false,
      nullptr, nullptr, false, false,
      "checkBox_koza_separation" },

    { ProgramDefinition::Kind::Feature,
      KEY_MULTI_GUI, false,
      nullptr, nullptr, false, false,
      nullptr, nullptr, false, false,
      "checkBox_multi_gui" },

    { ProgramDefinition::Kind::Feature,
      KEY_MAC_MENUBAR, false,
      nullptr, nullptr, false, false,
      nullptr, nullptr, false, false,
      "checkBox_mac_menubar" },

    { ProgramDefinition::Kind::Feature,
      KEY_NAME_SPACE, true,
      nullptr, nullptr, false, false,
      nullptr, nullptr, false, false,
      "checkBox" },

    { ProgramDefinition::Kind::Feature,
      KEY_TAG_SPACE, true,
      nullptr, nullptr, false, false,
      nullptr, nullptr, false, false,
      "checkBox" },

    { ProgramDefinition::Kind::Feature,
      "detailed_message", false,
      nullptr, nullptr, false, false,
      nullptr, nullptr, false, false,
      "toolButton_detailed_message" },
      
    { ProgramDefinition::Kind::Feature,
      KEY_TRACK_NUMBER, false,
      nullptr, nullptr, false, false,
      nullptr, nullptr, false, false,
      "checkBox_track_number" },
      
    { ProgramDefinition::Kind::Feature,
      KEY_TRACK_NUMBER2, false,
      nullptr, nullptr, false, false,
      nullptr, nullptr, false, false,
      "checkBox_track_number2" },
      
    { ProgramDefinition::Kind::Feature,
      KEY_TRACK_NUMBER_FROM_TITLE, false,
      nullptr, nullptr, false, false,
      nullptr, nullptr, false, false,
      "checkBox_track_number1" },
   
    { ProgramDefinition::Kind::Feature,
      KEY_AUTO_CORRECT_HDATE,  true,
      nullptr, nullptr, false, false,
      nullptr, nullptr, false, false,
      "auto_correct_hdate" }
};

// 個数取得の実装
int getFeatureCount() {
    return sizeof(FeatureSettings) / sizeof(FeatureSettings[0]);
}


/* ============================================================
 * Flag（実行時フラグ）
 * ------------------------------------------------------------
 * RuntimeConfig で使用される、保存されないフラグ。
 * ========================================================== */   
const FlagEntry FlagTable[] = {
    { KEY_NOGUI,        false, nullptr },
    { KEY_LAST_WEEK,    false, "checkBox_next_week2" },
    { KEY_THUMBNAIL,    false, "checkBox_thumbnail" },
    { KEY_BOTH_WEEKS,   false, nullptr },
    { KEY_PROGRAM_LIST, false, nullptr },
    { "featureX",       true, nullptr  }
};

// 個数取得の実装
int getFlagCount() {
    return sizeof(FlagTable) / sizeof(FlagTable[0]);
}

}
