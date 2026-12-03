/*
 *  SPDX-FileCopyrightText: 2026 Nicolas Fella <nicolas.fella@gmx.de>
 *
 *  SPDX-License-Identifier: LGPL-2.1-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL
 */

#include "volumeinfo.h"

#include <PulseAudioQt/Context>

qint64 VolumeInfo::normalVolume() const
{
    return PulseAudioQt::normalVolume();
}

qint64 VolumeInfo::minimumVolume() const
{
    return PulseAudioQt::minimumVolume();
}

qint64 VolumeInfo::maximumVolume() const
{
    // The maximum UI value suggested by PulseAudio (PA_VOLUME_UI_MAX) is 153% (11dB)
    // Set the maximum volume to 150% instead
    return PulseAudioQt::normalVolume() * 1.5;
}
