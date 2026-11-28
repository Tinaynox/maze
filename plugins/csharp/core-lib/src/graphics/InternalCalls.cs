using Maze.Core;
using System;
using System.Runtime.CompilerServices;

namespace Maze.Graphics
{
    public static class InternalCalls
    {
        #region MeshRenderer
        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void MeshRendererResizeMaterialsCount(NativePtr nativeComponentPtr, uint count);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void MeshRendererSetMaterialAssetUnit(NativePtr nativeComponentPtr, int index, AssetUnitId material);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void MeshRendererSetMaterialResourceId(NativePtr nativeComponentPtr, int index, int materialResourceId);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void MeshRendererSetMaterial(NativePtr nativeComponentPtr, int materialResourceId);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void MeshRendererGetMaterial(NativePtr nativeComponentPtr, out int outMaterialResourceId);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static int MeshRendererGetMaterialsCount(NativePtr nativeComponentPtr);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static int MeshRendererGetMaterialResourceIdAt(NativePtr nativeComponentPtr, int index);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void MeshRendererSetRenderMesh(NativePtr nativeComponentPtr, int renderMeshResourceId);
        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void MeshRendererGetRenderMesh(NativePtr nativeComponentPtr, out int outRenderMeshResourceId);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void MeshRendererSetEnabled(NativePtr nativeComponentPtr, bool enabled);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static bool MeshRendererGetEnabled(NativePtr nativeComponentPtr);
        #endregion

        #region MeshRendererInstanced
        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void MeshRendererInstancedSetMaterial(NativePtr nativeComponentPtr, int materialResourceId);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void MeshRendererInstancedGetMaterial(NativePtr nativeComponentPtr, out int outMaterialResourceId);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void MeshRendererInstancedSetRenderMesh(NativePtr nativeComponentPtr, int renderMeshResourceId);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void MeshRendererInstancedGetRenderMesh(NativePtr nativeComponentPtr, out int outRenderMeshResourceId);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void MeshRendererInstancedResizeModelMatrices(NativePtr nativeComponentPtr, int size);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void MeshRendererInstancedSetModelMatrix(NativePtr nativeComponentPtr, int index, ref TMat tm);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void MeshRendererInstancedResizeColors(NativePtr nativeComponentPtr, int size);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void MeshRendererInstancedSetColor(NativePtr nativeComponentPtr, int index, ref Vec4F color);
        #endregion

        #region FoliageData
        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static bool FoliageDataAddInstance(uint assetFileId, uint prefabAuid, ref Vec3F position, ref Vec4F rotation, float scale);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static bool FoliageDataRemoveInstance(uint assetFileId, uint prefabAuid, ref Vec3F position);
        #endregion

        #region FoliageRenderer
        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static uint FoliageRendererGetDataFileId(NativePtr nativeComponentPtr);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void FoliageRendererSetDataFileId(NativePtr nativeComponentPtr, uint assetFileId);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static bool FoliageRendererHasData(NativePtr nativeComponentPtr);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static bool FoliageRendererCreateDataFile(NativePtr nativeComponentPtr, string fullPath);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static bool FoliageRendererAddInstanceWorld(NativePtr nativeComponentPtr, uint prefabAuid, ref TMat worldTransform, out Vec3F outPosition, out Vec4F outRotation, out float outScale);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static bool FoliageRendererAddInstance(NativePtr nativeComponentPtr, uint prefabAuid, ref Vec3F position, ref Vec4F rotation, float scale);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static bool FoliageRendererRemoveInstance(NativePtr nativeComponentPtr, uint prefabAuid, ref Vec3F position);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static int FoliageRendererGetLayersCount(NativePtr nativeComponentPtr);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static uint FoliageRendererGetLayerPrefabAuid(NativePtr nativeComponentPtr, int layerIndex);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static int FoliageRendererGetInstancesCount(NativePtr nativeComponentPtr, uint prefabAuid);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static int FoliageRendererCopyInstances(NativePtr nativeComponentPtr, uint prefabAuid, float[] values);
        #endregion

        #region SkinnedMeshRenderer
        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void SkinnedMeshRendererResizeMaterialsCount(NativePtr nativeComponentPtr, uint count);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void SkinnedMeshRendererSetMaterialAssetUnitAt(NativePtr nativeComponentPtr, int index, AssetUnitId material);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void SkinnedMeshRendererSetMaterialResourceIdAt(NativePtr nativeComponentPtr, int index, int materialResourceId);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void SkinnedMeshRendererSetMaterialAssetUnit(NativePtr nativeComponentPtr, AssetUnitId material);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void SkinnedMeshRendererSetMaterial(NativePtr nativeComponentPtr, int materialResourceId);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void SkinnedMeshRendererGetMaterial(NativePtr nativeComponentPtr, out int outMaterialResourceId);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static int SkinnedMeshRendererGetMaterialsCount(NativePtr nativeComponentPtr);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static int SkinnedMeshRendererGetMaterialResourceIdAt(NativePtr nativeComponentPtr, int index);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void SkinnedMeshRendererSetRenderMesh(NativePtr nativeComponentPtr, int renderMeshResourceId);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void SkinnedMeshRendererGetRenderMesh(NativePtr nativeComponentPtr, out int outRenderMeshResourceId);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void SkinnedMeshRendererSetEnabled(NativePtr nativeComponentPtr, bool enabled);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static bool SkinnedMeshRendererGetEnabled(NativePtr nativeComponentPtr);
        #endregion

        #region SkinnedMeshSkeleton
        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void SkinnedMeshSkeletonSetRenderMesh(NativePtr nativeComponentPtr, int renderMeshResourceId);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void SkinnedMeshSkeletonGetRenderMesh(NativePtr nativeComponentPtr, out int outRenderMeshResourceId);
        [MethodImpl(MethodImplOptions.InternalCall)]
        public extern static int SkinnedMeshSkeletonPlayAnimation(
            NativePtr nativeComponentPtr,
            string animationName,
            float blendTime,
            float weight,
            float speed,
            bool loop,
            bool additive,
            bool stopCurrentAnimations,
            bool important,
            bool pauseEnding,
            bool pauseOnStop);

        [MethodImpl(MethodImplOptions.InternalCall)]
        public extern static bool SkinnedMeshSkeletonGetPlayerAnimationTime(
            NativePtr nativeComponentPtr,
            int playerIndex,
            out float outAnimationTime);

        [MethodImpl(MethodImplOptions.InternalCall)]
        public extern static bool SkinnedMeshSkeletonGetPlayerCurrentTime(
            NativePtr nativeComponentPtr,
            int playerIndex,
            out float outCurrentTime);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void SkinnedMeshSkeletonPlayerRewindTo(
            NativePtr nativeComponentPtr,
            int playerIndex,
            float time);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void SkinnedMeshSkeletonPlayerStop(
            NativePtr nativeComponentPtr,
            int playerIndex);

        [MethodImpl(MethodImplOptions.InternalCall)]
        public extern static float SkinnedMeshSkeletonGetAnimationSpeed(NativePtr nativeComponentPtr);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void SkinnedMeshSkeletonSetAnimationSpeed(
            NativePtr nativeComponentPtr,
            float animationSpeed);

        [MethodImpl(MethodImplOptions.InternalCall)]
        public extern static bool SkinnedMeshSkeletonGetBoneWorldPosition(
            NativePtr nativeComponentPtr,
            string boneName,
            out Vec3F outPosition);

        [MethodImpl(MethodImplOptions.InternalCall)]
        public extern static int SkinnedMeshSkeletonFindBoneIndex(
            NativePtr nativeComponentPtr,
            string boneName);

        [MethodImpl(MethodImplOptions.InternalCall)]
        public extern static bool SkinnedMeshSkeletonGetBoneWorldPositionByIndex(
            NativePtr nativeComponentPtr,
            int boneIndex,
            out Vec3F outPosition);
        #endregion

        #region LineRenderer2D
        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void LineRenderer2DGetWidth(NativePtr nativeComponentPtr, out float outValue);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void LineRenderer2DSetWidth(NativePtr nativeComponentPtr, float value);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void LineRenderer2DGetFeatherWidth(NativePtr nativeComponentPtr, out float outValue);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void LineRenderer2DSetFeatherWidth(NativePtr nativeComponentPtr, float value);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void LineRenderer2DGetColor(NativePtr nativeComponentPtr, out uint outColor);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void LineRenderer2DSetColor(NativePtr nativeComponentPtr, uint color);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void LineRenderer2DSetPositions(NativePtr nativeComponentPtr, Vec2F[] positions, int count);
        #endregion

        #region SpriteRenderer2D
        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void SpriteRenderer2DSetMaterial(NativePtr nativeComponentPtr, int materialResourceId);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void SpriteRenderer2DGetMaterial(NativePtr nativeComponentPtr, out int outMaterialResourceId);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void SpriteRenderer2DSetSprite(NativePtr nativeComponentPtr, int spriteResourceId);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void SpriteRenderer2DGetSprite(NativePtr nativeComponentPtr, out int outSpriteResourceId);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void SpriteRenderer2DSetColor(NativePtr nativeComponentPtr, uint color);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void SpriteRenderer2DGetColor(NativePtr nativeComponentPtr, out uint outColor);
        #endregion


        #region Camera3D
        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void Camera3DGetAspectRatio(NativePtr nativeComponentPtr, out float outValue);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void Camera3DGetOrthographicSize(NativePtr nativeComponentPtr, out float outValue);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void Camera3DSetOrthographicSize(NativePtr nativeComponentPtr, float value);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void Camera3DGetNearZ(NativePtr nativeComponentPtr, out float outValue);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void Camera3DSetNearZ(NativePtr nativeComponentPtr, float value);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void Camera3DGetFarZ(NativePtr nativeComponentPtr, out float outValue);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void Camera3DSetFarZ(NativePtr nativeComponentPtr, float value);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void Camera3DGetRenderMask(NativePtr nativeComponentPtr, out int outValue);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void Camera3DSetRenderMask(NativePtr nativeComponentPtr, int value);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void Camera3DGetRenderTarget(NativePtr nativeComponentPtr, out int outValue);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void Camera3DSetRenderTarget(NativePtr nativeComponentPtr, int value);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void Camera3DConvertViewportCoordsToRay(NativePtr nativeComponentPtr, ref Vec2F positionViewport, out Ray ray);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void Camera3DConvertWorldCoordsToViewportCoords(NativePtr nativeComponentPtr, ref Vec3F positionWS, out Vec2F outPositionViewport);
        #endregion

        #region Light3D
        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void Light3DGetRadius(NativePtr nativeComponentPtr, out float outValue);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void Light3DSetRadius(NativePtr nativeComponentPtr, float value);
        #endregion

        #region Mesh
        [MethodImpl(MethodImplOptions.InternalCall)]
        public extern static int CreateMesh();

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void DestroyMesh(int meshId);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void MeshAddSubMesh(int meshId, int subMeshId);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void MeshClear(int meshId);
        #endregion

        #region SubMesh
        [MethodImpl(MethodImplOptions.InternalCall)]
        public extern static int CreateSubMesh();

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void DestroySubMesh(int subMeshId);

        [MethodImpl(MethodImplOptions.InternalCall)]
        public extern static unsafe void SubMeshSetRenderDrawTopology(int subMeshId, int topology);

        [MethodImpl(MethodImplOptions.InternalCall)]
        public extern static unsafe void SubMeshSetIndicesU16(int subMeshId, ushort* indices, int count);

        [MethodImpl(MethodImplOptions.InternalCall)]
        public extern static unsafe void SubMeshSetIndicesU32(int subMeshId, uint* indices, int count);

        [MethodImpl(MethodImplOptions.InternalCall)]
        public extern static unsafe void SubMeshSetPositions(int subMeshId, Vec3F* positions, int count);

        [MethodImpl(MethodImplOptions.InternalCall)]
        public extern static unsafe void SubMeshSetNormals(int subMeshId, Vec3F* normals, int count);

        [MethodImpl(MethodImplOptions.InternalCall)]
        public extern static unsafe void SubMeshSetTangents(int subMeshId, Vec3F* tangents, int count);

        [MethodImpl(MethodImplOptions.InternalCall)]
        public extern static unsafe void SubMeshSetBitangents(int subMeshId, Vec3F* bitangents, int count);

        [MethodImpl(MethodImplOptions.InternalCall)]
        public extern static unsafe void SubMeshSetColors(int subMeshId, Vec4F* colors, int count);

        [MethodImpl(MethodImplOptions.InternalCall)]
        public extern static unsafe void SubMeshSetTexCoordsVec2F(int subMeshId, int uvIndex, Vec2F* uvs, int count);

        [MethodImpl(MethodImplOptions.InternalCall)]
        public extern static unsafe void SubMeshSetTexCoordsVec4F(int subMeshId, int uvIndex, Vec4F* uvs, int count);

        [MethodImpl(MethodImplOptions.InternalCall)]
        public extern static unsafe void SubMeshSetBlendWeights(int subMeshId, Vec4F* blendWeights, int count);

        [MethodImpl(MethodImplOptions.InternalCall)]
        public extern static unsafe void SubMeshSetBlendIndices(int subMeshId, Vec4F* blendIndices, int count);
        #endregion

        #region RenderMesh
        [MethodImpl(MethodImplOptions.InternalCall)]
        public extern static int CreateRenderMesh();

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void DestroyRenderMesh(int renderMeshId);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void RenderMeshLoadFromMesh(int renderMeshId, int meshId);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void RenderMeshClear(int renderMeshId);

        [MethodImpl(MethodImplOptions.InternalCall)]
        public extern static bool RenderMeshIsValid(int renderMeshId);

        [MethodImpl(MethodImplOptions.InternalCall)]
        public extern static bool RenderMeshGetId(string renderMeshName, out int outRenderMeshId);

        [MethodImpl(MethodImplOptions.InternalCall)]
        public extern static float RenderMeshCalculateBoundingSphereRadius(int renderMeshId);

        [MethodImpl(MethodImplOptions.InternalCall)]
        public extern static bool RenderMeshTraceRay(int renderMeshId, ref Vec3F origin, ref Vec3F dir, ref float t);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static bool RenderMeshTraceRayTexCoords0(int renderMeshId, ref Vec3F origin, ref Vec3F dir, ref float t, out Vec2F texCoords0);
        #endregion

        #region RenderWindow
        [MethodImpl(MethodImplOptions.InternalCall)]
        public extern static int CreateRenderWindow(ref Vec2U windowSize, string title, bool resizable, ref Vec2U minSize);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void DestroyRenderWindow(int resourceId);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static bool RenderWindowGetFocused(int resourceId);
        #endregion

        #region EcsRenderScene
        [MethodImpl(MethodImplOptions.InternalCall)]
        public extern static int EcsRenderSceneGetRenderTarget(NativePtr nativeComponentPtr);
        #endregion

        #region Canvas
        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void CanvasGetRenderTarget(NativePtr nativeComponentPtr, out int outValue);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void CanvasSetRenderTarget(NativePtr nativeComponentPtr, int value);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void CanvasGetRenderTargetRect(NativePtr nativeComponentPtr, out Rect2F value);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void CanvasConvertRenderTargetCoordsToViewportCoords(
            NativePtr nativeComponentPtr,
            ref Vec2F renderTargetPos,
            out Vec2F outViewportCoords);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void CanvasConvertViewportCoordsToRenderTargetCoords(
            NativePtr nativeComponentPtr,
            ref Vec2F viewportPos,
            out Vec2F outRenderTargetCoords);
        #endregion

        #region AbstractTextRenderer
        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void AbstractTextRendererGetText(NativePtr nativeComponentPtr, out string outValue);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void AbstractTextRendererSetText(NativePtr nativeComponentPtr, string value);
        #endregion

        #region GlobalShaderUniform
        [MethodImpl(MethodImplOptions.InternalCall)]
        public extern static bool GlobalShaderUniformIdIsValid(int globalShaderUniformId);

        [MethodImpl(MethodImplOptions.InternalCall)]
        public extern static int GlobalShaderUniformEnsure(string name);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void GlobalShaderUniformSetS32(int globalShaderUniformId, ref int value);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void GlobalShaderUniformSetF32(int globalShaderUniformId, ref float value);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void GlobalShaderUniformSetF64(int globalShaderUniformId, ref double value);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void GlobalShaderUniformSetBool(int globalShaderUniformId, ref bool value);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void GlobalShaderUniformSetVec2F(int globalShaderUniformId, ref Vec2F value);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void GlobalShaderUniformSetVec3F(int globalShaderUniformId, ref Vec3F value);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void GlobalShaderUniformSetVec4F(int globalShaderUniformId, ref Vec4F value);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void GlobalShaderUniformSetVec2S(int globalShaderUniformId, ref Vec2S value);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void GlobalShaderUniformSetVec3S(int globalShaderUniformId, ref Vec3S value);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void GlobalShaderUniformSetVec4S(int globalShaderUniformId, ref Vec4S value);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void GlobalShaderUniformSetVec2U(int globalShaderUniformId, ref Vec2U value);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void GlobalShaderUniformSetVec3U(int globalShaderUniformId, ref Vec3U value);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void GlobalShaderUniformSetVec4U(int globalShaderUniformId, ref Vec4U value);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void GlobalShaderUniformSetVec2B(int globalShaderUniformId, ref Vec2B value);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void GlobalShaderUniformSetVec3B(int globalShaderUniformId, ref Vec3B value);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void GlobalShaderUniformSetVec4B(int globalShaderUniformId, ref Vec4B value);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void GlobalShaderUniformSetMat3F(int globalShaderUniformId, ref Mat3F value);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void GlobalShaderUniformSetMat4F(int globalShaderUniformId, ref Mat4F value);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void GlobalShaderUniformSetTMat(int globalShaderUniformId, ref TMat value);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void GlobalShaderUniformSetColorF128(int globalShaderUniformId, ref ColorF128 value);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void GlobalShaderUniformSetTexture2D(int globalShaderUniformId, int textureId);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void GlobalShaderUniformApplyImmediate(int globalShaderUniformId);
        #endregion

        #region Material
        [MethodImpl(MethodImplOptions.InternalCall)]
        public extern static bool MaterialIsValid(int materialId);

        [MethodImpl(MethodImplOptions.InternalCall)]
        public extern static bool MaterialGetId(string materialName, out int outMaterialId);

        [MethodImpl(MethodImplOptions.InternalCall)]
        public extern static int MaterialCreateCopy(int materialId);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void DestroyMaterial(int materialId);

        [MethodImpl(MethodImplOptions.InternalCall)]
        public extern static int MaterialEnsureUniformIndex(int materialId, string name);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void MaterialUniformSetS32(int materialId, int uniformIndex, ref int value);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void MaterialUniformSetF32(int materialId, int uniformIndex, ref float value);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void MaterialUniformSetF64(int materialId, int uniformIndex, ref double value);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void MaterialUniformSetBool(int materialId, int uniformIndex, ref bool value);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void MaterialUniformSetVec2F(int materialId, int uniformIndex, ref Vec2F value);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void MaterialUniformSetVec3F(int materialId, int uniformIndex, ref Vec3F value);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void MaterialUniformSetVec4F(int materialId, int uniformIndex, ref Vec4F value);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void MaterialUniformSetVec2S(int materialId, int uniformIndex, ref Vec2S value);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void MaterialUniformSetVec3S(int materialId, int uniformIndex, ref Vec3S value);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void MaterialUniformSetVec4S(int materialId, int uniformIndex, ref Vec4S value);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void MaterialUniformSetVec2U(int materialId, int uniformIndex, ref Vec2U value);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void MaterialUniformSetVec3U(int materialId, int uniformIndex, ref Vec3U value);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void MaterialUniformSetVec4U(int materialId, int uniformIndex, ref Vec4U value);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void MaterialUniformSetVec2B(int materialId, int uniformIndex, ref Vec2B value);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void MaterialUniformSetVec3B(int materialId, int uniformIndex, ref Vec3B value);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void MaterialUniformSetVec4B(int materialId, int uniformIndex, ref Vec4B value);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void MaterialUniformSetMat3F(int materialId, int uniformIndex, ref Mat3F value);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void MaterialUniformSetMat4F(int materialId, int uniformIndex, ref Mat4F value);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void MaterialUniformSetTMat(int materialId, int uniformIndex, ref TMat value);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void MaterialUniformSetColorF128(int materialId, int uniformIndex, ref ColorF128 value);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void MaterialUniformSetTexture2D(int materialId, int uniformIndex, int textureId); 

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static int MaterialGetUniformTexture2D(int materialId, string uniformName);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void MaterialSetShaderFeatureEnabled(int materialId, string name, bool enabled);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static bool MaterialIsShaderFeatureEnabled(int materialId, string name);
        #endregion

        #region PixelSheet2D
        [MethodImpl(MethodImplOptions.InternalCall)]
        public extern static int CreatePixelSheet2D();

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void DestroyPixelSheet2D(int sheetId);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static int CreatePixelSheet2DFromAssetFile(string assetFileName);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static int PixelSheet2DGetDataSize(int sheetId);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static bool PixelSheet2DCopyDataTo(int sheetId, byte[] bytes);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static bool PixelSheet2DCopyDataFrom(int sheetId, byte[] bytes);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void PixelSheet2DSaveToFileAsTGA(int sheetId, string filename, bool resetAlpha);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void PixelSheet2DGetSize(int sheetId, out Vec2S value);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void PixelSheet2DSetSize(int sheetId, ref Vec2S value);

        [MethodImpl(MethodImplOptions.InternalCall)]
        public extern static int PixelSheet2DGetFormat(int sheetId);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void PixelSheet2DSetFormat(int sheetId, int format);

        [MethodImpl(MethodImplOptions.InternalCall)]
        public extern static uint PixelSheet2DGetPixelU32(int sheetId, int x, int y);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void PixelSheet2DSetPixelU32(int sheetId, int x, int y, uint color);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void PixelSheet2DFillU32(int sheetId, uint color);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void PixelSheet2DBlend(int sheetBaseId, int sheetApplyId);
        #endregion

        #region Texture2D
        [MethodImpl(MethodImplOptions.InternalCall)]
        public extern static int CreateTexture2D();

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void DestroyTexture2D(int textureId);

        [MethodImpl(MethodImplOptions.InternalCall)]
        public extern static int Texture2DReadAsPixelSheet(int textureId);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void Texture2DLoad(int textureId, int pixelSheetId);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static bool Texture2DLoadEmpty(int textureId, int width, int height, int pixelFormat);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void Texture2DGetSize(int textureId, out Vec2S outSize);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void Texture2DSetFilters(int textureId, int minFilter, int magFilter);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void Texture2DSetWrap(int textureId, int wrapS, int wrapT);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void Texture2DCopyImageFrom(int textureId, byte[] pixels, int pixelFormat, int width, int height, int x, int y, bool sync);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static string Texture2DGetName(int textureId);

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void Texture2DReload(int textureId);
        #endregion

        #region Sprite
        [MethodImpl(MethodImplOptions.InternalCall)]
        public extern static int CreateSprite();

        [MethodImpl(MethodImplOptions.InternalCall)]
        internal extern static void DestroySprite(int spriteId);

        [MethodImpl(MethodImplOptions.InternalCall)]
        public extern static bool SpriteIsValid(int spriteId);

        [MethodImpl(MethodImplOptions.InternalCall)]
        public extern static bool SpriteGetId(string spriteName, out int outSpriteId);

        [MethodImpl(MethodImplOptions.InternalCall)]
        public extern static bool SpriteGetColorOffset(int spriteId, out Vec2F outValue);

        [MethodImpl(MethodImplOptions.InternalCall)]
        public extern static bool SpriteGetColorPosition(int spriteId, out Vec2F outValue);

        [MethodImpl(MethodImplOptions.InternalCall)]
        public extern static bool SpriteGetColorSize(int spriteId, out Vec2F outValue);

        [MethodImpl(MethodImplOptions.InternalCall)]
        public extern static bool SpriteGetNativeSize(int spriteId, out Vec2F outValue);
        #endregion
    }
}
