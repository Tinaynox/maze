//////////////////////////////////////////
//
// Maze Engine
// Copyright (C) 2021 Dmitriy "Tinaynox" Nosov (tinaynox@gmail.com)
//
// This software is provided 'as-is', without any express or implied warranty.
// In no event will the authors be held liable for any damages arising from the use of this software.
//
// Permission is granted to anyone to use this software for any purpose,
// including commercial applications, and to alter it and redistribute it freely,
// subject to the following restrictions:
//
// 1. The origin of this software must not be misrepresented;
//    you must not claim that you wrote the original software.
//    If you use this software in a product, an acknowledgment
//    in the product documentation would be appreciated but is not required.
//
// 2. Altered source versions must be plainly marked as such,
//    and must not be misrepresented as being the original software.
//
// 3. This notice may not be removed or altered from any source distribution.
//
//////////////////////////////////////////


//////////////////////////////////////////
#include "SceneMain.hpp"
#include "maze-core/services/MazeLogStream.hpp"
#include "maze-core/ecs/MazeEntity.hpp"
#include "maze-core/ecs/MazeEcsWorld.hpp"
#include "maze-core/managers/MazeEntityManager.hpp"
#include "maze-core/managers/MazeAssetManager.hpp"
#include "maze-core/managers/MazeInputManager.hpp"
#include "maze-core/managers/MazeEntityManager.hpp"
#include "maze-core/ecs/components/MazeName.hpp"
#include "maze-core/ecs/components/MazeTransform2D.hpp"
#include "maze-core/ecs/components/MazeSizePolicy2D.hpp"
#include "maze-core/ecs/components/MazeTransform3D.hpp"
#include "maze-core/math/MazeAnimationCurve.hpp"
#include "maze-graphics/ecs/components/MazeCamera3D.hpp"
#include "maze-graphics/ecs/components/MazeCanvas.hpp"
#include "maze-graphics/ecs/components/MazeCanvasScaler.hpp"
#include "maze-graphics/ecs/components/MazeSpriteRenderer2D.hpp"
#include "maze-graphics/ecs/helpers/MazeSpriteHelper.hpp"
#include "maze-core/math/MazeMath.hpp"
#include "maze-core/math/MazeMathAlgebra.hpp"
#include "maze-core/math/MazeMathGeometry.hpp"
#include "maze-graphics/MazeMesh.hpp"
#include "maze-graphics/MazeSubMesh.hpp"
#include "maze-graphics/MazeVertexArrayObject.hpp"
#include "maze-graphics/managers/MazeGraphicsManager.hpp"
#include "maze-graphics/MazeShaderManager.hpp"
#include "maze-graphics/MazeTexture2D.hpp"
#include "maze-graphics/helpers/MazeGraphicsUtilsHelper.hpp"
#include "maze-graphics/MazeGPUTextureBuffer.hpp"
#include "maze-graphics/helpers/MazeMeshHelper.hpp"
#include "maze-graphics/loaders/mesh/MazeLoaderOBJ.hpp"
#include "maze-graphics/MazeRenderMesh.hpp"
#include "maze-graphics/MazeSprite.hpp"
#include "maze-graphics/managers/MazeSpriteManager.hpp"
#include "maze-graphics/managers/MazeMaterialManager.hpp"
#include "maze-graphics/managers/MazeRenderMeshManager.hpp"
#include "maze-graphics/managers/MazeTextureManager.hpp"
#include "maze-graphics/ecs/components/MazeLight3D.hpp"
#include "maze-render-system-opengl-core/MazeVertexArrayObjectOpenGL.hpp"
#include "maze-render-system-opengl-core/MazeShaderOpenGL.hpp"
#include "maze-render-system-opengl-core/MazeContextOpenGL.hpp"
#include "maze-render-system-opengl-core/MazeTexture2DOpenGL.hpp"
#include "maze-render-system-opengl-core/MazeShaderUniformOpenGL.hpp"
#include "maze-render-system-opengl-core/MazeStateMachineOpenGL.hpp"
#include "maze-render-system-opengl-core/MazeRenderQueueOpenGL.hpp"
#include "maze-render-system-opengl-core/MazeRenderWindowOpenGL.hpp"
#include "maze-editor-tools/managers/MazeColorPickerManager.hpp"
#include "maze-ui/ecs/components/MazeExperimental.hpp"
#include "maze-particles/ecs/components/MazeParticleSystem3D.hpp"
#include "maze-particles/managers/MazeParticlesManager.hpp"
#include "managers/EditorEntityManager.hpp"
#include "Editor.hpp"
#include "layout/EditorLayout.hpp"


//////////////////////////////////////////
namespace Maze
{
    //////////////////////////////////////////
    // Class SceneMain
    //
    //////////////////////////////////////////
    MAZE_IMPLEMENT_METACLASS_WITH_PARENT(SceneMain, EcsRenderScene);

    //////////////////////////////////////////
    SceneMain::SceneMain()
    {


    }

    //////////////////////////////////////////
    SceneMain::~SceneMain()
    {
    }

    //////////////////////////////////////////
    bool SceneMain::init(RenderTargetPtr const& _renderTarget)
    {
        if (!EcsRenderScene::init(_renderTarget))
            return false;

        return true;
    }

    //////////////////////////////////////////
    CanvasPtr const& SceneMain::ensurePrefabCanvas()
    {
        if (!m_prefabCanvas || !m_prefabCanvas->getEntityRaw() || !m_prefabCanvas->getEntityRaw()->getEcsScene())
        {
            EntityPtr mainCanvasEntity = createEntity("Prefab Canvas");
            m_prefabCanvas = mainCanvasEntity->createComponent<Canvas>();
            m_prefabCanvas->setClearColorFlag(true);
            m_prefabCanvas->setClearColor(ColorU32(99, 101, 140, 255));
            m_prefabCanvas->setSortOrder(-1000000);
            m_prefabCanvas->setViewport(EditorLayout::CalculateWorkViewport(EditorLayout::c_sceneViewport));

            CanvasScalerPtr canvasScaler = mainCanvasEntity->ensureComponent<CanvasScaler>();
            canvasScaler->setScaleMode(CanvasScalerScaleMode::ConstantPixelSize);
            canvasScaler->updateCanvasScale();

            m_prefabGridRenderer = SpriteHelper::CreateSprite(
                SpritePtr(),
                m_prefabCanvas->getTransform()->getSize(),
                Vec2F::c_zero,
                MaterialManager::GetCurrentInstance()->getBuiltinMaterial(BuiltinMaterialType::GraphGrid),
                m_prefabCanvas->getTransform(),
                this,
                Vec2F(0.5f, 0.5f),
                Vec2F(0.5f, 0.5f));
            m_prefabGridRenderer->getEntityRaw()->ensureComponent<SizePolicy2D>();
            m_prefabGridRenderer->getTransform()->setZ(-1000000);

            m_prefabViewRoot = SpriteHelper::CreateTransform2D(
                Vec2F(800.0f, 600.0f),
                Vec2F::c_zero,
                m_prefabCanvas->getTransform(),
                this,
                Vec2F(0.5f, 0.5f),
                Vec2F(0.5f, 0.5f));
        }

        return m_prefabCanvas;
    }

    //////////////////////////////////////////
    void SceneMain::destroyPrefabCanvas()
    {
        if (!m_prefabCanvas)
            return;

        if (m_prefabGridRenderer && m_prefabGridRenderer->getEntityRaw())
            m_prefabGridRenderer->getEntityRaw()->removeFromEcsWorld();

        if (m_prefabViewRoot && m_prefabViewRoot->getEntityRaw())
            m_prefabViewRoot->getEntityRaw()->removeFromEcsWorld();

        if (m_prefabCanvas->getEntityRaw())
            m_prefabCanvas->getEntityRaw()->removeFromEcsWorld();

        m_prefabGridRenderer.reset();
        m_prefabViewRoot.reset();
        m_prefabCanvas.reset();
    }

    //////////////////////////////////////////
    void SceneMain::destroyAllEntities()
    {
        EcsRenderScene::destroyAllEntities();
        destroyPrefabCanvas();
    }

    //////////////////////////////////////////
    void SceneMain::destroyAllEntitiesExcept(EntityPtr const& _value)
    {
        if (_value && m_prefabViewRoot)
        {
            Transform2D* transform = _value->getComponentRaw<Transform2D>();
            if (transform && transform->getParent() == m_prefabViewRoot)
                transform->setParent(Transform2DPtr());
        }

        EcsRenderScene::destroyAllEntitiesExcept(_value);
        if (m_prefabCanvas && _value != m_prefabCanvas->getEntity())
            destroyPrefabCanvas();
    }


} // namespace Maze
//////////////////////////////////////////
