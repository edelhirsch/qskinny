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

    qreal grainOpacity = 0.14;
    qreal grainSize = 2.0;
    qreal grainContrast = 1.4;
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
qreal Background::grainOpacity() const { return m_data->grainOpacity; }
qreal Background::grainSize() const { return m_data->grainSize; }
qreal Background::grainContrast() const { return m_data->grainContrast; }

void Background::setVignetteCenter( const QPointF& p )
{
    if ( m_data->vignetteCenter != p ) { m_data->vignetteCenter = p; update(); }
}

void Background::setVignetteRadius( qreal r )
{
    if ( m_data->vignetteRadius != r ) { m_data->vignetteRadius = r; update(); }
}

void Background::setGrainOpacity( qreal v )
{
    if ( m_data->grainOpacity != v ) { m_data->grainOpacity = v; update(); }
}

void Background::setGrainSize( qreal v )
{
    if ( m_data->grainSize != v ) { m_data->grainSize = v; update(); }
}

void Background::setGrainContrast( qreal v )
{
    if ( m_data->grainContrast != v ) { m_data->grainContrast = v; update(); }
}

#include "moc_Background.cpp"
