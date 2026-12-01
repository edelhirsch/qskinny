/******************************************************************************
 * Copyright (C) The authors
 *           SPDX-License-Identifier: BSD-3-Clause
 *****************************************************************************/

#pragma once

#include <QskControl.h>
#include <QPointF>
#include <QColor>

/*
    A non-interactive, full-area control that paints the dashboard background:
    a radial vignette (coloured from its Panel gradient), a soft directional
    light source and a neutral procedural film grain. The heavy lifting happens
    in BackgroundNode / the background fragment shader; this class only holds the
    tunable parameters so they can be tweaked (and later themed per color scheme).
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

    // light source
    QColor lightColor() const;
    void setLightColor( const QColor& );

    QPointF lightPosition() const;
    void setLightPosition( const QPointF& );

    qreal lightIntensity() const;
    void setLightIntensity( qreal );

    qreal lightSpread() const;
    void setLightSpread( qreal );

    // film grain
    qreal grainOpacity() const;
    void setGrainOpacity( qreal );

    qreal grainScale() const;
    void setGrainScale( qreal );

    qreal grainContrast() const;
    void setGrainContrast( qreal );

    int grainOctaves() const;
    void setGrainOctaves( int );

  private:
    class PrivateData;
    std::unique_ptr< PrivateData > m_data;
};
