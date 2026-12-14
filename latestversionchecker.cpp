#include "latestversionchecker.h"
#include "networkclient.h"

#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonParseError>
#include <QUrl>
#include <QDebug>

namespace {

const QUrl LatestReleaseUrl(
    "https://api.github.com/repos/"
    "CSReviser/CaptureStream2/releases/latest"
);

} // namespace

LatestVersionChecker::LatestVersionChecker(
    NetworkClient& client,
    QObject* parent)
    : QObject(parent)
    , m_client(client)
{
    m_timeoutTimer.setSingleShot(true);
    m_retryTimer.setSingleShot(true);

    connect(
        &m_timeoutTimer,
        &QTimer::timeout,
        this,
        [this]() {

            if (m_reply) {
                qWarning() << "GitHub request timeout";

                m_reply->abort();
            }
        }
    );

    connect(
        &m_retryTimer,
        &QTimer::timeout,
        this,
        &LatestVersionChecker::startRequest
    );
}

// ============================================================
// Public
// ============================================================

void LatestVersionChecker::request()
{
    if (m_status == Status::Checking) {
        return;
    }

    m_attempt = 0;
    m_errorString.clear();

    setStatus(Status::Checking);

    startRequest();
}

QString LatestVersionChecker::latestVersion() const
{
    return m_latestVersion;
}

QString LatestVersionChecker::latestVersionFormatted() const
{
    return m_latestVersion.left(4) + "/" + m_latestVersion.mid(4, 2) + "/" + m_latestVersion.mid(6, 2);

}

LatestVersionChecker::Status
LatestVersionChecker::status() const
{
    return m_status;
}

QString LatestVersionChecker::errorString() const
{
    return m_errorString;
}

// ============================================================
// Request
// ============================================================

void LatestVersionChecker::startRequest()
{
    ++m_attempt;

    QNetworkRequest request(LatestReleaseUrl);

    request.setHeader(
        QNetworkRequest::UserAgentHeader,
        "CaptureStream2"
    );

    request.setRawHeader(
        "Accept",
        "application/vnd.github+json"
    );

    request.setTransferTimeout(TimeoutMs);

    qDebug() << "GitHub release request:"
             << "Attempt" << m_attempt
             << "/" << MaxRetry;

    m_reply = m_client.get(request);

    connect(
        m_reply,
        &QNetworkReply::finished,
        this,
        &LatestVersionChecker::handleFinished
    );

    m_timeoutTimer.start(TimeoutMs);
}

// ============================================================
// Response
// ============================================================

void LatestVersionChecker::handleFinished()
{
    m_timeoutTimer.stop();

    if (!m_reply) {
        return;
    }

    QNetworkReply* reply = m_reply.data();
    m_reply = nullptr;

    const QByteArray response = reply->readAll();

    const int httpStatus =
        reply->attribute(
            QNetworkRequest::HttpStatusCodeAttribute
        ).toInt();

    const QNetworkReply::NetworkError networkError =
        reply->error();

    const QString networkErrorString =
        reply->errorString();

    reply->deleteLater();

    qDebug() << "GitHub HTTP status:" << httpStatus;
    qDebug() << "GitHub response size:" << response.size();

    if (networkError != QNetworkReply::NoError ||
        httpStatus != 200) {

        QString error = networkErrorString;

        if (error.isEmpty()) {
            error = QStringLiteral("HTTP error: %1")
                        .arg(httpStatus);
        }

        retryOrFail(error, httpStatus);
        return;
    }

    QString parseError;

    const QString version =
        parseLatestVersion(response, &parseError);

    if (version.isEmpty()) {
        retryOrFail(parseError, httpStatus);
        return;
    }

    const bool changed = (m_latestVersion != version);

    m_latestVersion = version;
    m_errorString.clear();

    qDebug() << "Latest version:" << m_latestVersion;

    setStatus(Status::Success);

    if (changed) {
        emit versionChanged(m_latestVersion);
    }

    emit finished(true);
}

// ============================================================
// Retry
// ============================================================

void LatestVersionChecker::retryOrFail(
    const QString& error,
    int httpStatus)
{
    m_errorString = error;

    qWarning() << "GitHub request failed:"
               << error
               << "HTTP:" << httpStatus;

    // 4xx（429を除く）は基本的に再試行しない
    const bool retryable =
        httpStatus == 0 ||
        httpStatus == 429 ||
        httpStatus >= 500 ||
        httpStatus == 200;

    if (retryable && m_attempt < MaxRetry) {

        const int delay =
            qMin(1000 * (1 << (m_attempt - 1)), 5000);

        qDebug() << "Retry after:" << delay << "ms";

        m_retryTimer.start(delay);
        return;
    }

    setStatus(Status::Failed);

    emit finished(false);
}

// ============================================================
// JSON
// ============================================================

QString LatestVersionChecker::parseLatestVersion(
    const QByteArray& json,
    QString* error) const
{
    QJsonParseError parseError;

    const QJsonDocument doc =
        QJsonDocument::fromJson(json, &parseError);

    if (parseError.error != QJsonParseError::NoError) {

        if (error) {
            *error = parseError.errorString();
        }

        return QString();
    }

    if (!doc.isObject()) {

        if (error) {
            *error = QStringLiteral(
                "GitHub response is not a JSON object");
        }

        return QString();
    }

    const QJsonObject obj = doc.object();

    const QString version =
        obj.value("tag_name").toString().trimmed();

    if (version.isEmpty()) {

        if (error) {
            *error = QStringLiteral(
                "tag_name is missing");
        }

        return QString();
    }

    return version;
}

// ============================================================
// Status
// ============================================================

void LatestVersionChecker::setStatus(Status status)
{
    if (m_status == status) {
        return;
    }

    m_status = status;

    emit statusChanged(m_status);
}
