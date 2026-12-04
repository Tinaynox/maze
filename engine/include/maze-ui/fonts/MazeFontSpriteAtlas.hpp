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
#if (!defined(_MazeFontSpriteAtlas_hpp_))
#define _MazeFontSpriteAtlas_hpp_


//////////////////////////////////////////
#include "maze-ui/MazeUIHeader.hpp"
#include "maze-ui/fonts/MazeFontGlyph.hpp"


//////////////////////////////////////////
namespace Maze
{
    //////////////////////////////////////////
    MAZE_USING_MANAGED_SHARED_PTR(Sprite);
    MAZE_USING_MANAGED_SHARED_PTR(Texture2D);


    //////////////////////////////////////////
    // Struct FontSpriteAtlasEntry
    //
    //////////////////////////////////////////
    struct MAZE_UI_API FontSpriteAtlasEntry
    {
        Texture2DPtr texture;
        // Texture coordinates of the first frame
        Rect2F textureCoords;
        FontGlyphAnimation animation;
    };


    //////////////////////////////////////////
    // Class FontSpriteAtlas
    //
    // Packs all sprite glyphs of a font (with their animation frames) into a single mipmapped
    // texture, so any number of emojis takes one texture slot of the font shader
    //
    //////////////////////////////////////////
    class MAZE_UI_API FontSpriteAtlas
    {
    public:

        //////////////////////////////////////////
        // Entries get the same indices as _sprites
        void build(Vector<SpritePtr> const& _sprites);

        //////////////////////////////////////////
        void clear();

        //////////////////////////////////////////
        inline FontSpriteAtlasEntry const& getEntry(Size _index) const { return m_entries[_index]; }

        //////////////////////////////////////////
        void collectAllTextures(Vector<Texture2DPtr>& _result) const;

    protected:
        Vector<FontSpriteAtlasEntry> m_entries;
    };


} // namespace Maze
//////////////////////////////////////////


#endif // _MazeFontSpriteAtlas_hpp_
//////////////////////////////////////////
