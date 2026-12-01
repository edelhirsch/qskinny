/******************************************************************************
 * Copyright (C) The authors
 *           SPDX-License-Identifier: BSD-3-Clause
 *****************************************************************************/

#pragma once

#include <QskSkinlet.h>

class BackgroundSkinlet : public QskSkinlet
{
        Q_GADGET

    public:
        enum NodeRole
        {
            PanelRole,
        };

        Q_INVOKABLE BackgroundSkinlet( QskSkin* = nullptr );

    protected:
        QSGNode* updateSubNode( const QskSkinnable*,
                                quint8 nodeRole, QSGNode* ) const override;
};
