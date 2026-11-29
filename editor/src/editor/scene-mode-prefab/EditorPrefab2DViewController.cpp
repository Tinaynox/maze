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

#include "EditorPrefab2DViewController.hpp"
#include "maze-core/ecs/MazeEntity.hpp"
#include "maze-core/ecs/MazeEcsWorld.hpp"
#include "maze-core/managers/MazeInputManager.hpp"
#include "maze-core/managers/MazeUpdateManager.hpp"
#include "maze-core/settings/MazeSettingsManager.hpp"
#include "maze-core/math/MazeMath.hpp"
#include "maze-graphics/ecs/components/MazeCanvas.hpp"
#include "maze-graphics/managers/MazeMaterialManager.hpp"
#include "maze-graphics/ecs/components/MazeSpriteRenderer2D.hpp"
#include "maze-graphics/ecs/components/MazeAbstractTextRenderer2D.hpp"
#include "maze-ui/ecs/components/MazeClickButton2D.hpp"
#include "maze-ui/ecs/components/MazeEditBox2D.hpp"
#include "maze-ui/ecs/helpers/MazeUIHelper.hpp"
#include "maze-editor-tools/layout/MazeEditorToolsStyles.hpp"
#include "maze-editor-tools/helpers/MazeEditorToolsUIHelper.hpp"
#include "maze-editor-tools/managers/MazeSelectionManager.hpp"
#include "Editor.hpp"
#include "layout/EditorLayout.hpp"
#include "helpers/EditorHelper.hpp"
#include "managers/EditorManager.hpp"
#include "managers/EditorPrefabManager.hpp"
#include "scenes/SceneMain.hpp"
#include "scenes/SceneMainTools.hpp"
#include "settings/MazeEditorSceneSettings.hpp"
#include <cmath>


//////////////////////////////////////////
namespace Maze
{
    //////////////////////////////////////////
    F32 const EditorPrefab2DViewController::c_zoomMin = 0.02f;
    F32 const EditorPrefab2DViewController::c_zoomMax = 64.0f;
    F32 const EditorPrefab2DViewController::c_wheelZoomFactorPerNotch = 1.2f;
    F32 const EditorPrefab2DViewController::c_framingMarginPixels = 32.0f;
    F32 const EditorPrefab2DViewController::c_framingSharpness = 14.0f;
    F32 const EditorPrefab2DViewController::c_clickMoveThresholdPixels = 4.0f;
    F32 const EditorPrefab2DViewController::c_gridMinorSpacing = 10.0f;
    F32 const EditorPrefab2DViewController::c_gridLevelSpacingFactor = 10.0f;


    //////////////////////////////////////////
    // Class EditorPrefab2DViewController
    //
    //////////////////////////////////////////
    EditorPrefab2DViewController::EditorPrefab2DViewController()
    {
    }

    //////////////////////////////////////////
    EditorPrefab2DViewController::~EditorPrefab2DViewController()
    {
        if (UpdateManager::GetInstancePtr())
            UpdateManager::GetInstancePtr()->removeUpdatable(this);

        if (InputManager::GetInstancePtr())
        {
            InputManager::GetInstancePtr()->eventMouse.unsubscribe(this);
            InputManager::GetInstancePtr()->eventKeyboard.unsubscribe(this);
        }
    }

    //////////////////////////////////////////
    EditorPrefab2DViewControllerPtr EditorPrefab2DViewController::Create(Transform2DPtr const& _topBarLayout)
    {
        EditorPrefab2DViewControllerPtr obj;
        MAZE_CREATE_AND_INIT_SHARED_PTR(EditorPrefab2DViewController, obj, init(_topBarLayout));
        return obj;
    }

    //////////////////////////////////////////
    bool EditorPrefab2DViewController::init(Transform2DPtr const& _topBarLayout)
    {
        SceneMainToolsPtr const& toolsScene = EditorManager::GetInstancePtr()->getSceneMainTools();
        FontMaterialPtr const& fontMaterial = EditorToolsStyles::GetInstancePtr()->getDefaultFontMaterial();

        m_fitButton = UIHelper::CreateDefaultClickButton(
            "Fit",
            fontMaterial,
            Vec2F(32.0f, 18.0f),
            Vec2F::c_zero,
            _topBarLayout,
            toolsScene.get());
        m_fitButton->eventClick.subscribe(
            [this](Button2D* _button, CursorInputEvent& _event)
            {
                framePrefab(true);
            });

        m_zoomButton = UIHelper::CreateDefaultClickButton(
            "",
            fontMaterial,
            Vec2F(46.0f, 18.0f),
            Vec2F::c_zero,
            _topBarLayout,
            toolsScene.get());
        m_zoomButton->eventClick.subscribe(
            [this](Button2D* _button, CursorInputEvent& _event)
            {
                setZoomAroundCanvasCenter(1.0f, true);
            });

        m_zoomText = EditorToolsUIHelper::CreateText(
            "100%",
            fontMaterial,
            12,
            HorizontalAlignment2D::Center,
            VerticalAlignment2D::Middle,
            m_zoomButton->getTransform()->getSize(),
            Vec2F::c_zero,
            m_zoomButton->getTransform(),
            toolsScene.get());
        m_zoomText->setColor(ColorU32::c_black);

        UpdateManager::GetInstancePtr()->addUpdatable(this);
        InputManager::GetInstancePtr()->eventMouse.subscribe(this, &EditorPrefab2DViewController::notifyMouse);
        InputManager::GetInstancePtr()->eventKeyboard.subscribe(this, &EditorPrefab2DViewController::notifyKeyboard);

        updateTopBar();

        return true;
    }

    //////////////////////////////////////////
    void EditorPrefab2DViewController::notifyPrefabAttached()
    {
        m_framing = false;
        m_panButtonId = -1;
        m_clickPending = false;
        m_hasLastPick = false;
        m_zoom = 1.0f;
        m_pan = Vec2F::c_zero;
        m_framePrefabPending = true;
        m_gridMaterial.reset();
        m_appliedGraphRect = Vec4F::c_zero;
        m_appliedFrameRect = Vec4F::c_zero;
    }

    //////////////////////////////////////////
    bool EditorPrefab2DViewController::isViewActive() const
    {
        if (!EditorHelper::IsPrefab2DViewActive())
            return false;

        SceneMainPtr const& sceneMain = EditorManager::GetInstancePtr()->getSceneMain();
        return sceneMain && sceneMain->getPrefabCanvas() && sceneMain->getPrefabViewRoot();
    }

    //////////////////////////////////////////
    Vec2F EditorPrefab2DViewController::getCanvasSize() const
    {
        SceneMainPtr const& sceneMain = EditorManager::GetInstancePtr()->getSceneMain();
        if (!sceneMain || !sceneMain->getPrefabCanvas())
            return Vec2F::c_zero;

        return sceneMain->getPrefabCanvas()->getTransform()->getSize();
    }

    //////////////////////////////////////////
    Vec2F EditorPrefab2DViewController::convertRenderWindowToCanvas(Vec2F const& _renderWindowPosition) const
    {
        return EditorLayout::ConvertRenderWindowCoordsToWorkspaceViewport(_renderWindowPosition);
    }

    //////////////////////////////////////////
    bool EditorPrefab2DViewController::isInsideCanvas(Vec2F const& _canvasPosition) const
    {
        Vec2F canvasSize = getCanvasSize();
        return _canvasPosition.x >= 0.0f && _canvasPosition.y >= 0.0f &&
            _canvasPosition.x < canvasSize.x && _canvasPosition.y < canvasSize.y;
    }

    //////////////////////////////////////////
    Vec2F EditorPrefab2DViewController::convertCanvasToDesign(Vec2F const& _canvasPosition) const
    {
        return (_canvasPosition - getCanvasSize() * 0.5f - m_pan) / m_zoom;
    }

    //////////////////////////////////////////
    void EditorPrefab2DViewController::zoomAroundCanvasPosition(Vec2F const& _canvasPosition, F32 _zoom)
    {
        F32 zoom = Math::Clamp(_zoom, c_zoomMin, c_zoomMax);
        Vec2F centerOffset = _canvasPosition - getCanvasSize() * 0.5f;
        m_pan = centerOffset - (centerOffset - m_pan) * (zoom / m_zoom);
        m_zoom = zoom;
        m_framing = false;
    }

    //////////////////////////////////////////
    void EditorPrefab2DViewController::setZoomAroundCanvasCenter(F32 _zoom, bool _animated)
    {
        F32 zoom = Math::Clamp(_zoom, c_zoomMin, c_zoomMax);
        Vec2F pan = m_pan * (zoom / m_zoom);

        if (_animated)
        {
            m_targetZoom = zoom;
            m_targetPan = pan;
            m_framing = true;
        }
        else
        {
            m_zoom = zoom;
            m_pan = pan;
            m_framing = false;
        }
    }

    //////////////////////////////////////////
    void EditorPrefab2DViewController::frameDesignRect(Vec2F const& _designMin, Vec2F const& _designMax, bool _animated)
    {
        Vec2F canvasSize = getCanvasSize();
        Vec2F availableSize = canvasSize - Vec2F(c_framingMarginPixels * 2.0f);
        if (availableSize.x <= 1.0f || availableSize.y <= 1.0f)
            return;

        Vec2F rectSize = _designMax - _designMin;
        rectSize.x = Math::Max(rectSize.x, 1.0f);
        rectSize.y = Math::Max(rectSize.y, 1.0f);

        F32 zoom = Math::Clamp(Math::Min(availableSize.x / rectSize.x, availableSize.y / rectSize.y), c_zoomMin, c_zoomMax);
        Vec2F pan = -(_designMin + _designMax) * 0.5f * zoom;

        if (_animated)
        {
            m_targetZoom = zoom;
            m_targetPan = pan;
            m_framing = true;
        }
        else
        {
            m_zoom = zoom;
            m_pan = pan;
            m_framing = false;
        }
    }

    //////////////////////////////////////////
    void EditorPrefab2DViewController::framePrefab(bool _animated)
    {
        if (!isViewActive())
            return;

        Vec2F designMin;
        Vec2F designMax;
        if (calculatePrefabRootDesignBounds(true, designMin, designMax))
        {
            frameDesignRect(designMin, designMax, _animated);
            return;
        }

        Vec2F halfDesignSize = EditorManager::GetInstancePtr()->getSceneMain()->getPrefabViewRoot()->getSize() * 0.5f;
        frameDesignRect(-halfDesignSize, halfDesignSize, _animated);
    }

    //////////////////////////////////////////
    void EditorPrefab2DViewController::frameSelectionOrPrefab(bool _animated)
    {
        if (!isViewActive())
            return;

        Vec2F designMin;
        Vec2F designMax;
        if (calculateSelectionDesignBounds(designMin, designMax))
            frameDesignRect(designMin, designMax, _animated);
        else
            framePrefab(_animated);
    }

    //////////////////////////////////////////
    bool EditorPrefab2DViewController::calculateSelectionDesignBounds(Vec2F& _outMin, Vec2F& _outMax) const
    {
        bool hasBounds = false;

        for (EntityPtr const& entity : SelectionManager::GetInstancePtr()->getSelectedEntities())
        {
            if (!entity || !EditorHelper::IsPrefabEntityOrDescendant(entity.get()))
                continue;

            if (Transform2D* transform = entity->getComponentRaw<Transform2D>())
                accumulateDesignBounds(transform, false, hasBounds, _outMin, _outMax);
        }

        return hasBounds;
    }

    //////////////////////////////////////////
    bool EditorPrefab2DViewController::calculatePrefabRootDesignBounds(
        bool _includeChildren,
        Vec2F& _outMin,
        Vec2F& _outMax) const
    {
        EntityPtr const& prefabEntity = EditorPrefabManager::GetInstancePtr()->getPrefabEntity();
        Transform2D* prefabTransform = prefabEntity ? prefabEntity->getComponentRaw<Transform2D>() : nullptr;
        if (!prefabTransform)
            return false;

        bool hasBounds = false;
        accumulateDesignBounds(prefabTransform, _includeChildren, hasBounds, _outMin, _outMax);
        return hasBounds;
    }

    //////////////////////////////////////////
    void EditorPrefab2DViewController::accumulateDesignBounds(
        Transform2D* _transform,
        bool _includeChildren,
        bool& _hasBounds,
        Vec2F& _outMin,
        Vec2F& _outMax) const
    {
        Entity* entity = _transform->getEntityRaw();
        if (!entity || !entity->getActiveSelf())
            return;

        Transform2DPtr const& viewRoot = EditorManager::GetInstancePtr()->getSceneMain()->getPrefabViewRoot();
        TMat worldToViewRoot = viewRoot->getWorldTransform().inversed();
        Vec2F halfDesignSize = viewRoot->getSize() * 0.5f;

        Vec2F corners[4];
        _transform->calculateWorldCorners(corners);
        for (Vec2F const& corner : corners)
        {
            Vec2F designPosition = worldToViewRoot.transform(corner) - halfDesignSize;
            if (!_hasBounds)
            {
                _outMin = designPosition;
                _outMax = designPosition;
                _hasBounds = true;
            }
            else
            {
                _outMin.x = Math::Min(_outMin.x, designPosition.x);
                _outMin.y = Math::Min(_outMin.y, designPosition.y);
                _outMax.x = Math::Max(_outMax.x, designPosition.x);
                _outMax.y = Math::Max(_outMax.y, designPosition.y);
            }
        }

        if (!_includeChildren)
            return;

        for (Transform2D* child : _transform->getChildren())
            accumulateDesignBounds(child, true, _hasBounds, _outMin, _outMax);
    }

    //////////////////////////////////////////
    void EditorPrefab2DViewController::collectPickCandidates(
        Transform2D* _transform,
        Vec2F const& _worldPosition,
        Vector<Entity*>& _outCandidates) const
    {
        Entity* entity = _transform->getEntityRaw();
        if (!entity || !entity->getActiveSelf())
            return;

        bool isRenderable =
            entity->getComponentRaw<SpriteRenderer2D>() != nullptr ||
            entity->getComponentInheritedFrom<AbstractTextRenderer2D>() != nullptr;

        if (isRenderable)
        {
            Vec2F localPosition = _transform->getWorldTransform().inversed().transform(_worldPosition);
            Vec2F const& size = _transform->getSize();
            if (localPosition.x >= 0.0f && localPosition.y >= 0.0f && localPosition.x <= size.x && localPosition.y <= size.y)
                _outCandidates.push_back(entity);
        }

        _transform->updateChildrenOrder();
        for (Transform2D* child : _transform->getChildren())
            collectPickCandidates(child, _worldPosition, _outCandidates);
    }

    //////////////////////////////////////////
    void EditorPrefab2DViewController::pickAtCanvasPosition(Vec2F const& _canvasPosition)
    {
        EntityPtr const& prefabEntity = EditorPrefabManager::GetInstancePtr()->getPrefabEntity();
        Transform2D* prefabTransform = prefabEntity ? prefabEntity->getComponentRaw<Transform2D>() : nullptr;
        if (!prefabTransform)
            return;

        Vector<Entity*> candidates;
        collectPickCandidates(prefabTransform, _canvasPosition, candidates);

        if (candidates.empty())
        {
            m_hasLastPick = false;
            SelectionManager::GetInstancePtr()->unselectObjects();
            return;
        }

        S32 pickIndex = (S32)candidates.size() - 1;

        bool isRepeatedClick = m_hasLastPick &&
            (_canvasPosition - m_lastPickCanvasPosition).squaredLength() <= c_clickMoveThresholdPixels * c_clickMoveThresholdPixels;

        if (isRepeatedClick)
        {
            for (S32 i = (S32)candidates.size() - 1; i >= 0; --i)
            {
                if (SelectionManager::GetInstancePtr()->isObjectSelected(candidates[i]->getId()))
                {
                    pickIndex = (i > 0) ? i - 1 : (S32)candidates.size() - 1;
                    break;
                }
            }
        }

        m_hasLastPick = true;
        m_lastPickCanvasPosition = _canvasPosition;

        Entity* pickedEntity = candidates[pickIndex];
        SelectionManager::GetInstancePtr()->selectObject(
            pickedEntity->getEcsWorld()->getEntity(pickedEntity->getId()));
    }

    //////////////////////////////////////////
    void EditorPrefab2DViewController::notifyMouse(InputEventMouseData const& _data)
    {
        if (!isViewActive())
        {
            m_panButtonId = -1;
            m_clickPending = false;
            return;
        }

        if (!Editor::GetInstancePtr()->getMainRenderWindow()->getFocused())
            return;

        Vec2F renderWindowPosition((F32)_data.x, (F32)_data.y);
        Vec2F canvasPosition = convertRenderWindowToCanvas(renderWindowPosition);

        switch (_data.type)
        {
            case InputEventMouseType::Move:
            {
                if (m_panButtonId >= 0)
                {
                    m_pan += renderWindowPosition - m_panLastRenderWindowPosition;
                    m_panLastRenderWindowPosition = renderWindowPosition;
                    m_framing = false;
                }

                if (m_clickPending &&
                    (renderWindowPosition - m_clickStartRenderWindowPosition).squaredLength() > c_clickMoveThresholdPixels * c_clickMoveThresholdPixels)
                    m_clickPending = false;

                break;
            }
            case InputEventMouseType::ButtonDown:
            {
                if (!isInsideCanvas(canvasPosition))
                    break;

                bool altDown =
                    InputManager::GetInstancePtr()->getKeyState(KeyCode::LAlt) ||
                    InputManager::GetInstancePtr()->getKeyState(KeyCode::RAlt);

                if (_data.buttonId == 1 || _data.buttonId == 2 || (_data.buttonId == 0 && altDown))
                {
                    m_panButtonId = _data.buttonId;
                    m_panLastRenderWindowPosition = renderWindowPosition;
                    m_clickPending = false;
                }
                else
                if (_data.buttonId == 0)
                {
                    m_clickPending = true;
                    m_clickStartRenderWindowPosition = renderWindowPosition;
                }

                break;
            }
            case InputEventMouseType::ButtonUp:
            {
                if (_data.buttonId == m_panButtonId)
                    m_panButtonId = -1;

                if (_data.buttonId == 0 && m_clickPending)
                {
                    m_clickPending = false;
                    if (isInsideCanvas(canvasPosition))
                        pickAtCanvasPosition(canvasPosition);
                }

                break;
            }
            case InputEventMouseType::Wheel:
            {
                if (!isInsideCanvas(canvasPosition) || _data.z == 0)
                    break;

                F32 notches = (F32)_data.z / 120.0f;
                zoomAroundCanvasPosition(canvasPosition, m_zoom * std::pow(c_wheelZoomFactorPerNotch, notches));
                break;
            }
            default:
                break;
        }
    }

    //////////////////////////////////////////
    void EditorPrefab2DViewController::notifyKeyboard(InputEventKeyboardData const& _data)
    {
        if (_data.type != InputEventKeyboardType::KeyDown || _data.isKeyRepeat())
            return;

        if (!isViewActive() || EditBox2D::IsTextInputActive())
            return;

        if (!Editor::GetInstancePtr()->getMainRenderWindow()->getFocused())
            return;

        Vec2F canvasPosition = convertRenderWindowToCanvas(InputManager::GetInstancePtr()->getCursorPosition(0));
        if (!isInsideCanvas(canvasPosition))
            return;

        if (_data.keyCode == KeyCode::F && !_data.isModifierDown())
            frameSelectionOrPrefab(true);
        else
        if (_data.keyCode == KeyCode::Home)
            framePrefab(true);
    }

    //////////////////////////////////////////
    void EditorPrefab2DViewController::update(F32 _dt)
    {
        updateTopBar();

        if (!isViewActive())
            return;

        if (m_framePrefabPending)
        {
            Vec2F canvasSize = getCanvasSize();
            if (canvasSize.x > c_framingMarginPixels * 2.0f + 1.0f && canvasSize.y > c_framingMarginPixels * 2.0f + 1.0f)
            {
                m_framePrefabPending = false;
                framePrefab(false);
            }
        }

        updateFraming(UpdateManager::GetInstancePtr()->getUnscaledDeltaTime());
        applyViewTransform();
        updateGrid();
    }

    //////////////////////////////////////////
    void EditorPrefab2DViewController::updateFraming(F32 _dt)
    {
        if (!m_framing)
            return;

        F32 t = 1.0f - std::exp(-c_framingSharpness * _dt);
        F32 logZoom = Math::Lerp(std::log(m_zoom), std::log(m_targetZoom), t);
        m_zoom = std::exp(logZoom);
        m_pan = Math::Lerp(m_pan, m_targetPan, t);

        if (Math::Abs(std::log(m_targetZoom) - logZoom) < 1e-3f && (m_targetPan - m_pan).squaredLength() < 0.0625f)
        {
            m_zoom = m_targetZoom;
            m_pan = m_targetPan;
            m_framing = false;
        }
    }

    //////////////////////////////////////////
    void EditorPrefab2DViewController::applyViewTransform()
    {
        Transform2DPtr const& viewRoot = EditorManager::GetInstancePtr()->getSceneMain()->getPrefabViewRoot();

        if (viewRoot->getLocalPosition() != m_pan)
            viewRoot->setLocalPosition(m_pan);

        Vec2F scale(m_zoom, m_zoom);
        if (viewRoot->getLocalScale() != scale)
            viewRoot->setLocalScale(scale);
    }

    //////////////////////////////////////////
    void EditorPrefab2DViewController::updateGrid()
    {
        SceneMainPtr const& sceneMain = EditorManager::GetInstancePtr()->getSceneMain();
        SpriteRenderer2DPtr const& gridRenderer = sceneMain->getPrefabGridRenderer();
        if (!gridRenderer)
            return;

        bool gridEnabled = SettingsManager::GetInstancePtr()->getSettingsRaw<EditorSceneSettings>()->getPrefabDebugGridEnabled();
        if (gridRenderer->getEntityRaw()->getActiveSelf() != gridEnabled)
            gridRenderer->getEntityRaw()->setActiveSelf(gridEnabled);

        if (!gridEnabled)
            return;

        if (!m_gridMaterial || gridRenderer->getMaterial() != m_gridMaterial)
        {
            MaterialPtr const& builtinMaterial = MaterialManager::GetCurrentInstance()->getBuiltinMaterial(BuiltinMaterialType::GraphGrid);
            if (!builtinMaterial)
                return;

            m_gridMaterial = builtinMaterial->createCopy();
            m_gridMaterial->setUniform(MAZE_HCS("u_minorSpacing"), c_gridMinorSpacing);
            m_gridMaterial->setUniform(MAZE_HCS("u_levelSpacingFactor"), c_gridLevelSpacingFactor);
            m_gridMaterial->setUniform(MAZE_HCS("u_axisLineColor"), ColorF128(1.0f, 0.75f, 0.35f, 0.35f));
            m_gridMaterial->setUniform(MAZE_HCS("u_frameColor"), ColorF128(1.0f, 1.0f, 1.0f, 0.55f));
            m_gridMaterial->setUniform(MAZE_HCS("u_frameOutsideColor"), ColorF128(0.0f, 0.0f, 0.0f, 0.12f));
            m_gridMaterial->setUniform(MAZE_HCS("u_frameWidthPixels"), 1.0f);
            gridRenderer->setMaterial(m_gridMaterial);
            m_appliedGraphRect = Vec4F::c_zero;
            m_appliedFrameRect = Vec4F::c_zero;
        }

        Vec2F canvasSize = getCanvasSize();
        Vec2F designSize = sceneMain->getPrefabViewRoot()->getSize();
        Vec2F rootAnchorOffset = Vec2F::c_zero;
        EntityPtr const& prefabEntity = EditorPrefabManager::GetInstancePtr()->getPrefabEntity();
        if (Transform2D* prefabTransform = prefabEntity ? prefabEntity->getComponentRaw<Transform2D>() : nullptr)
            rootAnchorOffset = (prefabTransform->getAnchor() - Vec2F(0.5f, 0.5f)) * designSize;

        Vec2F graphOrigin = convertCanvasToDesign(Vec2F::c_zero) - rootAnchorOffset;
        Vec2F graphSize = canvasSize / m_zoom;

        Vec4F graphRect(graphOrigin.x, graphOrigin.y, graphSize.x, graphSize.y);
        if (graphRect != m_appliedGraphRect)
        {
            m_appliedGraphRect = graphRect;
            m_gridMaterial->setUniform(MAZE_HCS("u_graphRect"), graphRect);
        }

        Vec2F rootDesignMin = -designSize * 0.5f;
        Vec2F rootDesignMax = designSize * 0.5f;
        calculatePrefabRootDesignBounds(false, rootDesignMin, rootDesignMax);

        Vec2F frameOrigin = rootDesignMin - rootAnchorOffset;
        Vec2F frameSize = rootDesignMax - rootDesignMin;
        Vec4F frameRect(frameOrigin.x, frameOrigin.y, frameSize.x, frameSize.y);
        if (frameRect != m_appliedFrameRect)
        {
            m_appliedFrameRect = frameRect;
            m_gridMaterial->setUniform(MAZE_HCS("u_frameRect"), frameRect);
        }
    }

    //////////////////////////////////////////
    void EditorPrefab2DViewController::updateTopBar()
    {
        bool visible = isViewActive();
        if (visible != m_topBarVisible)
        {
            m_topBarVisible = visible;
            m_fitButton->getEntityRaw()->setActiveSelf(visible);
            m_zoomButton->getEntityRaw()->setActiveSelf(visible);
        }

        if (!visible)
            return;

        S32 zoomPercent = (S32)Math::Round(m_zoom * 100.0f);
        if (zoomPercent != m_displayedZoomPercent)
        {
            m_displayedZoomPercent = zoomPercent;
            m_zoomText->setTextFormatted("%d%%", zoomPercent);
        }
    }


} // namespace Maze
//////////////////////////////////////////
