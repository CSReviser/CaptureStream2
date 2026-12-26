#include "quarterstartoverridedialog.h"
#include "ui_quarterstartoverridedialog.h"

#include "nhkcalendar.h"
#include "settings.h"

#include <QSettings>
#include <QComboBox>
#include <QDialogButtonBox>
#include <QPushButton>
#include <QMessageBox>
#include <QLocale>

#include <algorithm>

// ============================================================
// Constructor / Destructor
// ============================================================

QuarterStartOverrideDialog::QuarterStartOverrideDialog(
    QWidget *parent
)
    : QDialog(parent)
    , ui(new Ui::QuarterStartOverrideDialog)
{
    ui->setupUi(this);

    initializeUi();
    initializeFiscalYears();

    connect(
        ui->comboFiscalYear,
        QOverload<int>::of(&QComboBox::currentIndexChanged),
        this,
        &QuarterStartOverrideDialog::onFiscalYearChanged
    );

    connect(
        ui->buttonBox,
        &QDialogButtonBox::accepted,
        this,
        &QuarterStartOverrideDialog::accept
    );

    connect(
        ui->buttonBox,
        &QDialogButtonBox::rejected,
        this,
        &QuarterStartOverrideDialog::reject
    );

    connect(
        ui->buttonBox->button(QDialogButtonBox::Apply),
        &QPushButton::clicked,
        this,
        [this]() {
            saveOverrides();
        }
    );

    // 初期年度を表示
    onFiscalYearChanged(ui->comboFiscalYear->currentIndex());
 
    // ===== フラグ復元 =====
    auto &settings = Settings::instance();

    ui->checkBox->setChecked(
        settings.checked[Constants::KEY_TRACK_NUMBER]
    );
    
    ui->checkBox_3->setChecked(
        settings.checked[Constants::KEY_TRACK_NUMBER_FROM_TITLE]
    );

    ui->checkBox_2->setChecked(
        settings.checked[Constants::KEY_TRACK_NUMBER2]
    );
    
}

void QuarterStartOverrideDialog::applyFlags()
{
    auto &settings = Settings::instance();

    settings.checked[Constants::KEY_TRACK_NUMBER] =
        ui->checkBox->isChecked();

    settings.checked[Constants::KEY_TRACK_NUMBER_FROM_TITLE] =
        ui->checkBox_3->isChecked();
        
    settings.checked[Constants::KEY_TRACK_NUMBER2] =
        ui->checkBox_2->isChecked();
}

QuarterStartOverrideDialog::~QuarterStartOverrideDialog()
{
    delete ui;
}

// ============================================================
// UI initialization
// ============================================================

void QuarterStartOverrideDialog::initializeUi()
{
    setWindowTitle(tr("年度別Q開始日補正設定"));

    // 年度選択
    ui->comboFiscalYear->setMinimumContentsLength(10);

    // 補正日コンボボックス
    const QList<QComboBox*> combos = {
        ui->comboQ1,
        ui->comboQ2,
        ui->comboQ3,
        ui->comboQ4
    };

    for (auto *combo : combos) {
        combo->setSizeAdjustPolicy(
            QComboBox::AdjustToContents
        );
    }
}

// ============================================================
// Fiscal year list
// ============================================================

void QuarterStartOverrideDialog::initializeFiscalYears()
{
    const int currentFiscalYear =
        NHKCalendar::getFiscalYear(QDate::currentDate());
/*
    constexpr int YEAR_RANGE = 5;

    for (int year = currentFiscalYear - YEAR_RANGE;
         year <= currentFiscalYear + YEAR_RANGE;
         ++year) {
*/
    constexpr int PAST_YEAR_RANGE = 1;
    constexpr int FUTURE_YEAR_RANGE = 5;

    for (int year = currentFiscalYear - PAST_YEAR_RANGE;
         year <= currentFiscalYear + FUTURE_YEAR_RANGE;
         ++year) {

        ui->comboFiscalYear->addItem(
            tr("%1年度").arg(year),
            year
        );
    }

    const int index =
        ui->comboFiscalYear->findData(currentFiscalYear);

    if (index >= 0) {
        ui->comboFiscalYear->setCurrentIndex(index);
    }
}

// ============================================================
// Fiscal year changed
// ============================================================

void QuarterStartOverrideDialog::onFiscalYearChanged(
    int index
)
{
    if (index < 0)
        return;

    // 変更前の年度の編集内容を保持
    if (m_currentFiscalYear != 0) {
        captureCurrentOverrides();
    }

    m_currentFiscalYear =
        ui->comboFiscalYear->itemData(index).toInt();

    // 通常計算日を更新
    updateQuarterDates();

    // 補正データを読み込む
    loadOverrides();

    // 候補日を再構築
    for (int quarter = 1; quarter <= 4; ++quarter) {
        updateQuarterDate(quarter);
    }
}

// ============================================================
// Calculate normal quarter start dates
// ============================================================

void QuarterStartOverrideDialog::updateQuarterDates()
{
    for (int quarter = 1; quarter <= 4; ++quarter) {

        const QDate date =
            NHKCalendar::getQuarterStart(
                m_currentFiscalYear,
                quarter
            );

        m_normalDates[quarter - 1] = date;

        QLabel *label = nullptr;

        switch (quarter) {
        case 1:
            label = ui->labelQ1Date;
            break;

        case 2:
            label = ui->labelQ2Date;
            break;

        case 3:
            label = ui->labelQ3Date;
            break;

        case 4:
            label = ui->labelQ4Date;
            break;
        }

        if (!label)
            continue;

        if (date.isValid()) {
            label->setText(
                QLocale(QLocale::Japanese)
                    .toString(date, "yyyy/MM/dd (ddd)")
            );
        } else {
            label->setText(tr("計算できません"));
        }
    }
}

// ============================================================
// Update one quarter
// ============================================================

void QuarterStartOverrideDialog::updateQuarterDate(
    int quarter
)
{
    if (quarter < 1 || quarter > 4)
        return;

    const QDate normalDate =
        m_normalDates[quarter - 1];

    if (!normalDate.isValid())
        return;

    QComboBox *combo = nullptr;

    switch (quarter) {
    case 1:
        combo = ui->comboQ1;
        break;

    case 2:
        combo = ui->comboQ2;
        break;

    case 3:
        combo = ui->comboQ3;
        break;

    case 4:
        combo = ui->comboQ4;
        break;
    }

    if (!combo)
        return;

    populateDateCandidates(quarter, normalDate);
}

// ============================================================
// Populate candidate dates
// ============================================================

void QuarterStartOverrideDialog::populateDateCandidates(
    int quarter,
    const QDate &normalDate
)
{
    QComboBox *combo = nullptr;

    switch (quarter) {
    case 1:
        combo = ui->comboQ1;
        break;

    case 2:
        combo = ui->comboQ2;
        break;

    case 3:
        combo = ui->comboQ3;
        break;

    case 4:
        combo = ui->comboQ4;
        break;

    default:
        return;
    }

    if (!combo)
        return;

    const QDate overrideDate =
        m_pendingOverrides[m_currentFiscalYear][quarter - 1];

    combo->blockSignals(true);
    combo->clear();

    // 補正なし
    combo->addItem(
        tr("補正なし"),
        QVariant()
    );

    // Qごとの対象月
    QList<int> allowedMonths;

    switch (quarter) {
    case 1:
        allowedMonths = {3, 4};
        break;

    case 2:
        allowedMonths = {6, 7};
        break;

    case 3:
        allowedMonths = {9, 10};
        break;

    case 4:
        allowedMonths = {12, 1};
        break;
    }

    // 通常計算日の前後7日間の月曜日
    for (int offset = -7; offset <= 7; ++offset) {

        const QDate candidate =
            normalDate.addDays(offset);

        if (candidate.dayOfWeek() != Qt::Monday)
            continue;

        if (!allowedMonths.contains(candidate.month()))
            continue;

        const QString text =
            QLocale(QLocale::Japanese)
                .toString(candidate, "yyyy/MM/dd (ddd)");

        combo->addItem(text, candidate);
    }

    // 保存済みの補正日が候補範囲外でも、
    // 有効な日付であれば選択肢に残す
    if (overrideDate.isValid()) {

        const bool validMonth =
            allowedMonths.contains(overrideDate.month());

        const bool validDay =
            overrideDate.dayOfWeek() == Qt::Monday;

        if (validMonth && validDay &&
            combo->findData(overrideDate) < 0) {

            const QString text =
                QLocale(QLocale::Japanese)
                    .toString(overrideDate, "yyyy/MM/dd (ddd)");

            combo->addItem(text, overrideDate);
        }
    }

    // 保存済みの補正日を選択
    if (overrideDate.isValid()) {

        const int index =
            combo->findData(overrideDate);

        if (index >= 0)
            combo->setCurrentIndex(index);

    } else {

        combo->setCurrentIndex(0);
    }

    combo->blockSignals(false);
}

// ============================================================
// Load overrides
// ============================================================

void QuarterStartOverrideDialog::loadOverrides()
{
    if (m_loadedYears.contains(m_currentFiscalYear)) {
        return;
    }

    m_pendingOverrides[m_currentFiscalYear] =
        Settings::instance().quarterStartOverrides(
            m_currentFiscalYear);

    m_loadedYears.insert(m_currentFiscalYear);
}

// ============================================================
// Capture current UI values
// ============================================================

void QuarterStartOverrideDialog::captureCurrentOverrides()
{
    if (m_currentFiscalYear == 0)
        return;

    const QList<QComboBox*> combos = {
        ui->comboQ1,
        ui->comboQ2,
        ui->comboQ3,
        ui->comboQ4
    };

    std::array<QDate, 4> dates;

    for (int i = 0; i < 4; ++i) {
        dates[i] = combos[i]->currentData().toDate();
    }

    if (!m_pendingOverrides.contains(m_currentFiscalYear) ||
        m_pendingOverrides.value(m_currentFiscalYear) != dates) {

        m_pendingOverrides[m_currentFiscalYear] = dates;
        m_dirtyYears.insert(m_currentFiscalYear);
    }
}

// ============================================================
// Validate
// ============================================================

bool QuarterStartOverrideDialog::validateSettings() const
{
    for (int quarter = 1; quarter <= 4; ++quarter) {

        const QDate normalDate =
            m_normalDates[quarter - 1];

        if (!normalDate.isValid())
            return false;

        const QDate date =
            m_pendingOverrides.value(m_currentFiscalYear)
                [quarter - 1];

        if (!date.isValid())
            continue;

        if (date.dayOfWeek() != Qt::Monday)
            return false;

        QList<int> allowedMonths;

        switch (quarter) {
        case 1:
            allowedMonths = {3, 4};
            break;

        case 2:
            allowedMonths = {6, 7};
            break;

        case 3:
            allowedMonths = {9, 10};
            break;

        case 4:
            allowedMonths = {12, 1};
            break;
        }

        if (!allowedMonths.contains(date.month()))
            return false;
    }

    return true;
}

// ============================================================
// Save overrides
// ============================================================

bool QuarterStartOverrideDialog::saveOverrides()
{
    captureCurrentOverrides();

    for (int year : m_dirtyYears) {

        const auto dates =
            m_pendingOverrides.value(year);

        if (!Settings::instance().setQuarterStartOverrides(
                year, dates)) {
            return false;
        }
    }

    // チェックボックスの状態をSettingsに反映
    applyFlags();

    // iniファイルに保存
    Settings::instance().save();

    m_dirtyYears.clear();

    return true;
}

// ============================================================
// Accept
// ============================================================

void QuarterStartOverrideDialog::accept()
{
    if (saveOverrides())
        QDialog::accept();
}

