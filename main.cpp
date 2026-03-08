#include <QApplication>
#include <QDBusArgument>
#include <QDBusConnection>
#include <QDBusMessage>
#include <QDBusMetaType>
#include <QDBusPendingCallWatcher>
#include <QMessageBox>
#include <QString>
#include <QProcess>

struct Color {
    quint32 color;
};

QDBusArgument &operator<<(QDBusArgument &arg, const Color &c) {
    arg.beginStructure();
    arg << c.color;
    arg.endStructure();
    return arg;
}

const QDBusArgument &operator>>(const QDBusArgument &arg, Color &c) {
    arg.beginStructure();
    arg >> c.color;
    arg.endStructure();
    return arg;
}

Q_DECLARE_METATYPE(Color)

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    qDBusRegisterMetaType<Color>();

    QDBusMessage msg = QDBusMessage::createMethodCall("org.kde.KWin", "/ColorPicker", "org.kde.kwin.ColorPicker", "pick");

    QDBusPendingCall asyncCall = QDBusConnection::sessionBus().asyncCall(msg);
    QDBusPendingCallWatcher *watcher = new QDBusPendingCallWatcher(asyncCall, &app);

    QObject::connect(watcher, &QDBusPendingCallWatcher::finished, [&](QDBusPendingCallWatcher *w) {
        QDBusMessage reply = w -> reply();

        if (reply.type() == QDBusMessage::ErrorMessage) {
            QMessageBox::warning(nullptr, "Error", reply.errorMessage());
        } else {
            QVariant arg = reply.arguments().first();
            Color cs = qdbus_cast<Color>(arg);
            QString color = QString("#%1").arg(cs.color & 0xFFFFFF, 6, 16, QChar('0')).toUpper();
            QProcess::startDetached("wl-copy", {color});
            QMessageBox::information(nullptr, "Copied to Clipboard", color + " has been copied to your clipboard.");
        }

        w -> deleteLater();
    });

    return app.exec();
}
