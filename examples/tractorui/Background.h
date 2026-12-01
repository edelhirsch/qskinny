/******************************************************************************
 * Copyright (C) The authors
 *           SPDX-License-Identifier: BSD-3-Clause
 *****************************************************************************/

#pragma once

#include <QskControl.h>
#include <QPointF>

/*
    A non-interactive, full-area control that paints the dashboard background:
    a radial vignette (coloured from its Panel gradient) plus a neutral,
    overlay-blended film grain. The rendering happens in BackgroundNode / the
    background fragment shader; this class only holds the tunable parameters.
 */
class Background : public QskControl
{
    Q_OBJECT

  public:
    QSK_SUBCONTROLS( Panel )

    Background( QQuickItem* parent = nullptr );
    ~Background() override;

    // vignette
    QPointF vignetteCenter() const;
    void setVignetteCenter( const QPointF& );

    qreal vignetteRadius() const;
    void setVignetteRadius( qreal );

    // film grain
    qreal grainOpacity() const;         // additive grain amplitude (0..1)
    void setGrainOpacity( qreal );

    qreal grainSize() const;            // speck size in pixels
    void setGrainSize( qreal );

    qreal grainContrast() const;        // spreads the grain around mid-grey
    void setGrainContrast( qreal );

  private:
    class PrivateData;
    std::unique_ptr< PrivateData > m_data;
};
