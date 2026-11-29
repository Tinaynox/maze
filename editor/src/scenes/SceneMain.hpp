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
#pragma once
#if (!defined(_SceneMain_hpp_))
#define _SceneMain_hpp_


//////////////////////////////////////////
#include "maze-core/ecs/MazeEcsScene.hpp"
#include "maze-core/MazeBaseTypes.hpp"
#include "maze-core/ecs/components/MazeTransform2D.hpp"
#include "maze-core/ecs/components/MazeTransform3D.hpp"
#include "maze-core/math/MazeQuaternion.hpp"
#include "maze-graphics/MazeMesh.hpp"
#include "maze-graphics/MazeShader.hpp"
#include "maze-graphics/MazeTexture2D.hpp"
#include "maze-graphics/MazeMaterial.hpp"
#include "maze-graphics/MazeRenderPass.hpp"
#include "maze-graphics/MazeRenderTarget.hpp"
#include "maze-graphics/ecs/components/MazeMeshRenderer.hpp"
#include "maze-graphics/ecs/components/MazeSystemTextRenderer2D.hpp"
#include "maze-graphics/ecs/components/MazeCanvas.hpp"
#include "maze-graphics/ecs/MazeEcsRenderScene.hpp"


//////////////////////////////////////////
namespace Maze
{
    //////////////////////////////////////////
    MAZE_USING_SHARED_PTR(SceneMain);
    MAZE_USING_SHARED_PTR(Canvas);


    //////////////////////////////////////////
    // Class SceneMain
    //
    //////////////////////////////////////////
    MAZE_USING_SHARED_PTR(SpriteRenderer2D);
    MAZE_USING_SHARED_PTR(Transform2D);


    //////////////////////////////////////////
    class SceneMain
        : public EcsRenderScene
    {
    public:

        //////////////////////////////////////////
        MAZE_DECLARE_METACLASS_WITH_PARENT(SceneMain, EcsRenderScene);

    public:
    
        //////////////////////////////////////////
        virtual ~SceneMain();

        //////////////////////////////////////////
        CanvasPtr const& ensurePrefabCanvas();

        //////////////////////////////////////////
        inline CanvasPtr const& getPrefabCanvas() const { return m_prefabCanvas; }

        //////////////////////////////////////////
        inline Transform2DPtr const& getPrefabViewRoot() const { return m_prefabViewRoot; }

        //////////////////////////////////////////
        inline SpriteRenderer2DPtr const& getPrefabGridRenderer() const { return m_prefabGridRenderer; }

        //////////////////////////////////////////
        void destroyAllEntities();

        //////////////////////////////////////////
        void destroyAllEntitiesExcept(EntityPtr const& _value);

        //////////////////////////////////////////
        void destroyPrefabCanvas();

    protected:

        //////////////////////////////////////////
        SceneMain();

        //////////////////////////////////////////
        bool init(RenderTargetPtr const& _renderTarget);

    protected:
        CanvasPtr m_prefabCanvas;
        Transform2DPtr m_prefabViewRoot;
        SpriteRenderer2DPtr m_prefabGridRenderer;
    };


} // namespace Maze
//////////////////////////////////////////


#endif // _SceneMain_hpp_
//////////////////////////////////////////
