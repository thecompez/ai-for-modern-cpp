#pragma once

#include <QObject>
#include <QtQml/qqmlregistration.h>

/** Exposes the qualification core's result to QML. */
class ResultBridge : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    Q_PROPERTY(int value READ value CONSTANT)

public:
    using QObject::QObject;

    /** Returns the median computed by the named C++ module. */
    [[nodiscard]] int value() const;
};
