/******************************************************************************
 * Copyright (C) The authors
 *           SPDX-License-Identifier: BSD-3-Clause
 *****************************************************************************/

#include "Background.h"

QSK_SUBCONTROL( Background, Panel )

class Background::PrivateData
{
  public:
    QPointF vignetteCenter { 0.5, 0.3 };
    qreal vignetteRadius = 1.15;

    QColor lightColor { Qt::white };
    QPointF lightPosition { 0.3, 0.15 };
    qreal lightIntensity = 0.28;
    qreal lightSpread = 0.65;

    qreal grainOpacity = 0.16;
    qreal grainScale = 200.0;
    qreal grainContrast = 2.6;
    int grainOctaves = 2;
};

Background::Background( QQuickItem* parent )
    : QskControl( parent )
    , m_data( new PrivateData )
{
    // purely decorative: never steal input from the tiles on top
    setAcceptedMouseButtons( Qt::NoButton );
    setFocusPolicy( Qt::NoFocus );
}

Background::~Background() = default;

QPointF Background::vignetteCenter() const { return m_data->vignetteCenter; }
qreal Background::vignetteRadius() const { return m_data->vignetteRadius; }
QColor Background::lightColor() const { return m_data->lightColor; }
QPointF Background::lightPosition() const { return m_data->lightPosition; }
qreal Background::lightIntensity() const { return m_data->lightIntensity; }
qreal Background::lightSpread() const { return m_data->lightSpread; }
qreal Background::grainOpacity() const { return m_data->grainOpacity; }
qreal Background::grainScale() const { return m_data->grainScale; }
qreal Background::grainContrast() const { return m_data->grainContrast; }
int Background::grainOctaves() const { return m_data->grainOctaves; }

void Background::setVignetteCenter( const QPointF& p )
{
    if ( m_data->vignetteCenter != p ) { m_data->vignetteCenter = p; update(); }
}

void Background::setVignetteRadius( qreal r )
{
    if ( m_data->vignetteRadius != r ) { m_data->vignetteRadius = r; update(); }
}

void Background::setLightColor( const QColor& c )
{
    if ( m_data->lightColor != c ) { m_data->lightColor = c; update(); }
}

void Background::setLightPosition( const QPointF& p )
{
    if ( m_data->lightPosition != p ) { m_data->lightPosition = p; update(); }
}

void Background::setLightIntensity( qreal v )
{
    if ( m_data->lightIntensity != v ) { m_data->lightIntensity = v; update(); }
}

void Background::setLightSpread( qreal v )
{
    if ( m_data->lightSpread != v ) { m_data->lightSpread = v; update(); }
}

void Background::setGrainOpacity( qreal v )
{
    if ( m_data->grainOpacity != v ) { m_data->grainOpacity = v; update(); }
}

void Background::setGrainScale( qreal v )
{
    if ( m_data->grainScale != v ) { m_data->grainScale = v; update(); }
}

void Background::setGrainContrast( qreal v )
{
    if ( m_data->grainContrast != v ) { m_data->grainContrast = v; update(); }
}

void Background::setGrainOctaves( int v )
{
    if ( m_data->grainOctaves != v ) { m_data->grainOctaves = v; update(); }
}

#include "moc_Background.cpp"
