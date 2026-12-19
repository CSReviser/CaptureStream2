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

// constants_programs.h
#pragma once
#include <QString>
#include <QMap>
#include <QMultiMap>
#include <QStringList>

namespace Constants {

struct ProgramDefinition {
    enum class Kind { English, Optional, Spec, Feature };
    Kind kind;
    const char* keyChecked;
    bool checkedDefault;
    const char* keyId;
    const char* idDefault;
    bool saveId;
    bool hasId; 
    const char* keyLabel;
    const char* labelDefault;
    bool saveLabel;
    bool hasLabel; 
    const char* objectName;
};


// ===== 番組ID =====
// ===== English番組ID =====
extern const char* const PROGRAM_ID_BASIC0;	// 小学生の基礎英語
extern const char* const PROGRAM_ID_BASIC1;	// 基礎英語 【レベル１】
extern const char* const PROGRAM_ID_BASIC2;	// 基礎英語 【レベル２】
extern const char* const PROGRAM_ID_KAIWA;	// ラジオ英会話
extern const char* const PROGRAM_ID_TIMETRIAL;	// 英会話タイムトライアル
extern const char* const PROGRAM_ID_ENJOY;	// エンジョイ・シンプル・イングリッシュ
extern const char* const PROGRAM_ID_BUSINESS;	// ラジオビジネス英語
extern const char* const PROGRAM_ID_GENDAI;	// ニュースで学ぶ「現代英語」
// ===== その他語学講座番組ID =====
extern const char* const PROGRAM_ID_FRENCH;	// まいにちフランス語
extern const char* const PROGRAM_ID_FRENCH_UP;	// まいにちフランス語 応用編
extern const char* const PROGRAM_ID_FRENCH_LOW;	// まいにちフランス語 入門編
extern const char* const PROGRAM_ID_GERMAN;	// まいにちドイツ語
extern const char* const PROGRAM_ID_GERMAN_UP;	// まいにちドイツ語 応用編
extern const char* const PROGRAM_ID_GERMAN_LOW;	// まいにちドイツ語 入門編
extern const char* const PROGRAM_ID_SPANIS;	// まいにちスペイン語 
extern const char* const PROGRAM_ID_SPANIS_UP;	// まいにちスペイン語  応用編
extern const char* const PROGRAM_ID_SPANIS_LOW;	// まいにちスペイン語  入門編
extern const char* const PROGRAM_ID_ITALIAN;	// まいにちイタリア語
extern const char* const PROGRAM_ID_ITALIAN_UP;	// まいにちイタリア語 応用編
extern const char* const PROGRAM_ID_ITALIAN_LOW;	// まいにちイタリア語 入門編
extern const char* const PROGRAM_ID_RUSSIAN;	// まいにちロシア語
extern const char* const PROGRAM_ID_RUSSIAN_UP;	// まいにちロシア語 応用編
extern const char* const PROGRAM_ID_RUSSIAN_LOW;	// まいにちロシア語 入門編
extern const char* const PROGRAM_ID_CHINESE;	// まいにち中国語
extern const char* const PROGRAM_ID_HANGEUL;	// まいにちハングル講座
extern const char* const PROGRAM_ID_PORTUGUESE;	// ポルトガル語
// ===== 高校講座番組ID =====
extern const char* const PROGRAM_ID_HIGH_SCHOOL1;	// 英語コミュニケーションII
extern const char* const PROGRAM_ID_HIGH_SCHOOL2;	// 英語コミュニケーションIII
extern const char* const PROGRAM_ID_HIGH_SCHOOL3;	// 論理・表現I
extern const char* const PROGRAM_ID_HIGH_SCHOOL4;	// 言語文化

    
// --- 配列の宣言（実体は.cpp） ---
extern const ProgramDefinition EnglishPrograms[];
extern const int EnglishCount;

extern const ProgramDefinition OptionalPrograms[];
extern const int OptionalCount;

extern const ProgramDefinition SpecPrograms[];
extern const int SpecCount;

extern const  char* AUDIO_EXT_LIST[];
extern const int AUDIO_EXT_COUNT;

// --- コンテナ系の取得関数 ---
const QMap<QString, QString>& getMap();
const QMultiMap<QString, QString>& getMultiMap();
const QMultiMap<QString, QString>& getMultiMap1();
const std::vector<QStringList>& getOptPresets();
const std::vector<QStringList>& getPresets();


// --- その他の構造体 ---
struct Item { const QString key; const char* defaultValue; };
extern const Item TITLE_ITEMS[];
extern const Item FILENAME_ITEMS[];
extern const int ITEM_COUNT;

struct CustomizePreset { const char* value; const char* label; };
extern const CustomizePreset FILENAME_PRESETS[];
extern const int FILENAME_PRESET_COUNT;
extern const CustomizePreset TITLE_PRESETS[];
extern const int TITLE_PRESETS_COUNT;

// 固定文字列は利便性のため inline のまま維持（変更頻度が低いため）
inline constexpr auto prefix = "http://cgi2.nhk.or.jp/gogaku/st/xml/";
inline constexpr auto suffix = "listdataflv.xml";
inline constexpr auto json_prefix = "https://www.nhk.or.jp/radioondemand/json/";



    // --- 実体配列の参照宣言 ---
    extern const ProgramDefinition EnglishPrograms[];
    extern const ProgramDefinition OptionalPrograms[];
    extern const ProgramDefinition SpecPrograms[];

    // --- 【重要】個数を自動で返す関数 ---
    int getEnglishCount();
    int getOptionalCount();
    int getSpecCount();
    int getItemCount();
    int getAudioExtCount();
    
    // std::array の代わりに使う側のための別名（セマンティクス維持）
    int getOptPresetSize();
    int getPresetSize();
//    inline int getOptPresetSize() { return getOptionalCount(); }
//    inline int getPresetSize() { return getSpecCount(); }

// English keywords
extern const char* PROGRAM_KEYWORDS_ENGLISH[];

// Other language keywords
extern const char* PROGRAM_KEYWORDS_OTHER[];

// keyword counts
extern const int PROGRAM_KEYWORDS_ENGLISH_COUNT;
extern const int PROGRAM_KEYWORDS_OTHER_COUNT;

// exclude tag
extern const char* PROGRAM_EXCLUDE_TAG;

struct OptionPresetLabel {
    const char* objectName;
    const char* label;
};

struct SpecPresetLabel {
    const char* objectName;
    const char* label;
};
extern const OptionPresetLabel OPTION_LABEL[];
extern const int OPTION_LABEL_COUNT;
int getOptionLabelCount();

extern const SpecPresetLabel SPEC_LABEL[];
extern const int SPEC_LABEL_COUNT;
int getSpecLabelCount();

// 入門編、初級編、応用編分離キーワード
extern const char* LEVEL_WORDS[];
 extern const int LEVEL_WORDS_COUNT;

// 深夜時間帯再放送番組
extern const QStringList MIDNIGHT_PROGRAM;
extern const int DAY_CHANGE_TIME;
extern const QStringList EARYBROADCAST_PROGRAM;

} // namespace Constants



