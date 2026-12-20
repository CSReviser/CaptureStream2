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
#include <array>

namespace Ui {
class QuarterStartOverrideDialog;
}

class QuarterStartOverrideDialog : public QDialog
{
    Q_OBJECT

public:
    explicit QuarterStartOverrideDialog(QWidget *parent = nullptr);
    ~QuarterStartOverrideDialog();

private slots:
    void onFiscalYearChanged(int index);

private:
    void initializeUi();
    void initializeFiscalYears();

    void updateQuarterDates();
    void updateQuarterDate(int quarter);

    void loadOverrides();
    void saveOverrides();

    void populateDateCandidates(
        int quarter,
        const QDate &normalDate
    );

    bool validateSettings() const;

private:
    Ui::QuarterStartOverrideDialog *ui;

    int m_fiscalYear = 0;

    std::array<QDate, 4> m_normalDates;
};

#endif
