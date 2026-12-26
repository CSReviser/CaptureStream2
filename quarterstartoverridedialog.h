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
#ifndef QUARTERSTARTOVERRIDEDIALOG_H
#define QUARTERSTARTOVERRIDEDIALOG_H

#include <QDialog>
#include <QDate>
#include <QMap>
#include <QSet>

#include <array>

namespace Ui {
class QuarterStartOverrideDialog;
}

class QuarterStartOverrideDialog : public QDialog
{
    Q_OBJECT

public:
    explicit QuarterStartOverrideDialog(
        QWidget *parent = nullptr
    );

    ~QuarterStartOverrideDialog();

protected:
    void accept() override;

private slots:
    void onFiscalYearChanged(int index);

private:
    // 初期化
    void initializeUi();
    void initializeFiscalYears();

    // Q開始日の表示・更新
    void updateQuarterDates();
    void updateQuarterDate(int quarter);

    // 補正日の読み込み・保存
    void loadOverrides();
    bool saveOverrides();

    // 補正日の候補生成
    void populateDateCandidates(
        int quarter,
        const QDate &normalDate
    );

    // 画面の入力内容をメモリに反映
    void captureCurrentOverrides();

    // 入力検証
    bool validateSettings() const;
    
    void applyFlags();

private:
    Ui::QuarterStartOverrideDialog *ui = nullptr;

    // 現在表示中の年度
    int m_currentFiscalYear = 0;

    // Q1～Q4の通常計算日
    std::array<QDate, 4> m_normalDates;

    // 年度別の補正開始日
    // 配列の添字 0～3 は Q1～Q4
    QMap<int, std::array<QDate, 4>> m_pendingOverrides;

    // 読み込み済み年度
    QSet<int> m_loadedYears;

    // 編集された年度
    QSet<int> m_dirtyYears;
};

#endif // QUARTERSTARTOVERRIDEDIALOG_H
