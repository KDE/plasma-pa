/*
 *  SPDX-FileCopyrightText: 2026 Nicolas Fella <nicolas.fella@gmx.de>
 *
 *  SPDX-License-Identifier: LGPL-2.1-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL
 */

#include "streamfiltermodel.h"

#include <PulseAudioQt/Models>
#include <PulseAudioQt/Stream>

StreamFilterModel::StreamFilterModel(QObject *parent)
    : QSortFilterProxyModel(parent)
{
}

bool StreamFilterModel::filterVirtualStreams() const
{
    return m_filterVirtualStreams;
}

void StreamFilterModel::setFilterVirtualStreams(bool filter)
{
    if (filter != m_filterVirtualStreams) {
        beginFilterChange();
        m_filterVirtualStreams = filter;
        Q_EMIT filterVirtualStreamsChanged();
        endFilterChange(QSortFilterProxyModel::Direction::Rows);
    }
}

QStringList StreamFilterModel::excludedClients() const
{
    return m_excludedClients;
}

void StreamFilterModel::setExcludedClients(const QStringList &excludedClients)
{
    if (excludedClients != m_excludedClients) {
        beginFilterChange();
        m_excludedClients = excludedClients;
        Q_EMIT excludedClientsChanged();
        endFilterChange(QSortFilterProxyModel::Direction::Rows);
    }
}

bool StreamFilterModel::filterAcceptsRow(int source_row, const QModelIndex &source_parent) const
{
    const QModelIndex index = sourceModel()->index(source_row, 0, source_parent);

    const PulseAudioQt::Stream *stream = index.data(PulseAudioQt::AbstractModel::PulseObjectRole).value<PulseAudioQt::Stream *>();
    Q_ASSERT(stream);

    // ignore monitor streams
    if (stream->properties()["stream.monitor"].toBool()) {
        return false;
    }

    if (m_filterVirtualStreams && stream->isVirtualStream()) {
        return false;
    }

    if (stream->client()) {
        for (const auto &clientName : std::as_const(m_excludedClients)) {
            if (clientName == stream->client()->name()) {
                return false;
            }
        }
    }

    return true;
}
