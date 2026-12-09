/*
 *  SPDX-FileCopyrightText: 2026 Nicolas Fella <nicolas.fella@gmx.de>
 *
 *  SPDX-License-Identifier: LGPL-2.1-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL
 */

#pragma once

#include <QObject>
#include <QSortFilterProxyModel>
#include <qqmlregistration.h>

class DeviceFilterModel : public QSortFilterProxyModel
{
    Q_OBJECT
    QML_ELEMENT

    Q_PROPERTY(int count READ rowCount NOTIFY rowCountChanged FINAL)
    Q_PROPERTY(bool filterVirtualDevices READ filterVirtualDevices WRITE setFilterVirtualDevices NOTIFY filterVirtualDevicesChanged FINAL)
    Q_PROPERTY(bool filterOutInactiveDevices READ filterOutInactiveDevices WRITE setFilterOutInactiveDevices NOTIFY filterOutInactiveDevicesChanged FINAL)

public:
    DeviceFilterModel(QObject *parent = nullptr);

    bool filterVirtualDevices() const;
    void setFilterVirtualDevices(bool filter);
    Q_SIGNAL void filterVirtualDevicesChanged();

    bool filterOutInactiveDevices() const;
    void setFilterOutInactiveDevices(bool filter);
    Q_SIGNAL void filterOutInactiveDevicesChanged();

    Q_SIGNAL void rowCountChanged();

    bool filterAcceptsRow(int source_row, const QModelIndex &source_parent) const override;

private:
    bool m_filterVirtualDevices = false;
    bool m_filterOutInactiveDevices = false;
};
