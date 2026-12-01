/******************************************************************************
 * QSkinny - Copyright (C) The authors
 *           SPDX-License-Identifier: BSD-3-Clause
 *****************************************************************************/

#include "BackgroundNode.h"
#include <QskInternalMacros.h>

#include <qcolor.h>
#include <qsgmaterial.h>
#include <qsgmaterialshader.h>

#include <cstring>

QSK_QT_PRIVATE_BEGIN
#include <private/qsgnode_p.h>
QSK_QT_PRIVATE_END

#if QT_VERSION < QT_VERSION_CHECK( 6, 0, 0 )
#include <QSGMaterialRhiShader>
using RhiShader = QSGMaterialRhiShader;
#else
using RhiShader = QSGMaterialShader;
#endif

namespace
{
    class Material final : public QSGMaterial
    {
      public:
        Material();

#if QT_VERSION < QT_VERSION_CHECK( 6, 0, 0 )
        QSGMaterialShader* createShader() const override;
#else
        QSGMaterialShader* createShader( QSGRendererInterface::RenderMode ) const override;
#endif

        QSGMaterialType* type() const override;
        int compare( const QSGMaterial* other ) const override;

        QVector4D m_color1 { 0, 0, 0, 1 };
        QVector4D m_color2 { 0, 0, 0, 1 };
        QVector4D m_grain {};      // resolution.xy (px), grain size (px), grain opacity
        QVector4D m_vignette {};   // center.xy, radius, grain contrast
    };
}

namespace
{
    class ShaderRhi final : public RhiShader
    {
      public:
        ShaderRhi()
        {
            const QString root( ":/qskinny/shaders/" );
            setShaderFileName( VertexStage, root + "background.vert.qsb" );
            setShaderFileName( FragmentStage, root + "background.frag.qsb" );
        }

        bool updateUniformData( RenderState& state,
            QSGMaterial* const newMaterial, QSGMaterial* const oldMaterial ) override
        {
            const auto matOld = static_cast< Material* >( oldMaterial );
            const auto matNew = static_cast< Material* >( newMaterial );

            Q_ASSERT( state.uniformData()->size() >= 132 );

            auto data = state.uniformData()->data();
            bool changed = false;

            if ( state.isMatrixDirty() )
            {
                const auto matrix = state.combinedMatrix();
                memcpy( data + 0, matrix.constData(), 64 );
                changed = true;
            }

            if ( matOld == nullptr || matNew->m_color1 != matOld->m_color1 )
            {
                memcpy( data + 64, &matNew->m_color1, 16 );
                changed = true;
            }

            if ( matOld == nullptr || matNew->m_color2 != matOld->m_color2 )
            {
                memcpy( data + 80, &matNew->m_color2, 16 );
                changed = true;
            }

            if ( matOld == nullptr || matNew->m_grain != matOld->m_grain )
            {
                memcpy( data + 96, &matNew->m_grain, 16 );
                changed = true;
            }

            if ( matOld == nullptr || matNew->m_vignette != matOld->m_vignette )
            {
                memcpy( data + 112, &matNew->m_vignette, 16 );
                changed = true;
            }

            if ( state.isOpacityDirty() )
            {
                const float opacity = state.opacity();
                memcpy( data + 128, &opacity, 4 );
                changed = true;
            }

            return changed;
        }
    };
}

#if QT_VERSION < QT_VERSION_CHECK( 6, 0, 0 )

namespace
{
    // the old type of shader - specific for OpenGL

    class ShaderGL final : public QSGMaterialShader
    {
        struct Uniforms
        {
            int matrix = -1;
            int color1 = -1;
            int color2 = -1;
            int grain = -1;
            int vignette = -1;
            int opacity = -1;
        };

      public:
        ShaderGL()
        {
            const QString root( ":/qskinny/shaders/" );
            setShaderSourceFile( QOpenGLShader::Vertex, root + "background.vert" );
            setShaderSourceFile( QOpenGLShader::Fragment, root + "background.frag" );
        }

        char const* const* attributeNames() const override
        {
            static char const* const names[] = { "in_vertex", "in_coord", nullptr };
            return names;
        }

        void initialize() override
        {
            QSGMaterialShader::initialize();

            const auto* const p = program();

            id.matrix = p->uniformLocation( "matrix" );
            id.color1 = p->uniformLocation( "color1" );
            id.color2 = p->uniformLocation( "color2" );
            id.grain = p->uniformLocation( "grain" );
            id.vignette = p->uniformLocation( "vignette" );
            id.opacity = p->uniformLocation( "opacity" );
        }

        void updateState( const QSGMaterialShader::RenderState& state,
            QSGMaterial* const newMaterial, QSGMaterial* const oldMaterial ) override
        {
            auto* const p = program();

            if ( state.isMatrixDirty() )
                p->setUniformValue( id.matrix, state.combinedMatrix() );

            if ( state.isOpacityDirty() )
                p->setUniformValue( id.opacity, state.opacity() );

            auto updateMaterial = ( oldMaterial == nullptr ) ||
                ( newMaterial->compare( oldMaterial ) != 0 );

            updateMaterial |= state.isCachedMaterialDataDirty();

            if ( updateMaterial )
            {
                const auto* const material = static_cast< const Material* >( newMaterial );

                p->setUniformValue( id.color1, material->m_color1 );
                p->setUniformValue( id.color2, material->m_color2 );
                p->setUniformValue( id.grain, material->m_grain );
                p->setUniformValue( id.vignette, material->m_vignette );
            }
        }

      private:
        Uniforms id;
    };
}

#endif

namespace
{
    Material::Material()
    {
        setFlag( QSGMaterial::Blending, true );
#if QT_VERSION < QT_VERSION_CHECK( 6, 0, 0 )
        setFlag( QSGMaterial::SupportsRhiShader, true );
#endif
    }

#if QT_VERSION < QT_VERSION_CHECK( 6, 0, 0 )

    QSGMaterialShader* Material::createShader() const
    {
        if ( !( flags() & QSGMaterial::RhiShaderWanted ) )
            return new ShaderGL();

        return new ShaderRhi();
    }

#else

    QSGMaterialShader* Material::createShader( QSGRendererInterface::RenderMode ) const
    {
        return new ShaderRhi();
    }

#endif

    QSGMaterialType* Material::type() const
    {
        static QSGMaterialType staticType;
        return &staticType;
    }

    int Material::compare( const QSGMaterial* const other ) const
    {
        auto material = static_cast< const Material* >( other );

        if ( ( material->m_color1 == m_color1 )
            && ( material->m_color2 == m_color2 )
            && ( material->m_grain == m_grain )
            && ( material->m_vignette == m_vignette ) )
        {
            return 0;
        }

        return QSGMaterial::compare( other );
    }
}

class BackgroundNodePrivate final : public QSGGeometryNodePrivate
{
  public:
    BackgroundNodePrivate()
        : geometry( QSGGeometry::defaultAttributes_TexturedPoint2D(), 4 )
    {
    }

    QSGGeometry geometry;
    Material material;
    QRectF rect;
};

BackgroundNode::BackgroundNode()
    : QSGGeometryNode( *new BackgroundNodePrivate )
{
    Q_D( BackgroundNode );

    setGeometry( &d->geometry );
    setMaterial( &d->material );

    d->geometry.setDrawingMode( QSGGeometry::DrawTriangleStrip );
    d->material.setFlag( QSGMaterial::Blending );
}

BackgroundNode::~BackgroundNode() = default;

void BackgroundNode::setBackgroundData(
    const QRectF& rect,
    const QColor& innerColor, const QColor& outerColor,
    const QPointF& vignetteCenter, qreal vignetteRadius,
    qreal grainOpacity, qreal grainSize, qreal grainContrast )
{
    if ( rect.isEmpty() )
    {
        setBoundingRectangle( {} );
        return;
    }

    Q_D( BackgroundNode );

    if ( d->rect != rect )
        setBoundingRectangle( rect );

    const QVector4D c1( innerColor.redF(), innerColor.greenF(), innerColor.blueF(), 1.0f );
    const QVector4D c2( outerColor.redF(), outerColor.greenF(), outerColor.blueF(), 1.0f );

    const QVector4D grain(
        static_cast< float >( rect.width() ), static_cast< float >( rect.height() ),
        static_cast< float >( grainSize ), static_cast< float >( grainOpacity ) );

    const QVector4D vignette(
        static_cast< float >( vignetteCenter.x() ), static_cast< float >( vignetteCenter.y() ),
        static_cast< float >( vignetteRadius ), static_cast< float >( grainContrast ) );

    bool dirty = false;

    if ( d->material.m_color1 != c1 ) { d->material.m_color1 = c1; dirty = true; }
    if ( d->material.m_color2 != c2 ) { d->material.m_color2 = c2; dirty = true; }
    if ( d->material.m_grain != grain ) { d->material.m_grain = grain; dirty = true; }
    if ( d->material.m_vignette != vignette ) { d->material.m_vignette = vignette; dirty = true; }

    if ( dirty )
        markDirty( QSGNode::DirtyMaterial );
}

void BackgroundNode::setBoundingRectangle( const QRectF& rect )
{
    Q_D( BackgroundNode );

    if ( d->rect == rect )
        return;

    d->rect = rect;

    // coord runs 0..1 across the rect (used as uv in the shader)
    QSGGeometry::updateTexturedRectGeometry(
        &d->geometry, d->rect, { 0.0, 0.0, 1.0, 1.0 } );
    d->geometry.markVertexDataDirty();

    markDirty( QSGNode::DirtyGeometry );
}
