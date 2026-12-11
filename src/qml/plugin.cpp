/*
    SPDX-FileCopyrightText: 2014-2015 Harald Sitter <sitter@kde.org>
    SPDX-FileCopyrightText: 2022 ivan (@ratijas) tkachenko <me@ratijas.tk>

    SPDX-License-Identifier: LGPL-2.1-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL
*/

#include "plugin.h"

#include <QJSValue>
#include <QQmlEngine>

#include <PulseAudioQt/Context>

void qml_register_types_org_kde_plasma_private_volume();

void Plugin::registerTypes(const char * /*uri*/)
{
    // Reference the registration function so linker doesn't drop it
    volatile auto registration = &qml_register_types_org_kde_plasma_private_volume;
    Q_UNUSED(registration);

    PulseAudioQt::Context::setApplicationId(QStringLiteral("org.kde.plasma-pa"));
}

#include "moc_plugin.cpp"
