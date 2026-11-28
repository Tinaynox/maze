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
#include "MazeCSharpHeader.hpp"
#include "maze-plugin-csharp/mono-binds/MazeMonoBindsGraphics.hpp"
#include "maze-plugin-csharp/ecs/components/MazeMonoBehaviour.hpp"
#include "maze-plugin-csharp/mono/MazeMonoEngine.hpp"
#include "maze-core/assets/MazeAssetUnitId.hpp"
#include "maze-core/helpers/MazeThreadHelper.hpp"
#include "maze-core/managers/MazeTaskManager.hpp"
#include "maze-core/memory/MazeMemory.hpp"
#include "maze-graphics/ecs/components/MazeMeshRenderer.hpp"
#include "maze-graphics/ecs/components/MazeMeshRendererInstanced.hpp"
#include "maze-graphics/ecs/components/MazeFoliageRenderer.hpp"
#include "maze-graphics/ecs/components/MazeSkinnedMeshRenderer.hpp"
#include "maze-graphics/ecs/components/MazeSkinnedMeshSkeleton.hpp"
#include "maze-core/ecs/components/MazeTransform3D.hpp"
#include "maze-graphics/ecs/components/MazeCamera3D.hpp"
#include "maze-graphics/ecs/components/MazeLight3D.hpp"
#include "maze-graphics/ecs/components/MazeCanvas.hpp"
#include "maze-graphics/ecs/components/MazeAbstractTextRenderer2D.hpp"
#include "maze-graphics/ecs/components/MazeAbstractTextRenderer3D.hpp"
#include "maze-graphics/ecs/components/MazeSpriteRenderer2D.hpp"
#include "maze-graphics/ecs/components/MazeLineRenderer2D.hpp"
#include "maze-graphics/ecs/MazeEcsRenderScene.hpp"
#include "maze-graphics/managers/MazeMaterialManager.hpp"
#include "maze-graphics/managers/MazeSpriteManager.hpp"
#include "maze-graphics/managers/MazeRenderMeshManager.hpp"
#include "maze-graphics/managers/MazeTextureManager.hpp"
#include "maze-graphics/MazeSubMesh.hpp"
#include "maze-graphics/MazeMesh.hpp"
#include "maze-graphics/MazeGlobalShaderUniform.hpp"
#include "maze-graphics/MazeShaderManager.hpp"
#include "maze-graphics/MazeRenderPass.hpp"
#include "maze-graphics/MazeMeshSkeletonAnimator.hpp"
#include "maze-graphics/MazeMeshSkeletonAnimation.hpp"
#include "maze-graphics/helpers/MazePixelSheet2DHelper.hpp"



//////////////////////////////////////////
namespace Maze
{
    //////////////////////////////////////////
    inline void MeshRendererResizeMaterialsCount(Component* _component, U32 _count)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(MeshRenderer);

        Vector<MaterialAssetRef> materials = _component->castRaw<MeshRenderer>()->getMaterialRefs();
        materials.resize(_count);
        _component->castRaw<MeshRenderer>()->setMaterialRefs(materials);
    }

    //////////////////////////////////////////
    inline void MeshRendererSetMaterialAssetUnit(Component* _component, S32 _index, AssetUnitId _auid)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(MeshRenderer);

        MaterialPtr const& material = MaterialManager::GetCurrentInstance()->getOrLoadMaterial(_auid);
        Vector<MaterialAssetRef> materials = _component->castRaw<MeshRenderer>()->getMaterialRefs();

        if (_index >= materials.size())
            materials.resize(_index + 1);
        materials[_index] = { MaterialAssetRef(material) };

        _component->castRaw<MeshRenderer>()->setMaterialRefs(materials);
    }

    //////////////////////////////////////////
    inline void MeshRendererSetMaterialResourceId(Component* _component, S32 _index, S32 _resourceId)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(MeshRenderer);

        Material* material = Material::GetResourceFast(_resourceId);
        Vector<MaterialAssetRef> materials = _component->castRaw<MeshRenderer>()->getMaterialRefs();

        if (_index >= materials.size())
            materials.resize(_index + 1);
        materials[_index] = { MaterialAssetRef(material) };

        _component->castRaw<MeshRenderer>()->setMaterialRefs(materials);
    }

    //////////////////////////////////////////
    inline void MeshRendererSetMaterial(Component* _component, S32 _resourceId)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(MeshRenderer);

        Material* material = Material::GetResourceFast(_resourceId);
        _component->castRaw<MeshRenderer>()->setMaterial(material ? material->getSharedPtr() : MaterialPtr());
    }

    //////////////////////////////////////////
    inline void MeshRendererGetMaterial(Component* _component, S32& _outResourceId)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(MeshRenderer);

        MaterialPtr const& material = _component->castRaw<MeshRenderer>()->getMaterial();
        if (material)
            _outResourceId = material->getResourceId();
        else
            _outResourceId = c_invalidResourceId;
    }

    //////////////////////////////////////////
    inline S32 MeshRendererGetMaterialsCount(Component* _component)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT_RETURN_VALUE(MeshRenderer, 0);
        return (S32)_component->castRaw<MeshRenderer>()->getMaterialRefs().size();
    }

    //////////////////////////////////////////
    inline S32 MeshRendererGetMaterialResourceIdAt(Component* _component, S32 _index)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT_RETURN_VALUE(MeshRenderer, c_invalidResourceId);

        Vector<MaterialAssetRef> const& materials = _component->castRaw<MeshRenderer>()->getMaterialRefs();
        if (_index < 0 || _index >= (S32)materials.size() || !materials[_index].getMaterial())
            return c_invalidResourceId;

        return materials[_index].getMaterial()->getResourceId();
    }

    //////////////////////////////////////////
    inline void MeshRendererSetRenderMesh(Component* _component, S32 _resourceId)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(MeshRenderer);

        RenderMesh* renderMesh = RenderMesh::GetResourceFast(_resourceId);
        _component->castRaw<MeshRenderer>()->setRenderMesh(renderMesh ? renderMesh->getSharedPtr() : RenderMeshPtr());
    }

    //////////////////////////////////////////
    inline void MeshRendererGetRenderMesh(Component* _component, S32& _outResourceId)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(MeshRenderer);

        RenderMeshPtr const& renderMesh = _component->castRaw<MeshRenderer>()->getRenderMesh();
        if (renderMesh)
            _outResourceId = renderMesh->getResourceId();
        else
            _outResourceId = c_invalidResourceId;
    }

    //////////////////////////////////////////
    inline void MeshRendererSetEnabled(Component* _component, bool _enabled)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(MeshRenderer);
        _component->castRaw<MeshRenderer>()->setEnabled(_enabled);
    }

    //////////////////////////////////////////
    inline bool MeshRendererGetEnabled(Component* _component)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT_RETURN_VALUE(MeshRenderer, false);
        return _component->castRaw<MeshRenderer>()->getEnabled();
    }

    //////////////////////////////////////////
    inline void MeshRendererInstancedSetMaterial(Component* _component, S32 _resourceId)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(MeshRendererInstanced);

        Material* material = Material::GetResourceFast(_resourceId);
        _component->castRaw<MeshRendererInstanced>()->setMaterial(material ? material->getSharedPtr() : MaterialPtr());
    }

    //////////////////////////////////////////
    inline void MeshRendererInstancedGetMaterial(Component* _component, S32& _outResourceId)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(MeshRendererInstanced);

        MaterialPtr const& material = _component->castRaw<MeshRendererInstanced>()->getMaterial();
        if (material)
            _outResourceId = material->getResourceId();
        else
            _outResourceId = c_invalidResourceId;
    }

    //////////////////////////////////////////
    inline void MeshRendererInstancedSetRenderMesh(Component* _component, S32 _resourceId)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(MeshRendererInstanced);

        RenderMesh* renderMesh = RenderMesh::GetResourceFast(_resourceId);
        _component->castRaw<MeshRendererInstanced>()->setRenderMesh(renderMesh ? renderMesh->getSharedPtr() : RenderMeshPtr());
    }

    //////////////////////////////////////////
    inline void MeshRendererInstancedGetRenderMesh(Component* _component, S32& _outResourceId)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(MeshRendererInstanced);

        RenderMeshPtr const& renderMesh = _component->castRaw<MeshRendererInstanced>()->getRenderMesh();
        if (renderMesh)
            _outResourceId = renderMesh->getResourceId();
        else
            _outResourceId = c_invalidResourceId;
    }

    //////////////////////////////////////////
    inline void MeshRendererInstancedResizeModelMatrices(Component* _component, S32 _size)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(MeshRendererInstanced);
        _component->castRaw<MeshRendererInstanced>()->resizeModelMatrices(_size);
    }

    //////////////////////////////////////////
    inline void MeshRendererInstancedSetModelMatrix(Component* _component, S32 _index, TMat const& _tm)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(MeshRendererInstanced);
        _component->castRaw<MeshRendererInstanced>()->setModelMatrix(_index, _tm);
    }

    //////////////////////////////////////////
    inline void MeshRendererInstancedResizeColors(Component* _component, S32 _size)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(MeshRendererInstanced);
        _component->castRaw<MeshRendererInstanced>()->resizeColors(_size);
    }

    //////////////////////////////////////////
    inline void MeshRendererInstancedSetColor(Component* _component, S32 _index, Vec4F const& _color)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(MeshRendererInstanced);
        _component->castRaw<MeshRendererInstanced>()->setColor(_index, _color);
    }

    //////////////////////////////////////////
    inline void FoliageInstanceToMono(FoliageInstance const& _instance, Vec3F& _outPosition, Vec4F& _outRotation, F32& _outScale)
    {
        Quaternion rotation = _instance.getRotation();
        _outPosition = _instance.position;
        _outRotation = Vec4F(rotation.x, rotation.y, rotation.z, rotation.w);
        _outScale = _instance.scale;
    }

    //////////////////////////////////////////
    inline FoliageInstance FoliageInstanceFromMono(Vec3F const& _position, Vec4F const& _rotation, F32 _scale)
    {
        FoliageInstance instance;
        instance.position = _position;
        instance.scale = _scale;
        instance.setRotation(Quaternion(_rotation.w, _rotation.x, _rotation.y, _rotation.z));
        return instance;
    }

    //////////////////////////////////////////
    inline bool FoliageDataAddInstance(
        U32 _assetFileId,
        U32 _prefabAuid,
        Vec3F const& _position,
        Vec4F const& _rotation,
        F32 _scale)
    {
        FoliageDataPtr data = FoliageData::GetLoaded(_assetFileId);
        if (!data)
            return false;

        data->addInstance(_prefabAuid, FoliageInstanceFromMono(_position, _rotation, _scale));
        return true;
    }

    //////////////////////////////////////////
    inline bool FoliageDataRemoveInstance(U32 _assetFileId, U32 _prefabAuid, Vec3F const& _position)
    {
        FoliageDataPtr data = FoliageData::GetLoaded(_assetFileId);
        return data ? data->removeInstance(_prefabAuid, _position) : false;
    }

    //////////////////////////////////////////
    inline U32 FoliageRendererGetDataFileId(Component* _component)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT_RETURN_VALUE(FoliageRenderer, c_invalidAssetFileId);
        return _component->castRaw<FoliageRenderer>()->getDataFileId();
    }

    //////////////////////////////////////////
    inline void FoliageRendererSetDataFileId(Component* _component, U32 _assetFileId)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(FoliageRenderer);
        _component->castRaw<FoliageRenderer>()->setDataFileId(_assetFileId);
    }

    //////////////////////////////////////////
    inline bool FoliageRendererHasData(Component* _component)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT_RETURN_VALUE(FoliageRenderer, false);
        return _component->castRaw<FoliageRenderer>()->getData() != nullptr;
    }

    //////////////////////////////////////////
    inline bool FoliageRendererCreateDataFile(Component* _component, MonoString* _fullPath)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT_RETURN_VALUE(FoliageRenderer, false);

        Char* cstr = mono_string_to_utf8(_fullPath);
        bool result = _component->castRaw<FoliageRenderer>()->createDataFile(Path(cstr));
        mono_free(cstr);
        return result;
    }

    //////////////////////////////////////////
    inline bool FoliageRendererAddInstanceWorld(
        Component* _component,
        U32 _prefabAuid,
        TMat const& _worldTransform,
        Vec3F& _outPosition,
        Vec4F& _outRotation,
        F32& _outScale)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT_RETURN_VALUE(FoliageRenderer, false);

        FoliageInstance instance;
        if (!_component->castRaw<FoliageRenderer>()->addInstance(_prefabAuid, _worldTransform, instance))
            return false;

        FoliageInstanceToMono(instance, _outPosition, _outRotation, _outScale);
        return true;
    }

    //////////////////////////////////////////
    inline bool FoliageRendererAddInstance(
        Component* _component,
        U32 _prefabAuid,
        Vec3F const& _position,
        Vec4F const& _rotation,
        F32 _scale)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT_RETURN_VALUE(FoliageRenderer, false);
        return _component->castRaw<FoliageRenderer>()->addInstance(
            _prefabAuid,
            FoliageInstanceFromMono(_position, _rotation, _scale));
    }

    //////////////////////////////////////////
    inline bool FoliageRendererRemoveInstance(Component* _component, U32 _prefabAuid, Vec3F const& _position)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT_RETURN_VALUE(FoliageRenderer, false);
        return _component->castRaw<FoliageRenderer>()->removeInstance(_prefabAuid, _position);
    }

    //////////////////////////////////////////
    inline S32 FoliageRendererGetLayersCount(Component* _component)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT_RETURN_VALUE(FoliageRenderer, 0);

        FoliageDataPtr const& data = _component->castRaw<FoliageRenderer>()->getData();
        return data ? data->getLayersCount() : 0;
    }

    //////////////////////////////////////////
    inline U32 FoliageRendererGetLayerPrefabAuid(Component* _component, S32 _layerIndex)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT_RETURN_VALUE(FoliageRenderer, c_invalidAssetUnitId);

        FoliageDataPtr const& data = _component->castRaw<FoliageRenderer>()->getData();
        if (!data || _layerIndex < 0 || _layerIndex >= data->getLayersCount())
            return c_invalidAssetUnitId;

        return data->getLayer(_layerIndex).prefabAuid;
    }

    //////////////////////////////////////////
    inline S32 FoliageRendererGetInstancesCount(Component* _component, U32 _prefabAuid)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT_RETURN_VALUE(FoliageRenderer, 0);

        FoliageDataPtr const& data = _component->castRaw<FoliageRenderer>()->getData();
        return data ? (S32)data->getInstancesCount(_prefabAuid) : 0;
    }

    //////////////////////////////////////////
    // 8 floats per instance: local position (3), rotation quaternion x y z w (4), scale (1)
    inline S32 FoliageRendererCopyInstances(Component* _component, U32 _prefabAuid, MonoArray* _values)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT_RETURN_VALUE(FoliageRenderer, 0);

        FoliageDataPtr const& data = _component->castRaw<FoliageRenderer>()->getData();
        if (!data || !_values)
            return 0;

        S32 layerIndex = data->findLayerIndex(_prefabAuid);
        if (layerIndex < 0)
            return 0;

        Size capacity = (Size)mono_array_length(_values) / 8u;
        F32* out = mono_array_addr(_values, F32, 0);

        Size written = 0u;
        for (auto const& chunkData : data->getLayer(layerIndex).chunks)
        {
            for (FoliageInstance const& instance : chunkData.second.instances)
            {
                if (written >= capacity)
                    return (S32)written;

                Quaternion rotation = instance.getRotation();
                F32* values = out + written * 8u;
                values[0] = instance.position.x;
                values[1] = instance.position.y;
                values[2] = instance.position.z;
                values[3] = rotation.x;
                values[4] = rotation.y;
                values[5] = rotation.z;
                values[6] = rotation.w;
                values[7] = instance.scale;
                ++written;
            }
        }

        return (S32)written;
    }

    //////////////////////////////////////////
    inline void SkinnedMeshRendererResizeMaterialsCount(Component* _component, U32 _count)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(SkinnedMeshRenderer);

        Vector<MaterialAssetRef> materials = _component->castRaw<SkinnedMeshRenderer>()->getMaterialRefs();
        materials.resize(_count);
        _component->castRaw<SkinnedMeshRenderer>()->setMaterialRefs(materials);
    }

    //////////////////////////////////////////
    inline void SkinnedMeshRendererSetMaterialAssetUnitAt(Component* _component, S32 _index, AssetUnitId _auid)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(SkinnedMeshRenderer);

        MaterialPtr const& material = MaterialManager::GetCurrentInstance()->getOrLoadMaterial(_auid);
        Vector<MaterialAssetRef> materials = _component->castRaw<SkinnedMeshRenderer>()->getMaterialRefs();

        if (_index >= materials.size())
            materials.resize(_index + 1);
        materials[_index] = { MaterialAssetRef(material) };

        _component->castRaw<SkinnedMeshRenderer>()->setMaterialRefs(materials);
    }

    //////////////////////////////////////////
    inline void SkinnedMeshRendererSetMaterialResourceIdAt(Component* _component, S32 _index, S32 _resourceId)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(SkinnedMeshRenderer);

        Material* material = Material::GetResourceFast(_resourceId);
        Vector<MaterialAssetRef> materials = _component->castRaw<SkinnedMeshRenderer>()->getMaterialRefs();

        if (_index >= materials.size())
            materials.resize(_index + 1);
        materials[_index] = { MaterialAssetRef(material) };

        _component->castRaw<SkinnedMeshRenderer>()->setMaterialRefs(materials);
    }

    //////////////////////////////////////////
    inline void SkinnedMeshRendererSetMaterialAssetUnit(Component* _component, AssetUnitId _auid)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(SkinnedMeshRenderer);

        MaterialPtr const& material = MaterialManager::GetCurrentInstance()->getOrLoadMaterial(_auid);
        _component->castRaw<SkinnedMeshRenderer>()->setMaterial(material);
    }

    //////////////////////////////////////////
    inline void SkinnedMeshRendererSetMaterial(Component* _component, S32 _resourceId)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(SkinnedMeshRenderer);

        Material* material = Material::GetResourceFast(_resourceId);
        _component->castRaw<SkinnedMeshRenderer>()->setMaterial(material ? material->getSharedPtr() : MaterialPtr());
    }

    //////////////////////////////////////////
    inline void SkinnedMeshRendererGetMaterial(Component* _component, S32& _outResourceId)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(SkinnedMeshRenderer);

        MaterialPtr const& material = _component->castRaw<SkinnedMeshRenderer>()->getMaterial();
        if (material)
            _outResourceId = material->getResourceId();
        else
            _outResourceId = c_invalidResourceId;
    }

    //////////////////////////////////////////
    inline S32 SkinnedMeshRendererGetMaterialsCount(Component* _component)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT_RETURN_VALUE(SkinnedMeshRenderer, 0);
        return (S32)_component->castRaw<SkinnedMeshRenderer>()->getMaterialRefs().size();
    }

    //////////////////////////////////////////
    inline S32 SkinnedMeshRendererGetMaterialResourceIdAt(Component* _component, S32 _index)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT_RETURN_VALUE(SkinnedMeshRenderer, c_invalidResourceId);

        Vector<MaterialAssetRef> const& materials = _component->castRaw<SkinnedMeshRenderer>()->getMaterialRefs();
        if (_index < 0 || _index >= (S32)materials.size() || !materials[_index].getMaterial())
            return c_invalidResourceId;

        return materials[_index].getMaterial()->getResourceId();
    }

    //////////////////////////////////////////
    inline void SkinnedMeshRendererSetRenderMesh(Component* _component, S32 _resourceId)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(SkinnedMeshRenderer);

        RenderMesh* renderMesh = RenderMesh::GetResourceFast(_resourceId);
        _component->castRaw<SkinnedMeshRenderer>()->setRenderMesh(renderMesh ? renderMesh->getSharedPtr() : RenderMeshPtr());
    }

    //////////////////////////////////////////
    inline void SkinnedMeshRendererGetRenderMesh(Component* _component, S32& _outResourceId)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(SkinnedMeshRenderer);

        RenderMeshPtr const& renderMesh = _component->castRaw<SkinnedMeshRenderer>()->getRenderMesh();
        if (renderMesh)
            _outResourceId = renderMesh->getResourceId();
        else
            _outResourceId = c_invalidResourceId;
    }

    //////////////////////////////////////////
    inline void SkinnedMeshRendererSetEnabled(Component* _component, bool _enabled)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(SkinnedMeshRenderer);
        _component->castRaw<SkinnedMeshRenderer>()->setEnabled(_enabled);
    }

    //////////////////////////////////////////
    inline bool SkinnedMeshRendererGetEnabled(Component* _component)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT_RETURN_VALUE(SkinnedMeshRenderer, false);
        return _component->castRaw<SkinnedMeshRenderer>()->getEnabled();
    }

    //////////////////////////////////////////
    inline void SkinnedMeshSkeletonSetRenderMesh(Component* _component, S32 _resourceId)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(SkinnedMeshSkeleton);

        RenderMesh* renderMesh = RenderMesh::GetResourceFast(_resourceId);
        _component->castRaw<SkinnedMeshSkeleton>()->setRenderMesh(renderMesh ? renderMesh->getSharedPtr() : RenderMeshPtr());
    }

    //////////////////////////////////////////
    inline void SkinnedMeshSkeletonGetRenderMesh(Component* _component, S32& _outResourceId)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(SkinnedMeshSkeleton);

        RenderMeshPtr const& renderMesh = _component->castRaw<SkinnedMeshSkeleton>()->getRenderMesh();
        if (renderMesh)
            _outResourceId = renderMesh->getResourceId();
        else
            _outResourceId = c_invalidResourceId;
    }

    //////////////////////////////////////////
    inline S32 SkinnedMeshSkeletonPlayAnimation(
        Component* _component,
        MonoString* _animationName,
        F32 _blendTime,
        F32 _weight,
        F32 _speed,
        bool _loop,
        bool _additive,
        bool _stopCurrentAnimations,
        bool _important,
        bool _pauseEnding,
        bool _pauseOnStop)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT_RETURN_VALUE(SkinnedMeshSkeleton, -1);

        Char* cstr = mono_string_to_utf8(_animationName);
        MeshSkeletonAnimationStartParams params;
        params.blendTime = _blendTime;
        params.weight = _weight;
        params.speed = _speed;
        params.flags =
            (_loop ? U8(MeshSkeletonAnimationStartFlags::Looped) : 0u) |
            (_additive ? U8(MeshSkeletonAnimationStartFlags::Additive) : 0u) |
            (_stopCurrentAnimations ? U8(MeshSkeletonAnimationStartFlags::StopCurrentAnimations) : 0u) |
            (_important ? U8(MeshSkeletonAnimationStartFlags::Important) : 0u) |
            (_pauseEnding ? U8(MeshSkeletonAnimationStartFlags::PauseEnding) : 0u) |
            (_pauseOnStop ? U8(MeshSkeletonAnimationStartFlags::PauseOnStop) : 0u);
        S32 playerIndex = _component->castRaw<SkinnedMeshSkeleton>()->playAnimation(HashedCString(cstr), params);
        mono_free(cstr);

        return playerIndex;
    }

    //////////////////////////////////////////
    inline bool SkinnedMeshSkeletonGetPlayerAnimationTime(
        Component* _component,
        S32 _playerIndex,
        F32& _outAnimationTime)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT_RETURN_VALUE(SkinnedMeshSkeleton, false);
        MAZE_ERROR_RETURN_VALUE_IF(_playerIndex < 0 || _playerIndex >= MESH_SKELETON_ANIMATOR_PLAYERS_COUNT, false, "PlayerIndex is invalid - %d", _playerIndex);

        MeshSkeletonAnimatorPtr const& animator = _component->castRaw<SkinnedMeshSkeleton>()->getAnimator();
        MeshSkeletonAnimatorPlayerPtr const& player = animator->getPlayer(_playerIndex);
        if (!player)
            return false;

        MeshSkeletonAnimationPtr const& animation = player->getAnimation();
        if (!animation)
            return false;

        _outAnimationTime = animation->getAnimationTime();
        return true;
    }

    //////////////////////////////////////////
    inline bool SkinnedMeshSkeletonGetPlayerCurrentTime(
        Component* _component,
        S32 _playerIndex,
        F32& _outCurrentTime)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT_RETURN_VALUE(SkinnedMeshSkeleton, false);
        MAZE_ERROR_RETURN_VALUE_IF(_playerIndex < 0 || _playerIndex >= MESH_SKELETON_ANIMATOR_PLAYERS_COUNT, false, "PlayerIndex is invalid - %d", _playerIndex);

        MeshSkeletonAnimatorPtr const& animator = _component->castRaw<SkinnedMeshSkeleton>()->getAnimator();
        MeshSkeletonAnimatorPlayerPtr const& player = animator->getPlayer(_playerIndex);
        if (!player)
            return false;

        _outCurrentTime = player->getCurrentTime();
        return true;
    }

    //////////////////////////////////////////
    inline void SkinnedMeshSkeletonPlayerRewindTo(
        Component* _component,
        S32 _playerIndex,
        F32 _time)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(SkinnedMeshSkeleton);
        MAZE_ERROR_RETURN_IF(_playerIndex < 0 || _playerIndex >= MESH_SKELETON_ANIMATOR_PLAYERS_COUNT, "PlayerIndex is invalid - %d", _playerIndex);

        MeshSkeletonAnimatorPtr const& animator = _component->castRaw<SkinnedMeshSkeleton>()->getAnimator();
        MeshSkeletonAnimatorPlayerPtr const& player = animator->getPlayer(_playerIndex);
        if (!player)
            return;

        player->rewindTo(_time);
    }

    //////////////////////////////////////////
    inline void SkinnedMeshSkeletonPlayerStop(
        Component* _component,
        S32 _playerIndex)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(SkinnedMeshSkeleton);
        MAZE_ERROR_RETURN_IF(_playerIndex < 0 || _playerIndex >= MESH_SKELETON_ANIMATOR_PLAYERS_COUNT, "PlayerIndex is invalid - %d", _playerIndex);

        MeshSkeletonAnimatorPtr const& animator = _component->castRaw<SkinnedMeshSkeleton>()->getAnimator();
        MeshSkeletonAnimatorPlayerPtr const& player = animator->getPlayer(_playerIndex);
        if (!player)
            return;

        player->stop();
    }

    //////////////////////////////////////////
    inline F32 SkinnedMeshSkeletonGetAnimationSpeed(Component* _component)
    {
        MAZE_ERROR_RETURN_VALUE_IF(_component->getClassUID() != ClassInfo<SkinnedMeshSkeleton>::UID(), 0.0f, "Component is not SkinnedMeshSkeleton!");

        MeshSkeletonAnimatorPtr const& animator = _component->castRaw<SkinnedMeshSkeleton>()->getAnimator();
        return animator->getAnimationSpeed();
    }

    //////////////////////////////////////////
    inline void SkinnedMeshSkeletonSetAnimationSpeed(
        Component* _component,
        F32 _animationSpeed)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(SkinnedMeshSkeleton);

        MeshSkeletonAnimatorPtr const& animator = _component->castRaw<SkinnedMeshSkeleton>()->getAnimator();
        animator->setAnimationSpeed(_animationSpeed);
    }

    //////////////////////////////////////////
    inline S32 SkinnedMeshSkeletonFindBoneIndex(
        Component* _component,
        MonoString* _boneName)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT_RETURN_VALUE(SkinnedMeshSkeleton, -1);

        MeshSkeletonAnimatorPtr const& animator = _component->castRaw<SkinnedMeshSkeleton>()->getAnimator();
        if (!animator)
            return -1;

        MeshSkeletonPtr const& skeleton = animator->getSkeleton();
        if (!skeleton)
            return -1;

        Char* cstr = mono_string_to_utf8(_boneName);
        MeshSkeleton::BoneIndex boneIndex = skeleton->findBoneIndex(HashedCString(cstr));
        mono_free(cstr);

        return (S32)boneIndex;
    }

    //////////////////////////////////////////
    inline bool SkinnedMeshSkeletonGetBoneWorldPositionByIndex(
        Component* _component,
        S32 _boneIndex,
        Vec3F& _outPosition)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT_RETURN_VALUE(SkinnedMeshSkeleton, false);

        if (_boneIndex < 0)
            return false;

        MeshSkeletonAnimatorPtr const& animator = _component->castRaw<SkinnedMeshSkeleton>()->getAnimator();
        if (!animator)
            return false;

        MeshSkeletonPtr const& skeleton = animator->getSkeleton();
        if (!skeleton)
            return false;

        Vector<TMat> const& bonesGlobalTransforms = animator->getBonesGlobalTransforms();
        if ((Size)_boneIndex >= bonesGlobalTransforms.size())
            return false;

        Transform3D* transform3D = _component->getEntityRaw()->getComponentRaw<Transform3D>();
        if (!transform3D)
            return false;

        TMat boneWorldTm = transform3D->getWorldTransform().transform(
            skeleton->getRootTransform().transform(bonesGlobalTransforms[_boneIndex]));

        _outPosition = boneWorldTm.getTranslation();
        return true;
    }

    //////////////////////////////////////////
    inline bool SkinnedMeshSkeletonGetBoneWorldPosition(
        Component* _component,
        MonoString* _boneName,
        Vec3F& _outPosition)
    {
        S32 boneIndex = SkinnedMeshSkeletonFindBoneIndex(_component, _boneName);
        if (boneIndex < 0)
            return false;

        return SkinnedMeshSkeletonGetBoneWorldPositionByIndex(_component, boneIndex, _outPosition);
    }


    //////////////////////////////////////////
    inline void LineRenderer2DGetWidth(Component* _component, F32& _outValue)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(LineRenderer2D);
        _outValue = _component->castRaw<LineRenderer2D>()->getWidth();
    }

    //////////////////////////////////////////
    inline void LineRenderer2DSetWidth(Component* _component, F32 _value)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(LineRenderer2D);
        _component->castRaw<LineRenderer2D>()->setWidth(_value);
    }

    //////////////////////////////////////////
    inline void LineRenderer2DGetFeatherWidth(Component* _component, F32& _outValue)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(LineRenderer2D);
        _outValue = _component->castRaw<LineRenderer2D>()->getFeatherWidth();
    }

    //////////////////////////////////////////
    inline void LineRenderer2DSetFeatherWidth(Component* _component, F32 _value)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(LineRenderer2D);
        _component->castRaw<LineRenderer2D>()->setFeatherWidth(_value);
    }

    //////////////////////////////////////////
    inline void LineRenderer2DGetColor(Component* _component, U32& _outColor)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(LineRenderer2D);
        _outColor = ColorU32::FromVec4F32(_component->castRaw<LineRenderer2D>()->getColor().evaluate(0.0f)).toRGBA_U8();
    }

    //////////////////////////////////////////
    inline void LineRenderer2DSetColor(Component* _component, U32 _color)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(LineRenderer2D);
        _component->castRaw<LineRenderer2D>()->setColor(ColorF128(ColorU32(_color)));
    }

    //////////////////////////////////////////
    inline void LineRenderer2DSetPositions(Component* _component, MonoArray* _positions, S32 _count)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(LineRenderer2D);

        LineRenderer2D* lineRenderer = _component->castRaw<LineRenderer2D>();
        if (!_positions || _count <= 0)
        {
            lineRenderer->clear();
            return;
        }

        Size count = Math::Min((Size)_count, (Size)mono_array_length(_positions));
        lineRenderer->setPositions(mono_array_addr(_positions, Vec2F, 0), count);
    }


    //////////////////////////////////////////
    inline void SpriteRenderer2DSetMaterial(Component* _component, S32 _resourceId)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(SpriteRenderer2D);

        Material* material = Material::GetResourceFast(_resourceId);
        _component->castRaw<SpriteRenderer2D>()->setMaterial(material ? material->getSharedPtr() : MaterialPtr());
    }

    //////////////////////////////////////////
    inline void SpriteRenderer2DGetMaterial(Component* _component, S32& _outResourceId)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(SpriteRenderer2D);

        MaterialPtr const& material = _component->castRaw<SpriteRenderer2D>()->getMaterial();
        _outResourceId = material ? material->getResourceId() : c_invalidResourceId;
    }

    //////////////////////////////////////////
    inline void SpriteRenderer2DSetSprite(Component* _component, S32 _resourceId)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(SpriteRenderer2D);

        Sprite* sprite = Sprite::GetResourceFast(_resourceId);
        _component->castRaw<SpriteRenderer2D>()->setSprite(sprite ? sprite->getSharedPtr() : SpritePtr());
    }

    //////////////////////////////////////////
    inline void SpriteRenderer2DGetColor(Component* _component, U32& _outColor)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(SpriteRenderer2D);
        _outColor = _component->castRaw<SpriteRenderer2D>()->getColor().toRGBA_U8();
    }

    //////////////////////////////////////////
    inline void SpriteRenderer2DSetColor(Component* _component, U32 _color)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(SpriteRenderer2D);

        _component->castRaw<SpriteRenderer2D>()->setColor(ColorU32(_color));
    }

    //////////////////////////////////////////
    inline void SpriteRenderer2DGetSprite(Component* _component, S32& _outResourceId)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(SpriteRenderer2D);

        SpritePtr const& sprite = _component->castRaw<SpriteRenderer2D>()->getSprite();        
        _outResourceId = sprite ? sprite->getResourceId() : c_invalidResourceId;
    }

    //////////////////////////////////////////
    inline void Camera3DGetAspectRatio(Component* _component, F32& _outValue)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(Camera3D);
        _outValue = _component->castRaw<Camera3D>()->getAspectRatio();
    }

    //////////////////////////////////////////
    inline void Camera3DGetOrthographicSize(Component* _component, F32& _outValue)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(Camera3D);
        _outValue = _component->castRaw<Camera3D>()->getOrthographicSize();
    }

    //////////////////////////////////////////
    inline void Camera3DSetOrthographicSize(Component* _component, F32 _value)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(Camera3D);
        _component->castRaw<Camera3D>()->setOrthographicSize(_value);
    }

    //////////////////////////////////////////
    inline void Camera3DGetNearZ(Component* _component, F32& _outValue)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(Camera3D);
        _outValue = _component->castRaw<Camera3D>()->getNearZ();
    }

    //////////////////////////////////////////
    inline void Camera3DSetNearZ(Component* _component, F32 _value)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(Camera3D);
        _component->castRaw<Camera3D>()->setNearZ(_value);
    }

    //////////////////////////////////////////
    inline void Camera3DGetFarZ(Component* _component, F32& _outValue)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(Camera3D);
        _outValue = _component->castRaw<Camera3D>()->getFarZ();
    }

    //////////////////////////////////////////
    inline void Camera3DSetFarZ(Component* _component, F32 _value)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(Camera3D);
        _component->castRaw<Camera3D>()->setFarZ(_value);
    }

    //////////////////////////////////////////
    inline void Camera3DGetRenderMask(Component* _component, S32& _outValue)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(Camera3D);
        _outValue = _component->castRaw<Camera3D>()->getRenderMask();
    }

    //////////////////////////////////////////
    inline void Camera3DSetRenderMask(Component* _component, S32 _value)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(Camera3D);
        _component->castRaw<Camera3D>()->setRenderMask(_value);
    }

    //////////////////////////////////////////
    inline void Camera3DGetRenderTarget(Component* _component, S32& _outValue)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(Camera3D);
        RenderTargetPtr const& renderTarget = _component->castRaw<Camera3D>()->getRenderTarget();
        _outValue = renderTarget ? renderTarget->getResourceId() : c_invalidResourceId;
    }

    //////////////////////////////////////////
    inline void Camera3DSetRenderTarget(Component* _component, S32 _resourceId)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(Camera3D);

        RenderTarget* renderTarget = RenderWindow::GetResourceFast(_resourceId);
        _component->castRaw<Camera3D>()->setRenderTarget(renderTarget ? renderTarget->getSharedPtr() : nullptr);
    }

    //////////////////////////////////////////
    inline void Camera3DConvertViewportCoordsToRay(Component* _component, Vec2F const& _positionV, Ray& _ray)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(Camera3D);

        _ray = _component->castRaw<Camera3D>()->convertViewportCoordsToRay(_positionV);
    }

    //////////////////////////////////////////
    inline void Camera3DConvertWorldCoordsToViewportCoords(Component* _component, Vec3F const& _positionWS, Vec2F& _outPositionV)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(Camera3D);

        _outPositionV = _component->castRaw<Camera3D>()->convertWorldCoordsToViewportCoords(_positionWS);
    }

    //////////////////////////////////////////
    inline void Light3DGetRadius(Component* _component, F32& _outValue)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(Light3D);
        _outValue = _component->castRaw<Light3D>()->getRadius();
    }

    //////////////////////////////////////////
    inline void Light3DSetRadius(Component* _component, F32 _value)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(Light3D);
        _component->castRaw<Light3D>()->setRadius(_value);
    }

    //////////////////////////////////////////
    inline S32 CreateSubMesh()
    {
        SubMeshPtr subMesh = SubMesh::Create();
        subMesh->setName("Mono Mesh");
        subMesh.incRef();
        return subMesh->getResourceId();
    }

    //////////////////////////////////////////
    inline void DestroySubMesh(S32 _subMeshId)
    {
        TaskManager::GetInstancePtr()->addMainThreadTask(
            [_subMeshId]()
            {
                if (SubMesh* subMesh = SubMesh::GetResourceFast(_subMeshId))
                    subMesh->getSharedPtr().decRef();
            });
    }

    //////////////////////////////////////////
    inline void SubMeshSetRenderDrawTopology(
        S32 _subMeshId,
        S32 _topology)
    {
        if (SubMesh* subMesh = SubMesh::GetResourceUnsafe(_subMeshId))
            subMesh->setRenderDrawTopology((RenderDrawTopology)_topology);
    }

    //////////////////////////////////////////
    inline void SubMeshSetIndicesU16(
        S32 _subMeshId,
        U16 const* _indices,
        S32 _count)
    {
        if (SubMesh* subMesh = SubMesh::GetResourceUnsafe(_subMeshId))
            subMesh->setIndices(_indices, (Size)_count);
    }

    //////////////////////////////////////////
    inline void SubMeshSetIndicesU32(
        S32 _subMeshId,
        U32 const* _indices,
        S32 _count)
    {
        if (SubMesh* subMesh = SubMesh::GetResourceUnsafe(_subMeshId))
            subMesh->setIndices(_indices, (Size)_count);
    }

    //////////////////////////////////////////
    inline void SubMeshSetPositions(
        S32 _subMeshId,
        Vec3F const* _positions,
        S32 _count)
    {
        if (SubMesh* subMesh = SubMesh::GetResourceUnsafe(_subMeshId))
            subMesh->setPositions(_positions, (Size)_count);
    }

    //////////////////////////////////////////
    inline void SubMeshSetNormals(
        S32 _subMeshId,
        Vec3F const* _normals,
        S32 _count)
    {
        if (SubMesh* subMesh = SubMesh::GetResourceUnsafe(_subMeshId))
            subMesh->setNormals(_normals, (Size)_count);
    }

    //////////////////////////////////////////
    inline void SubMeshSetTangents(
        S32 _subMeshId,
        Vec3F const* _tangents,
        S32 _count)
    {
        if (SubMesh* subMesh = SubMesh::GetResourceUnsafe(_subMeshId))
            subMesh->setTangents(_tangents, (Size)_count);
    }

    //////////////////////////////////////////
    inline void SubMeshSetBitangents(
        S32 _subMeshId,
        Vec3F const* _bitangents,
        S32 _count)
    {
        if (SubMesh* subMesh = SubMesh::GetResourceUnsafe(_subMeshId))
            subMesh->setBitangents(_bitangents, (Size)_count);
    }

    //////////////////////////////////////////
    inline void SubMeshSetColors(
        S32 _subMeshId,
        Vec4F const* _colors,
        S32 _count)
    {
        if (SubMesh* subMesh = SubMesh::GetResourceUnsafe(_subMeshId))
            subMesh->setColors(_colors, (Size)_count);
    }

    //////////////////////////////////////////
    inline void SubMeshSetTexCoordsVec2F(
        S32 _subMeshId,
        S32 _uvIndex,
        Vec2F const* _uv,
        S32 _count)
    {
        if (SubMesh* subMesh = SubMesh::GetResourceUnsafe(_subMeshId))
            subMesh->setTexCoords(_uvIndex, _uv, (Size)_count);
    }

    //////////////////////////////////////////
    inline void SubMeshSetTexCoordsVec4F(
        S32 _subMeshId,
        S32 _uvIndex,
        Vec4F const* _uv,
        S32 _count)
    {
        if (SubMesh* subMesh = SubMesh::GetResourceUnsafe(_subMeshId))
            subMesh->setTexCoords(_uvIndex, _uv, (Size)_count);
    }

    //////////////////////////////////////////
    inline void SubMeshSetBlendWeights(
        S32 _subMeshId,
        Vec4F const* _blendWeights,
        S32 _count)
    {
        if (SubMesh* subMesh = SubMesh::GetResourceUnsafe(_subMeshId))
            subMesh->setBlendWeights(_blendWeights, (Size)_count);
    }

    //////////////////////////////////////////
    inline void SubMeshSetBlendIndices(
        S32 _subMeshId,
        Vec4F const* _blendIndices,
        S32 _count)
    {
        if (SubMesh* subMesh = SubMesh::GetResourceUnsafe(_subMeshId))
            subMesh->setBlendIndices(_blendIndices, (Size)_count);
    }

    //////////////////////////////////////////
    inline S32 CreateMesh()
    {
        MeshPtr mesh = Mesh::Create();
        mesh.incRef();
        return mesh->getResourceId();
    }

    //////////////////////////////////////////
    inline void DestroyMesh(S32 _meshId)
    {
        TaskManager::GetInstancePtr()->addMainThreadTask(
            [_meshId]()
            {
                if (Mesh* mesh = Mesh::GetResourceFast(_meshId))
                    mesh->getSharedPtr().decRef();
            });
    }

    //////////////////////////////////////////
    inline void MeshAddSubMesh(S32 _meshId, S32 _subMeshId)
    {
        if (Mesh* mesh = Mesh::GetResourceFast(_meshId))
            if (SubMesh* subMesh = SubMesh::GetResourceFast(_subMeshId))
                mesh->addSubMesh(subMesh->getSharedPtr());
    }

    //////////////////////////////////////////
    inline void MeshClear(S32 _meshId)
    {
        if (Mesh* mesh = Mesh::GetResourceFast(_meshId))
            mesh->clear();
    }

    //////////////////////////////////////////
    inline S32 CreateRenderMesh()
    {
        RenderMeshPtr renderMesh = RenderMesh::Create();
        renderMesh->setName(MAZE_HS("Mono Mesh"));
        renderMesh.incRef();
        // Debug::Log("Mono Mesh created(%x).", renderMesh.get());
        return renderMesh->getResourceId();
    }

    //////////////////////////////////////////
    inline void DestroyRenderMesh(S32 _renderMeshId)
    {
        TaskManager::GetInstancePtr()->addMainThreadTask(
            [_renderMeshId]()
            {
                if (RenderMesh* renderMesh = RenderMesh::GetResourceFast(_renderMeshId))
                {
                    // Debug::Log("Mono Mesh destroyed(%x).", renderMesh);
                    renderMesh->getSharedPtr().decRef();
                }
            });
    }

    //////////////////////////////////////////
    inline void RenderMeshLoadFromMesh(S32 _renderMeshId, S32 _meshId)
    {
        if (RenderMesh* renderMesh = RenderMesh::GetResourceFast(_renderMeshId))
            if (Mesh* mesh = Mesh::GetResourceFast(_meshId))
                renderMesh->loadFromMesh(mesh->getSharedPtr());
    }

    //////////////////////////////////////////
    inline void RenderMeshClear(S32 _renderMeshId)
    {
        if (RenderMesh* renderMesh = RenderMesh::GetResourceFast(_renderMeshId))
            renderMesh->clear();
    }

    //////////////////////////////////////////
    inline bool RenderMeshIsValid(S32 _renderMeshId)
    {
        RenderMesh* renderMesh = RenderMesh::GetResourceFast(_renderMeshId);
        return !!renderMesh;
    }

    //////////////////////////////////////////
    inline bool RenderMeshGetId(MonoString* _renderMeshName, S32& _outValue)
    {
        Char* cstr = mono_string_to_utf8(_renderMeshName);
        RenderMeshPtr const& renderMesh = RenderMeshManager::GetCurrentInstancePtr()->getOrLoadRenderMesh(HashedCString(cstr));
        mono_free(cstr);
        if (renderMesh)
        {
            _outValue = renderMesh->getResourceId();
            return true;
        }
        else
        {
            _outValue = c_invalidResourceId;
            return false;
        }
    }

    //////////////////////////////////////////
    inline F32 RenderMeshCalculateBoundingSphereRadius(S32 _renderMeshId)
    {
        if (RenderMesh* renderMesh = RenderMesh::GetResourceFast(_renderMeshId))
            return renderMesh->calculateBoundingSphereRadius();
        return 0.0f;
    }

    //////////////////////////////////////////
    inline bool RenderMeshTraceRay(S32 _renderMeshId, Vec3F const& _origin, Vec3F const& _direction, F32 &_t)
    {
        if (RenderMesh* renderMesh = RenderMesh::GetResourceFast(_renderMeshId))
            return renderMesh->traceRay(_origin, _direction, _t);
        return false;
    }

    //////////////////////////////////////////
    inline bool RenderMeshTraceRayTexCoords0(S32 _renderMeshId, Vec3F const& _origin, Vec3F const& _direction, F32 &_t, Vec2F& _outTexCoords0)
    {
        if (RenderMesh* renderMesh = RenderMesh::GetResourceFast(_renderMeshId))
            return renderMesh->traceRay(_origin, _direction, _t, &_outTexCoords0);
        return false;
    }

    //////////////////////////////////////////
    inline S32 CreateRenderWindow(
        Vec2U const& _size,
        MonoString* _title,
        bool _resizable,
        Vec2U const& _minSize)
    {
        Char* titleUtf8 = mono_string_to_utf8(_title);

        WindowParams::Flags flags = WindowParams::Flags(WindowStyleFlags::Titlebar | WindowStyleFlags::CloseButton | WindowStyleFlags::Background);
        if (_resizable)
            flags = WindowParams::Flags(flags | WindowStyleFlags::Resizable | WindowStyleFlags::MinimizeButton | WindowStyleFlags::MaximizeButton);

        RenderWindowParams params;
        params.windowParams =
            WindowParams::Create(
                _size,
                32,
                titleUtf8,
                WindowMode::Windowed,
                false,
                0,
                0,
                flags);
        params.windowParams->minClientSize = _minSize;

        mono_free(titleUtf8);

        RenderWindowPtr renderWindow = RenderWindow::Create(params);
        renderWindow.incRef();
        return renderWindow->getResourceId();
    }

    //////////////////////////////////////////
    inline void DestroyRenderWindow(S32 _resourceId)
    {
        auto func =
            [_resourceId]()
            {
                if (RenderWindow* renderTarget = (RenderWindow*)RenderWindow::GetResourceFast(_resourceId))
                    renderTarget->getSharedPtr().decRef();
            };


        if (TaskManager::IsMainThread())
            func();
        else
            TaskManager::GetInstancePtr()->addMainThreadTask(func);
    }

    //////////////////////////////////////////
    inline bool RenderWindowGetFocused(S32 _resourceId)
    {
        RenderWindow* renderWindow = (RenderWindow*)RenderWindow::GetResourceFast(_resourceId);
        return renderWindow && renderWindow->getFocused();
    }

    //////////////////////////////////////////
    inline S32 EcsRenderSceneGetRenderTarget(Component* _component)
    {
        EcsRenderScene* scene = _component->getEntityRaw()->getEcsScene()->castRaw<EcsRenderScene>();
        return scene->getRenderTarget()->getResourceId();
    }

    //////////////////////////////////////////
    inline void CanvasGetRenderTarget(Component* _component, S32& _outValue)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(Canvas);
        RenderTargetPtr const& renderTarget = _component->castRaw<Canvas>()->getRenderTarget();
        _outValue = renderTarget ? renderTarget->getResourceId() : c_invalidResourceId;
    }

    //////////////////////////////////////////
    inline void CanvasSetRenderTarget(Component* _component, S32 _resourceId)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(Canvas);

        RenderTarget* renderTarget = RenderWindow::GetResourceFast(_resourceId);
        _component->castRaw<Canvas>()->setRenderTarget(renderTarget ? renderTarget->getSharedPtr() : nullptr);
    }

    //////////////////////////////////////////
    inline void CanvasGetRenderTargetRect(Component* _component, Rect2F& _outValue)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(Canvas);
        _outValue = _component->castRaw<Canvas>()->getRenderTargetRect();
    }

    //////////////////////////////////////////
    inline void CanvasConvertRenderTargetCoordsToViewportCoords(
        Component* _component,
        Vec2F const& _renderTargetPosition,
        Vec2F& _outValue)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(Canvas);
        _outValue = _component->castRaw<Canvas>()->convertRenderTargetCoordsToViewportCoords(_renderTargetPosition);
    }

    //////////////////////////////////////////
    inline void CanvasConvertViewportCoordsToRenderTargetCoords(
        Component* _component,
        Vec2F const& _viewportPosition,
        Vec2F& _outValue)
    {
        MAZE_MONO_BIND_VALIDATE_COMPONENT(Canvas);
        _outValue = _component->castRaw<Canvas>()->convertViewportCoordsToRenderTargetCoords(_viewportPosition);
    }    

    //////////////////////////////////////////
    inline void AbstractTextRendererGetText(Component* _component, MonoString* _text)
    {
        MAZE_ERROR_RETURN_IF(!_component->getMetaClass()->isInheritedFrom<AbstractTextRenderer>(), "Component is not AbstractTextRenderer!");
        String const& text = _component->castRaw<AbstractTextRenderer>()->getText();
        mono_string_new(MonoEngine::GetMonoDomain(), text.c_str());
    }

    //////////////////////////////////////////
    inline void AbstractTextRendererSetText(Component* _component, MonoString* _text)
    {
        MAZE_ERROR_RETURN_IF(!_component->getMetaClass()->isInheritedFrom<AbstractTextRenderer>(), "Component is not AbstractTextRenderer!");
        Char* cstr = mono_string_to_utf8(_text);
        _component->castRaw<AbstractTextRenderer>()->setText(cstr);
        mono_free(cstr);
    }

    //////////////////////////////////////////
    inline bool GlobalShaderUniformIdIsValid(S32 _globalShaderUniformId)
    {
        GlobalShaderUniform* uniform = GlobalShaderUniform::GetResourceFast(_globalShaderUniformId);
        return !!uniform;
    }

    //////////////////////////////////////////
    inline S32 GlobalShaderUniformEnsure(MonoString* _name)
    {
        S32 result = -1;

        Char* cstr = mono_string_to_utf8(_name);

        GlobalShaderUniformPtr const& uniform = ShaderManager::GetCurrentInstancePtr()->ensureGlobalShaderUniform(
            HashedCString(cstr));
        if (uniform)
            result = uniform->getResourceId();

        mono_free(cstr);

        return result;
    }

    //////////////////////////////////////////
    #define IMPLEMENT_GLOBAL_SHADER_UNIFORM_SET(DType)                                \
        inline void GlobalShaderUniformSet ## DType (S32 _id, DType const& _value)    \
        {                                                                             \
            if (GlobalShaderUniform* uniform = GlobalShaderUniform::GetResourceFast(_id)) \
                uniform->setValue(_value);                                            \
        }
    IMPLEMENT_GLOBAL_SHADER_UNIFORM_SET(S32);
    IMPLEMENT_GLOBAL_SHADER_UNIFORM_SET(F32);
    IMPLEMENT_GLOBAL_SHADER_UNIFORM_SET(F64);
    IMPLEMENT_GLOBAL_SHADER_UNIFORM_SET(Bool);
    IMPLEMENT_GLOBAL_SHADER_UNIFORM_SET(Vec2F);
    IMPLEMENT_GLOBAL_SHADER_UNIFORM_SET(Vec3F);
    IMPLEMENT_GLOBAL_SHADER_UNIFORM_SET(Vec4F);
    IMPLEMENT_GLOBAL_SHADER_UNIFORM_SET(Vec2S);
    IMPLEMENT_GLOBAL_SHADER_UNIFORM_SET(Vec3S);
    IMPLEMENT_GLOBAL_SHADER_UNIFORM_SET(Vec4S);
    IMPLEMENT_GLOBAL_SHADER_UNIFORM_SET(Vec2U);
    IMPLEMENT_GLOBAL_SHADER_UNIFORM_SET(Vec3U);
    IMPLEMENT_GLOBAL_SHADER_UNIFORM_SET(Vec4U);
    IMPLEMENT_GLOBAL_SHADER_UNIFORM_SET(Vec2B);
    IMPLEMENT_GLOBAL_SHADER_UNIFORM_SET(Vec3B);
    IMPLEMENT_GLOBAL_SHADER_UNIFORM_SET(Vec4B);
    IMPLEMENT_GLOBAL_SHADER_UNIFORM_SET(Mat3F);
    IMPLEMENT_GLOBAL_SHADER_UNIFORM_SET(Mat4F);
    IMPLEMENT_GLOBAL_SHADER_UNIFORM_SET(TMat);

    inline void GlobalShaderUniformSetColorF128(S32 _id, Vec4F const& _value)
    {
        if (GlobalShaderUniform* uniform = GlobalShaderUniform::GetResourceFast(_id))
            uniform->setValue(ColorF128(_value));
    }

    //////////////////////////////////////////
    inline void GlobalShaderUniformSetTexture2D(S32 _id, S32 _texture2DId)
    {
        if (GlobalShaderUniform* uniform = GlobalShaderUniform::GetResourceFast(_id))
            uniform->setValue(Texture2D::GetResourceFast(_texture2DId));
    }


    //////////////////////////////////////////
    inline void GlobalShaderUniformApplyImmediate(S32 _id)
    {
        if (GlobalShaderUniform* uniform = GlobalShaderUniform::GetResourceFast(_id))
            uniform->applyImmediate();
    }


    //////////////////////////////////////////
    inline bool MaterialIsValid(S32 _materialId)
    {
        Material* material = Material::GetResourceFast(_materialId);
        return !!material;
    }

    //////////////////////////////////////////
    inline bool MaterialGetId(MonoString* _materialName, S32& _outValue)
    {
        if (!_materialName)
        {
            _outValue = c_invalidResourceId;
            return false;
        }

        Char* cstr = mono_string_to_utf8(_materialName);
        MaterialPtr const& material = MaterialManager::GetCurrentInstance()->getOrLoadMaterial(HashedCString(cstr));
        mono_free(cstr);
        if (material)
        {
            _outValue = material->getResourceId();
            return true;
        }
        else
        {
            _outValue = c_invalidResourceId;
            return false;
        }
    }

    //////////////////////////////////////////
    inline S32 MaterialCreateCopy(S32 _materialId)
    {
        Material* material = Material::GetResourceFast(_materialId);
        if (material == nullptr)
            return c_invalidResourceId;

        MaterialPtr materialCopy = material->createCopy();
        materialCopy->setName(HashedString("Mono Material - " + material->getName().getString()));
        materialCopy.incRef();
        // Debug::Log("Mono Material created(%x).", materialCopy.get());
        return materialCopy->getResourceId();
    }

    //////////////////////////////////////////
    inline void DestroyMaterial(S32 _materialId)
    {
        TaskManager::GetInstancePtr()->addMainThreadTask(
            [_materialId]()
            {
                if (Material* material = Material::GetResourceFast(_materialId))
                {
                    // Debug::Log("Mono Material destroyed(%x).", material);
                    material->getSharedPtr().decRef();
                }
            });
    }

    //////////////////////////////////////////
    inline S32 MaterialEnsureUniformIndex(S32 _materialId, MonoString* _name)
    {
        if (Material* material = Material::GetResourceFast(_materialId))
        {
            Char* cstr = mono_string_to_utf8(_name);
            ShaderUniformVariantPtr const& shaderUniformVariant = material->ensureUniform(HashedCString(cstr));
            mono_free(cstr);

            Size index = material->getUniforms().find(shaderUniformVariant) - material->getUniforms().begin();
            return (S32)index;
        }

        return -1;
    }

    //////////////////////////////////////////
    #define IMPLEMENT_MATERIAL_UNIFORM_SET(DType)                                                             \
        inline void MaterialUniformSet ## DType (S32 _materialId, S32 _uniformId, DType const& _value)        \
        {                                                                                                     \
            if (Material* material = Material::GetResourceFast(_materialId))                                      \
            {                                                                                                 \
                ShaderUniformVariantPtr const& uniform = material->getUniform(_uniformId);                    \
                if (uniform)                                                                                  \
                    uniform->set(_value);                                                                     \
            }                                                                                                 \
        }
    IMPLEMENT_MATERIAL_UNIFORM_SET(S32);
    IMPLEMENT_MATERIAL_UNIFORM_SET(F32);
    IMPLEMENT_MATERIAL_UNIFORM_SET(F64);
    IMPLEMENT_MATERIAL_UNIFORM_SET(Bool);
    IMPLEMENT_MATERIAL_UNIFORM_SET(Vec2F);
    IMPLEMENT_MATERIAL_UNIFORM_SET(Vec3F);
    IMPLEMENT_MATERIAL_UNIFORM_SET(Vec4F);
    IMPLEMENT_MATERIAL_UNIFORM_SET(Vec2S);
    IMPLEMENT_MATERIAL_UNIFORM_SET(Vec3S);
    IMPLEMENT_MATERIAL_UNIFORM_SET(Vec4S);
    IMPLEMENT_MATERIAL_UNIFORM_SET(Vec2U);
    IMPLEMENT_MATERIAL_UNIFORM_SET(Vec3U);
    IMPLEMENT_MATERIAL_UNIFORM_SET(Vec4U);
    IMPLEMENT_MATERIAL_UNIFORM_SET(Vec2B);
    IMPLEMENT_MATERIAL_UNIFORM_SET(Vec3B);
    IMPLEMENT_MATERIAL_UNIFORM_SET(Vec4B);
    IMPLEMENT_MATERIAL_UNIFORM_SET(Mat3F);
    IMPLEMENT_MATERIAL_UNIFORM_SET(Mat4F);
    IMPLEMENT_MATERIAL_UNIFORM_SET(TMat);


    //////////////////////////////////////////
    inline void MaterialUniformSetColorF128(S32 _materialId, S32 _uniformId, Vec4F const& _value)
    {
        if (Material* material = Material::GetResourceFast(_materialId))
        {
            ShaderUniformVariantPtr const& uniform = material->getUniform(_uniformId);
            if (uniform)
                uniform->set(ColorF128(_value));
        }
    }

    //////////////////////////////////////////
    inline void MaterialUniformSetTexture2D(S32 _materialId, S32 _uniformId, S32 _texture2DId)
    {
        if (Material* material = Material::GetResourceFast(_materialId))
        {
            ShaderUniformVariantPtr const& uniform = material->getUniform(_uniformId);
            if (uniform)
            {
                if (Texture2D* texture2D = Texture2D::GetResourceFast(_texture2DId))
                    uniform->set(texture2D);
            }
        }
    }


    //////////////////////////////////////////
    inline S32 MaterialGetUniformTexture2D(S32 _materialId, MonoString* _name)
    {
        Material* material = Material::GetResourceFast(_materialId);
        if (!material || !_name)
            return c_invalidResourceId;

        Char* cstr = mono_string_to_utf8(_name);
        HashedCString name(cstr);
        S32 result = c_invalidResourceId;
        if (material->hasUniform(name))
        {
            ShaderUniformVariantPtr const& uniform = material->getUniform(name);
            if (uniform && uniform->getType() == ShaderUniformType::UniformTexture2D)
                if (Texture2D* texture = uniform->getTexture2DRaw())
                    result = texture->getResourceId();
        }
        mono_free(cstr);

        return result;
    }

    //////////////////////////////////////////
    inline void MaterialSetShaderFeatureEnabled(S32 _materialId, MonoString* _name, bool _enabled)
    {
        Material* material = Material::GetResourceFast(_materialId);
        if (!material || !_name)
            return;

        Char* cstr = mono_string_to_utf8(_name);
        ShaderFeature feature;
        feature.name = cstr;
        feature.enabled = _enabled;
        mono_free(cstr);

        for (Size i = 0, in = material->getRenderPassesCount(RenderPassType::Default); i < in; ++i)
            if (RenderPassPtr const& renderPass = material->getRenderPass(RenderPassType::Default, i))
                renderPass->setShaderFeature(feature);
    }

    //////////////////////////////////////////
    inline bool MaterialIsShaderFeatureEnabled(S32 _materialId, MonoString* _name)
    {
        Material* material = Material::GetResourceFast(_materialId);
        if (!material || !_name)
            return false;

        Char* cstr = mono_string_to_utf8(_name);
        String name = cstr;
        mono_free(cstr);

        for (Size i = 0, in = material->getRenderPassesCount(RenderPassType::Default); i < in; ++i)
            if (RenderPassPtr const& renderPass = material->getRenderPass(RenderPassType::Default, i))
                if (ShaderFeature const* feature = renderPass->getShaderFeature(name))
                    if (feature->enabled)
                        return true;

        return false;
    }


    //////////////////////////////////////////
    inline S32 CreateTexture2D()
    {
        Texture2DPtr texture = Texture2D::Create();
        texture->setName("Mono Texture");
        texture.incRef();
        return texture->getResourceId();
    }

    //////////////////////////////////////////
    inline void DestroyTexture2D(S32 _textureId)
    {
        TaskManager::GetInstancePtr()->addMainThreadTask(
            [_textureId]()
        {
            if (Texture2D* texture = Texture2D::GetResourceFast(_textureId))
                texture->getSharedPtr().decRef();
        });
    }

    //////////////////////////////////////////
    inline S32 Texture2DReadAsPixelSheet(S32 _textureId)
    {
        if (Texture2D* texture = Texture2D::GetResourceFast(_textureId))
        {
            PixelSheet2D* sheet = MemoryBlockAllocationNew<PixelSheet2D>();
            if (texture->readAsPixelSheet(*sheet))
                return sheet->getResourceId();
            MemoryBlockAllocationDelete(sheet);
        }

        return c_invalidResourceId;
    }

    //////////////////////////////////////////
    inline void Texture2DLoad(S32 _textureId, S32 _pixelSheetId)
    {
        if (Texture2D* texture = Texture2D::GetResourceFast(_textureId))
            if (PixelSheet2D const* pixelSheet = PixelSheet2D::GetResourceFast(_pixelSheetId))
                texture->loadTexture(*pixelSheet);
    }

    //////////////////////////////////////////
    inline bool Texture2DLoadEmpty(S32 _textureId, S32 _width, S32 _height, S32 _pixelFormat)
    {
        MAZE_ERROR_RETURN_VALUE_IF(_width <= 0 || _height <= 0, false, "Invalid texture size: %dx%d", _width, _height);

        if (Texture2D* texture = Texture2D::GetResourceFast(_textureId))
            return texture->loadEmpty((U32)_width, (U32)_height, (PixelFormat::Enum)_pixelFormat);

        return false;
    }

    //////////////////////////////////////////
    inline void Texture2DGetSize(S32 _textureId, Vec2S& _outSize)
    {
        if (Texture2D* texture = Texture2D::GetResourceFast(_textureId))
            _outSize = texture->getSize();
        else
            _outSize = Vec2S::c_zero;
    }

    //////////////////////////////////////////
    inline MonoString* Texture2DGetName(S32 _textureId)
    {
        if (Texture2D* texture = Texture2D::GetResourceFast(_textureId))
            return mono_string_new(mono_domain_get(), texture->getName().c_str());
        return nullptr;
    }

    //////////////////////////////////////////
    inline void Texture2DReload(S32 _textureId)
    {
        if (Texture2D* texture = Texture2D::GetResourceFast(_textureId))
            texture->reload();
    }

    //////////////////////////////////////////
    inline void Texture2DSetFilters(S32 _textureId, S32 _minFilter, S32 _magFilter)
    {
        if (Texture2D* texture = Texture2D::GetResourceFast(_textureId))
        {
            texture->setMinFilter(TextureFilter((TextureFilter::Enum)_minFilter));
            texture->setMagFilter(TextureFilter((TextureFilter::Enum)_magFilter));
        }
    }

    //////////////////////////////////////////
    inline void Texture2DSetWrap(S32 _textureId, S32 _wrapS, S32 _wrapT)
    {
        if (Texture2D* texture = Texture2D::GetResourceFast(_textureId))
        {
            texture->setWrapS(TextureWrap((TextureWrap::Enum)_wrapS));
            texture->setWrapT(TextureWrap((TextureWrap::Enum)_wrapT));
        }
    }

    //////////////////////////////////////////
    // Uploads a tightly packed _width x _height block of _pixels into the texture at (_x, _y)
    inline void Texture2DCopyImageFrom(
        S32 _textureId,
        MonoArray* _pixels,
        S32 _pixelFormat,
        S32 _width,
        S32 _height,
        S32 _x,
        S32 _y,
        bool _sync)
    {
        MAZE_ERROR_RETURN_IF(!_pixels, "Pixels array is null!");
        MAZE_ERROR_RETURN_IF(_width <= 0 || _height <= 0 || _x < 0 || _y < 0, "Invalid copy rect!");

        Texture2D* texture = Texture2D::GetResourceFast(_textureId);
        if (!texture)
            return;

        Size requiredBytes = (Size)_width * (Size)_height * (Size)PixelFormat::GetBytesPerPixel((PixelFormat::Enum)_pixelFormat);
        Size arrayBytes = (Size)mono_array_length(_pixels);
        MAZE_ERROR_RETURN_IF(requiredBytes == 0 || arrayBytes < requiredBytes, "Pixels array is too small: %u < %u", (U32)arrayBytes, (U32)requiredBytes);

        texture->copyImageFrom(
            mono_array_addr(_pixels, U8, 0),
            (PixelFormat::Enum)_pixelFormat,
            (U32)_width,
            (U32)_height,
            (U32)_x,
            (U32)_y,
            _sync);
    }


    //////////////////////////////////////////
    inline S32 CreatePixelSheet2D()
    {
        PixelSheet2D* sheet = MemoryBlockAllocationNew<PixelSheet2D>();
        return sheet->getResourceId();
    }

    //////////////////////////////////////////
    inline S32 CreatePixelSheet2DFromAssetFile(MonoString* _assetFileName)
    {
        if (!_assetFileName)
            return c_invalidResourceId;

        Char* cstr = mono_string_to_utf8(_assetFileName);
        Vector<PixelSheet2D> pixelSheets = TextureManager::GetCurrentInstancePtr()->loadPixelSheets2D(String(cstr));
        mono_free(cstr);

        if (pixelSheets.empty() || pixelSheets[0].getWidth() == 0 || pixelSheets[0].getHeight() == 0)
            return c_invalidResourceId;

        PixelSheet2D* sheet = MemoryBlockAllocationNew<PixelSheet2D>();
        *sheet = eastl::move(pixelSheets[0]);
        return sheet->getResourceId();
    }

    //////////////////////////////////////////
    inline void DestroyPixelSheet2D(S32 _sheet2DId)
    {
        TaskManager::GetInstancePtr()->addMainThreadTask(
            [_sheet2DId]()
            {
                if (PixelSheet2D* sheet = PixelSheet2D::GetResourceFast(_sheet2DId))
                    MemoryBlockAllocationDelete<PixelSheet2D>(sheet);
            });
    }

    //////////////////////////////////////////
    inline void PixelSheet2DSaveToFileAsTGA(
        S32 _sheet2DId,
        MonoString* _filename,
        bool _resetAlpha)
    {
        if (PixelSheet2D const* sheet = PixelSheet2D::GetResourceFast(_sheet2DId))
        {
            Char* cstr = mono_string_to_utf8(_filename);
            PixelSheet2DHelper::SaveTGA(*sheet, cstr, _resetAlpha);
            mono_free(cstr);
        }
    }

    //////////////////////////////////////////
    inline void PixelSheet2DGetSize(
        S32 _sheet2DId,
        Vec2S& _outValue)
    {
        if (PixelSheet2D const* sheet = PixelSheet2D::GetResourceFast(_sheet2DId))
            _outValue = sheet->getSize();
    }

    //////////////////////////////////////////
    inline void PixelSheet2DSetSize(
        S32 _sheet2DId,
        Vec2S const& _value)
    {
        if (PixelSheet2D* sheet = PixelSheet2D::GetResourceFast(_sheet2DId))
            sheet->setSize(_value);
    }

    //////////////////////////////////////////
    inline S32 PixelSheet2DGetFormat(S32 _sheet2DId)
    {
        if (PixelSheet2D const* sheet = PixelSheet2D::GetResourceFast(_sheet2DId))
            return (S32)sheet->getFormat();
        return S32(PixelFormat::Unknown);
    }

    //////////////////////////////////////////
    inline void PixelSheet2DSetFormat(
        S32 _sheet2DId,
        S32 _format)
    {
        if (PixelSheet2D* sheet = PixelSheet2D::GetResourceFast(_sheet2DId))
            return sheet->setFormat(PixelFormat::Enum(_format));
    }

    //////////////////////////////////////////
    inline U32 PixelSheet2DGetPixelU32(
        S32 _sheet2DId,
        S32 _x,
        S32 _y)
    {
        if (PixelSheet2D const* sheet = PixelSheet2D::GetResourceFast(_sheet2DId))
        {
            MAZE_DEBUG_ASSERT(sheet->getBytesPerPixel() == 4);
            return *((U32 const*)sheet->getPixel(_x, _y));
        }

        return 0u;
    }

    //////////////////////////////////////////
    inline void PixelSheet2DSetPixelU32(
        S32 _sheet2DId,
        S32 _x,
        S32 _y,
        U32 _color)
    {
        if (PixelSheet2D* sheet = PixelSheet2D::GetResourceFast(_sheet2DId))
        {
            MAZE_DEBUG_ASSERT(sheet->getBytesPerPixel() == 4);
            sheet->setPixel(_x, _y, _color);
        }
    }

    //////////////////////////////////////////
    inline S32 PixelSheet2DGetDataSize(S32 _sheet2DId)
    {
        if (PixelSheet2D* sheet = PixelSheet2D::GetResourceFast(_sheet2DId))
            return (S32)sheet->getDataSize();
        return 0;
    }

    //////////////////////////////////////////
    inline bool PixelSheet2DCopyDataTo(S32 _sheet2DId, MonoArray* _bytes)
    {
        PixelSheet2D* sheet = PixelSheet2D::GetResourceFast(_sheet2DId);
        if (!sheet || !_bytes)
            return false;

        Size dataSize = sheet->getDataSize();
        MAZE_ERROR_RETURN_VALUE_IF((Size)mono_array_length(_bytes) < dataSize, false, "Bytes array is too small!");
        memcpy(mono_array_addr(_bytes, U8, 0), sheet->getDataRO(), dataSize);
        return true;
    }

    //////////////////////////////////////////
    inline bool PixelSheet2DCopyDataFrom(S32 _sheet2DId, MonoArray* _bytes)
    {
        PixelSheet2D* sheet = PixelSheet2D::GetResourceFast(_sheet2DId);
        if (!sheet || !_bytes)
            return false;

        Size dataSize = sheet->getDataSize();
        MAZE_ERROR_RETURN_VALUE_IF((Size)mono_array_length(_bytes) < dataSize, false, "Bytes array is too small!");
        memcpy(sheet->getDataRW(), mono_array_addr(_bytes, U8, 0), dataSize);
        return true;
    }

    //////////////////////////////////////////
    inline void PixelSheet2DFillU32(S32 _sheet2DId, U32 _color)
    {
        if (PixelSheet2D* sheet = PixelSheet2D::GetResourceFast(_sheet2DId))
            sheet->fill(ColorU32(_color));
    }

    //////////////////////////////////////////
    inline void PixelSheet2DBlend(S32 _sheet2DBaseId, S32 _sheet2DApplyId)
    {
        if (PixelSheet2D* sheetBase = PixelSheet2D::GetResourceFast(_sheet2DBaseId))
        {
            if (PixelSheet2D* sheetApply = PixelSheet2D::GetResourceFast(_sheet2DApplyId))
            {
                MAZE_ERROR_RETURN_IF(sheetBase->getFormat() != sheetApply->getFormat(), "Failed to blend pixel sheets because of different format %s vs %s",
                    PixelFormat::ToCString(sheetBase->getFormat()), PixelFormat::ToCString(sheetApply->getFormat()));

                MAZE_ERROR_RETURN_IF(sheetBase->getSize() != sheetApply->getSize(), "Failed to blend pixel sheets because of different size %dx%d vs %dx%d",
                    sheetBase->getSize().x, sheetBase->getSize().y, sheetApply->getSize().x, sheetApply->getSize().y);

                MAZE_ERROR_RETURN_IF(sheetBase->getFormat() != PixelFormat::RGBA_U8, "Failed to blend pixel sheets because of unsupported formal - %s", PixelFormat::ToCString(sheetBase->getFormat()));

                S32 bpp = sheetBase->getBytesPerPixel();
                Size pixelCount = sheetBase->getSize().x * sheetBase->getSize().y;

                U8* __restrict dst = sheetBase->getDataRW();
                U8 const* __restrict src = sheetApply->getDataRO();

                for (Size i = 0; i < pixelCount; ++i)
                {
                    U32& d = reinterpret_cast<U32&>(dst[i * bpp]);
                    U32  s = reinterpret_cast<U32 const&>(src[i * bpp]);

                    U32 r = ((d & 0xFFu) * (s & 0xFFu)) / 255u;
                    U32 g = (((d & 0xFF00u) >> 8) * ((s & 0xFF00u) >> 8)) / 255u;
                    U32 b = (((d & 0xFF0000u) >> 16) * ((s & 0xFF0000u) >> 16)) / 255u;
                    U32 a = (((d & 0xFF000000u) >> 24) * ((s & 0xFF000000u) >> 24)) / 255u;

                    d = (a << 24) | (b << 16) | (g << 8) | r;
                }
            }
        }
    }

    //////////////////////////////////////////
    inline S32 CreateSprite()
    {
        SpritePtr texture = Sprite::Create();
        texture->setName(MAZE_HS("Mono Sprite"));
        texture.incRef();
        return texture->getResourceId();
    }

    //////////////////////////////////////////
    inline void DestroySprite(S32 _spriteId)
    {
        TaskManager::GetInstancePtr()->addMainThreadTask(
            [_spriteId]()
            {
                if (Sprite* texture = Sprite::GetResourceFast(_spriteId))
                    texture->getSharedPtr().decRef();
            });
    }

    //////////////////////////////////////////
    inline bool SpriteIsValid(S32 _spriteId)
    {
        Sprite* sprite = Sprite::GetResourceFast(_spriteId);
        return !!sprite;
    }

    //////////////////////////////////////////
    inline bool SpriteGetId(MonoString* _spriteName, S32& _outValue)
    {
        Char* cstr = mono_string_to_utf8(_spriteName);
        SpritePtr const& sprite = SpriteManager::GetCurrentInstance()->getOrLoadSprite(HashedCString(cstr), true);
        mono_free(cstr);
        if (sprite)
        {
            _outValue = sprite->getResourceId();
            return true;
        }
        else
        {
            _outValue = c_invalidResourceId;
            return false;
        }
    }

    //////////////////////////////////////////
    inline bool SpriteGetColorOffset(S32 _spriteId, Vec2F& _outValue)
    {
        if (Sprite* sprite = Sprite::GetResourceFast(_spriteId))
        {
            _outValue = sprite->getColorOffset();
            return true;
        }
        _outValue = Vec2F::c_zero;
        return false;
    }

    //////////////////////////////////////////
    inline bool SpriteGetColorPosition(S32 _spriteId, Vec2F& _outValue)
    {
        if (Sprite* sprite = Sprite::GetResourceFast(_spriteId))
        {
            _outValue = sprite->getColorPosition();
            return true;
        }
        _outValue = Vec2F::c_zero;
        return false;
    }

    //////////////////////////////////////////
    inline bool SpriteGetColorSize(S32 _spriteId, Vec2F& _outValue)
    {
        if (Sprite* sprite = Sprite::GetResourceFast(_spriteId))
        {
            _outValue = sprite->getColorSize();
            return true;
        }
        _outValue = Vec2F::c_zero;
        return false;
    }

    //////////////////////////////////////////
    inline bool SpriteGetNativeSize(S32 _spriteId, Vec2F& _outValue)
    {
        if (Sprite* sprite = Sprite::GetResourceFast(_spriteId))
        {
            _outValue = sprite->getNativeSize();
            return true;
        }
        _outValue = Vec2F::c_zero;
        return false;
    }


    //////////////////////////////////////////
    void MAZE_PLUGIN_CSHARP_API BindCppFunctionsGraphics()
    {
        // MeshRenderer
        MAZE_GRAPHICS_MONO_BIND_FUNC(MeshRendererResizeMaterialsCount);
        MAZE_GRAPHICS_MONO_BIND_FUNC(MeshRendererSetMaterialAssetUnit);
        MAZE_GRAPHICS_MONO_BIND_FUNC(MeshRendererSetMaterialResourceId);
        MAZE_GRAPHICS_MONO_BIND_FUNC(MeshRendererSetMaterial);
        MAZE_GRAPHICS_MONO_BIND_FUNC(MeshRendererGetMaterial);
        MAZE_GRAPHICS_MONO_BIND_FUNC(MeshRendererGetMaterialsCount);
        MAZE_GRAPHICS_MONO_BIND_FUNC(MeshRendererGetMaterialResourceIdAt);
        MAZE_GRAPHICS_MONO_BIND_FUNC(MeshRendererSetRenderMesh);
        MAZE_GRAPHICS_MONO_BIND_FUNC(MeshRendererGetRenderMesh);
        MAZE_GRAPHICS_MONO_BIND_FUNC(MeshRendererSetEnabled);
        MAZE_GRAPHICS_MONO_BIND_FUNC(MeshRendererGetEnabled);

        // MeshRendererInstanced
        MAZE_GRAPHICS_MONO_BIND_FUNC(MeshRendererInstancedSetMaterial);
        MAZE_GRAPHICS_MONO_BIND_FUNC(MeshRendererInstancedGetMaterial);
        MAZE_GRAPHICS_MONO_BIND_FUNC(MeshRendererInstancedSetRenderMesh);
        MAZE_GRAPHICS_MONO_BIND_FUNC(MeshRendererInstancedGetRenderMesh);
        MAZE_GRAPHICS_MONO_BIND_FUNC(MeshRendererInstancedResizeModelMatrices);
        MAZE_GRAPHICS_MONO_BIND_FUNC(MeshRendererInstancedSetModelMatrix);
        MAZE_GRAPHICS_MONO_BIND_FUNC(MeshRendererInstancedResizeColors);
        MAZE_GRAPHICS_MONO_BIND_FUNC(MeshRendererInstancedSetColor);

        // FoliageData
        MAZE_GRAPHICS_MONO_BIND_FUNC(FoliageDataAddInstance);
        MAZE_GRAPHICS_MONO_BIND_FUNC(FoliageDataRemoveInstance);

        // FoliageRenderer
        MAZE_GRAPHICS_MONO_BIND_FUNC(FoliageRendererGetDataFileId);
        MAZE_GRAPHICS_MONO_BIND_FUNC(FoliageRendererSetDataFileId);
        MAZE_GRAPHICS_MONO_BIND_FUNC(FoliageRendererHasData);
        MAZE_GRAPHICS_MONO_BIND_FUNC(FoliageRendererCreateDataFile);
        MAZE_GRAPHICS_MONO_BIND_FUNC(FoliageRendererAddInstanceWorld);
        MAZE_GRAPHICS_MONO_BIND_FUNC(FoliageRendererAddInstance);
        MAZE_GRAPHICS_MONO_BIND_FUNC(FoliageRendererRemoveInstance);
        MAZE_GRAPHICS_MONO_BIND_FUNC(FoliageRendererGetLayersCount);
        MAZE_GRAPHICS_MONO_BIND_FUNC(FoliageRendererGetLayerPrefabAuid);
        MAZE_GRAPHICS_MONO_BIND_FUNC(FoliageRendererGetInstancesCount);
        MAZE_GRAPHICS_MONO_BIND_FUNC(FoliageRendererCopyInstances);

        // SkinnedMeshRenderer
        MAZE_GRAPHICS_MONO_BIND_FUNC(SkinnedMeshRendererResizeMaterialsCount);
        MAZE_GRAPHICS_MONO_BIND_FUNC(SkinnedMeshRendererSetMaterialAssetUnitAt);
        MAZE_GRAPHICS_MONO_BIND_FUNC(SkinnedMeshRendererSetMaterialResourceIdAt);
        MAZE_GRAPHICS_MONO_BIND_FUNC(SkinnedMeshRendererSetMaterialAssetUnit);
        MAZE_GRAPHICS_MONO_BIND_FUNC(SkinnedMeshRendererSetMaterial);
        MAZE_GRAPHICS_MONO_BIND_FUNC(SkinnedMeshRendererGetMaterial);
        MAZE_GRAPHICS_MONO_BIND_FUNC(SkinnedMeshRendererGetMaterialsCount);
        MAZE_GRAPHICS_MONO_BIND_FUNC(SkinnedMeshRendererGetMaterialResourceIdAt);
        MAZE_GRAPHICS_MONO_BIND_FUNC(SkinnedMeshRendererSetRenderMesh);
        MAZE_GRAPHICS_MONO_BIND_FUNC(SkinnedMeshRendererGetRenderMesh);
        MAZE_GRAPHICS_MONO_BIND_FUNC(SkinnedMeshRendererSetEnabled);
        MAZE_GRAPHICS_MONO_BIND_FUNC(SkinnedMeshRendererGetEnabled);

        // SkinnedMeshSkeleton
        MAZE_GRAPHICS_MONO_BIND_FUNC(SkinnedMeshSkeletonSetRenderMesh);
        MAZE_GRAPHICS_MONO_BIND_FUNC(SkinnedMeshSkeletonGetRenderMesh);
        MAZE_GRAPHICS_MONO_BIND_FUNC(SkinnedMeshSkeletonPlayAnimation);
        MAZE_GRAPHICS_MONO_BIND_FUNC(SkinnedMeshSkeletonGetPlayerAnimationTime);
        MAZE_GRAPHICS_MONO_BIND_FUNC(SkinnedMeshSkeletonGetPlayerCurrentTime);
        MAZE_GRAPHICS_MONO_BIND_FUNC(SkinnedMeshSkeletonPlayerRewindTo);
        MAZE_GRAPHICS_MONO_BIND_FUNC(SkinnedMeshSkeletonPlayerStop);
        MAZE_GRAPHICS_MONO_BIND_FUNC(SkinnedMeshSkeletonGetAnimationSpeed);
        MAZE_GRAPHICS_MONO_BIND_FUNC(SkinnedMeshSkeletonSetAnimationSpeed);
        MAZE_GRAPHICS_MONO_BIND_FUNC(SkinnedMeshSkeletonGetBoneWorldPosition);
        MAZE_GRAPHICS_MONO_BIND_FUNC(SkinnedMeshSkeletonFindBoneIndex);
        MAZE_GRAPHICS_MONO_BIND_FUNC(SkinnedMeshSkeletonGetBoneWorldPositionByIndex);

        // LineRenderer2D
        MAZE_GRAPHICS_MONO_BIND_FUNC(LineRenderer2DGetWidth);
        MAZE_GRAPHICS_MONO_BIND_FUNC(LineRenderer2DSetWidth);
        MAZE_GRAPHICS_MONO_BIND_FUNC(LineRenderer2DGetFeatherWidth);
        MAZE_GRAPHICS_MONO_BIND_FUNC(LineRenderer2DSetFeatherWidth);
        MAZE_GRAPHICS_MONO_BIND_FUNC(LineRenderer2DGetColor);
        MAZE_GRAPHICS_MONO_BIND_FUNC(LineRenderer2DSetColor);
        MAZE_GRAPHICS_MONO_BIND_FUNC(LineRenderer2DSetPositions);

        // SpriteRenderer2D
        MAZE_GRAPHICS_MONO_BIND_FUNC(SpriteRenderer2DSetMaterial);
        MAZE_GRAPHICS_MONO_BIND_FUNC(SpriteRenderer2DGetMaterial);
        MAZE_GRAPHICS_MONO_BIND_FUNC(SpriteRenderer2DSetSprite);
        MAZE_GRAPHICS_MONO_BIND_FUNC(SpriteRenderer2DGetSprite);
        MAZE_GRAPHICS_MONO_BIND_FUNC(SpriteRenderer2DSetColor);
        MAZE_GRAPHICS_MONO_BIND_FUNC(SpriteRenderer2DGetColor);

        // Camera3D
        MAZE_GRAPHICS_MONO_BIND_FUNC(Camera3DGetOrthographicSize);
        MAZE_GRAPHICS_MONO_BIND_FUNC(Camera3DSetOrthographicSize);
        MAZE_GRAPHICS_MONO_BIND_FUNC(Camera3DGetAspectRatio);
        MAZE_GRAPHICS_MONO_BIND_FUNC(Camera3DGetNearZ);
        MAZE_GRAPHICS_MONO_BIND_FUNC(Camera3DSetNearZ);
        MAZE_GRAPHICS_MONO_BIND_FUNC(Camera3DGetFarZ);
        MAZE_GRAPHICS_MONO_BIND_FUNC(Camera3DSetFarZ);
        MAZE_GRAPHICS_MONO_BIND_FUNC(Camera3DGetRenderMask);
        MAZE_GRAPHICS_MONO_BIND_FUNC(Camera3DSetRenderMask);
        MAZE_GRAPHICS_MONO_BIND_FUNC(Camera3DGetRenderTarget);
        MAZE_GRAPHICS_MONO_BIND_FUNC(Camera3DSetRenderTarget);
        MAZE_GRAPHICS_MONO_BIND_FUNC(Camera3DConvertViewportCoordsToRay);
        MAZE_GRAPHICS_MONO_BIND_FUNC(Camera3DConvertWorldCoordsToViewportCoords);

        // Light3D
        MAZE_GRAPHICS_MONO_BIND_FUNC(Light3DGetRadius);
        MAZE_GRAPHICS_MONO_BIND_FUNC(Light3DSetRadius);        
        
        // SubMesh
        MAZE_GRAPHICS_MONO_BIND_FUNC(CreateSubMesh);
        MAZE_GRAPHICS_MONO_BIND_FUNC(DestroySubMesh);
        MAZE_GRAPHICS_MONO_BIND_FUNC(SubMeshSetRenderDrawTopology);
        MAZE_GRAPHICS_MONO_BIND_FUNC(SubMeshSetIndicesU16);
        MAZE_GRAPHICS_MONO_BIND_FUNC(SubMeshSetIndicesU32);
        MAZE_GRAPHICS_MONO_BIND_FUNC(SubMeshSetPositions);
        MAZE_GRAPHICS_MONO_BIND_FUNC(SubMeshSetNormals);
        MAZE_GRAPHICS_MONO_BIND_FUNC(SubMeshSetTangents);
        MAZE_GRAPHICS_MONO_BIND_FUNC(SubMeshSetBitangents);
        MAZE_GRAPHICS_MONO_BIND_FUNC(SubMeshSetColors);
        MAZE_GRAPHICS_MONO_BIND_FUNC(SubMeshSetTexCoordsVec2F);
        MAZE_GRAPHICS_MONO_BIND_FUNC(SubMeshSetTexCoordsVec4F);
        MAZE_GRAPHICS_MONO_BIND_FUNC(SubMeshSetBlendWeights);
        MAZE_GRAPHICS_MONO_BIND_FUNC(SubMeshSetBlendIndices);

        // Mesh
        MAZE_GRAPHICS_MONO_BIND_FUNC(CreateMesh);
        MAZE_GRAPHICS_MONO_BIND_FUNC(DestroyMesh);
        MAZE_GRAPHICS_MONO_BIND_FUNC(MeshAddSubMesh);
        MAZE_GRAPHICS_MONO_BIND_FUNC(MeshClear);

        // RenderMesh
        MAZE_GRAPHICS_MONO_BIND_FUNC(CreateRenderMesh);
        MAZE_GRAPHICS_MONO_BIND_FUNC(DestroyRenderMesh);
        MAZE_GRAPHICS_MONO_BIND_FUNC(RenderMeshLoadFromMesh);
        MAZE_GRAPHICS_MONO_BIND_FUNC(RenderMeshClear);
        MAZE_GRAPHICS_MONO_BIND_FUNC(RenderMeshIsValid);
        MAZE_GRAPHICS_MONO_BIND_FUNC(RenderMeshGetId);
        MAZE_GRAPHICS_MONO_BIND_FUNC(RenderMeshCalculateBoundingSphereRadius);
        MAZE_GRAPHICS_MONO_BIND_FUNC(RenderMeshTraceRay);
        MAZE_GRAPHICS_MONO_BIND_FUNC(RenderMeshTraceRayTexCoords0);

        // RenderWindow
        MAZE_GRAPHICS_MONO_BIND_FUNC(CreateRenderWindow);
        MAZE_GRAPHICS_MONO_BIND_FUNC(DestroyRenderWindow);
        MAZE_GRAPHICS_MONO_BIND_FUNC(RenderWindowGetFocused);

        // EcsRenderScene
        MAZE_GRAPHICS_MONO_BIND_FUNC(EcsRenderSceneGetRenderTarget);

        // Canvas
        MAZE_GRAPHICS_MONO_BIND_FUNC(CanvasGetRenderTarget);
        MAZE_GRAPHICS_MONO_BIND_FUNC(CanvasSetRenderTarget);
        MAZE_GRAPHICS_MONO_BIND_FUNC(CanvasGetRenderTargetRect);
        MAZE_GRAPHICS_MONO_BIND_FUNC(CanvasConvertRenderTargetCoordsToViewportCoords);
        MAZE_GRAPHICS_MONO_BIND_FUNC(CanvasConvertViewportCoordsToRenderTargetCoords);

        // AbstractTextRenderer
        MAZE_GRAPHICS_MONO_BIND_FUNC(AbstractTextRendererGetText);
        MAZE_GRAPHICS_MONO_BIND_FUNC(AbstractTextRendererSetText);

        // GlobalShaderUniform
        MAZE_GRAPHICS_MONO_BIND_FUNC(GlobalShaderUniformIdIsValid);
        MAZE_GRAPHICS_MONO_BIND_FUNC(GlobalShaderUniformEnsure);
        MAZE_GRAPHICS_MONO_BIND_FUNC(GlobalShaderUniformSetS32);
        MAZE_GRAPHICS_MONO_BIND_FUNC(GlobalShaderUniformSetF32);
        MAZE_GRAPHICS_MONO_BIND_FUNC(GlobalShaderUniformSetF64);
        MAZE_GRAPHICS_MONO_BIND_FUNC(GlobalShaderUniformSetBool);
        MAZE_GRAPHICS_MONO_BIND_FUNC(GlobalShaderUniformSetVec2F);
        MAZE_GRAPHICS_MONO_BIND_FUNC(GlobalShaderUniformSetVec3F);
        MAZE_GRAPHICS_MONO_BIND_FUNC(GlobalShaderUniformSetVec4F);
        MAZE_GRAPHICS_MONO_BIND_FUNC(GlobalShaderUniformSetVec2S);
        MAZE_GRAPHICS_MONO_BIND_FUNC(GlobalShaderUniformSetVec3S);
        MAZE_GRAPHICS_MONO_BIND_FUNC(GlobalShaderUniformSetVec4S);
        MAZE_GRAPHICS_MONO_BIND_FUNC(GlobalShaderUniformSetVec2U);
        MAZE_GRAPHICS_MONO_BIND_FUNC(GlobalShaderUniformSetVec3U);
        MAZE_GRAPHICS_MONO_BIND_FUNC(GlobalShaderUniformSetVec4U);
        MAZE_GRAPHICS_MONO_BIND_FUNC(GlobalShaderUniformSetVec2B);
        MAZE_GRAPHICS_MONO_BIND_FUNC(GlobalShaderUniformSetVec3B);
        MAZE_GRAPHICS_MONO_BIND_FUNC(GlobalShaderUniformSetVec4B);
        MAZE_GRAPHICS_MONO_BIND_FUNC(GlobalShaderUniformSetMat3F);
        MAZE_GRAPHICS_MONO_BIND_FUNC(GlobalShaderUniformSetMat4F);
        MAZE_GRAPHICS_MONO_BIND_FUNC(GlobalShaderUniformSetTMat);
        MAZE_GRAPHICS_MONO_BIND_FUNC(GlobalShaderUniformSetColorF128);
        MAZE_GRAPHICS_MONO_BIND_FUNC(GlobalShaderUniformSetTexture2D);
        MAZE_GRAPHICS_MONO_BIND_FUNC(GlobalShaderUniformApplyImmediate);

        // Material
        MAZE_GRAPHICS_MONO_BIND_FUNC(MaterialIsValid);
        MAZE_GRAPHICS_MONO_BIND_FUNC(MaterialGetId);
        MAZE_GRAPHICS_MONO_BIND_FUNC(MaterialCreateCopy);
        MAZE_GRAPHICS_MONO_BIND_FUNC(DestroyMaterial);
        MAZE_GRAPHICS_MONO_BIND_FUNC(MaterialEnsureUniformIndex);
        MAZE_GRAPHICS_MONO_BIND_FUNC(MaterialUniformSetS32);
        MAZE_GRAPHICS_MONO_BIND_FUNC(MaterialUniformSetF32);
        MAZE_GRAPHICS_MONO_BIND_FUNC(MaterialUniformSetF64);
        MAZE_GRAPHICS_MONO_BIND_FUNC(MaterialUniformSetBool);
        MAZE_GRAPHICS_MONO_BIND_FUNC(MaterialUniformSetVec2F);
        MAZE_GRAPHICS_MONO_BIND_FUNC(MaterialUniformSetVec3F);
        MAZE_GRAPHICS_MONO_BIND_FUNC(MaterialUniformSetVec4F);
        MAZE_GRAPHICS_MONO_BIND_FUNC(MaterialUniformSetVec2S);
        MAZE_GRAPHICS_MONO_BIND_FUNC(MaterialUniformSetVec3S);
        MAZE_GRAPHICS_MONO_BIND_FUNC(MaterialUniformSetVec4S);
        MAZE_GRAPHICS_MONO_BIND_FUNC(MaterialUniformSetVec2U);
        MAZE_GRAPHICS_MONO_BIND_FUNC(MaterialUniformSetVec3U);
        MAZE_GRAPHICS_MONO_BIND_FUNC(MaterialUniformSetVec4U);
        MAZE_GRAPHICS_MONO_BIND_FUNC(MaterialUniformSetVec2B);
        MAZE_GRAPHICS_MONO_BIND_FUNC(MaterialUniformSetVec3B);
        MAZE_GRAPHICS_MONO_BIND_FUNC(MaterialUniformSetVec4B);
        MAZE_GRAPHICS_MONO_BIND_FUNC(MaterialUniformSetMat3F);
        MAZE_GRAPHICS_MONO_BIND_FUNC(MaterialUniformSetMat4F);
        MAZE_GRAPHICS_MONO_BIND_FUNC(MaterialUniformSetTMat);
        MAZE_GRAPHICS_MONO_BIND_FUNC(MaterialUniformSetColorF128);
        MAZE_GRAPHICS_MONO_BIND_FUNC(MaterialUniformSetTexture2D);
        MAZE_GRAPHICS_MONO_BIND_FUNC(MaterialGetUniformTexture2D);
        MAZE_GRAPHICS_MONO_BIND_FUNC(MaterialSetShaderFeatureEnabled);
        MAZE_GRAPHICS_MONO_BIND_FUNC(MaterialIsShaderFeatureEnabled);

        // Texture2D
        MAZE_GRAPHICS_MONO_BIND_FUNC(CreateTexture2D);
        MAZE_GRAPHICS_MONO_BIND_FUNC(DestroyTexture2D);
        MAZE_GRAPHICS_MONO_BIND_FUNC(Texture2DReadAsPixelSheet);
        MAZE_GRAPHICS_MONO_BIND_FUNC(Texture2DLoad);
        MAZE_GRAPHICS_MONO_BIND_FUNC(Texture2DLoadEmpty);
        MAZE_GRAPHICS_MONO_BIND_FUNC(Texture2DGetSize);
        MAZE_GRAPHICS_MONO_BIND_FUNC(Texture2DSetFilters);
        MAZE_GRAPHICS_MONO_BIND_FUNC(Texture2DSetWrap);
        MAZE_GRAPHICS_MONO_BIND_FUNC(Texture2DCopyImageFrom);
        MAZE_GRAPHICS_MONO_BIND_FUNC(Texture2DGetName);
        MAZE_GRAPHICS_MONO_BIND_FUNC(Texture2DReload);
        
        // PixelSheet2D
        MAZE_GRAPHICS_MONO_BIND_FUNC(CreatePixelSheet2D);
        MAZE_GRAPHICS_MONO_BIND_FUNC(DestroyPixelSheet2D);
        MAZE_GRAPHICS_MONO_BIND_FUNC(CreatePixelSheet2DFromAssetFile);
        MAZE_GRAPHICS_MONO_BIND_FUNC(PixelSheet2DGetDataSize);
        MAZE_GRAPHICS_MONO_BIND_FUNC(PixelSheet2DCopyDataTo);
        MAZE_GRAPHICS_MONO_BIND_FUNC(PixelSheet2DCopyDataFrom);
        MAZE_GRAPHICS_MONO_BIND_FUNC(PixelSheet2DSaveToFileAsTGA);
        MAZE_GRAPHICS_MONO_BIND_FUNC(PixelSheet2DGetSize);
        MAZE_GRAPHICS_MONO_BIND_FUNC(PixelSheet2DSetSize);
        MAZE_GRAPHICS_MONO_BIND_FUNC(PixelSheet2DGetFormat);
        MAZE_GRAPHICS_MONO_BIND_FUNC(PixelSheet2DSetFormat);
        MAZE_GRAPHICS_MONO_BIND_FUNC(PixelSheet2DGetPixelU32);
        MAZE_GRAPHICS_MONO_BIND_FUNC(PixelSheet2DSetPixelU32);
        MAZE_GRAPHICS_MONO_BIND_FUNC(PixelSheet2DFillU32);
        MAZE_GRAPHICS_MONO_BIND_FUNC(PixelSheet2DBlend);

        // Sprite
        MAZE_GRAPHICS_MONO_BIND_FUNC(CreateSprite);
        MAZE_GRAPHICS_MONO_BIND_FUNC(DestroySprite);
        MAZE_GRAPHICS_MONO_BIND_FUNC(SpriteIsValid);
        MAZE_GRAPHICS_MONO_BIND_FUNC(SpriteGetId);
        MAZE_GRAPHICS_MONO_BIND_FUNC(SpriteGetColorOffset);
        MAZE_GRAPHICS_MONO_BIND_FUNC(SpriteGetColorPosition);
        MAZE_GRAPHICS_MONO_BIND_FUNC(SpriteGetColorSize);
        MAZE_GRAPHICS_MONO_BIND_FUNC(SpriteGetNativeSize);
    }

} // namespace Maze
//////////////////////////////////////////
