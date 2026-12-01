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
        QVector4D m_lightColor { 1, 1, 1, 1 };
        QVector4D m_params1 {};   // light.xy, intensity, spread
        QVector4D m_params2 {};   // grain opacity, scale, contrast, octaves
        QVector4D m_params3 {};   // aspect, vignette center.xy, vignette radius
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

            Q_ASSERT( state.uniformData()->size() >= 164 );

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

            if ( matOld == nullptr || matNew->m_lightColor != matOld->m_lightColor )
            {
                memcpy( data + 96, &matNew->m_lightColor, 16 );
                changed = true;
            }

            if ( matOld == nullptr || matNew->m_params1 != matOld->m_params1 )
            {
                memcpy( data + 112, &matNew->m_params1, 16 );
                changed = true;
            }

            if ( matOld == nullptr || matNew->m_params2 != matOld->m_params2 )
            {
                memcpy( data + 128, &matNew->m_params2, 16 );
                changed = true;
            }

            if ( matOld == nullptr || matNew->m_params3 != matOld->m_params3 )
            {
                memcpy( data + 144, &matNew->m_params3, 16 );
                changed = true;
            }

            if ( state.isOpacityDirty() )
            {
                const float opacity = state.opacity();
                memcpy( data + 160, &opacity, 4 );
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
            int lightColor = -1;
            int params1 = -1;
            int params2 = -1;
            int params3 = -1;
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
            id.lightColor = p->uniformLocation( "lightColor" );
            id.params1 = p->uniformLocation( "params1" );
            id.params2 = p->uniformLocation( "params2" );
            id.params3 = p->uniformLocation( "params3" );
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
                p->setUniformValue( id.lightColor, material->m_lightColor );
                p->setUniformValue( id.params1, material->m_params1 );
                p->setUniformValue( id.params2, material->m_params2 );
                p->setUniformValue( id.params3, material->m_params3 );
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
            && ( material->m_lightColor == m_lightColor )
            && ( material->m_params1 == m_params1 )
            && ( material->m_params2 == m_params2 )
            && ( material->m_params3 == m_params3 ) )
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
    const QColor& lightColor, const QPointF& lightPosition,
    qreal lightIntensity, qreal lightSpread,
    qreal grainOpacity, qreal grainScale, qreal grainContrast, int grainOctaves )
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
    const QVector4D lc( lightColor.redF(), lightColor.greenF(), lightColor.blueF(), 1.0f );

    const float aspect = ( rect.height() > 0.0 )
        ? static_cast< float >( rect.width() / rect.height() ) : 1.0f;

    const QVector4D p1(
        static_cast< float >( lightPosition.x() ), static_cast< float >( lightPosition.y() ),
        static_cast< float >( lightIntensity ), static_cast< float >( lightSpread ) );

    const QVector4D p2(
        static_cast< float >( grainOpacity ), static_cast< float >( grainScale ),
        static_cast< float >( grainContrast ), static_cast< float >( grainOctaves ) );

    const QVector4D p3( aspect,
        static_cast< float >( vignetteCenter.x() ), static_cast< float >( vignetteCenter.y() ),
        static_cast< float >( vignetteRadius ) );

    bool dirty = false;

    if ( d->material.m_color1 != c1 ) { d->material.m_color1 = c1; dirty = true; }
    if ( d->material.m_color2 != c2 ) { d->material.m_color2 = c2; dirty = true; }
    if ( d->material.m_lightColor != lc ) { d->material.m_lightColor = lc; dirty = true; }
    if ( d->material.m_params1 != p1 ) { d->material.m_params1 = p1; dirty = true; }
    if ( d->material.m_params2 != p2 ) { d->material.m_params2 = p2; dirty = true; }
    if ( d->material.m_params3 != p3 ) { d->material.m_params3 = p3; dirty = true; }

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
