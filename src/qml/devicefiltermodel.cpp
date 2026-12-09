/*
 *  SPDX-FileCopyrightText: 2026 Nicolas Fella <nicolas.fella@gmx.de>
 *
 *  SPDX-License-Identifier: LGPL-2.1-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL
 */

#include "devicefiltermodel.h"

#include <PulseAudioQt/Device>
#include <PulseAudioQt/Models>

DeviceFilterModel::DeviceFilterModel(QObject *parent)
    : QSortFilterProxyModel(parent)
{
    connect(this, &DeviceFilterModel::modelReset, this, &DeviceFilterModel::rowCountChanged);
    connect(this, &DeviceFilterModel::rowsInserted, this, &DeviceFilterModel::rowCountChanged);
    connect(this, &DeviceFilterModel::rowsRemoved, this, &DeviceFilterModel::rowCountChanged);
}

bool DeviceFilterModel::filterVirtualDevices() const
{
    return m_filterVirtualDevices;
}

void DeviceFilterModel::setFilterVirtualDevices(bool filter)
{
    if (filter != m_filterVirtualDevices) {
        beginFilterChange();
        m_filterVirtualDevices = filter;
        Q_EMIT filterVirtualDevicesChanged();
        endFilterChange(QSortFilterProxyModel::Direction::Rows);
    }
}

bool DeviceFilterModel::filterOutInactiveDevices() const
{
    return m_filterOutInactiveDevices;
}

void DeviceFilterModel::setFilterOutInactiveDevices(bool filter)
{
    if (filter != m_filterOutInactiveDevices) {
        beginFilterChange();
        m_filterOutInactiveDevices = filter;
        Q_EMIT filterOutInactiveDevicesChanged();
        endFilterChange(QSortFilterProxyModel::Direction::Rows);
    }
}

bool DeviceFilterModel::filterAcceptsRow(int source_row, const QModelIndex &source_parent) const
{
    const QModelIndex index = sourceModel()->index(source_row, 0, source_parent);

    const PulseAudioQt::Device *device = index.data(PulseAudioQt::AbstractModel::PulseObjectRole).value<PulseAudioQt::Device *>();
    Q_ASSERT(device);

    // Don't ever show the dummy output, that's silly
    if (device->name() == u"auto_null") {
        return false;
    }

    if (m_filterVirtualDevices && device->isVirtualDevice()) {
        return false;
    }

    if (m_filterOutInactiveDevices) {
        const auto ports = device->ports();

        if (ports.length() == 1 && ports[0]->availability() == PulseAudioQt::Port::Unavailable) {
            return false;
        }
    }

    return true;
}
