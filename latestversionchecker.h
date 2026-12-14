#ifndef LATESTVERSIONCHECKER_H
#define LATESTVERSIONCHECKER_H

#include <QObject>
#include <QPointer>
#include <QTimer>
#include <QString>

class NetworkClient;
class QNetworkReply;

class LatestVersionChecker : public QObject
{
    Q_OBJECT

public:
    enum class Status
    {
        NotChecked,
        Checking,
        Success,
        Failed
    };
    Q_ENUM(Status)

    explicit LatestVersionChecker(
        NetworkClient& client,
        QObject* parent = nullptr);

    // 最新バージョン取得開始
    void request();

    // 取得結果
    QString latestVersion() const;
    QString latestVersionFormatted() const;
    
    // 取得状態
    Status status() const;

    // 最後のエラー
    QString errorString() const;
    
signals:
    void statusChanged(Status status);

    void versionChanged(const QString& version);

    void finished(bool success);

private:
    void startRequest();
    void handleFinished();

    void setStatus(Status status);
    void retryOrFail(const QString& error, int httpStatus = 0);

    QString parseLatestVersion(
        const QByteArray& json,
        QString* error = nullptr) const;

private:
    NetworkClient& m_client;

    QPointer<QNetworkReply> m_reply;

    QTimer m_timeoutTimer;
    QTimer m_retryTimer;

    QString m_latestVersion;
    QString m_errorString;

    Status m_status = Status::NotChecked;

    int m_attempt = 0;

    static constexpr int MaxRetry = 3;
    static constexpr int TimeoutMs = 10000;
};

#endif // LATESTVERSIONCHECKER_H
