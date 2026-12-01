/******************************************************************************
 * Copyright (C) The authors
 *           SPDX-License-Identifier: BSD-3-Clause
 *****************************************************************************/

#include "BackgroundSkinlet.h"

#include "Background.h"
#include "BackgroundNode.h"

#include <QskGradient.h>
#include <QskSGNode.h>

using Q = Background;

BackgroundSkinlet::BackgroundSkinlet( QskSkin* skin )
    : QskSkinlet( skin )
{
    setNodeRoles( { PanelRole } );
}

QSGNode* BackgroundSkinlet::updateSubNode( const QskSkinnable* skinnable,
    quint8 nodeRole, QSGNode* node ) const
{
    const auto q = static_cast< const Q* >( skinnable );

    if ( nodeRole == PanelRole )
    {
        const auto rect = q->contentsRect();
        if ( rect.isEmpty() )
            return nullptr;

        const auto gradient = q->gradientHint( Q::Panel );
        const auto inner = gradient.startColor();
        const auto outer = gradient.endColor();

        auto backgroundNode = QskSGNode::ensureNode< BackgroundNode >( node );
        backgroundNode->setBackgroundData( rect,
            inner, outer, q->vignetteCenter(), q->vignetteRadius(),
            q->grainOpacity(), q->grainSize(), q->grainContrast() );

        return backgroundNode;
    }

    return QskSkinlet::updateSubNode( skinnable, nodeRole, node );
}

#include "moc_BackgroundSkinlet.cpp"
