#include <QDebug>
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlError>
#include <QQuickWindow>
#include <QString>
#include <QTimer>

int main(int argc, char* argv[])
{
    QGuiApplication application(argc, argv);
    QQmlApplicationEngine engine;
    bool qmlWarning = false;
    QObject::connect(&engine, &QQmlApplicationEngine::warnings, &application, [&qmlWarning](const auto&) {
        qmlWarning = true;
    });
    engine.loadFromModule("ImportStdProbe", "Main");
    if (engine.rootObjects().isEmpty()) return 1;

    auto* window = qobject_cast<QQuickWindow*>(engine.rootObjects().constFirst());
    if (!window) return 2;

    const bool smoke = application.arguments().contains(QStringLiteral("--smoke"));
    QTimer::singleShot(0, &application, [&application, &qmlWarning, window, smoke] {
        auto* label = window->findChild<QObject*>(QStringLiteral("medianLabel"));
        const auto expected = QStringLiteral("Median: 3");
        if (qmlWarning || !window->isVisible() || !label || label->property("text").toString() != expected) {
            qCritical() << "QT_IMPORT_STD_FAIL";
            application.exit(3);
            return;
        }

        qInfo().noquote() << "QT_IMPORT_STD_PASS:" << expected;
        if (smoke) application.quit();
    });
    return application.exec();
}
