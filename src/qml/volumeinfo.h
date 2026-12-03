/*
 *  SPDX-FileCopyrightText: 2026 Nicolas Fella <nicolas.fella@gmx.de>
 *
 *  SPDX-License-Identifier: LGPL-2.1-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL
 */

#pragma once

#include <QObject>
#include <qqmlregistration.h>

class VolumeInfo : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

    Q_PROPERTY(qint64 normalVolume READ normalVolume CONSTANT FINAL)
    Q_PROPERTY(qint64 minimumVolume READ minimumVolume CONSTANT FINAL)
    Q_PROPERTY(qint64 maximumVolume READ maximumVolume CONSTANT FINAL)

public:
    qint64 normalVolume() const;
    qint64 minimumVolume() const;
    qint64 maximumVolume() const;
};
