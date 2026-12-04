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
#if (!defined(_MazeFontGlyph_hpp_))
#define _MazeFontGlyph_hpp_


//////////////////////////////////////////
#include "maze-ui/MazeUIHeader.hpp"
#include "maze-core/math/MazeRect2.hpp"
#include "maze-core/math/MazeVec3.hpp"
#include "maze-core/ecs/MazeEntity.hpp"


//////////////////////////////////////////
namespace Maze
{
    //////////////////////////////////////////
    MAZE_USING_MANAGED_SHARED_PTR(Sprite);
    MAZE_USING_MANAGED_SHARED_PTR(Texture2D);
    MAZE_USING_SHARED_PTR(TrueTypeFont);
    

    //////////////////////////////////////////
    // Struct FontGlyphAnimation
    //
    // Played entirely by the font vertex shader - the text mesh is never rebuilt
    //
    //////////////////////////////////////////
    struct MAZE_UI_API FontGlyphAnimation
    {
        //////////////////////////////////////////
        // Each component holds two 12-bit integers (see GetGlyphFrameOffset in the font shaders):
        //   x - frames count, columns count
        //   y - frame duration (1/1000 s), loop delay (1/100 s)
        //   z - frame stride (1/4096 of the texture)
        // Zero vector means a static glyph
        Vec3F pack() const;

        U32 framesCount = 1u;
        U32 columns = 1u;
        F32 frameDuration = 0.0f;
        F32 loopDelay = 0.0f;
        // Distance between neighbor frames in texture coordinates
        Vec2F frameStride = Vec2F::c_zero;
    };


    //////////////////////////////////////////
    // Struct FontGlyph
    //
    //////////////////////////////////////////
    struct MAZE_UI_API FontGlyph
    {
        // Offset to move horizontally to the next character
        F32 advance = 0.0f;
        // Bounding rectangle of the glyph, in coordinates relative to the baseline
        Rect2F	bounds;
        // Font's texture
        Texture2DPtr texture;
        // Texture coordinates of the glyph inside the font's texture
        Rect2S textureRect;
        // Texture coordinates of the glyph inside the font's texture
        Rect2F textureCoords;
        // Keeps its own colors, only the text alpha is applied
        bool colored = false;
        FontGlyphAnimation animation;
    };


    //////////////////////////////////////////
    // Enum FontGlyphStorageType
    //
    //////////////////////////////////////////
    enum class MAZE_UI_API FontGlyphStorageType
    {
        None = 0,
        TrueTypeFont,
        Sprite,
        Entity
    };


    //////////////////////////////////////////
    // Struct SpriteFontGlyphData
    //
    // Metrics are in ems, so a sprite glyph follows any font size
    //
    //////////////////////////////////////////
    struct MAZE_UI_API SpriteFontGlyphData
    {
        String spriteName;

        // Glyph height, the glyph is centered on capital letters
        F32 scale = 1.2f;
        Vec2F offset = Vec2F::c_zero;
        // Empty space on each side
        F32 spacing = 0.06f;
        // Multiplied by the text color (for monochrome icons)
        bool tinted = false;

        SpritePtr sprite;
        Size atlasEntryIndex = 0u;
        Map<U32, FontGlyph> glyphs;
    };


    //////////////////////////////////////////
    // Struct EntityFontGlyphData
    //
    //////////////////////////////////////////
    struct MAZE_UI_API EntityFontGlyphData
    {
        //////////////////////////////////////////
        FontGlyph const& ensureGlyph(U32 _fontSize);

        //////////////////////////////////////////
        EntityPtr const& getPrefab();

        EntityPtr prefab;
        String prefabName;
        U32 prefabGlyphFontSize = 0u;
        FontGlyph prefabGlyph;
        Map<U32, FontGlyph> glyphs;
    };


    //////////////////////////////////////////
    // Struct FontGlyphStorageData
    //
    //////////////////////////////////////////
    struct MAZE_UI_API FontGlyphStorageData
        : public MultiDelegateCallbackReceiver
    {
        //////////////////////////////////////////
        inline FontGlyphStorageData(FontGlyphStorageType _type = FontGlyphStorageType::None)
            : fromCodePoints(0)
            , toCodePoints(0)
            , type(_type)
        {
        }

        //////////////////////////////////////////
        virtual ~FontGlyphStorageData()
        {
            setTrueTypeFont(nullptr);
        }

        //////////////////////////////////////////
        inline FontGlyphStorageData(FontGlyphStorageData const& _other)
        {
            fromCodePoints = _other.fromCodePoints;
            toCodePoints = _other.toCodePoints;
            type = _other.type;

            spriteData = _other.spriteData;
            entityData = _other.entityData;

            setTrueTypeFont(_other.trueTypeFont);
        }

        //////////////////////////////////////////
        inline bool contains(U32 _codePoint) const
        {
            return (_codePoint >= fromCodePoints) && (_codePoint <= toCodePoints);
        }

        //////////////////////////////////////////
        void collectAllTextures(U32 _fontSize, bool _bold, Vector<Texture2DPtr>& _result) const;


        //////////////////////////////////////////
        void setTrueTypeFont(TrueTypeFontPtr const& _trueTypeFont);

        //////////////////////////////////////////
        inline TrueTypeFontPtr const& getTrueTypeFont() const { return trueTypeFont; }

    public:

        //////////////////////////////////////////
        MultiDelegate<> eventTexturesChanged;

    private:

        //////////////////////////////////////////
        void notifyTexturesChanged()
        {
            eventTexturesChanged();
        }

    public:
        U32 fromCodePoints;
        U32 toCodePoints;
        FontGlyphStorageType type;

        SpriteFontGlyphData spriteData;
        EntityFontGlyphData entityData;

    private:
        TrueTypeFontPtr trueTypeFont;
    };
    

} // namespace Maze
//////////////////////////////////////////


#endif // _MazeFont_hpp_
//////////////////////////////////////////
