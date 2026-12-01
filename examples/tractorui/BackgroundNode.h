/******************************************************************************
 * QSkinny - Copyright (C) The authors
 *           SPDX-License-Identifier: BSD-3-Clause
 *****************************************************************************/

#pragma once

#include "QskGlobal.h"
#include <qsgnode.h>

class QColor;
class QPointF;

class BackgroundNodePrivate;

/*
    A full-rect node that renders the textured dashboard background in a single
    fragment shader: a radial vignette, a soft directional light source and a
    neutral procedural film grain. See shaders/background(-vulkan).frag.
 */
class BackgroundNode : public QSGGeometryNode
{
  public:
    BackgroundNode();
    ~BackgroundNode() override;

    void setBackgroundData(
        const QRectF& rect,
        const QColor& innerColor, const QColor& outerColor,
        const QPointF& vignetteCenter, qreal vignetteRadius,
        const QColor& lightColor, const QPointF& lightPosition,
        qreal lightIntensity, qreal lightSpread,
        qreal grainOpacity, qreal grainScale, qreal grainContrast, int grainOctaves );

  private:
    void setBoundingRectangle( const QRectF& );

    Q_DECLARE_PRIVATE( BackgroundNode )
};
