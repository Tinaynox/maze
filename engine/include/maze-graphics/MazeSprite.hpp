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
#if (!defined(_MazeSprite_hpp_))
#define _MazeSprite_hpp_


//////////////////////////////////////////
#include "maze-graphics/MazeGraphicsHeader.hpp"
#include "maze-graphics/MazeRenderWindow.hpp"
#include "maze-graphics/MazeRenderDrawTopology.hpp"
#include "maze-core/utils/MazeMultiDelegate.hpp"
#include "maze-core/utils/MazeEnumClass.hpp"
#include "maze-core/system/MazeWindowVideoMode.hpp"
#include "maze-core/system/MazeWindow.hpp"
#include "maze-core/utils/MazeUpdater.hpp"
#include "maze-core/utils/MazeManagedSharedObject.hpp"
#include "maze-core/system/MazeInputEvent.hpp"
#include "maze-core/containers/MazeFastVector.hpp"
#include "maze-core/math/MazeRect2.hpp"


//////////////////////////////////////////
namespace Maze
{
    //////////////////////////////////////////
    MAZE_USING_MANAGED_SHARED_PTR(Sprite);
    MAZE_USING_MANAGED_SHARED_PTR(Texture2D);


    //////////////////////////////////////////
    // Struct SpriteSliceBorder
    //
    //////////////////////////////////////////
    struct MAZE_GRAPHICS_API SpriteSliceBorder
    {
        //////////////////////////////////////////
        SpriteSliceBorder();

        //////////////////////////////////////////
        SpriteSliceBorder(F32 _left, F32 _bottom, F32 _right, F32 _top);

        //////////////////////////////////////////
        bool isBorderExists() const;

        F32 left;
        F32 bottom;
        F32 right;
        F32 top;        
    };


    //////////////////////////////////////////
    // Struct SpriteFlipbook
    //
    // Frame animation laid out as a grid, left to right, top to bottom.
    // Described by the 'flipbook' block of the sprite asset unit (.mzmeta)
    //
    //////////////////////////////////////////
    struct MAZE_GRAPHICS_API SpriteFlipbook
    {
        //////////////////////////////////////////
        static SpriteFlipbook FromDataBlock(DataBlock const& _dataBlock);

        //////////////////////////////////////////
        inline bool isAnimated() const { return framesCount > 1; }

        //////////////////////////////////////////
        inline bool operator==(SpriteFlipbook const& _other) const
        {
            return columns == _other.columns
                && rows == _other.rows
                && framesCount == _other.framesCount
                && framesPerSecond == _other.framesPerSecond
                && loopDelay == _other.loopDelay;
        }

        //////////////////////////////////////////
        inline bool operator!=(SpriteFlipbook const& _other) const { return !(*this == _other); }

        S32 columns = 1;
        S32 rows = 1;
        S32 framesCount = 1;
        F32 framesPerSecond = 12.0f;
        // Seconds the last frame is held before the animation restarts
        F32 loopDelay = 0.0f;
    };


    //////////////////////////////////////////
    // Class Sprite
    //
    //                  nativeSize
    //                -------------------
    //                |    colorSize    |
    //                |   -----------   |
    //                |   |XYXYXYXYX|   |
    //                |   |YXYXYXYXY|   |
    //                |   |XYXYXYXYX|   |
    // colorOffset    |-> o----------   |
    // colorPosition  | /               |
    //                -------------------
    //
    //////////////////////////////////////////
    class MAZE_GRAPHICS_API Sprite
        : public ManagedSharedObject<Sprite>
        , public IndexedResource<Sprite>
        , public MultiDelegateCallbackReceiver
        , public IStringSerializable
    {
    public:

        //////////////////////////////////////////
        virtual ~Sprite();

        //////////////////////////////////////////
        static SpritePtr Create();

        //////////////////////////////////////////
        static SpritePtr Create(
            Texture2DPtr const& _texture,
            Vec2F const& _colorPosition,
            Vec2F const& _colorSize,
            Vec2F const& _colorOffset,
            Vec2F const& _nativeSize = Vec2F::c_zero);

        //////////////////////////////////////////
        static SpritePtr Create(
            Texture2DPtr const& _texture,
            Vec2F const& _nativePosition = Vec2F::c_zero,
            Vec2F const& _nativeSize = Vec2F::c_zero);

        //////////////////////////////////////////
        void set(Texture2DPtr const& _texture);

        //////////////////////////////////////////
        void set(
            Texture2DPtr const& _texture,
            Vec2F const& _colorPosition,
            Vec2F const& _colorSize,
            Vec2F const& _colorOffset,
            Vec2F const& _nativeSize);


        //////////////////////////////////////////
        HashedString const& getName() const { return m_name; }

        //////////////////////////////////////////
        void setName(HashedString const& _name)
        {
            m_name = _name;
            eventDataChanged(this);
        }


        //////////////////////////////////////////
        inline Texture2DPtr const& getTexture() const { return m_texture; }


        //////////////////////////////////////////
        inline Vec2F const& getColorOffset() const { return m_colorOffset; }


        //////////////////////////////////////////
        void setColorPosition(Vec2F const& _colorPosition);

        //////////////////////////////////////////
        inline Vec2F const& getColorPosition() const { return m_colorPosition; }

        //////////////////////////////////////////
        void setColorSize(Vec2F const& _colorSize);

        //////////////////////////////////////////
        inline Vec2F const& getColorSize() const { return m_colorSize; }


        //////////////////////////////////////////
        void setNativeSize(Vec2F const& _nativeSize);

        //////////////////////////////////////////
        inline Vec2F const& getNativeSize() const { return m_nativeSize; }


        //////////////////////////////////////////
        inline Vec2F const& getTextureCoordLB() const { return m_textureCoordLB; }

        //////////////////////////////////////////
        inline Vec2F const& getTextureCoordRT() const { return m_textureCoordRT; }

        //////////////////////////////////////////
        inline Vec2F getTextureCoordSize() const { return m_textureCoordRT - m_textureCoordLB; }


        //////////////////////////////////////////
        inline void setSliceBorder(SpriteSliceBorder const& _sliceBorder)
        {
            m_sliceBorder = _sliceBorder;
            eventDataChanged(this);
        }

        //////////////////////////////////////////
        inline void setSliceBorder(F32 _left, F32 _bottom, F32 _right, F32 _top)
        {
            setSliceBorder(SpriteSliceBorder(_left, _bottom, _right, _top));
        }

        //////////////////////////////////////////
        inline SpriteSliceBorder const& getSliceBorder() const { return m_sliceBorder; }

        //////////////////////////////////////////
        // The color rect of a flipbook sprite is its first frame
        void setFlipbook(SpriteFlipbook const& _flipbook);

        //////////////////////////////////////////
        inline SpriteFlipbook const& getFlipbook() const { return m_flipbook; }

        //////////////////////////////////////////
        // Rect of the flipbook frame inside the texture, in pixels
        Rect2F getFrameRect(S32 _frameIndex) const;


        //////////////////////////////////////////
        void updateTextureCoords();

    public:

        //////////////////////////////////////////
        MultiDelegate<Sprite*> eventDataChanged;

    public:

        //////////////////////////////////////////
        virtual String toString() const MAZE_OVERRIDE;

        //////////////////////////////////////////
        virtual void setString(CString _data, Size _count) MAZE_OVERRIDE;

    public:

        //////////////////////////////////////////
        static void FromString(SpritePtr& _value, CString _data, Size _count);

        //////////////////////////////////////////
        static void ToString(Sprite const* _value, String& _data);

    protected:

        //////////////////////////////////////////
        Sprite();

        //////////////////////////////////////////
        bool init();

        //////////////////////////////////////////
        bool init(
            Texture2DPtr const& _texture,
            Vec2F const& _colorPosition,
            Vec2F const& _colorSize,
            Vec2F const& _colorOffset,
            Vec2F const& _nativeSize);

        //////////////////////////////////////////
        // Invoked when the texture receives new pixel data (e.g. async loading finished)
        void notifyTextureLoaded(Texture2D* _texture);

        //////////////////////////////////////////
        void updateAutoSize();

    protected:
        HashedString m_name;
        Texture2DPtr m_texture;

        Vec2F m_colorOffset;
        Vec2F m_colorPosition;
        Vec2F m_colorSize;
        Vec2F m_nativeSize;

        Vec2F m_textureCoordLB;
        Vec2F m_textureCoordRT;

        SpriteSliceBorder m_sliceBorder;

        SpriteFlipbook m_flipbook;

        // True while colorSize/nativeSize mirror the texture (or flipbook frame) size,
        // so they are recalculated when the texture data arrives
        bool m_autoSize = false;
    };
        

    //////////////////////////////////////////
    // Class SpriteAssetRef
    //
    //////////////////////////////////////////
    class MAZE_GRAPHICS_API SpriteAssetRef
        : public IStringSerializable
        , public IDataBlockSerializable
    {
    public:

        //////////////////////////////////////////
        SpriteAssetRef(Sprite* _value)
            : m_sprite(_value ? _value->getSharedPtr() : nullptr)
        {}

        //////////////////////////////////////////
        SpriteAssetRef(SpritePtr const& _value = nullptr)
            : m_sprite(_value)
        {}

        //////////////////////////////////////////
        void setSprite(Sprite* _value) { m_sprite = _value ? _value->getSharedPtr() : nullptr; }

        //////////////////////////////////////////
        void setSprite(SpritePtr const& _value) { m_sprite = _value; }

        //////////////////////////////////////////
        inline SpritePtr const& getSprite() const { return m_sprite; }

        //////////////////////////////////////////
        virtual String toString() const MAZE_OVERRIDE;

        //////////////////////////////////////////
        virtual void setString(CString _data, Size _count) MAZE_OVERRIDE;


        //////////////////////////////////////////
        inline bool operator==(SpriteAssetRef const& _value) const { return m_sprite == _value.getSprite(); }

        //////////////////////////////////////////
        inline bool operator!=(SpriteAssetRef const& _value) const { return m_sprite != _value.getSprite(); }

    public:
        //////////////////////////////////////////
        virtual bool loadFromDataBlock(DataBlock const& _dataBlock) MAZE_OVERRIDE;

        //////////////////////////////////////////
        virtual void toDataBlock(DataBlock& _dataBlock) const MAZE_OVERRIDE;

    private:
        SpritePtr m_sprite;
    };

} // namespace Maze
//////////////////////////////////////////


#endif // _MazeSprite_hpp_
//////////////////////////////////////////
