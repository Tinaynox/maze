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
#include "MazeUIHeader.hpp"
#include "maze-ui/fonts/MazeFontSpriteAtlas.hpp"
#include "maze-core/managers/MazeAssetManager.hpp"
#include "maze-core/assets/MazeAssetFile.hpp"
#include "maze-graphics/MazeSprite.hpp"
#include "maze-graphics/MazeTexture2D.hpp"
#include "maze-graphics/MazePixelSheet2D.hpp"
#include "maze-graphics/MazeRenderSystem.hpp"
#include "maze-graphics/managers/MazeTextureManager.hpp"
#include "maze-graphics/helpers/MazePixelSheet2DHelper.hpp"


//////////////////////////////////////////
namespace Maze
{
    //////////////////////////////////////////
    // Bigger sprites are downscaled to this height
    static S32 const c_glyphHeightMax = 64;

    //////////////////////////////////////////
    // Cells are aligned to 2^3 texels and padded by a half of it, so glyphs don't bleed
    // into each other through the first 3 mip levels (down to 8px glyphs)
    static S32 const c_cellAlignment = 8;
    static S32 const c_cellPadding = c_cellAlignment / 2;

    //////////////////////////////////////////
    static S32 const c_atlasSizeMin = 128;
    static S32 const c_atlasSizeMax = 4096;


    //////////////////////////////////////////
    // Struct FontSpriteAtlasBlock
    //
    // Grid of animation frames (or a single static frame)
    //
    //////////////////////////////////////////
    struct FontSpriteAtlasBlock
    {
        //////////////////////////////////////////
        inline Vec2S getSize() const { return Vec2S(cellSize.x * columns, cellSize.y * rows); }

        //////////////////////////////////////////
        inline Vec2S getCellPosition(S32 _frameIndex) const
        {
            return Vec2S(
                position.x + (_frameIndex % columns) * cellSize.x,
                position.y + (_frameIndex / columns) * cellSize.y);
        }

        Size entryIndex = 0u;
        Sprite const* sprite = nullptr;
        PixelSheet2D pixels;

        Vec2S glyphSize = Vec2S::c_zero;
        Vec2S cellSize = Vec2S::c_zero;
        S32 columns = 1;
        S32 rows = 1;

        Vec2S position = Vec2S::c_zero;
    };


    //////////////////////////////////////////
    static bool LoadSpritePixels(Sprite const* _sprite, PixelSheet2D& _outPixels)
    {
        Texture2DPtr const& texture = _sprite->getTexture();

        AssetFilePtr const& assetFile = AssetManager::GetInstancePtr()->getAssetFileByFileName(texture->getName().asHashedCString());
        if (assetFile)
        {
            Vector<PixelSheet2D> pixelSheets = TextureManager::GetCurrentInstancePtr()->loadPixelSheets2D(assetFile);
            return !pixelSheets.empty() && PixelSheet2DHelper::ConvertToRGBA_U8(pixelSheets[0], _outPixels);
        }

        PixelSheet2D pixelSheet;
        return texture->readAsPixelSheet(pixelSheet, PixelFormat::None) && PixelSheet2DHelper::ConvertToRGBA_U8(pixelSheet, _outPixels);
    }

    //////////////////////////////////////////
    // Alpha weighted area filter
    static void ResampleFrame(
        PixelSheet2D const& _src,
        Rect2F const& _srcRect,
        PixelSheet2D& _dst,
        Vec2S const& _dstPosition,
        Vec2S const& _dstSize)
    {
        U8 const* const srcData = _src.getDataRO();
        U8* const dstData = _dst.getDataRW();

        Vec2F const scale(_srcRect.size.x / (F32)_dstSize.x, _srcRect.size.y / (F32)_dstSize.y);

        for (S32 y = 0; y < _dstSize.y; ++y)
        {
            F32 const srcY0 = _srcRect.position.y + (F32)y * scale.y;
            F32 const srcY1 = srcY0 + scale.y;
            S32 const rowBegin = Math::Clamp((S32)srcY0, 0, _src.getHeight() - 1);
            S32 const rowEnd = Math::Clamp((S32)Math::Ceil(srcY1), rowBegin + 1, _src.getHeight());

            for (S32 x = 0; x < _dstSize.x; ++x)
            {
                F32 const srcX0 = _srcRect.position.x + (F32)x * scale.x;
                F32 const srcX1 = srcX0 + scale.x;
                S32 const columnBegin = Math::Clamp((S32)srcX0, 0, _src.getWidth() - 1);
                S32 const columnEnd = Math::Clamp((S32)Math::Ceil(srcX1), columnBegin + 1, _src.getWidth());

                F32 color[3] = { 0.0f, 0.0f, 0.0f };
                F32 alpha = 0.0f;
                F32 weightSum = 0.0f;

                for (S32 row = rowBegin; row < rowEnd; ++row)
                {
                    F32 const rowWeight = Math::Min(srcY1, (F32)(row + 1)) - Math::Max(srcY0, (F32)row);

                    for (S32 column = columnBegin; column < columnEnd; ++column)
                    {
                        F32 const weight = rowWeight * (Math::Min(srcX1, (F32)(column + 1)) - Math::Max(srcX0, (F32)column));
                        if (weight <= 0.0f)
                            continue;

                        U8 const* texel = srcData + ((Size)row * (Size)_src.getWidth() + (Size)column) * 4u;
                        F32 const alphaWeight = weight * (F32)texel[3];

                        for (S32 c = 0; c < 3; ++c)
                            color[c] += alphaWeight * (F32)texel[c];
                        alpha += alphaWeight;
                        weightSum += weight;
                    }
                }

                if (alpha <= 0.0f || weightSum <= 0.0f)
                    continue;

                U8* texel = dstData + ((Size)(_dstPosition.y + y) * (Size)_dst.getWidth() + (Size)(_dstPosition.x + x)) * 4u;
                for (S32 c = 0; c < 3; ++c)
                    texel[c] = (U8)Math::Clamp(color[c] / alpha + 0.5f, 0.0f, 255.0f);
                texel[3] = (U8)Math::Clamp(alpha / weightSum + 0.5f, 0.0f, 255.0f);
            }
        }
    }

    //////////////////////////////////////////
    // Spreads colors into transparent texels, otherwise bilinear and mip filtering
    // would darken glyph edges with their black color
    static void BleedColors(
        PixelSheet2D& _sheet,
        Vec2S const& _cellPosition,
        Vec2S const& _cellSize,
        Vector<U8>& _filledScratch,
        Vector<U8>& _prevFilledScratch)
    {
        U8* const data = _sheet.getDataRW();
        Size const sheetWidth = (Size)_sheet.getWidth();
        auto getTexel =
            [&](S32 _x, S32 _y) -> U8*
            {
                return data + ((Size)(_cellPosition.y + _y) * sheetWidth + (Size)(_cellPosition.x + _x)) * 4u;
            };

        _filledScratch.resize((Size)_cellSize.x * (Size)_cellSize.y);
        for (S32 y = 0; y < _cellSize.y; ++y)
            for (S32 x = 0; x < _cellSize.x; ++x)
                _filledScratch[y * _cellSize.x + x] = getTexel(x, y)[3] > 0u ? 1u : 0u;

        for (S32 pass = 0; pass < c_cellAlignment; ++pass)
        {
            _prevFilledScratch = _filledScratch;

            for (S32 y = 0; y < _cellSize.y; ++y)
            {
                for (S32 x = 0; x < _cellSize.x; ++x)
                {
                    if (_prevFilledScratch[y * _cellSize.x + x])
                        continue;

                    U32 color[3] = { 0u, 0u, 0u };
                    U32 neighborsCount = 0u;

                    S32 const neighborYEnd = Math::Min(_cellSize.y, y + 2);
                    S32 const neighborXEnd = Math::Min(_cellSize.x, x + 2);
                    for (S32 neighborY = Math::Max(0, y - 1); neighborY < neighborYEnd; ++neighborY)
                    {
                        for (S32 neighborX = Math::Max(0, x - 1); neighborX < neighborXEnd; ++neighborX)
                        {
                            if (!_prevFilledScratch[neighborY * _cellSize.x + neighborX])
                                continue;

                            U8 const* neighbor = getTexel(neighborX, neighborY);
                            for (S32 c = 0; c < 3; ++c)
                                color[c] += neighbor[c];
                            ++neighborsCount;
                        }
                    }

                    if (neighborsCount == 0u)
                        continue;

                    U8* texel = getTexel(x, y);
                    for (S32 c = 0; c < 3; ++c)
                        texel[c] = (U8)(color[c] / neighborsCount);
                    _filledScratch[y * _cellSize.x + x] = 1u;
                }
            }
        }
    }

    //////////////////////////////////////////
    // Shelf packing, expects blocks sorted by height (tallest first)
    static bool PackBlocks(Vector<FontSpriteAtlasBlock>& _blocks, Vec2S const& _atlasSize)
    {
        Vec2S cursor = Vec2S::c_zero;
        S32 shelfHeight = 0;

        for (FontSpriteAtlasBlock& block : _blocks)
        {
            Vec2S const size = block.getSize();

            if (cursor.x + size.x > _atlasSize.x)
            {
                cursor = Vec2S(0, cursor.y + shelfHeight);
                shelfHeight = 0;
            }

            if (size.x > _atlasSize.x || cursor.y + size.y > _atlasSize.y)
                return false;

            block.position = cursor;
            cursor.x += size.x;
            shelfHeight = Math::Max(shelfHeight, size.y);
        }

        return true;
    }

    //////////////////////////////////////////
    static void SetupBlockLayout(FontSpriteAtlasBlock& _block)
    {
        Vec2F const& frameSize = _block.sprite->getColorSize();
        _block.glyphSize.y = Math::Clamp((S32)Math::Round(frameSize.y), 1, c_glyphHeightMax);
        _block.glyphSize.x = Math::Max(1, (S32)Math::Round(frameSize.x * (F32)_block.glyphSize.y / frameSize.y));

        _block.cellSize = Vec2S(
            (S32)Math::Align((Size)(_block.glyphSize.x + 2 * c_cellPadding), (Size)c_cellAlignment),
            (S32)Math::Align((Size)(_block.glyphSize.y + 2 * c_cellPadding), (Size)c_cellAlignment));

        // Keep the block close to a square
        S32 const framesCount = _block.sprite->getFlipbook().framesCount;
        while (_block.columns * _block.columns * _block.cellSize.x < framesCount * _block.cellSize.y)
            ++_block.columns;
        _block.columns = Math::Min(_block.columns, framesCount);
        _block.rows = (framesCount + _block.columns - 1) / _block.columns;
    }


    //////////////////////////////////////////
    // Class FontSpriteAtlas
    //
    //////////////////////////////////////////
    void FontSpriteAtlas::build(Vector<SpritePtr> const& _sprites)
    {
        MAZE_PROFILE_EVENT("FontSpriteAtlas::build");

        clear();
        m_entries.resize(_sprites.size());

        Vector<FontSpriteAtlasBlock> blocks;
        blocks.reserve(_sprites.size());

        for (Size i = 0; i < _sprites.size(); ++i)
        {
            Sprite const* sprite = _sprites[i].get();
            if (!sprite || !sprite->getTexture() || sprite->getColorSize().x < 1.0f || sprite->getColorSize().y < 1.0f)
                continue;

            blocks.emplace_back();
            FontSpriteAtlasBlock& block = blocks.back();
            if (LoadSpritePixels(sprite, block.pixels))
            {
                block.entryIndex = i;
                block.sprite = sprite;
                SetupBlockLayout(block);
                continue;
            }
            blocks.pop_back();

            MAZE_WARNING(
                "Sprite '%s' has no readable pixels - it takes a separate font texture slot and is not animated!",
                sprite->getName().c_str());
            m_entries[i].texture = sprite->getTexture();
            m_entries[i].textureCoords = Rect2F(sprite->getTextureCoordLB(), sprite->getTextureCoordSize());
        }

        if (blocks.empty())
            return;

        eastl::sort(
            blocks.begin(),
            blocks.end(),
            [](FontSpriteAtlasBlock const& _a, FontSpriteAtlasBlock const& _b) { return _a.getSize().y > _b.getSize().y; });

        S32 const atlasSizeMax = Math::Min((S32)c_atlasSizeMax, RenderSystem::GetCurrentInstancePtr()->getTextureMaxSize());
        Vec2S atlasSize(c_atlasSizeMin, c_atlasSizeMin);
        while (!PackBlocks(blocks, atlasSize))
        {
            if (atlasSize.x <= atlasSize.y)
                atlasSize.x *= 2;
            else
                atlasSize.y *= 2;

            MAZE_ERROR_RETURN_IF(
                Math::Max(atlasSize.x, atlasSize.y) > atlasSizeMax,
                "Font sprites don't fit into a %dx%d atlas!", atlasSizeMax, atlasSizeMax);
        }

        PixelSheet2D atlasSheet(atlasSize, PixelFormat::RGBA_U8);
        atlasSheet.fill((U8)0u);

        Texture2DPtr texture = Texture2D::Create();
        Vec2F const invAtlasSize(1.0f / (F32)atlasSize.x, 1.0f / (F32)atlasSize.y);

        Vector<U8> filledScratch;
        Vector<U8> prevFilledScratch;

        for (FontSpriteAtlasBlock const& block : blocks)
        {
            SpriteFlipbook const& flipbook = block.sprite->getFlipbook();

            for (S32 i = 0; i < flipbook.framesCount; ++i)
            {
                Vec2S const cellPosition = block.getCellPosition(i);
                ResampleFrame(
                    block.pixels,
                    block.sprite->getFrameRect(i),
                    atlasSheet,
                    Vec2S(cellPosition.x + c_cellPadding, cellPosition.y + c_cellPadding),
                    block.glyphSize);
                BleedColors(atlasSheet, cellPosition, block.cellSize, filledScratch, prevFilledScratch);
            }

            FontSpriteAtlasEntry& entry = m_entries[block.entryIndex];
            entry.texture = texture;
            entry.textureCoords = Rect2F(
                (F32)(block.position.x + c_cellPadding) * invAtlasSize.x,
                (F32)(block.position.y + c_cellPadding) * invAtlasSize.y,
                (F32)block.glyphSize.x * invAtlasSize.x,
                (F32)block.glyphSize.y * invAtlasSize.y);

            if (flipbook.isAnimated())
            {
                entry.animation.framesCount = (U32)flipbook.framesCount;
                entry.animation.columns = (U32)block.columns;
                entry.animation.frameDuration = 1.0f / flipbook.framesPerSecond;
                entry.animation.loopDelay = flipbook.loopDelay;
                entry.animation.frameStride = Vec2F(
                    (F32)block.cellSize.x * invAtlasSize.x,
                    (F32)block.cellSize.y * invAtlasSize.y);
            }
        }

        texture->setName(HashedString("FontSpriteAtlas"));
        texture->loadTexture(atlasSheet);
        texture->setMagFilter(TextureFilter::Linear);
        texture->setMinFilter(TextureFilter::LinearMipmapLinear);
    }

    //////////////////////////////////////////
    void FontSpriteAtlas::clear()
    {
        m_entries.clear();
    }

    //////////////////////////////////////////
    void FontSpriteAtlas::collectAllTextures(Vector<Texture2DPtr>& _result) const
    {
        for (FontSpriteAtlasEntry const& entry : m_entries)
        {
            if (entry.texture && eastl::find(_result.begin(), _result.end(), entry.texture) == _result.end())
                _result.push_back(entry.texture);
        }
    }


} // namespace Maze
//////////////////////////////////////////
