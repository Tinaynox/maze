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
#include "maze-ui/managers/MazeFontManager.hpp"
#include "maze-core/managers/MazeAssetManager.hpp"
#include "maze-core/managers/MazeAssetUnitManager.hpp"
#include "maze-graphics/MazeTexture2D.hpp"
#include "maze-graphics/MazeSprite.hpp"
#include "maze-graphics/managers/MazeGraphicsManager.hpp"
#include "maze-graphics/MazeRenderSystem.hpp"
#include "maze-core/math/MazeMathAlgebra.hpp"
#include "maze-core/managers/MazeSceneManager.hpp"
#include "maze-core/assets/MazeAssetFile.hpp"
#include "maze-core/helpers/MazeFileHelper.hpp"
#include "maze-ui/managers/MazeTrueTypeFontManager.hpp"
#include "maze-ui/managers/MazeFontMaterialManager.hpp"
#include "maze-ui/fonts/MazeFont.hpp"
#include "maze-ui/assets/MazeAssetUnitFont.hpp"


//////////////////////////////////////////
namespace Maze
{
    //////////////////////////////////////////
    // Class FontManager
    //
    //////////////////////////////////////////
    FontManager* FontManager::s_instance = nullptr;

    //////////////////////////////////////////
    FontManager::FontManager()
    {
        s_instance = this;
    }

    //////////////////////////////////////////
    FontManager::~FontManager()
    {
        s_instance = nullptr;
    }

    //////////////////////////////////////////
    void FontManager::Initialize(FontManagerPtr& _uiManager)
    {
        MAZE_CREATE_AND_INIT_SHARED_PTR(FontManager, _uiManager, init());
    }

    //////////////////////////////////////////
    bool FontManager::init()
    {
        TrueTypeFontManager::Initialize(m_trueTypeFontManager);
        if (!m_trueTypeFontManager)
            return false;

        FontMaterialManager::Initialize(m_fontMaterialManager);
        if (!m_fontMaterialManager)
            return false;
        

        if (AssetUnitManager::GetInstancePtr())
        {
            AssetUnitManager::GetInstancePtr()->registerAssetUnitProcessor(
                AssetUnitFont::GetDataBlockId(),
                [](AssetFilePtr const& _file, DataBlock const& _data)
                {
                    return AssetUnitFont::Create(_file, _data);
                });

            AssetUnitManager::GetInstancePtr()->eventAssetUnitAdded.subscribe(
                [](AssetUnitPtr const& _assetUnit)
                {
                    if (_assetUnit->getClassUID() == ClassInfo<AssetUnitFont>::UID())
                        _assetUnit->castRaw<AssetUnitFont>()->initFont();
                });
        }

        if (AssetManager::GetInstancePtr())
        {
            AssetManager::GetInstancePtr()->eventAssetFileAdded.subscribe(
                [](AssetFilePtr const& _assetFile, HashedString const& _extension)
                {
                    if (_extension == MAZE_HCS("mzfont"))
                    {
                        if (!_assetFile->getAssetUnit<AssetUnitFont>())
                            _assetFile->addAssetUnit(AssetUnitFont::Create(_assetFile));
                    }
                    else
                    if (_extension == MAZE_HCS("mzfontextension"))
                    {
                        if (FontManager::GetInstancePtr())
                            FontManager::GetInstancePtr()->m_pendingFontExtensions.push_back(_assetFile);
                    }
                });

            AssetManager::GetInstancePtr()->eventAssetsDirectoryPathAdded.subscribe(
                [](Path const& _path)
                {
                    if (FontManager::GetInstancePtr())
                        FontManager::GetInstancePtr()->applyPendingFontExtensions();
                });

            AssetManager::GetInstancePtr()->eventAssetFileMoved.subscribe(
                [](AssetFilePtr const& _assetFile, Path const& _prevPath)
            {
                if (_assetFile->getExtension() == Path("mzfont"))
                {
                    if (!FontManager::GetInstancePtr())
                        return;

                    StringKeyMap<FontLibraryData>& fontsLibrary = FontManager::GetInstancePtr()->m_fontsLibrary;
                    String prevMaterialName = FileHelper::GetFileNameInPath(_prevPath).toUTF8();
                    StringKeyMap<FontLibraryData>::iterator it = fontsLibrary.find(prevMaterialName);
                    if (it != fontsLibrary.end())
                    {
                        String newAssetName = _assetFile->getFileName().toUTF8();
                        it->second.font->setName(HashedString(newAssetName));
                        fontsLibrary.insert(newAssetName, it->second);
                        fontsLibrary.erase(it);
                    }
                }
            });
        }

        return true;
    }

    //////////////////////////////////////////
    void FontManager::applyPendingFontExtensions()
    {
        Vector<AssetFilePtr> extensions;
        extensions.swap(m_pendingFontExtensions);

        for (AssetFilePtr const& assetFile : extensions)
            applyFontExtension(assetFile);
    }

    //////////////////////////////////////////
    void FontManager::applyFontExtension(AssetFilePtr const& _assetFile)
    {
        DataBlock dataBlock;
        MAZE_ERROR_RETURN_IF(
            !_assetFile->readToDataBlock(dataBlock),
            "Failed to read font extension '%s'!", _assetFile->getFileName().toUTF8().c_str());

        CString spritesFrom = dataBlock.getCString(MAZE_HCS("spritesFrom"));
        MAZE_ERROR_RETURN_IF(
            !spritesFrom,
            "Font extension '%s' has no spritesFrom!", _assetFile->getFileName().toUTF8().c_str());

        for (DataBlock::DataBlockIndex i = 0; i < dataBlock.getDataBlocksCount(); ++i)
        {
            DataBlock const* targetBlock = dataBlock.getDataBlock(i);
            if (targetBlock->getName() != MAZE_HCS("target"))
                continue;

            CString targetName = targetBlock->getCString(MAZE_HCS("font"));
            if (!targetName)
                continue;

            // Editor fonts don't exist in the player
            FontLibraryData const* targetData = getFontLibraryData(targetName);
            if (!targetData || !targetData->font)
                continue;

            FontPtr const target = targetData->font;
            target->addSpritesSource(MAZE_HASHED_CSTRING(spritesFrom));
        }
    }

    //////////////////////////////////////////
    FontLibraryData const* FontManager::getFontLibraryData(HashedCString _fontName)
    {
        StringKeyMap<FontLibraryData>::const_iterator it = m_fontsLibrary.find(_fontName);
        if (it != m_fontsLibrary.end())
            return &it->second;
        return nullptr;
    }

    //////////////////////////////////////////
    FontPtr const& FontManager::getOrLoadFont(
        HashedCString _font,
        bool _syncLoad)
    {
        static FontPtr const nullPointer;

        FontLibraryData const* libraryData = getFontLibraryData(_font);
        if (libraryData)
        {
            if (libraryData->callbacks.requestLoad)
                libraryData->callbacks.requestLoad(_syncLoad);

            return libraryData->font;
        }

        AssetFilePtr const& assetFile = AssetManager::GetInstancePtr()->getAssetFileByFileName(_font);
        if (!assetFile)
            return nullPointer;

        FontPtr font = Font::Create(assetFile);
        if (!font)
            return nullPointer;

        font->setName(HashedString(_font));
        FontLibraryData* data = addFontToLibrary(font);
        if (data)
        {
            data->callbacks.requestReload =
                [
                    assetFileWeak = (AssetFileWPtr)assetFile,
                    fontWeak = (FontWPtr)font
                ](bool _immediate)
                {
                    AssetFilePtr assetFile = assetFileWeak.lock();
                    FontPtr font = fontWeak.lock();
                    if (assetFile && font)
                        font->loadFromAssetFile(assetFile);
                };
            data->callbacks.hasAnyOfTags =
                [assetFileWeak = (AssetFileWPtr)assetFile](Set<String> const& _tags)
                {
                    if (AssetFilePtr assetFile = assetFileWeak.lock())
                        return assetFile->hasAnyOfTags(_tags);

                    return false;
                };

            return data->font;
        }

        return nullPointer;
    }

    //////////////////////////////////////////
    FontLibraryData* FontManager::addFontToLibrary(
        FontPtr const& _font,
        FontLibraryDataCallbacks const& _callbacks,
        DataBlock const& _info)
    {
        auto it2 = m_fontsLibrary.insert(
            _font->getName(),
            { _font, _callbacks, _info });
        return it2;
    }

    //////////////////////////////////////////
    void FontManager::removeFontFromLibrary(HashedCString _fontName)
    {
        m_fontsLibrary.erase(_fontName);
    }

    //////////////////////////////////////////
    String const& FontManager::getFontName(Font const* _font)
    {
        static String nullPointer;

        for (auto const& fontData : m_fontsLibrary)
        {
            if (fontData.second.font.get() == _font)
                return fontData.first;
        }

        return nullPointer;
    }

    //////////////////////////////////////////
    void FontManager::unloadAssetFontMaterials(Set<String> const& _tags)
    {
        Vector<std::function<void(bool)>> unloadCallbacks;

        m_fontsLibrary.iterate(
            [&](HashedCString _name, FontLibraryData const& _data)
            {
                if (_data.callbacks.hasAnyOfTags && _data.callbacks.hasAnyOfTags(_tags) && _data.callbacks.requestUnload)
                    unloadCallbacks.push_back(_data.callbacks.requestUnload);

                return true;
            });

        for (std::function<void(bool)> const& unloadCallback : unloadCallbacks)
            unloadCallback(true);
    }


} // namespace Maze
//////////////////////////////////////////
