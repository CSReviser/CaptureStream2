## 語学講座CS2    
## [NHKゴガク](https://www.nhk.jp/g/gogaku/) 　
* **[「NHKゴガク 語学講座アプリ」サービス終了](https://www.nhk.jp/g/gogaku/blog/1sxdndppr/)**
* **[「NHKゴガク 語学講座アプリ」から「NHK ONE らじる★らじる」への移行をお願いいたします](https://www.nhk.jp/g/gogaku/blog/kyfxn4qe4f_p/)**
* **[【NHK語学】【動画で解説】「らじる★らじる」をぜひお使いください！](https://www.nhk.jp/g/gogaku/blog/8pkkz1xbx0d/)**


## [ブログ (お知らせ、他)](https://csreviser.github.io/CS2-blog/)  [［X：旧twitter］](https://twitter.com/CSReviser) 
## [［類似アプリ］](./application)                                

#### 語学講座CS2は、NHKラジオ語学講座の「らじる★らじる」（聴き逃し）ストリーミング配信を自動録音するためのデスクトップアプリです。録音した語学講座のファイルは、著作権法で認められた範囲内でご利用ください。                
* **2026年度最新版は2026/10/06版です。開発環境はQt6.12.0を使っています。[QtとOSの対応はこちらで確認できます。](./Qt_vs_OS)**
* **2027年度に向けた情報収集や対応する課題等については[既知課題](./#既知課題-1)に記載していきます。**
* **類似アプリと混同など語学講座CS2に関するAI誤情報事例を[FAQのページ](./FAQ#ai誤情報事例)にまとめました。**     
  
***

## ＜目次＞
1. ### **[ドキュメント](./#ドキュメント-1)**
1. ### **[実行ファイル](./#実行ファイル-1)**
1. ### **[開発テスト版](./#開発テスト版-1)**
1. ### [イメージ](./#語学講座cs2-イメージ)
1. ### [既知課題](./#既知課題-1)

***

### ＜ドキュメント＞
* **[なぜ録音が必要か？](./why_need_recording)**
* **[参考データ／参考情報](./data_information)**
* **[初めての方へ](./introduction)**
* **[語学講座CSとの主な違い](./CS_vs_CS2)** 
* **[制限事項](./limitations)** 
* **[必要要件](./requirements)** 
* **[対応OS(QtとOSの対応)](./Qt_vs_OS)**     
* **[ストリーミング公開期間](./Streaming_period)**
* **[対象講座と番組ID一覧](./courses_name)** 
* **[インストール手順](./install)** 
* **[MacOS版について](./macos)** 
* **[アップデート（更新）](./update)**
* **[各種設定手順](./settings)**
* **[Tips(応用・活用例)](./tips)**
* **[FAQ（よくある質問）](./FAQ)**
* **[トラブルシューティング](./troubleshooting)** 
* **[ffmpeg最新版入手サイト](./FFMPEG)**
* **[類似アプリ](./application)**     
* **[関連ツール](./tools)**       
* **[NHK高校講座(英語科)](./school)**     
* **[リンク](./link)**
* **[書籍（参考書籍）](./books)**
* **[英語多聴・多読関連リンク（参考情報）](./extensive_reading)**

#### ［　[ＴＯＰ](./)　**｜**　[目次](./#目次)　] 

***
### ＜実行ファイル＞
**このサイトで提供している実行ファイルにはデジタル署名がないため、OSによって警告が表示される場合があります。悪意のあるコードは含まれておりませんが、不安のある方は使用をお控えください。なお、ソースコードを公開していますので、ご自身で実行ファイルをビルドすることも可能です。ただし、ビルドした場合でもセキュリティ警告が完全に回避される保証はありません。[インストール手順はこちらから使用するOSに合った手順をお選びください。](./install)**      


### [2026/10/06版リリースノート（ブログ）](https://csreviser.github.io/CS2-blog/2026/10/06/)
### MacOS用 
* ### **[CaptureStream2-MacOS-AppleSilicon-20261006.dmg](https://github.com/CSReviser/CaptureStream2/releases/download/20261006/CaptureStream2-MacOS-AppleSilicon-20261006.dmg)**
* ### **[CaptureStream2-MacOS-Universal-20261006.dmg](https://github.com/CSReviser/CaptureStream2/releases/download/20261006/CaptureStream2-MacOS-Universal-20261006.dmg)**
> ⚠️ [【MacOSユーザの方へ】](./macos)、[FAQ](./FAQ#macos)および[【必要要件】](./requirements)をご確認頂き、リスクをご理解の上で自己解決できる方、動作確認にご協力頂ける方はご利用ください。         
> Macユーザー間の情報交換の場として[こちらに【macOS関係の情報交換】](https://github.com/CSReviser/CaptureStream2/discussions/24)を作成しました。         
> Apple Silicon Macをご使用の方はAppleSilicon版をintel Macの方はUniversal版をご使用下さい。     


### Windows用
* ### **[CaptureStream2-Windows-20261006.zip 【64bit版】](https://github.com/CSReviser/CaptureStream2/releases/download/20261006/CaptureStream2-Windows-20261006.zip)**
> ⚠️ ご注意：本ソフトウェアはデジタル署名されていないため、Windows 11の「スマート アプリ コントロール（Smart App Control）」が有効な環境では実行できない場合があります。  
> Smart App Controlが有効なPCでは、署名付きのアプリケーションのみが許可されます。詳細はMicrosoftの公式ドキュメントをご参照ください。             


### Linux用（参考公開）
* ### **[CaptureStream2-AppImage-x64-20261006.zip](https://github.com/CSReviser/CaptureStream2/releases/download/20261006/CaptureStream2-AppImage-x64-20261006.zip)**
* ### **[CaptureStream2-AppImage-arm64-20261006.zip](https://github.com/CSReviser/CaptureStream2/releases/download/20261006/CaptureStream2-AppImage-arm64-20261006.zip)**
  ##### ※このサイトで提供している実行ファイルが動作しないときはご自身でビルドをお試しください。Ubuntuでのビルド手順は[こちら](./install_linux)を参考にしてください。
  ##### **※ Appimage版はfuseなど追加モジュールのinstallが必要な場合があります。**
  ##### **※ Linux OSにWINEをinstallしてWindows版を使うという方法もあります。**

### Ubuntu用（参考公開）
* ### **[CaptureStream2-Ubuntu-20261006.zip](https://github.com/CSReviser/CaptureStream2/releases/download/20261006/CaptureStream2-ubuntu-20261006.zip)**
  ##### ※このサイトで提供している実行ファイルが動作しないときはご自身でビルドをお試しください。Ubuntuでのビルド手順は[こちら](./install_linux)を参考にしてください。


### ※バグ報告などは[こちら](https://github.com/CSReviser/CaptureStream2/discussions/36)に投稿してください。
#### 　　　　　　

#### ［　[ＴＯＰ](./)　**｜**　[目次](./#目次)　] 
***
### ＜style sheet＞
* **[stylesheet変更例(講座ボタン色変更)](./stylesheet)**


### Mac用
* ### **[stylesheet-mac.zip](https://github.com/CSReviser/cs2-builder/releases/download/20260406/stylesheet-mac.zip)**


### Windows用
* ### **[stylesheet-win.zip](https://github.com/CSReviser/CaptureStream2/releases/download/20250608/stylesheet-win.zip)**


### Linux / Ubuntu用
* ### **[stylesheet-ubu.zip](https://github.com/CSReviser/CaptureStream2/releases/download/20250608/stylesheet-ubu.zip)**


### ＜アイコン＞
* **[アイコン例(OS別に設定必要)](./icons)**

### 全ＯＳ用
  * ### **[icons.zip](https://github.com/CSReviser/cs2-builder/releases/download/20261118/icons.zip)**



#### ［　[ＴＯＰ](./)　**｜**　[目次](./#目次)　] 

***
### ＜開発テスト版＞
* **[2026/12/27テスト版(回数指定機能追加他、2027年度準備)](./test_release)**
### ※バグ報告などは[こちら](https://github.com/CSReviser/CaptureStream2/discussions/35)に投稿してください。
#### 　　　　　　

#### ［　[ＴＯＰ](./)　**｜**　[目次](./#目次)　] 

***
### ＜語学講座CS2 イメージ＞
#### ［macOS版］
<img src="https://github.com/user-attachments/assets/890fab4f-7f26-4d96-95c1-ff547e3a90e3" width="350"> 

#### ［Windows版］
<img src="https://github.com/user-attachments/assets/09853647-953d-4a62-a3b2-18838afb51ad" width="350"> 

#### ［Ubuntu版］
<img src="https://github.com/user-attachments/assets/c6497566-8d98-401f-894a-47bbafc17703" width="350"> 


#### ［　[ＴＯＰ](./)　**｜**　[目次](./#目次)　] 

***
### ＜既知課題＞         
**※ 2026/12/25現在、確認している不具合はありません。2026年度最新版は、2026/10/06版です。**

### 2027年度版リリース時適用予定：
  * **[前週］機能削除**
  * **録音対象期間指定機能追加**
    * **最新N回指定**
    * **週単位期間指定**
* **外観設定機能追加**
* **アイコンを変更する機能追加**
* **macOS版：**
    * **AppleSilicon版を無印macOS版に変更**
    * **xcode-27移行(採用)**
    * **stylesheet検索フォルダ変更**
    * **ffmpeg検索フォルダ優先順位変更**
    * **標準/ポータブルモード両対応**
    * **別設定を複数持てるようにする変更**


### 2027年度語学講座関連情報：
* **[NHK ONE for School全面リニューアル](https://edu.web.nhk/school/info/14908.html)**
* **[「NHKゴガク 語学講座アプリ」サービス終了](https://www.nhk.jp/g/gogaku/blog/1sxdndppr/)**
* **[「NHKゴガク 語学講座アプリ」から「NHK ONE らじる★らじる」への移行をお願いいたします](https://www.nhk.jp/g/gogaku/blog/kyfxn4qe4f_p/)**
* **[語学番組の配信期間延長とNHKゴガクアプリの終了のおしらせ](https://www.nhk.or.jp/radio/magazine/article/radiru-info/inf20261223.html)**

    
### 2026年12月30日：
* **[深く知りたい!英語でニュースを読み解くと](https://www.nhk.jp/p/rs/5LVVPXXKVK/)**

### 2027年01月14日：
* **[Qt6.12.2リリース予定](https://wiki.qt.io/Qt_6.12_Release)**

### 2027年01月15日：
* **[NHKゴガクアプリ アプリストアでのダウンロード終了](https://www.nhk.jp/g/gogaku/blog/1sxdndppr/)**

### 2027年02月上旬〜中旬：
* **2027年度語学講座情報収集**

### 2027年03月04日：
* **[Qt6.12.3リリース予定](https://wiki.qt.io/Qt_6.12_Release)**

### 2026年03月17日：
* **[Qt6.13リリース予定](https://wiki.qt.io/Qt_6.13_Release)**

### 2027年03月末〜04月頭頃：
* **[NHK ONE for School全面リニューアル](https://edu.web.nhk/school/info/14908.html)**

### 2026年03月29日：
* **2027年度 NHK語学講座放送開始**

### 2026年04月01日：
* **[「NHKゴガク 語学講座アプリ」サービス終了](https://www.nhk.jp/g/gogaku/blog/1sxdndppr/)**
* **[「NHKゴガク 語学講座アプリ」から「NHK ONE らじる★らじる」への移行をお願いいたします](https://www.nhk.jp/g/gogaku/blog/kyfxn4qe4f_p/)**


### 2027年04月上旬：
* **2027年度版リリース**
* **macOS27正式対応**

### 2027年04〜05月頃：
* **ubuntu22.04LTSサポート終了**

### 2027年10月12日：
* **[Windows10個人向けESU終了](https://www.microsoft.com/ja-jp/windows/extended-security-updates)**

### 2028年10月：
* **Windows10のESU（拡張セキュリティ更新）終了**


### 日程未定：
* **全OS共通**
  * **ffmpeg Ver9.1への対応**
  * **qmake/proファイル終了**
  * **開発環境Mac試行**
  * **ffmpeg同梱中止検討**
  * **GitHub actionsでのテスト環境構築**
  * **バイナリ作成終了**
* **macOS関係**
  * **NFD/NFC文字コード問題対応検討**
  * **Homebrew tap試行中**
  * **Intelサポート終了(Apple)対応**
* **Windows関係**
  * **32bit版(Windows版)終了検討**
  * **style sheet見直・修正**
* **Linux関係**
  * **install手順(Appimage版)作成**
  * **WINEを使うinstall手順作成**
  * **docker image作成検討**
  * **Wayland環境対応検討**
  * **日本語入力(番組名での任意番組設定)**
  * **systemd利用自動実行手順作成**
* **ubuntu関係**
  * **Ubuntu24.04LTS移行**
  * **Ubuntu26.04LTS環境構築**
* **ドキュメント整備関係**
  * **Tipsページ充実**
  * **2026年度対応見直・修正**
  * **FAQページの充実、修正**
  * **エラーメッセージ一覧作成**

#### ［　[ＴＯＰ](./)　**｜**　[目次](./#目次)　] 

***
**※ 録音した語学講座のファイルは著作権法で許されている範囲内でご利用ください。**                 

***

#### ［　[ＴＯＰ](./)　**｜**　[目次](./#目次)　] 

***

 <link rel="shortcut icon" type="image/x-icon" href="https://avatars.githubusercontent.com/u/46049273?v=4">
 <link rel="shortcut icon" type="image/x-icon" href="https://raw.githubusercontent.com/CSReviser/CaptureStream2/master/icon.ico">
 <meta name="twitter:image:src" content="https://avatars.githubusercontent.com/u/46049273?v=4">
