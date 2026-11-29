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
#if (!defined(_EditorPrefab2DViewController_hpp_))
#define _EditorPrefab2DViewController_hpp_


//////////////////////////////////////////
#include "maze-core/ecs/components/MazeTransform2D.hpp"
#include "maze-core/utils/MazeDelegate.hpp"
#include "maze-core/utils/MazeUpdater.hpp"
#include "maze-core/system/MazeInputEvent.hpp"
#include "maze-graphics/MazeMaterial.hpp"


//////////////////////////////////////////
namespace Maze
{
    //////////////////////////////////////////
    MAZE_USING_SHARED_PTR(EditorPrefab2DViewController);
    MAZE_USING_SHARED_PTR(ClickButton2D);
    MAZE_USING_SHARED_PTR(AbstractTextRenderer2D);
    MAZE_USING_SHARED_PTR(Entity);


    //////////////////////////////////////////
    // Class EditorPrefab2DViewController
    //
    //////////////////////////////////////////
    class EditorPrefab2DViewController
        : public Updatable
        , public MultiDelegateCallbackReceiver
    {
    public:

        //////////////////////////////////////////
        static F32 const c_zoomMin;
        static F32 const c_zoomMax;
        static F32 const c_wheelZoomFactorPerNotch;
        static F32 const c_framingMarginPixels;
        static F32 const c_framingSharpness;
        static F32 const c_clickMoveThresholdPixels;
        static F32 const c_gridMinorSpacing;
        static F32 const c_gridLevelSpacingFactor;

    public:

        //////////////////////////////////////////
        virtual ~EditorPrefab2DViewController();

        //////////////////////////////////////////
        static EditorPrefab2DViewControllerPtr Create(Transform2DPtr const& _topBarLayout);


        //////////////////////////////////////////
        virtual void update(F32 _dt) MAZE_OVERRIDE;


        //////////////////////////////////////////
        void notifyPrefabAttached();

        //////////////////////////////////////////
        void frameSelectionOrPrefab(bool _animated);

        //////////////////////////////////////////
        void framePrefab(bool _animated);

        //////////////////////////////////////////
        void setZoomAroundCanvasCenter(F32 _zoom, bool _animated);

    protected:

        //////////////////////////////////////////
        EditorPrefab2DViewController();

        //////////////////////////////////////////
        bool init(Transform2DPtr const& _topBarLayout);


        //////////////////////////////////////////
        void notifyMouse(InputEventMouseData const& _data);

        //////////////////////////////////////////
        void notifyKeyboard(InputEventKeyboardData const& _data);


        //////////////////////////////////////////
        bool isViewActive() const;

        //////////////////////////////////////////
        Vec2F getCanvasSize() const;

        //////////////////////////////////////////
        Vec2F convertRenderWindowToCanvas(Vec2F const& _renderWindowPosition) const;

        //////////////////////////////////////////
        bool isInsideCanvas(Vec2F const& _canvasPosition) const;

        //////////////////////////////////////////
        Vec2F convertCanvasToDesign(Vec2F const& _canvasPosition) const;


        //////////////////////////////////////////
        void zoomAroundCanvasPosition(Vec2F const& _canvasPosition, F32 _zoom);

        //////////////////////////////////////////
        void frameDesignRect(Vec2F const& _designMin, Vec2F const& _designMax, bool _animated);

        //////////////////////////////////////////
        bool calculateSelectionDesignBounds(Vec2F& _outMin, Vec2F& _outMax) const;

        //////////////////////////////////////////
        void accumulateDesignBounds(
            Transform2D* _transform,
            bool _includeChildren,
            bool& _hasBounds,
            Vec2F& _outMin,
            Vec2F& _outMax) const;

        //////////////////////////////////////////
        bool calculatePrefabRootDesignBounds(
            bool _includeChildren,
            Vec2F& _outMin,
            Vec2F& _outMax) const;


        //////////////////////////////////////////
        void pickAtCanvasPosition(Vec2F const& _canvasPosition);

        //////////////////////////////////////////
        void collectPickCandidates(
            Transform2D* _transform,
            Vec2F const& _worldPosition,
            Vector<Entity*>& _outCandidates) const;


        //////////////////////////////////////////
        void updateFraming(F32 _dt);

        //////////////////////////////////////////
        void applyViewTransform();

        //////////////////////////////////////////
        void updateGrid();

        //////////////////////////////////////////
        void updateTopBar();

    protected:
        F32 m_zoom = 1.0f;
        Vec2F m_pan = Vec2F::c_zero;

        bool m_framing = false;
        F32 m_targetZoom = 1.0f;
        Vec2F m_targetPan = Vec2F::c_zero;

        bool m_framePrefabPending = false;

        S32 m_panButtonId = -1;
        Vec2F m_panLastRenderWindowPosition = Vec2F::c_zero;

        bool m_clickPending = false;
        Vec2F m_clickStartRenderWindowPosition = Vec2F::c_zero;

        bool m_hasLastPick = false;
        Vec2F m_lastPickCanvasPosition = Vec2F::c_zero;

        MaterialPtr m_gridMaterial;
        Vec4F m_appliedGraphRect = Vec4F::c_zero;
        Vec4F m_appliedFrameRect = Vec4F::c_zero;

        ClickButton2DPtr m_fitButton;
        ClickButton2DPtr m_zoomButton;
        AbstractTextRenderer2DPtr m_zoomText;
        S32 m_displayedZoomPercent = -1;
        bool m_topBarVisible = true;
    };


} // namespace Maze
//////////////////////////////////////////


#endif // _EditorPrefab2DViewController_hpp_
//////////////////////////////////////////
