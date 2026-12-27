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

#include "mainwindow.h"
#include "constants.h"
#include "settings.h"
#include "runtimeconfig.h"
#include "ui_mainwindow.h"
#include "recordingcore.h"
#include "customizedialog.h"
#include "scrambledialog.h"
#include "settingsdialog.h"
#include "utility.h"
#include "programrepository.h"
#include "programlistservice.h"
#include "programformatter.h"
#include "guistate.h"
#include "networkclient.h"
#include "programresolver.h"
#include "appearancedialog.h"
#include "quarterstartoverridedialog.h"
#include "recordingperiod.h"

#include <QRegularExpression>
#include <QMessageBox>
#include <QMenuBar>
#include <QByteArray>
#include <QStringList>
#include <QCoreApplication>
#include <QGuiApplication>
#include <QFile>
#include <QDir>
#include <QFileInfo>
#include <QThread>
#include <QSettings>
#include <QInputDialog>
#include <QFileDialog>
#include <QTextStream>
#include <QUrl>
#include <QUrlQuery>
#include <QTemporaryFile>
#include <QVariant>
#include <QDesktopServices>
#include <QSysInfo>
#include <QVector>
#include <QSet>
#include <QString>
#include <QProcessEnvironment>
#include <QWidget>
#include <QTimer>
#include <QVersionNumber>

namespace {

#ifdef Q_OS_WIN
	constexpr const char* STYLE_SHEET = "stylesheet-win.qss";
#elif defined(Q_OS_MACOS)
	constexpr const char* STYLE_SHEET = "stylesheet-mac.qss";
#else
	constexpr const char* STYLE_SHEET = "stylesheet-ubu.qss";
#endif

	QString version() {
		QString result;
			result = QString::fromUtf8( "  (" ) + QString::fromUtf8(Constants::AppVersion) + QString::fromUtf8( ")" );
		return result;
	}
}

QString MainWindow::outputDir;

QString MainWindow::optional[] = {"0953", "4412", "0943", "4410", "0946", "4411", "0948", "4413", "0948", "4413"};
QString MainWindow::ffmpeg_folder;
bool MainWindow::multi_gui_flag;
		
MainWindow::MainWindow( Settings& settings, QWidget *parent )
		: QMainWindow( parent ), ui( new Ui::MainWindowClass ), recordingCore( NULL )
		, settings(settings), m_latestVersionChecker(m_networkClient) {

connect(
    &m_latestVersionChecker,
    &LatestVersionChecker::finished,
    this,
    [this](bool success) {

        if (!success) {
            qDebug() << "Latest version check failed";
            return;
        }
        showLatestVersion(
//           m_latestVersionChecker.latestVersion()
           m_latestVersionChecker.latestVersionFormatted()
        );
    }
);


QTimer::singleShot(
    1000,
    this,
    [this]() {
        m_latestVersionChecker.request();
    }
);

	// バージョン取得開始
//	m_latestVersionChecker.request();
    
	ui->setupUi( this );
	
	// 外観適用
//	applyApplicationAppearance();
	setApplicationIcon();
	
	resize(540, 500);
	settings.load();

	// ★ 番組一覧の初期化（非同期）
	auto &repo = ProgramRepository::instance();
	repo.updatePrograms();

	// ★ 番組一覧更新後に UI を更新したい場合
//	connect(&repo, &ProgramRepository::programListUpdated,
//	    this, &MainWindow::onProgramListUpdated);


	ui->comboBox_extension->clear();
	for (int i = 0; i < Constants::AUDIO_EXT_COUNT; ++i) {
	    ui->comboBox_extension->addItem(QString::fromUtf8(Constants::AUDIO_EXT_LIST[i]));
	}
	restoreGui();
	
	this->setWindowTitle( Constants::AppName + version() );
	QString ver_tmp1 = Constants::AppVersion;
	QString ver_tmp2 = ver_tmp1.remove("/");
//	QString ver_tmp3 = Utility::getLatest_version();

            const QString latest =
                m_latestVersionChecker.latestVersion();

            qDebug() << "Latest version:" << latest;

/*
	QString url =
	    "https://api.github.com/repos/CSReviser/CaptureStream2/releases/latest";
	QByteArray res = m_client.getSync(QUrl(url), 100, 20);
	QString ver_tmp3 = Utility::parseLatestVersion(res);
*/
//	NetworkClient client;
//	QString ver_tmp3 = Utility::getLatest_version(client);
	QString ver_tmp3 = m_latestVersionChecker.latestVersion();	
	int current_version = ver_tmp2.toInt();
	int Latest_version = ver_tmp3.left(8).toInt();
	if ( Latest_version > current_version )
		this->setWindowTitle( this->windowTitle() + QString("  upgrade!" ) );
		
	bool native = false;
#ifdef Q_OS_MACOS		// Macのウィンドウメニュー切り替え
	native = settings.checked[QString::fromUtf8(Constants::KEY_MAC_MENUBAR)];
#endif
	menuBar()->setNativeMenuBar(native);

//#if !defined( Q_OS_MACOS ) && !defined( Q_OS_WIN )
	QPoint bottomLeft = geometry().bottomLeft();
	bottomLeft += QPoint( 0, menuBar()->height() + statusBar()->height() + 3 );
	messagewindow.move( bottomLeft );
//#endif
#if !defined( Q_OS_MACOS ) && !defined( Q_OS_WIN )
	if (!Settings::instance().messageWindowGeometry.isEmpty()) {
 	       messagewindow.restoreGeometry(Settings::instance().messageWindowGeometry);
	} else {
	        QPoint pos = mapToGlobal(QPoint(width(), 0));
	        pos += QPoint(20, 20);
	        messagewindow.move(pos);
	}
#endif
	// 「カスタマイズ」メニューの構築
	customizeMenu = menuBar()->addMenu( QString::fromUtf8( "カスタマイズ" ) );

	QAction* action = new QAction( QString::fromUtf8( "保存フォルダ設定..." ), this );
	connect( action, SIGNAL( triggered() ), this, SLOT( customizeSaveFolder() ) );
	customizeMenu->addAction( action );
	action = new QAction( QString::fromUtf8( "保存フォルダ開く..." ), this );
	connect( action, SIGNAL( triggered() ), this, SLOT( customizeFolderOpen() ) );
	customizeMenu->addAction( action );
	customizeMenu->addSeparator();
	action = new QAction( QString::fromUtf8( "ffmpegパス設定..." ), this );
	connect( action, SIGNAL( triggered() ), this, SLOT( ffmpegFolder() ) );
	customizeMenu->addAction( action );
	customizeMenu->addSeparator();

	action = new QAction( QString::fromUtf8( "ファイル名設定..." ), this );
	connect( action, SIGNAL( triggered() ), this, SLOT( customizeFileName() ) );
	customizeMenu->addAction( action );

	action = new QAction( QString::fromUtf8( "タイトルタグ設定..." ), this );
	connect( action, SIGNAL( triggered() ), this, SLOT( customizeTitle() ) );
	customizeMenu->addAction( action );
	customizeMenu->addSeparator();

	customizeMenu->addSeparator();
	action = new QAction( QString::fromUtf8( "外観設定..." ), this );
	connect( action, SIGNAL( triggered() ), this, SLOT( showAppearanceDialog() ) );
	customizeMenu->addAction( action );
	customizeMenu->addSeparator();

	customizeMenu->addSeparator();
	action = new QAction( QString::fromUtf8( "トラック番号設定..." ), this );
	connect( action, SIGNAL( triggered() ), this, SLOT( showQuarterStartOverrideDialog() ) );
	customizeMenu->addAction( action );
	customizeMenu->addSeparator();
			
	action = new QAction( QString::fromUtf8( "番組一覧表示..." ), this );
	connect( action, SIGNAL( triggered() ), this, SLOT( programlist() ) );
	customizeMenu->addAction( action );

	action = new QAction( QString::fromUtf8( "番組ID指定録音..." ), this );
	connect( action, SIGNAL( triggered() ), this, SLOT( program_id() ) );
	customizeMenu->addAction( action );
	
	customizeMenu->addSeparator();
	action = new QAction( QString::fromUtf8( "任意番組設定..." ), this );
	connect( action, SIGNAL( triggered() ), this, SLOT( customizeScramble() ) );
	customizeMenu->addAction( action );
	
	action = new QAction( QString::fromUtf8( "その他設定..." ), this );
	connect( action, SIGNAL( triggered() ), this, SLOT( customizeSettings() ) );
	customizeMenu->addAction( action );

	customizeMenu->addSeparator();
	action = new QAction( QString::fromUtf8( "ホームページ表示..." ), this );
	connect( action, SIGNAL( triggered() ), this, SLOT( homepageOpen() ) );
	customizeMenu->addAction( action );

	customizeMenu->addSeparator();
	action = new QAction( QString::fromUtf8( "設定削除（終了）..." ), this );
	connect( action, SIGNAL( triggered() ), this, SLOT( closeEvent2() ) );
	customizeMenu->addAction( action );
	
	connect(ui->comboBox_extension, &QComboBox::currentTextChanged,
	        this, [](const QString& text){
	            auto &s = Settings::instance();
	            s.audioExtension = text;
	        });

	if(native){
		const QString latestVersion = Settings::instance().latestVersion();
		const QString currentVersion = Constants::AppVersion;
		int r = compareVersions( currentVersion, latestVersion );

		if (!latestVersion.isEmpty() && r < 0 ) {

	customizeMenu = menuBar()->addMenu( QString::fromUtf8( "最新版入手" ) );
	action = new QAction( QString::fromUtf8( "ホームページ表示..." ), this );
	connect( action, SIGNAL( triggered() ), this, SLOT( homepageOpen() ) );
	customizeMenu->addAction( action );

/*
			m_updateAction = new QAction(
	   			QStringLiteral("最新版入手"), this
			);

			m_updateAction->setMenuRole(QAction::NoRole);

   			 // ★ メニューバーに追加する前に表示状態を確定
			m_updateAction->setVisible(true);

			menuBar()->addAction(m_updateAction);

			connect(
			    m_updateAction,
			    &QAction::triggered,
			    this,
			    []() {
			         QDesktopServices::openUrl(
			            QUrl(QStringLiteral(
			                    "https://csreviser.github.io/"
			                    "CaptureStream2/#実行ファイル-1"
		  	          ))
			         );
			    }
			);
*/			
		}
	} 
	
	setupLatestVersionLabel();
	setupUpdateMenu();
	setupRecordingPeriodComboBox();	
	//action = new QAction( QString::fromUtf8( "スクランブル文字列..." ), this );
	//connect( action, SIGNAL( triggered() ), this, SLOT( customizeScramble() ) );
	//customizeMenu->addAction( action );

	QFont f = qApp->font();
	f.setPointSize( 11 );
	qApp->setFont(f);

	setApplicationStyleSheet();

        resize(540, 500);
        
        messagewindow.show();
        QTimer::singleShot(0, this, [this]{
        	restoreGui();
		if (!Settings::instance().messageWindowGeometry.isEmpty()) {
	 	       messagewindow.restoreGeometry(Settings::instance().messageWindowGeometry);
		} else {
		        QPoint pos = mapToGlobal(QPoint(width(), 0));
		        pos += QPoint(20, 20);
		        messagewindow.move(pos);
		}
	});
        messagewindow.close();

	multi_gui_flag = settings.checked[QString::fromUtf8(Constants::KEY_MULTI_GUI)];
	if(multi_gui_flag) Utility::remove_LockFile();
//	if ( !multi_gui_flag ) Utility::unLockFile();
//	Utility::remove_LockFile();
//	Utility::tryLockFile();
//	Utility::unLockFile();
setApplicationModeLabel();

}

MainWindow::~MainWindow() {
	if ( recordingCore ) {
		recordingCore->terminate();
		delete recordingCore;
	}
	saveGui();
	delete ui;
}

void MainWindow::closeEvent( QCloseEvent *event ) {
	Q_UNUSED( event )
	if ( recordingCore ) {
		messagewindow.appendParagraph( QString::fromUtf8( "レコーディングをキャンセル中..." ) );
		download();
	}
	Utility::unLockFile();
	messagewindow.close();
	QCoreApplication::exit();
}

void MainWindow::restoreGui()
{
    auto &s = Settings::instance();
    QVariant saved;
		
    // geometry 復元
    if (s.mainWindowSize.isValid())
        this->resize(s.mainWindowSize);

    if (!s.mainWindowPos.isNull())
        this->move(s.mainWindowPos);
    else if (!s.mainWindowGeometry.isEmpty()) {
        QSize windowSize = size();
        restoreGeometry(s.mainWindowGeometry);
        resize( windowSize );
    } else {
        resize(540, 500);
        move( 70, 22 );
    }

    // ===== English =====
    updateProgramButtons(Constants::EnglishPrograms, Constants::getEnglishCount(), s);
     // ===== Optional =====   
    updateProgramButtons(Constants::OptionalPrograms, Constants::getOptionalCount(), s);

    for (int i = 0; i < Constants::OptionalCount; i++) {
	const auto &p = Constants::OptionalPrograms[i];

    	// objectName からボタンを取得
	QAbstractButton* btn =
		this->findChild<QAbstractButton*>(QString::fromUtf8(p.objectName));

 	if (!btn)
 		continue; // UI に存在しない場合はスキップ

	// Settings の値を反映
	optional[i] = settings.ids[p.keyId];
    }

    // ===== Spec =====
    updateProgramButtons(Constants::SpecPrograms, Constants::getSpecCount(), s);
    // ===== Feature（チェックボックス）=====
    updateProgramButtons(Constants::FeatureSettings, Constants::getFeatureCount(), s);

    // saveFolder が未設定なら設定ダイアログを開く
     if (s.saveFolder.isEmpty()) {
	if (!Settings::instance().isPortableMode())
     			 customizeSaveFolder();
	else
     			 s.saveFolder = Utility::applicationFolderPath();
    }	
/*
#if !defined( Q_OS_MACOS )
	s.saveFolder = Utility::applicationBundlePath();
#else
        customizeSaveFolder();
#endif
    }
   
     if (!Utility::isValidSaveDir(s.saveFolder) || Utility::isSystemReservedDir(s.saveFolder))
     			 customizeSaveFolder();
*/     	 

    
    // audio_extension
    if (auto combo = findChild<QComboBox*>("comboBox_extension")) {
        int index = combo->findText(s.audioExtension);
        if (index >= 0)
            combo->setCurrentIndex(index);
     }           
    ui->checkBox_thumbnail->setChecked(settings.checked["thumbnail"]);

    multi_gui_flag = settings.checked[QString::fromUtf8(Constants::KEY_MULTI_GUI)];
    if(multi_gui_flag) Utility::remove_LockFile();

#if defined( Q_OS_WIN )
		outputDir = unixToWinePath(outputDir);
		ffmpeg_folder = unixToWinePath(ffmpeg_folder);
#else
		outputDir = convertWinePathToUnixAuto(outputDir);
		ffmpeg_folder = convertWinePathToUnixAuto(ffmpeg_folder);
#endif	
}

template <typename Container>
void MainWindow::updateProgramButtons(const Container &programs, int count, const Settings &s)
{
    for (int i =0; i< count; ++i) {
        const auto &p = programs[i];
        if (auto btn = findChild<QToolButton*>(QString::fromUtf8(p.objectName))) {

            QString label;
//          if (QString::fromUtf8(p.keyLabel).isEmpty()) {         
            if (p.hasLabel) {
               label = s.labels[p.keyLabel];
            }

            updateButtonUI(btn, s.checked[p.keyChecked], label);
        }
    }
}

void MainWindow::updateButtonUI(QToolButton* btn, bool checked, const QString& label)
{
    btn->blockSignals(true);
    btn->setChecked(checked);
    btn->blockSignals(false);

    if (label.isEmpty())
        return;
        
    QString clean = label;
    // 旧版 ini の混入対策：UI 状態（✓）を除去
    clean.remove( QString::fromUtf8("✓ ") );
    clean.remove( QString::fromUtf8("✓") );
    clean.remove(QChar(0x2713)); // ✓

    static const QString mark = QString::fromUtf8("✓ ");	// 状態に応じて「✓」付与

    btn->setText(checked ? mark + clean : clean);
//    btn->setText(checked ? mark + label : label);
}

void MainWindow::saveGui()
{
    auto &s = Settings::instance();

    // geometry 保存
    s.saveMainWindow(saveGeometry(), this->pos(), this->size());

    // English / Optional / Spec / Feature をすべて保存
    saveProgramButtons(Constants::EnglishPrograms, Constants::getEnglishCount(), s);
    saveProgramButtons(Constants::OptionalPrograms, Constants::getOptionalCount(), s);
    saveProgramButtons(Constants::SpecPrograms, Constants::getSpecCount(), s);
    saveProgramButtons(Constants::FeatureSettings, Constants::getFeatureCount(), s);
    

    // audio_extension
    if (auto combo = findChild<QComboBox*>( QString::fromUtf8(Constants::KEY_AudioExtension)))
        s.audioExtension = combo->currentText();

    // 最後に settings.ini へ保存
    s.save();
}

bool MainWindow::isValidExt(const QString& ext) {
    for (int i = 0; i < Constants::AUDIO_EXT_COUNT; ++i) {
        if (ext == Constants::AUDIO_EXT_LIST[i]) return true;
    }
    return false;
}

template <typename Container>
void MainWindow::saveProgramButtons(const Container &programs, int count, Settings &s)
{
    for (int i =0; i< count; ++i) {
        const auto &p = programs[i];
        if (QString::fromUtf8(p.objectName).isEmpty())
            continue;

        // QAbstractButton で統一（QToolButton も QCheckBox も継承）
        if (auto btn = findChild<QAbstractButton*>(QString::fromUtf8(p.objectName))) {
            s.checked[p.keyChecked] = btn->isChecked();
        }
    }
}

void MainWindow::setApplicationModeLabel()
{
    const bool portableMode =
        Settings::instance().isPortableMode();

    QString modeText;
    QString objectName;

#ifdef Q_OS_MACOS
    if (portableMode) {
        modeText = tr("ポータブルモード　");
        objectName = "portableModeLabel";
    }
#else
    if (!portableMode) {
        modeText = tr("インストールモード　");
        objectName = "installModeLabel";
    }
#endif

    if (modeText.isEmpty()) {
        return;
    }
    auto *modeLabel = new QLabel(modeText, this);
    modeLabel->setObjectName(objectName);

    statusBar()->addPermanentWidget(modeLabel);
    
modeLabel->setObjectName("portableModeLabel");

modeLabel->setStyleSheet(
    "QLabel {"
    " background-color: black;"
    " color: white;"
    "}");

statusBar()->addPermanentWidget(modeLabel);
    
    
}

void MainWindow::ffmpegFolder() {
	ffmpegFolderDialog();
}

void MainWindow::ffmpegFolderDialog()
{
    auto &s = Settings::instance();

    QMessageBox msgBox(this);
    QString message;
    if (!s.ffmpegFolder.isEmpty())
	    message = QString::fromUtf8("ffmpegがあるフォルダを設定しますか？\n固定設定：\n") 
                      + s.ffmpegFolder;
    else
	    message = QString::fromUtf8("ffmpegがあるフォルダを設定しますか？\n自動検索：\n") 
                      + FfmpegCapabilities::detectFfmpegFolder(s.saveFolder);   
    msgBox.setIcon(QMessageBox::Question);
    msgBox.setWindowTitle(tr("ffmpegがあるフォルダ設定"));
    msgBox.setText(message);

    QPushButton* setButton = msgBox.addButton(tr("設定する"), QMessageBox::ActionRole);
    QPushButton* searchButton = msgBox.addButton(tr("検索"), QMessageBox::ActionRole);
    QPushButton* bundledButton = msgBox.addButton(tr("同梱"), QMessageBox::ActionRole);
    QPushButton* resetButton = msgBox.addButton(tr("自動検索"), QMessageBox::ActionRole);
    msgBox.setStandardButtons(QMessageBox::Cancel);

    if (msgBox.exec() == QMessageBox::Cancel)
        return;

    QPushButton* clicked = qobject_cast<QPushButton*>(msgBox.clickedButton());

    if (clicked == setButton) {

        QString dir = QFileDialog::getExistingDirectory(
            this, tr("ffmpegがあるフォルダを指定してください"),
            s.ffmpegFolder,
            QFileDialog::ShowDirsOnly | QFileDialog::DontResolveSymlinks);

        if (!dir.isEmpty())
            s.ffmpegFolder = dir + QDir::separator();

    } else if (clicked == resetButton) {
        QString dir = FfmpegCapabilities::detectFfmpegFolder(s.saveFolder);
        QString msg = QString::fromUtf8("自動検索（初期値）を使用します。\n設定しますか？\n\n") + dir;
        if (QMessageBox::Yes == QMessageBox::question(this, tr("自動検索（初期値）設定"), msg))
                    s.ffmpegFolder = QString();

    } else if (clicked == searchButton) {

//        QString dir = FfmpegCapabilities::detectFfmpegFolder();
//        QString dir = FfmpegCapabilities::findExecutable(s.saveFolder);
        QString dir = FfmpegCapabilities::detectFfmpegFolder(s.saveFolder);
        if (!dir.isEmpty()) {
            QString msg = QString::fromUtf8("ffmpegがある下記フォルダを見つけました。\n設定しますか？\n\n") + dir;
            if (QMessageBox::Yes == QMessageBox::question(this, tr("ffmpegフォルダ設定"), msg))
                s.ffmpegFolder = dir + QDir::separator();
        }

    } else if (clicked == bundledButton) {

        QString dir = Utility::applicationBundlePath();
        QString msg = QString::fromUtf8("同梱のffmpegを使用します。\n設定しますか？\n\n") + dir;
        if (QMessageBox::Yes == QMessageBox::question(this, tr("同梱ffmpeg設定"), msg))
            s.ffmpegFolder = dir;
    }
}

void MainWindow::customizeSaveFolder()
{
    auto &s = Settings::instance();
    QString base = s.saveFolder;
    
    QMessageBox msgBox(this);
    msgBox.setIcon(QMessageBox::Information);
    msgBox.setWindowTitle(tr("保存先フォルダの指定"));
    msgBox.setText(
        tr("語学講座の録音ファイルを保存するフォルダを指定してください。\n\n"
           "録音ファイルを保存するため、書き込み可能なフォルダを指定する必要があります。")
    );
    msgBox.setStandardButtons(QMessageBox::Ok);
    msgBox.setDefaultButton(QMessageBox::Ok);
    msgBox.exec();
	
    QString dir; 	
    while (true) {

#if defined(Q_OS_WIN)
    QString folderPath;
    if (isWineEnvironment()) {
        folderPath = getPortableFolderDialog(
            this,
            tr("書き込み可能な保存フォルダを指定してください"),
            base
        );
    } else {
        folderPath = QFileDialog::getExistingDirectory(
            this,
            tr("書き込み可能な保存フォルダを指定してください"),
            base,
            QFileDialog::ShowDirsOnly | QFileDialog::DontResolveSymlinks
        );
    }
//    QString dir = QFileInfo(folderPath).absoluteFilePath();
	    dir = QFileInfo(folderPath).absoluteFilePath();
#else
//    QString dir = QFileDialog::getExistingDirectory(
    dir = QFileDialog::getExistingDirectory(
        this,
        tr("書き込み可能な保存フォルダを指定してください"),
        base,
        QFileDialog::ShowDirsOnly | QFileDialog::DontResolveSymlinks
    );
#endif

        if ((!Utility::isSystemReservedDir(dir) && Utility::isDirWritable(dir)) || dir.isEmpty() ) {
            // 保存先として設定
            break;
        }

        QMessageBox::warning(
            this,
            tr("保存先フォルダ"),
            tr("指定されたフォルダには書き込みできません。\n"
               "別のフォルダを指定してください。")
        );
    }
    
    if (!dir.isEmpty()) {
        s.saveFolder = dir + QDir::separator();

	setApplicationStyleSheet();
    }
}

void MainWindow::customizeFolderOpen()
{
    auto &s = Settings::instance();
    QString folder = s.saveFolder;

    bool success = false;

#if defined(Q_OS_WIN)
    if (isWineEnvironment()) {
        QString dir = convertWinePathToUnix(folder);
        openUrlWithFallbackDialog(QUrl::fromLocalFile(dir), this);
        success = true;
    } else {
        success = QDesktopServices::openUrl(QUrl("file:///" + folder, QUrl::TolerantMode));
    }
#elif defined(Q_OS_MACOS)
    success = QDesktopServices::openUrl(QUrl("file:///" + folder, QUrl::TolerantMode));
#elif defined(Q_OS_LINUX)
    QString dir = convertWinePathToUnixAuto(folder);
    QString cmd = QString("xdg-open \"%1\"").arg(dir);
    openUrlWithFallbackDialog(QUrl::fromLocalFile(dir), this);
    success = QProcess::startDetached("/bin/sh", QStringList() << "-c" << cmd);
    if (!success) {
        success = QDesktopServices::openUrl(folder);
    }
#else
    success = QDesktopServices::openUrl(QUrl("file:///" + folder, QUrl::TolerantMode));
    if (!success) {
        success = QDesktopServices::openUrl(folder);
    }
#endif

    if (!success) {
        success = QDesktopServices::openUrl(folder);
    }

    if (!success) {
        QString fallbackMessage =
            tr("フォルダを開くことができませんでした。\nパス: %1").arg(folder);
        QMessageBox::warning(nullptr, tr("エラー"), fallbackMessage);
    }
}

void MainWindow::customizeTitle() {
	CustomizeDialog dialog( Ui::TitleMode );
	dialog.exec();
}

void MainWindow::customizeFileName() {
	CustomizeDialog dialog( Ui::FileNameMode );
	dialog.exec();
}

void MainWindow::homepageOpen() {
	QString versionStr = Constants::AppVersion;
//	QString latestVersionRaw = Utility::getLatest_version();
//	QByteArray res = m_client.getSync(QUrl(url), 100, 20);
//	QString latestVersionRaw = Utility::parseLatestVersion(res);
	NetworkClient client;
//	QString latestVersionRaw = Utility::getLatest_version(client);
	
	QString latestVersionRaw = 
                m_latestVersionChecker.latestVersion();
	QString latestVersionFormatted = 
                m_latestVersionChecker.latestVersionFormatted();
//	QString latestVersionFormatted = latestVersionRaw.left(4) + "/" + latestVersionRaw.mid(4, 2) + "/" + latestVersionRaw.mid(6, 2);

	int currentVersion = versionStr.remove("/").toInt();
	int latestVersion = latestVersionRaw.left(8).toInt();
	
//	int r = compareVersions( Constants::AppVersion, m_latestVersionChecker.latestVersion() );
	int r = compareVersions( Constants::AppVersion, latestVersionFormatted );

	QString message;
	if ( r == 0 ) {
		message = QString::fromUtf8("最新版です\n現在：") + Constants::AppVersion +
		          QString::fromUtf8("\n表示しますか？");
	} else if ( r < 0 ) {
		message = QString::fromUtf8("最新版があります\n現在：") + Constants::AppVersion +
		          QString::fromUtf8("\n最新：") + latestVersionFormatted +
		          QString::fromUtf8("\n表示しますか？");
	} else {
		message = QString::fromUtf8("最新版を確認して下さい\n現在：") + Constants::AppVersion +
		          QString::fromUtf8("\n表示しますか？");
	}

/*	
	QString message;
	if (latestVersion > currentVersion) {
		message = QString::fromUtf8("最新版があります\n現在：") + Constants::AppVersion +
		          QString::fromUtf8("\n最新：") + latestVersionFormatted +
		          QString::fromUtf8("\n表示しますか？");
	} else if (latestVersion < currentVersion) {
		message = QString::fromUtf8("最新版を確認して下さい\n現在：") + Constants::AppVersion +
		          QString::fromUtf8("\n表示しますか？");
	} else {
		message = QString::fromUtf8("最新版です\n現在：") + Constants::AppVersion +
		          QString::fromUtf8("\n表示しますか？");
	}
*/
	int res = QMessageBox::question(this, tr("ホームページ表示"), message);
	if (res == QMessageBox::Yes) {
		openUrlWithFallbackDialog(QUrl("https://csreviser.github.io/CaptureStream2/", QUrl::TolerantMode),this);
//		QDesktopServices::openUrl(QUrl("https://csreviser.github.io/CaptureStream2/", QUrl::TolerantMode));
	}
}

void MainWindow::programlist() {

	QMessageBox msgbox(this);
	
	// ★ 番組一覧の初期化（非同期）
	auto &repo = ProgramRepository::instance();
	repo.updatePrograms();
	msgbox.setIcon(QMessageBox::Question);
	msgbox.setWindowTitle(tr("番組一覧表示"));
	msgbox.setText(tr("番組一覧を表示しますか？(レコーディング中は表示しません)\nEnglish\t\t：英語講座のみ\nOther Languages\t：語学講座のみ(英語講座除く)\nAll\t\t：らじる★らじる(聞き逃し)全番組"));
	QPushButton *anyButton = msgbox.addButton(tr("English"), QMessageBox::ActionRole);
	QPushButton *anyButton1 = msgbox.addButton(tr("Other Languages"), QMessageBox::ActionRole);
	QPushButton *anyButton2 = msgbox.addButton(tr("All"), QMessageBox::ActionRole);

//	msgbox.setStandardButtons(QMessageBox::Open | QMessageBox::YesToAll | QMessageBox::No);
	msgbox.setStandardButtons(QMessageBox::Cancel);
	msgbox.setDefaultButton(QMessageBox::Cancel);
	int button = msgbox.exec();	
	
    if (button != QMessageBox::Cancel) {
    
        if (msgbox.clickedButton() == anyButton)  id_List_flag = 1;
        if (msgbox.clickedButton() == anyButton1) id_List_flag = 2;
        if (msgbox.clickedButton() == anyButton2) id_List_flag = 3;

        messagewindow.show();
        messagewindow.appendParagraph("\n----------------------------------------");
        messagewindow.appendParagraph("*****　　番組一覧　　*****");
        messagewindow.appendParagraph("----------------------------------------");

        showProgramList();
    }	
}

void MainWindow::program_id() {

	bool ok = false;
	QString text = QInputDialog::getText(
	    this,                       // parent
	    tr("番組ID入力"),          // タイトル
	    tr("録音する番組IDを入力してください:"),     // ラベル
	    QLineEdit::Normal,          // 通常入力
	    QString(),                  // 初期値なし
	    &ok
	);
	
	if (ok && !text.isEmpty()) {
            	
		QStringList rawIds = text.split(QRegularExpression("[,\\s]+"), Qt::SkipEmptyParts);
		QStringList overrideIds = ProgramResolver::resolveUniqueList(rawIds);
            	
 	if ( !recordingCore ) {	//レコーディング実行
		saveGui();
		GuiState gui = GuiState::fromMainWindow(*this);
		RuntimeConfig runtime;
		runtime.applySettings(Settings::instance());
		runtime.applySettingsWithOverrideIds(Settings::instance(),  overrideIds);
		runtime.applyGui(gui);

		if ( messagewindow.text().length() > 0 )
			messagewindow.appendParagraph( "\n----------------------------------------" );
		ui->downloadButton->setEnabled( false );
		recordingCore = new RecordingCore( runtime );
		connect(recordingCore, &RecordingCore::messageGenerated,
		        &messagewindow, &MessageWindow::appendParagraph);

		connect(recordingCore, &RecordingCore::errorOccurred,
		        &messagewindow, &MessageWindow::appendParagraph);

		connect(recordingCore, &RecordingCore::finished,
		        this, &MainWindow::finished);
		        
		connect(ui->downloadButton, &QPushButton::clicked,
		        recordingCore, &RecordingCore::cancel);
		        
		recordingCore->start();
		ui->downloadButton->setText( QString::fromUtf8( "キャンセル" ) );
		ui->downloadButton->setEnabled( true );
	} else {	//キャンセル
//		recordingCore->cancel();	//wait中にSIGNALが発生するとデッドロックするためすべてdisconnect
//		finished();
	}
	}

	
}

void MainWindow::showProgramList()
{
    QStringList list = ProgramListService::buildProgramList(id_List_flag);

    for (auto& line : ProgramFormatter::toLines(list))
        messagewindow.appendParagraph(line);
}

void MainWindow::customizeScramble() {
	ScrambleDialog dialog( Settings::instance(), this );

	if (!dialog.exec())
	    return;
	    
	auto &s = Settings::instance();    
	updateProgramButtons(Constants::OptionalPrograms, Constants::getOptionalCount(), s);
}

void MainWindow::customizeSettings() {
	Settingsdialog dialog( Settings::instance(), this );

	if (!dialog.exec())
	    return;
	    
	auto &s = Settings::instance();  
	updateProgramButtons(Constants::SpecPrograms, Constants::getSpecCount(), s);
#ifdef Q_OS_MACOS
	menuBar()->setNativeMenuBar(settings.checked[QString::fromUtf8(Constants::KEY_MAC_MENUBAR)]);
#endif
}

void MainWindow::showAppearanceDialog()
{
    AppearanceDialog dialog(this);

    connect(&dialog,
            &AppearanceDialog::appearanceChanged,
            this,
            &MainWindow::applyApplicationAppearance);

    dialog.exec();
}

void MainWindow::applyApplicationAppearance()
{
    setApplicationStyleSheet();
    setApplicationIcon();
}

void MainWindow::setApplicationStyleSheet()
{
    auto &settings = Settings::instance();

    QString styleSheet;

    // 外部スタイルシートを使用する場合
    if (settings.useExternalStyleSheet()) {

        const QString baseName =
            Utility::applicationBaseName();

        QStringList fileNames;

        fileNames
            << baseName + ".qss"
            << STYLE_SHEET
            << "stylesheet.qss";

        const QStringList directories =
            Utility::applicationResourceDirectories();

        QStringList candidates;

        // 従来の外部スタイルシート検索処理
        for (const QString &fileName : fileNames) {
            for (const QString &directory : directories) {
                candidates
                    << QDir(directory).filePath(fileName);
            }
        }

        // Qt resource (従来仕様)
        candidates << QStringLiteral(":/") + STYLE_SHEET;

        styleSheet =
            Utility::loadFirstExistingTextFile(candidates);
    }
    else {
        // 内部スタイルシートを固定で使用
        styleSheet =
            Utility::loadBuiltInStyleSheet(settings.theme());
    }

    qApp->setStyleSheet(styleSheet);
}

void MainWindow::setApplicationIcon()
{
    auto &settings = Settings::instance();

    QIcon icon;

    // ===== 外部アイコン =====
    // 外部アイコンを使用する場合
    if (settings.useExternalIcons()) {

        const QString baseName =
            Utility::applicationBaseName();


        // 検索するファイル名
        QStringList fileNames;

#ifdef Q_OS_WIN
        fileNames
            << baseName + ".ico"
            << baseName + ".png"
            << "icon.png"
            << "icon.ico";
#elif defined(Q_OS_MACOS)
        fileNames
            << baseName + ".icns"
            << baseName + ".png"
            << "icon.png"
            << "icon.icns";
#else
        fileNames
            << baseName + ".png"
            << "icon.png";
#endif
  
        const QStringList directories =
                Utility::applicationResourceDirectories();

        QStringList candidates;

        // ファイル名の優先順位を優先して検索
        for (const QString &fileName : fileNames) {
                for (const QString &directory : directories) {
                    candidates
                        << QDir(directory).filePath(fileName);
                }
        }

        // Qt resource (fallback)
        candidates << QStringLiteral(":icon.png");
        
        const QString iconPath =
            Utility::findFirstExistingFile(candidates);
            
        if (!iconPath.isEmpty()) {
            icon = QIcon(iconPath);
        }
       
    }
    else {
    // ===== 内蔵アイコン =====
        // 内蔵アイコンを固定で使用
        icon = Utility::loadBuiltInIcon(
            settings.theme()
        );
    }

    if (!icon.isNull()) {
        setWindowIcon(icon);
        qApp->setWindowIcon(icon);
    }
}

void MainWindow::showQuarterStartOverrideDialog()
{
    QuarterStartOverrideDialog dialog(this);
    dialog.exec();
}

void MainWindow::download() {	//「レコーディング」または「キャンセル」ボタンが押されると呼び出される
	if ( !recordingCore ) {	//レコーディング実行
		saveGui();
		GuiState gui = GuiState::fromMainWindow(*this);
		RuntimeConfig runtime;
		runtime.applySettings(Settings::instance());
		runtime.applyGui(gui);

		if ( messagewindow.text().length() > 0 )
			messagewindow.appendParagraph( "\n----------------------------------------" );
		ui->downloadButton->setEnabled( false );
		recordingCore = new RecordingCore( runtime );
		connect(recordingCore, &RecordingCore::messageGenerated,
		        &messagewindow, &MessageWindow::appendParagraph);

		connect(recordingCore, &RecordingCore::errorOccurred,
		        &messagewindow, &MessageWindow::appendParagraph);

		connect(recordingCore, &RecordingCore::finished,
		        this, &MainWindow::finished);
		        
		connect(ui->downloadButton, &QPushButton::clicked,
		        recordingCore, &RecordingCore::cancel);
		        
		recordingCore->start();
		ui->downloadButton->setText( QString::fromUtf8( "キャンセル" ) );
		ui->downloadButton->setEnabled( true );
	} else {	//キャンセル
//		recordingCore->cancel();	//wait中にSIGNALが発生するとデッドロックするためすべてdisconnect
//		finished();
	}
}

void MainWindow::toggled(bool checked)
{
    auto* button = qobject_cast<QToolButton*>(sender());
    if (!button)
        return;

    const QString obj = button->objectName();

    // ProgramDefinition を objectName から直接検索
    const Constants::ProgramDefinition* p = findEntryByObjectName(obj);
    if (!p)
        return;

    // Settings を更新
    Settings& s = Settings::instance();
    s.checked[p->keyChecked] = checked;

    // タイトルは Settings から取得（ここが最重要）
    QString baseLabel;
    if (p->hasLabel) {
        // ユーザーが変更したタイトル
        baseLabel = s.labels[p->keyLabel];
    } else {
        // English など固定タイトル
        baseLabel = p->labelDefault;
    }

    // UI 更新（✓ の付け外しだけ担当）
    updateButtonUI(button, checked, baseLabel);
}

const Constants::ProgramDefinition* MainWindow::findEntryByObjectName(const QString& obj) const
{
    // 引数を「配列の先頭ポインタ」と「個数」に変更する
    auto search = [&](const Constants::ProgramDefinition* list, int count) -> const Constants::ProgramDefinition* {
        for (int i = 0; i < count; ++i) {
            const auto& p = list[i];
            if (QString(p.objectName) == obj)
                return &p;
        }
        return nullptr;
    };

    // 呼び出し時に Constants から取得した個数を渡す
    if (auto* p = search(Constants::EnglishPrograms, Constants::getEnglishCount()))  return p;
    if (auto* p = search(Constants::OptionalPrograms, Constants::getOptionalCount())) return p;
    if (auto* p = search(Constants::SpecPrograms, Constants::getSpecCount()))     return p;
    
    // FeatureSettings も同様に関数化されている前提です
    if (auto* p = search(Constants::FeatureSettings, Constants::getFeatureCount()))  return p;
    
    return nullptr;
}

void MainWindow::finished() {
	if ( recordingCore ) {
		ui->downloadButton->setEnabled( false );
		if ( recordingCore->isRunning() ) {	//キャンセルでMainWindow::downloadから呼ばれた場合
			recordingCore->cancel();
			recordingCore->wait();
			messagewindow.appendParagraph( QString::fromUtf8( "レコーディングをキャンセルしました。" ) );
		}
		delete recordingCore;
		recordingCore = NULL;
		ui->downloadButton->setText( QString::fromUtf8( "レコーディング" ) );
		ui->downloadButton->setEnabled( true );
	}
}

void MainWindow::closeEvent2( ) {
	int res = QMessageBox::question(this, tr("設定削除"), tr("削除しますか？"));
	if (res == QMessageBox::Yes) {
		if ( recordingCore ) {
			messagewindow.appendParagraph( QString::fromUtf8( "レコーディングをキャンセル中..." ) );
			download();
		}
		if (!Settings::deleteSettingsFile()){
		        QMessageBox::warning(
		            this,
		            tr("エラー"),
		            tr("設定ファイル削除に失敗しました")
 	       		);
		}
		Utility::unLockFile();
		messagewindow.close();
		Settings::deleteSettingsFile();
		QCoreApplication::quit();
	}
}

/// Wine環境かどうかを判定
bool MainWindow::isWineEnvironment() {
    if (qEnvironmentVariableIsSet("WINEPREFIX")) {
        return true;
    }
#ifdef Q_OS_WIN
    QSettings reg("HKEY_CURRENT_USER\\Software\\Wine", QSettings::NativeFormat);
    if (!reg.allKeys().isEmpty()) {
        return true;
    }
#endif
    return false;
}

/// URLを開く。失敗したら警告ダイアログを表示する
void MainWindow::openUrlWithFallbackDialog(const QUrl &url, QWidget *parent = nullptr) {
    bool success = false;

#if defined(Q_OS_WIN)
    if (isWineEnvironment()) {
        // ホストLinux側のシェルを明示的に呼び出す
        QString cmd = QString("xdg-open \"%1\"").arg(url.toString());
        success = QProcess::startDetached("/bin/sh", QStringList() << "-c" << cmd);
    } else {
        success = QDesktopServices::openUrl(url);
    }
#elif defined(Q_OS_MACOS)
    success = QProcess::startDetached("open", QStringList() << url.toString());
    if (!success) {
        success = QDesktopServices::openUrl(url);
    }
#elif defined(Q_OS_LINUX)
    QString cmd = QString("xdg-open \"%1\"").arg(url.toString());
    success = QProcess::startDetached("/bin/sh", QStringList() << "-c" << cmd);
    if (!success) {
        success = QDesktopServices::openUrl(url);
    }
#else
    success = QDesktopServices::openUrl(url);
#endif
    QString fallbackMessage;
    if (!success) {
            if (url.isLocalFile()) {
                fallbackMessage = QObject::tr("フォルダまたはファイルを開くことができませんでした。\nパス: %1").arg(url.toLocalFile());
            } else {
                fallbackMessage = QObject::tr("ブラウザでURLを開くことができませんでした。\nURL: %1").arg(url.toString());
            }
        QMessageBox::warning(parent, QObject::tr("エラー"), fallbackMessage);
    }       
}

#include <QRegularExpression>

QString MainWindow::convertWinePathToUnix(const QString &winePath)
{
    // 判定：先頭が英字1文字 + ":/" で始まる（例: "Z:/", "D:/", ...）
    static QRegularExpression driveRegex("^[A-Z]:/", QRegularExpression::CaseInsensitiveOption);

    if (!driveRegex.match(winePath).hasMatch())
        return winePath;  // 通常の UNIX パスとみなしてそのまま返す

    QString localPath = winePath;

    // "X:/" → "/" に変換（例: "Z:/home/user" → "/home/user"）
    localPath.remove(0, 2);  // "X:" を削除
    if (!localPath.startsWith('/'))
        localPath.prepend('/');  // "home/user" → "/home/user"

    return localPath;
}

QString MainWindow::normalizePathForWine(const QString &originalPath) {
    if (originalPath.startsWith("Z:/", Qt::CaseInsensitive)) {
        QString path = originalPath.mid(2); // "Z:" を除去
        path.replace("\\", "/");            // バックスラッシュをスラッシュに
        return path;
    }
    return originalPath;
}

bool MainWindow::isWinePathAvailable()
{
    return !QStandardPaths::findExecutable("winepath").isEmpty();
}

QString MainWindow::wineToUnixPath(const QString &winePath)
{
    if (!isWinePathAvailable())
        return QFileInfo(winePath).absoluteFilePath();

    QProcess process;
    process.start("winepath", QStringList() << "-u" << winePath);
    if (!process.waitForFinished(1000))
        return winePath;

    QString result = QString::fromUtf8(process.readAllStandardOutput()).trimmed();
    return result.isEmpty() ? winePath : result;
}

QString MainWindow::unixToWinePath(const QString &unixPath)
{
    if (!isWinePathAvailable())
        return unixPath;

    QProcess process;
    process.start("winepath", QStringList() << "-w" << unixPath);
    if (!process.waitForFinished(1000))
        return unixPath;

    QString result = QString::fromUtf8(process.readAllStandardOutput()).trimmed();
    return result.isEmpty() ? unixPath : result;
}

QString MainWindow::fallbackWineToUnixPath(const QString &winePath)
{
    static QRegularExpression driveRegex("^[A-Z]:/", QRegularExpression::CaseInsensitiveOption);
    if (!driveRegex.match(winePath).hasMatch())
        return winePath;

    QString localPath = QFileInfo(winePath).absoluteFilePath();
    localPath.remove(0, 2);
    if (!localPath.startsWith('/'))
        localPath.prepend('/');
    return localPath;
}

bool MainWindow::isRunningUnderWine()
{
#ifdef Q_OS_WIN
    QProcess process;
    process.start("cmd", QStringList() << "/C" << "ver");
    process.waitForFinished();
    QString output = QString::fromLocal8Bit(process.readAllStandardOutput());
    return output.contains("Wine", Qt::CaseInsensitive);
#else
    return false;
#endif
}

bool MainWindow::isRunningOnWine()
{
#ifdef Q_OS_WIN
    QFile file("/proc/version");
    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QByteArray content = file.readAll();
        return content.contains("Wine");
    }
#endif
    return false;
}

QString MainWindow::safeWineToUnixPath(const QString &maybeWinePath)
{
    if (!isRunningUnderWine())
        return maybeWinePath;

    if (isWinePathAvailable())
        return wineToUnixPath(maybeWinePath);

    return fallbackWineToUnixPath(maybeWinePath);
}

QString MainWindow::getPortableFolderDialog(QWidget *parent, const QString &title, const QString &initialDir)
{
    QFileDialog dialog(parent, title, initialDir);
    dialog.setFileMode(QFileDialog::Directory);
    dialog.setOption(QFileDialog::ShowDirsOnly, true);
    dialog.setOption(QFileDialog::DontUseNativeDialog, true); // ★重要
    if (dialog.exec() == QDialog::Accepted) {
        return dialog.selectedFiles().first();
    } else {
        QMessageBox::information(parent, QObject::tr("キャンセル"),
                                 QObject::tr("フォルダが選択されませんでした。"));
        return QString();
    }
}

QString MainWindow::getCompatibleFolderDialog(QWidget *parent, const QString &title, const QString &initialDir)
{
    QFileDialog dialog(parent, title, initialDir);
    dialog.setFileMode(QFileDialog::Directory);
    dialog.setOption(QFileDialog::ShowDirsOnly, true);

    if (isRunningOnWine()) {
        // Wine環境下では非ネイティブダイアログを強制使用
        dialog.setOption(QFileDialog::DontUseNativeDialog, true);
    }

    if (dialog.exec() == QDialog::Accepted) {
        return dialog.selectedFiles().first();
    } else {
        QMessageBox::information(parent, QObject::tr("キャンセル"),
                                 QObject::tr("フォルダが選択されませんでした。"));
        return QString();
    }
}

QString MainWindow::convertWinePathToUnixAuto(const QString &winePath)
{
    // まず Windows パス形式かどうかを正規表現で確認
    QRegularExpression regex("^([A-Z]):/(.+)", QRegularExpression::CaseInsensitiveOption);
    QRegularExpressionMatch match = regex.match(winePath);
    if (!match.hasMatch())
        return winePath; // すでに Unix 形式と思われる

    // winepath を試す
    QProcess proc;
    proc.start("winepath", QStringList() << "-u" << winePath);
    if (proc.waitForFinished(1000)) {
        QString output = QString::fromUtf8(proc.readAllStandardOutput()).trimmed();
        if (!output.isEmpty() && QFileInfo::exists(output)) {
            return output;
        }
    }

    // winepath が使えなかった場合、フォールバック手動変換（Z: → /、それ以外 → /mnt/x/...）
    QString driveLetter = match.captured(1).toUpper();
    QString subPath = match.captured(2);

    if (driveLetter == "Z") {
        return "/" + subPath;
    } else {
        return QString("/mnt/%1/%2").arg(driveLetter.toLower(), subPath);
    }
}

bool MainWindow::guiFlagValue(const QString& key) const
{
//    if (key == Constants::KEY_LAST_WEEK)   return ui->checkBox_next_week2->isChecked();
//   if (key == Constants::KEY_PROGRAM_LIST)return programList_all;

    if (key == Constants::KEY_LAST_WEEK)   return last_week2;
    if (key == Constants::KEY_NOGUI)       return false; // GUIでは常にfalse

    return false;
}

void MainWindow::setupLatestVersionLabel()
{
    m_latestVersionLabel = new QLabel(this);

    m_latestVersionLabel->setAlignment(
        Qt::AlignLeft | Qt::AlignVCenter
    );

    m_latestVersionLabel->setTextFormat(Qt::RichText);

    // リンクのマウス操作を有効化
    m_latestVersionLabel->setTextInteractionFlags(
        Qt::TextBrowserInteraction
    );

    // クリック時に外部ブラウザで開く
    m_latestVersionLabel->setOpenExternalLinks(true);
    
    m_latestVersionLabel->setStyleSheet(
        "QLabel {"
//        "    font-family: Meiryo, serif;"
        "    color: white;"
        "    font-weight: bold;"
//        "    font-size: 9pt;"
        "    padding-left: 5px;"
        "}"
    );

    m_latestVersionLabel->clear();

    // 左側に配置し、残りの幅を使用
    statusBar()->addWidget(m_latestVersionLabel, 1);
}

void MainWindow::showLatestVersion(
    const QString& latestVersion)
{
    auto &settings = Settings::instance();
    if (latestVersion.isEmpty()) {
        m_latestVersionLabel->clear();
        m_updateAction->setVisible(false);
        return;
    }

//    QString latestVersionFormatted = latestVersion.left(4) + "/" + latestVersion.mid(4, 2) + "/" + latestVersion.mid(6, 2);
     QString latestVersionFormatted = latestVersion;
    const QString currentVersion = Constants::AppVersion;
    int r = compareVersions( currentVersion, latestVersionFormatted );
    
    if ( r >= 0) {
        m_latestVersionLabel->clear();
        m_updateAction->setVisible(false);
        settings.setLatestVersion(QString());
        return;
    }
    
    if ( r < 0 ){
		this->setWindowTitle( this->windowTitle() + QString("  upgrade!" ) );
		settings.setLatestVersion(latestVersionFormatted);
    }

    // 新しいバージョンがある場合だけ表示

    // StatusBarの表示
    m_latestVersionLabel->setText(
        QStringLiteral("最新バージョン: %1")
            .arg(latestVersionFormatted)
    );

    // Updateメニューを表示
    m_updateAction->setVisible(true);

    m_updateAction->setToolTip(
        QStringLiteral("最新バージョン %1 が公開されています")
            .arg(latestVersionFormatted)
    );
}

void MainWindow::setupUpdateMenu()
{
    m_updateAction = new QAction(
        QStringLiteral("最新版入手"), this
    );

    m_updateAction->setToolTip(
        QStringLiteral("新しいバージョンが公開されています")
    );

    m_updateAction->setMenuRole(QAction::NoRole);

    m_updateAction->setFont(
        QFont(QString(), -1, QFont::Bold)
    );

    menuBar()->addAction(m_updateAction);
    m_updateAction->setVisible(false);
    connect(
        m_updateAction,
        &QAction::triggered,
        this,
        []() {
            QDesktopServices::openUrl(
                QUrl(
                    "https://csreviser.github.io/"
                    "CaptureStream2/#実行ファイル-1"
                )
            );
        }
    );
}


/*   
void MainWindow::setupUpdateMenu()
{
	customizeMenu = menuBar()->addMenu( QString::fromUtf8( "最新版入手" ) );
	m_updateAction = new QAction( QString::fromUtf8( "ホームページ表示..." ), this );
	connect( m_updateAction, SIGNAL( triggered() ), this, SLOT( homepageOpen() ) );
	customizeMenu->addAction( m_updateAction );
    m_updateAction->setVisible(false);
    

    m_updateMenu = new QMenu(
        QStringLiteral("最新版入手"), this
    );

    QAction* releaseAction =
        m_updateMenu->addAction(
            QStringLiteral("Open Release Page")
        );

    releaseAction->setMenuRole(QAction::NoRole);

    menuBar()->addMenu(m_updateMenu);

    // 初期状態では非表示
    m_updateMenu->menuAction()->setVisible(false);

    connect(
        releaseAction,
        &QAction::triggered,
        this,
        []() {
            QDesktopServices::openUrl(
                QUrl(
                    QStringLiteral(
                    "https://csreviser.github.io/"
                    "CaptureStream2/#実行ファイル-1"
                    )
                )
            );
        }
    );
   
}
*/ 
int MainWindow::compareVersions(
    const QString& version1,
    const QString& version2)
{
    auto normalize = [](QString version) {

        version.remove(
            QRegularExpression("^[vV]")
        );

        version.replace('/', '.');
        version.replace('-', '.');

        return version;
    };

    const QVersionNumber v1 =
        QVersionNumber::fromString(normalize(version1));

    const QVersionNumber v2 =
        QVersionNumber::fromString(normalize(version2));

    if (v1.isNull() || v2.isNull()) {
        qWarning() << "Invalid version:"
                   << version1 << version2;
        return 0;
    }

    return QVersionNumber::compare(v1, v2);
}

void MainWindow::setupRecordingPeriodComboBox()
{
    Settings& settings = Settings::instance();

    // =====================================
    // 期間選択
    // =====================================
    ui->comboBox_recordingPeriod->clear();

    ui->comboBox_recordingPeriod->addItem(
        "直近Ｎ回分",
        static_cast<int>(RecordingPeriod::LatestCount)
    );

    ui->comboBox_recordingPeriod->addItem(
        "直近１週間",
        static_cast<int>(RecordingPeriod::Last7Days)
    );

    ui->comboBox_recordingPeriod->addItem(
        "１～２週間前 ［前週］",
        static_cast<int>(RecordingPeriod::Days7To14)
    );

    ui->comboBox_recordingPeriod->addItem(
        "２～３週間前",
        static_cast<int>(RecordingPeriod::Days14To21)
    );

    ui->comboBox_recordingPeriod->addItem(
        "３～４週間前",
        static_cast<int>(RecordingPeriod::Days21To28)
    );

    ui->comboBox_recordingPeriod->addItem(
        "全期間",
        static_cast<int>(RecordingPeriod::All)
    );

    // =====================================
    // 回数選択
    // =====================================
    ui->comboBox_recordingCount->clear();

    for (int i = RecordingPeriodConfig::MIN_COUNT;
         i <= RecordingPeriodConfig::MAX_COUNT;
         ++i) {

        ui->comboBox_recordingCount->addItem(
            QString("%1回").arg(Utility::toFullWidthDigits(i)),
            i
        );
    }

    // =====================================
    // Settingsから保存済み設定を読み込む
    // =====================================

    const RecordingPeriod period =
        settings.getRecordingPeriod();

    const int count =
        settings.getRecordingCount();

    // 期間を反映
    int periodIndex =
        ui->comboBox_recordingPeriod->findData(
            static_cast<int>(period)
        );

    if (periodIndex < 0) {
        periodIndex =
            ui->comboBox_recordingPeriod->findData(
                static_cast<int>(
                    RecordingPeriodConfig::DEFAULT_PERIOD
                )
            );
    }

    ui->comboBox_recordingPeriod->setCurrentIndex(
        periodIndex
    );

    // 回数を反映
    int countIndex =
        ui->comboBox_recordingCount->findData(count);

    if (countIndex < 0) {
        countIndex =
            ui->comboBox_recordingCount->findData(
                RecordingPeriodConfig::DEFAULT_COUNT
            );
    }

    ui->comboBox_recordingCount->setCurrentIndex(
        countIndex
    );

    // =====================================
    // 回数選択の有効・無効
    // =====================================

    ui->comboBox_recordingCount->setEnabled(
        period == RecordingPeriod::LatestCount
    );

    // =====================================
    // 期間変更時
    // =====================================

    connect(
        ui->comboBox_recordingPeriod,
        &QComboBox::currentIndexChanged,
        this,
        [this](int index) {

            if (index < 0)
                return;

            Settings& settings = Settings::instance();

            const auto period =
                static_cast<RecordingPeriod>(
                    ui->comboBox_recordingPeriod
                        ->itemData(index).toInt()
                );
	 if ( period == RecordingPeriod::Days7To14 ) last_week2 = true;
            // Settingsを更新
            settings.setRecordingPeriod(period);

            // INIファイルに保存
            settings.save();

            // 回数選択の有効・無効を更新
            ui->comboBox_recordingCount->setEnabled(
                period == RecordingPeriod::LatestCount
            );
        }
    );

    // =====================================
    // 回数変更時
    // =====================================

connect(
    ui->comboBox_recordingCount,
    &QComboBox::currentIndexChanged,
    this,
    [this](int index) {

        if (index < 0)
            return;

        Settings& settings = Settings::instance();

        const int count =
            ui->comboBox_recordingCount
                ->itemData(index).toInt();

        settings.setRecordingCount(count);
        settings.save();
    }
);
}
