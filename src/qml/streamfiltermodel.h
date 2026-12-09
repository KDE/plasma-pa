/*
 *  SPDX-FileCopyrightText: 2026 Nicolas Fella <nicolas.fella@gmx.de>
 *
 *  SPDX-License-Identifier: LGPL-2.1-only OR LGPL-3.0-only OR LicenseRef-KDE-Accepted-LGPL
 */

#pragma once

#include <QObject>
#include <QSortFilterProxyModel>
#include <qqmlregistration.h>

class StreamFilterModel : public QSortFilterProxyModel
{
    Q_OBJECT
    QML_ELEMENT

    Q_PROPERTY(bool filterVirtualStreams READ filterVirtualStreams WRITE setFilterVirtualStreams NOTIFY filterVirtualStreamsChanged FINAL)
    Q_PROPERTY(QStringList excludedClients READ excludedClients WRITE setExcludedClients NOTIFY excludedClientsChanged FINAL)

public:
    StreamFilterModel(QObject *parent = nullptr);

    bool filterVirtualStreams() const;
    void setFilterVirtualStreams(bool filter);
    Q_SIGNAL void filterVirtualStreamsChanged();

    QStringList excludedClients() const;
    void setExcludedClients(const QStringList &excludedClients);
    Q_SIGNAL void excludedClientsChanged();

    bool filterAcceptsRow(int source_row, const QModelIndex &source_parent) const override;

private:
    bool m_filterVirtualStreams = false;
    QStringList m_excludedClients;
};
