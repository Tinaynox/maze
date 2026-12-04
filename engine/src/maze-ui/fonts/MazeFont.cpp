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
#include "maze-ui/fonts/MazeFont.hpp"
#include "maze-core/managers/MazeAssetUnitManager.hpp"
#include "maze-graphics/managers/MazeSpriteManager.hpp"
#include "maze-graphics/managers/MazeMaterialManager.hpp"
#include "maze-graphics/MazeSprite.hpp"
#include "maze-graphics/MazeMaterial.hpp"
#include "maze-core/assets/MazeAssetFile.hpp"
#include "maze-ui/managers/MazeTrueTypeFontManager.hpp"
#include "maze-ui/managers/MazeFontManager.hpp"
#include "maze-ui/assets/MazeAssetUnitFont.hpp"


//////////////////////////////////////////
namespace Maze
{
    //////////////////////////////////////////
    static bool IsIgnorableCodePoint(U32 _codePoint)
    {
        return _codePoint == 0x200Du || (_codePoint >= 0xFE00u && _codePoint <= 0xFE0Fu);
    }


    //////////////////////////////////////////
    // Class Font
    //
    //////////////////////////////////////////
    MAZE_IMPLEMENT_INDEXED_RESOURCE(Font);

    //////////////////////////////////////////
    Font::Font()
    {
        
    }

    //////////////////////////////////////////
    Font::~Font()
    {
        unsubscribeGlyphsData();
        unsubscribeSprites();
    }

    //////////////////////////////////////////
    FontPtr Font::Create()
    {
        FontPtr object;
        MAZE_CREATE_AND_INIT_SHARED_PTR(Font, object, init());
        return object;
    }

    //////////////////////////////////////////
    FontPtr Font::Create(
        AssetFilePtr const& _assetFile)
    {
        FontPtr font = Font::Create();

        if (font)
            font->loadFromAssetFile(_assetFile);

        return font;
    }

    //////////////////////////////////////////
    bool Font::init()
    {
        return true;
    }

    //////////////////////////////////////////
    bool Font::loadFromAssetFile(
        AssetFilePtr const& _assetFile)
    {
        MAZE_PROFILE_EVENT("Font::loadFromAssetFile");

        MAZE_ERROR_RETURN_VALUE_IF(!_assetFile, false, "Null asset file!");

        setName(HashedString(_assetFile->getFileName().toUTF8()));

        ByteBufferPtr assetFileHeader = _assetFile->readHeaderAsByteBuffer(6);
        assetFileHeader->setByte(5, 0);

        if (strstr((CString)assetFileHeader->getDataRO(), "xml") != nullptr)
        {
            Debug::LogWarning("Obsolete Material format - %s", _assetFile->getFileName().toUTF8().c_str());
            tinyxml2::XMLDocument doc;
            _assetFile->readToXMLDocument(doc);
            return loadFromXMLDocument(doc);
        }
        else
        {
            DataBlock dataBlock;
            ByteBufferPtr byteBuffer = _assetFile->readAsByteBuffer();
            dataBlock.loadFromByteBuffer(*byteBuffer.get());
            return loadFromDataBlock(dataBlock);
        }
        
    }

    //////////////////////////////////////////
    bool Font::loadFromXMLDocument(tinyxml2::XMLDocument& _doc)
    {
        tinyxml2::XMLNode* rootNode = _doc.FirstChild();
        MAZE_ERROR_RETURN_VALUE_IF(!rootNode, false, "File '%s' loading error - empty root node!", m_name.c_str());

        rootNode = rootNode->NextSibling();
        MAZE_ERROR_RETURN_VALUE_IF(!rootNode, false, "File '%s' loading error - empty root node children!", m_name.c_str());

        unsubscribeGlyphsData();
        unsubscribeSprites();
        m_spriteAtlasDirty = true;

        m_glyphsData.clear();
        m_glyphsMap.clear();

        tinyxml2::XMLNode* childNode = rootNode->FirstChild();
        while (childNode)
        {
            tinyxml2::XMLElement* childElement = childNode->ToElement();
            if (!childElement)
            {
                childNode = childNode->NextSibling();
                continue;
            }

            if (strcmp(childElement->Name(), "Main") == 0)
            {
                CString fileStr = childElement->Attribute("file");
                if (fileStr)
                {
                    m_defaultGlyphsData.type = FontGlyphStorageType::TrueTypeFont;
                    m_defaultGlyphsData.setTrueTypeFont(TrueTypeFontManager::GetInstancePtr()->getOrLoadTrueTypeFont(fileStr));
                }
            }
            else
            if (strcmp(childElement->Name(), "TrueType") == 0)
            {
                CString fileStr = childElement->Attribute("file");
                if (fileStr)
                {
                    const TrueTypeFontPtr& trueTypeFont = TrueTypeFontManager::GetInstancePtr()->getOrLoadTrueTypeFont(fileStr);
                    if (trueTypeFont)
                    {

                        tinyxml2::XMLNode* symbolsNode = childNode->FirstChild();
                        while (symbolsNode)
                        {
                            tinyxml2::XMLElement* symbolsElement = symbolsNode->ToElement();
                            if (!symbolsElement)
                            {
                                symbolsNode = symbolsNode->NextSibling();
                                continue;
                            }

                            CString fromStr = symbolsElement->Attribute("from");
                            CString toStr = symbolsElement->Attribute("to");
                            if (fromStr && toStr)
                            {
                                U32 from = 0;
                                U32 to = 0;
                                {
                                    StringStream ss;
                                    ss << std::hex << fromStr;
                                    ss >> from;
                                }
                                {
                                    StringStream ss;
                                    ss << std::hex << toStr;
                                    ss >> to;
                                }

                                FontGlyphStorageData glyphsData;
                                glyphsData.fromCodePoints = from;
                                glyphsData.toCodePoints = to;
                                glyphsData.type = FontGlyphStorageType::TrueTypeFont;
                                glyphsData.setTrueTypeFont(trueTypeFont);
                                m_glyphsData.push_back(glyphsData);
                                m_glyphsMap.clear();
                            }

                            symbolsNode = symbolsNode->NextSibling();
                        }
                    }
                }
            }
            else
            if (strcmp(childElement->Name(), "Sprite") == 0)
            {
                CString symbolStr = childElement->Attribute("symbol");
                CString spriteStr = childElement->Attribute("sprite");

                if (symbolStr && spriteStr)
                {
                    U32 symbol = 0;
                    StringStream ss;
                    ss << std::hex << symbolStr;
                    ss >> symbol;

                    SpriteFontGlyphData spriteData;
                    spriteData.spriteName = spriteStr;
                    addSpriteGlyph(symbol, spriteData);
                }
            }
            else
            if (strcmp(childElement->Name(), "Entity") == 0)
            {
                CString symbolStr = childElement->Attribute("symbol");
                CString prefabStr = childElement->Attribute("prefab");

                if (symbolStr && prefabStr)
                {
                    U32 symbol = 0;
                    StringStream ss;
                    ss << std::hex << symbolStr;
                    ss >> symbol;

                    FontGlyphStorageData glyphsData;
                    glyphsData.fromCodePoints = symbol;
                    glyphsData.toCodePoints = symbol;
                    glyphsData.type = FontGlyphStorageType::Entity;
                    glyphsData.entityData.prefabName = prefabStr;
                    glyphsData.entityData.prefab = nullptr; // prefabStr
                    glyphsData.entityData.prefabGlyphFontSize = StringHelper::StringToU32(childElement->Attribute("fontSize"));
                    glyphsData.entityData.prefabGlyph.advance = StringHelper::StringToF32(childElement->Attribute("advance"));
                    glyphsData.entityData.prefabGlyph.bounds.position = Vec2F::FromString(childElement->Attribute("boundsPosition"));
                    glyphsData.entityData.prefabGlyph.bounds.size = Vec2F::FromString(childElement->Attribute("boundsSize"));
                    m_glyphsData.push_back(glyphsData);
                    m_glyphsMap.clear();
                }
            }

            childNode = childNode->NextSibling();
        }

        importSpritesFromSources();

        subscribeGlyphsData();

        notifyTexturesChanged();

        return true;
    }

    //////////////////////////////////////////
    bool Font::loadFromDataBlock(DataBlock const& _dataBlock)
    {
        unsubscribeGlyphsData();
        unsubscribeSprites();
        m_spriteAtlasDirty = true;

        m_glyphsData.clear();
        m_glyphsMap.clear();

        for (DataBlock::DataBlockIndex i = 0; i < _dataBlock.getDataBlocksCount(); ++i)
        {
            DataBlock const* subBlock = _dataBlock.getDataBlock(i);
            if (subBlock->getName() == MAZE_HCS("main"))
            {
                CString fileStr = subBlock->getCString(MAZE_HCS("file"));
                if (fileStr)
                {
                    m_defaultGlyphsData.type = FontGlyphStorageType::TrueTypeFont;
                    m_defaultGlyphsData.setTrueTypeFont(TrueTypeFontManager::GetInstancePtr()->getOrLoadTrueTypeFont(fileStr));
                }
            }
            else
            if (subBlock->getName() == MAZE_HCS("trueType"))
            {
                CString fileStr = subBlock->getCString(MAZE_HCS("file"));
                if (fileStr)
                {
                    const TrueTypeFontPtr& trueTypeFont = TrueTypeFontManager::GetInstancePtr()->getOrLoadTrueTypeFont(fileStr);
                    if (trueTypeFont)
                    {
                        for (DataBlock::DataBlockIndex j = 0; j < subBlock->getDataBlocksCount(); ++j)
                        {
                            DataBlock const* symbolsBlock = subBlock->getDataBlock(j);

                            if (symbolsBlock->isParamExists(MAZE_HCS("from")) && symbolsBlock->isParamExists(MAZE_HCS("to")))
                            {
                                U32 from = symbolsBlock->getU32(MAZE_HCS("from"));
                                U32 to = symbolsBlock->getU32(MAZE_HCS("to"));

                                FontGlyphStorageData glyphsData;
                                glyphsData.fromCodePoints = from;
                                glyphsData.toCodePoints = to;
                                glyphsData.type = FontGlyphStorageType::TrueTypeFont;
                                glyphsData.setTrueTypeFont(trueTypeFont);
                                m_glyphsData.push_back(glyphsData);
                                m_glyphsMap.clear();
                            }
                        }
                    }
                }
            }
            else
            if (subBlock->getName() == MAZE_HCS("sprite"))
            {
                if (subBlock->isParamExists(MAZE_HCS("symbol")) && subBlock->isParamExists(MAZE_HCS("sprite")))
                {
                    SpriteFontGlyphData spriteData;
                    spriteData.spriteName = subBlock->getCString(MAZE_HCS("sprite"));
                    spriteData.scale = subBlock->getF32(MAZE_HCS("scale"), spriteData.scale);
                    spriteData.offset = subBlock->getVec2F(MAZE_HCS("offset"), spriteData.offset);
                    spriteData.spacing = subBlock->getF32(MAZE_HCS("spacing"), spriteData.spacing);
                    spriteData.tinted = subBlock->getBool(MAZE_HCS("tinted"), spriteData.tinted);
                    addSpriteGlyph(subBlock->getU32(MAZE_HCS("symbol")), spriteData);
                }
            }
            else
            if (subBlock->getName() == MAZE_HCS("entity"))
            {
                if (subBlock->isParamExists(MAZE_HCS("symbol")) && subBlock->isParamExists(MAZE_HCS("prefab")))
                {
                    U32 symbol = subBlock->getU32(MAZE_HCS("symbol"));
                    CString prefabStr = subBlock->getCString(MAZE_HCS("prefab"));

                    FontGlyphStorageData glyphsData;
                    glyphsData.fromCodePoints = symbol;
                    glyphsData.toCodePoints = symbol;
                    glyphsData.type = FontGlyphStorageType::Entity;
                    glyphsData.entityData.prefabName = prefabStr;
                    glyphsData.entityData.prefab = nullptr; // prefabStr
                    glyphsData.entityData.prefabGlyphFontSize = subBlock->getU32(MAZE_HCS("fontSize"));
                    glyphsData.entityData.prefabGlyph.advance = subBlock->getF32(MAZE_HCS("advance"));
                    glyphsData.entityData.prefabGlyph.bounds.position = subBlock->getVec2F(MAZE_HCS("boundsPosition"));
                    glyphsData.entityData.prefabGlyph.bounds.size = subBlock->getVec2F(MAZE_HCS("boundsSize"));
                    m_glyphsData.push_back(glyphsData);
                    m_glyphsMap.clear();
                }
            }
        }

        importSpritesFromSources();

        subscribeGlyphsData();

        notifyTexturesChanged();

        return true;
    }

    //////////////////////////////////////////
    void Font::toDataBlock(DataBlock& _dataBlock) const
    {
        MAZE_TODO;
    }

    //////////////////////////////////////////
    String Font::toString() const
    {
        String value;
        Font::ToString(this, value);
        return value;
    }

    //////////////////////////////////////////
    void Font::setString(CString _data, Size _count)
    {
        MAZE_TODO;
    }

    //////////////////////////////////////////
    FontGlyphStorageData* Font::getGlyphStorageData(U32 _codePoint)
    {
        auto it = m_glyphsMap.find(_codePoint);
        if (it != m_glyphsMap.end())
            return it->second;

        Vector<FontGlyphStorageData>::iterator it2 =
            eastl::find_if(
                m_glyphsData.begin(),
                m_glyphsData.end(),
                [_codePoint](FontGlyphStorageData const& _data) -> bool
            {
                return _data.contains(_codePoint);
            }
        );

        if (it2 == m_glyphsData.end())
        {
            FontGlyphStorageData* glyphsData = IsIgnorableCodePoint(_codePoint) ? &m_ignorableGlyphsData : nullptr;
            m_glyphsMap[_codePoint] = glyphsData;
            return glyphsData;
        }

        m_glyphsMap[_codePoint] = &(*it2);
        return &(*it2);
    }

    //////////////////////////////////////////
    FontGlyph const& Font::ensureGlyphFromStorage(FontGlyphStorageData* _storage, U32 _codePoint, U32 _fontSize, bool _bold)
    {
        static FontGlyph nullGlyph;

        if (!_storage)
        {
            if (m_defaultGlyphsData.getTrueTypeFont())
                return m_defaultGlyphsData.getTrueTypeFont()->ensureGlyph(_codePoint, _fontSize, _bold);

            return nullGlyph;
        }

        switch (_storage->type)
        {
            case FontGlyphStorageType::None: return nullGlyph;
            case FontGlyphStorageType::TrueTypeFont: return _storage->getTrueTypeFont()->ensureGlyph(_codePoint, _fontSize, _bold);
            case FontGlyphStorageType::Sprite: return ensureSpriteGlyph(_storage->spriteData, _fontSize);
            case FontGlyphStorageType::Entity: return _storage->entityData.ensureGlyph(_fontSize);
            default:
            {
                MAZE_NOT_IMPLEMENTED;
                break;
            }
        }

        return nullGlyph;
    }

    //////////////////////////////////////////
    FontGlyph const& Font::ensureGlyphFromStorage(FontGlyphStorageData* _storage, U32 _codePoint, U32 _fontSize, bool _bold, TTFPagePtr const& _ttfPage)
    {
        static FontGlyph nullGlyph;

        if (!_storage)
        {
            if (m_defaultGlyphsData.getTrueTypeFont())
                return m_defaultGlyphsData.getTrueTypeFont()->ensureGlyph(_codePoint, _fontSize, _bold, _ttfPage);

            return nullGlyph;
        }

        switch (_storage->type)
        {
            case FontGlyphStorageType::None: return nullGlyph;
            case FontGlyphStorageType::TrueTypeFont: return _storage->getTrueTypeFont()->ensureGlyph(_codePoint, _fontSize, _bold, _ttfPage);
            case FontGlyphStorageType::Sprite: return ensureSpriteGlyph(_storage->spriteData, _fontSize);
            case FontGlyphStorageType::Entity: return _storage->entityData.ensureGlyph(_fontSize);
            default:
            {
                MAZE_NOT_IMPLEMENTED;
                break;
            }
        }

        return nullGlyph;
    }

    //////////////////////////////////////////
    FontGlyph const& Font::ensureGlyph(U32 _codePoint, U32 _fontSize, bool _bold)
    {
        FontGlyphStorageData* glyphStorageData = getGlyphStorageData(_codePoint);
        return ensureGlyphFromStorage(glyphStorageData, _codePoint, _fontSize, _bold);
    }


    //////////////////////////////////////////
    FontGlyph const& Font::ensureOutlinedGlyphFromStorage(FontGlyphStorageData* _storage, U32 _codePoint, U32 _fontSize, bool _bold, F32 _outlineThickness)
    {
        static FontGlyph nullGlyph;

        if (!_storage)
        {
            if (m_defaultGlyphsData.getTrueTypeFont())
                return m_defaultGlyphsData.getTrueTypeFont()->ensureOutlinedGlyph(_codePoint, _fontSize, _bold, _outlineThickness);

            return nullGlyph;
        }

        switch (_storage->type)
        {
            case FontGlyphStorageType::None: return nullGlyph;
            case FontGlyphStorageType::TrueTypeFont: return _storage->getTrueTypeFont()->ensureOutlinedGlyph(_codePoint, _fontSize, _bold, _outlineThickness);
            case FontGlyphStorageType::Sprite: return ensureSpriteGlyph(_storage->spriteData, _fontSize);
            case FontGlyphStorageType::Entity: return _storage->entityData.ensureGlyph(_fontSize);
            default:
            {
                MAZE_NOT_IMPLEMENTED;
                break;
            }
        }

        return nullGlyph;
    }

    //////////////////////////////////////////
    FontGlyph const& Font::ensureOutlinedGlyphFromStorage(FontGlyphStorageData* _storage, U32 _codePoint, U32 _fontSize, bool _bold, F32 _outlineThickness, TTFPagePtr const& _ttfPage)
    {
        static FontGlyph nullGlyph;

        if (!_storage)
        {
            if (m_defaultGlyphsData.getTrueTypeFont())
                return m_defaultGlyphsData.getTrueTypeFont()->ensureOutlinedGlyph(_codePoint, _fontSize, _bold, _outlineThickness, _ttfPage);

            return nullGlyph;
        }

        switch (_storage->type)
        {
            case FontGlyphStorageType::None: return nullGlyph;
            case FontGlyphStorageType::TrueTypeFont: return _storage->getTrueTypeFont()->ensureOutlinedGlyph(_codePoint, _fontSize, _bold, _outlineThickness, _ttfPage);
            case FontGlyphStorageType::Sprite: return ensureSpriteGlyph(_storage->spriteData, _fontSize);
            case FontGlyphStorageType::Entity: return _storage->entityData.ensureGlyph(_fontSize);
            default:
            {
                MAZE_NOT_IMPLEMENTED;
                break;
            }
        }

        return nullGlyph;
    }

    //////////////////////////////////////////
    FontGlyph const& Font::ensureOutlinedGlyph(U32 _codePoint, U32 _fontSize, bool _bold, F32 _outlineThickness)
    {
        FontGlyphStorageData* glyphStorageData = getGlyphStorageData(_codePoint);
        return ensureOutlinedGlyphFromStorage(glyphStorageData, _codePoint, _fontSize, _bold, _outlineThickness);
    }

    //////////////////////////////////////////
    F32 Font::getLineSpacing(U32 _fontSize) const
    {
        if (!m_defaultGlyphsData.getTrueTypeFont())
            return _fontSize * 1.5f;

        return m_defaultGlyphsData.getTrueTypeFont()->getLineSpacing(_fontSize);
    }

    //////////////////////////////////////////
    F32 Font::getKerning(U32 _first, U32 _second, U32 _fontSize) const
    {
        if (!m_defaultGlyphsData.getTrueTypeFont())
            return 0.0f;

        return m_defaultGlyphsData.getTrueTypeFont()->getKerning(_first, _second, _fontSize);
    }

    //////////////////////////////////////////
    F32 Font::getUnderlinePosition(U32 _fontSize) const
    {
        if (!m_defaultGlyphsData.getTrueTypeFont())
            return 0.0f;

        return m_defaultGlyphsData.getTrueTypeFont()->getUnderlinePosition(_fontSize);
    }

    //////////////////////////////////////////
    F32 Font::getUnderlineThickness(U32 _fontSize) const
    {
        if (!m_defaultGlyphsData.getTrueTypeFont())
            return 1.0f;

        return m_defaultGlyphsData.getTrueTypeFont()->getUnderlineThickness(_fontSize);
    }

    //////////////////////////////////////////
    void Font::FromString(FontPtr& _value, CString _data, Size _count)
    {
        MAZE_PROFILE_EVENT("Font::FromString");

        if (!_data || strcmp(_data, "") == 0)
        {
            _value.reset();
            return;
        }

        if (_count == 0)
            _count = strlen(_data);

        FontManager* fontManager = FontManager::GetInstancePtr();

        if (IsResourceIdString(_data))
        {
            Font* resource = ResourceFromString(_data, _count);
            _value = resource ? resource->getSharedPtr() : nullptr;
        }
        else
        {
            _value = fontManager->getOrLoadFont(MAZE_HCS(_data));
        }
    }

    //////////////////////////////////////////
    void Font::ToString(Font const* _value, String& _data)
    {
        MAZE_PROFILE_EVENT("Font::ToString");

        if (!_value)
        {
            _data.clear();
            return;
        }

        FontManager* fontManager = FontManager::GetInstancePtr();

        String const& fontName = fontManager->getFontName(_value);
        if (!fontName.empty())
        {
            _data = fontName;
        }
        else
        {
            ResourceToString(_value, _data);
        }
    }

    //////////////////////////////////////////
    void Font::updateMaterialTextures()
    {
        TrueTypeFontPtr const& defaultFont = getDefaultFont();
    }

    //////////////////////////////////////////
    void Font::subscribeGlyphsData()
    {
        for (FontGlyphStorageData& glyphsData : m_glyphsData)
            glyphsData.eventTexturesChanged.subscribe(this, &Font::notifyTexturesChanged);

        m_defaultGlyphsData.eventTexturesChanged.subscribe(this, &Font::notifyTexturesChanged);
    }

    //////////////////////////////////////////
    void Font::unsubscribeGlyphsData()
    {
        for (FontGlyphStorageData& glyphsData : m_glyphsData)
            glyphsData.eventTexturesChanged.unsubscribe(this, &Font::notifyTexturesChanged);

        m_defaultGlyphsData.eventTexturesChanged.unsubscribe(this, &Font::notifyTexturesChanged);
    }

    //////////////////////////////////////////
    void Font::collectAllTextures(U32 _fontSize, bool _bold, Vector<Texture2DPtr>& _result) const
    {
        for (FontGlyphStorageData const& data : m_glyphsData)
            data.collectAllTextures(_fontSize, _bold, _result);

        m_defaultGlyphsData.collectAllTextures(_fontSize, _bold, _result);

        m_spriteAtlas.collectAllTextures(_result);
    }

    //////////////////////////////////////////
    void Font::addSpriteGlyph(U32 _codePoint, SpriteFontGlyphData const& _spriteData)
    {
        FontGlyphStorageData glyphsData(FontGlyphStorageType::Sprite);
        glyphsData.fromCodePoints = _codePoint;
        glyphsData.toCodePoints = _codePoint;
        glyphsData.spriteData = _spriteData;
        m_glyphsData.push_back(glyphsData);
        m_glyphsMap.clear();
    }

    //////////////////////////////////////////
    void Font::addSpritesSource(HashedCString _fontName)
    {
        if (eastl::find(m_spritesSources.begin(), m_spritesSources.end(), _fontName) != m_spritesSources.end())
            return;

        m_spritesSources.emplace_back(_fontName);

        bool const isLoaded = (getDefaultFont() != nullptr);
        if (!isLoaded)
            return;

        unsubscribeGlyphsData();
        unsubscribeSprites();
        m_spriteAtlasDirty = true;

        importSpritesFromSources();

        subscribeGlyphsData();

        notifyTexturesChanged();
    }

    //////////////////////////////////////////
    void Font::importSpritesFromSources()
    {
        for (HashedString const& sourceName : m_spritesSources)
        {
            FontPtr const source = FontManager::GetInstancePtr()->getOrLoadFont(sourceName.asHashedCString());
            if (!source || source.get() == this)
            {
                MAZE_ERROR("Font '%s': can't take sprites from '%s'!", m_name.c_str(), sourceName.c_str());
                continue;
            }

            for (FontGlyphStorageData const& sourceData : source->m_glyphsData)
            {
                if (sourceData.type != FontGlyphStorageType::Sprite)
                    continue;

                U32 const codePoint = sourceData.fromCodePoints;
                bool const hasOwnGlyph = eastl::any_of(
                    m_glyphsData.begin(),
                    m_glyphsData.end(),
                    [codePoint](FontGlyphStorageData const& _data) { return _data.contains(codePoint); });
                if (hasOwnGlyph)
                    continue;

                SpriteFontGlyphData spriteData = sourceData.spriteData;
                spriteData.sprite.reset();
                spriteData.glyphs.clear();
                addSpriteGlyph(codePoint, spriteData);
            }
        }
    }

    //////////////////////////////////////////
    FontGlyph const& Font::ensureSpriteGlyph(SpriteFontGlyphData& _spriteData, U32 _fontSize)
    {
        ensureSpriteAtlas();

        auto it = _spriteData.glyphs.find(_fontSize);
        if (it != _spriteData.glyphs.end())
            return it->second;

        FontGlyph& glyph = _spriteData.glyphs[_fontSize];
        if (!_spriteData.sprite)
            return glyph;

        FontSpriteAtlasEntry const& atlasEntry = m_spriteAtlas.getEntry(_spriteData.atlasEntryIndex);
        Vec2F const& nativeSize = _spriteData.sprite->getNativeSize();
        if (!atlasEntry.texture || nativeSize.y <= 0.0f)
            return glyph;

        F32 const fontSize = (F32)_fontSize;
        F32 const capHeight = getDefaultFont()
            ? getDefaultFont()->ensureGlyph('H', _fontSize, false).bounds.size.y
            : fontSize * 0.7f;

        // Whole pixels keep the following letters pixel perfect
        F32 const height = Math::Max(1.0f, Math::Round(fontSize * _spriteData.scale));
        F32 const spriteScale = height / nativeSize.y;
        F32 const width = Math::Round(nativeSize.x * spriteScale);
        F32 const spacing = Math::Round(fontSize * _spriteData.spacing);

        glyph.advance = width + spacing * 2.0f;
        glyph.bounds.position = Vec2F(
            spacing + Math::Round(fontSize * _spriteData.offset.x),
            Math::Round((capHeight - height) * 0.5f + fontSize * _spriteData.offset.y));
        glyph.bounds.position += _spriteData.sprite->getColorOffset() * spriteScale;
        glyph.bounds.size = _spriteData.sprite->getColorSize() * spriteScale;
        glyph.texture = atlasEntry.texture;
        glyph.textureCoords = atlasEntry.textureCoords;
        glyph.colored = !_spriteData.tinted;
        glyph.animation = atlasEntry.animation;

        return glyph;
    }

    //////////////////////////////////////////
    void Font::ensureSpriteAtlas()
    {
        if (!m_spriteAtlasDirty)
            return;

        MAZE_PROFILE_EVENT("Font::ensureSpriteAtlas");

        unsubscribeSprites();

        Vector<SpritePtr> sprites;
        for (FontGlyphStorageData& glyphsData : m_glyphsData)
        {
            if (glyphsData.type != FontGlyphStorageType::Sprite)
                continue;

            SpriteFontGlyphData& spriteData = glyphsData.spriteData;
            spriteData.glyphs.clear();
            spriteData.sprite = SpriteManager::GetCurrentInstance()->getOrLoadSprite(spriteData.spriteName);
            if (!spriteData.sprite)
            {
                MAZE_ERROR("Font '%s': undefined sprite '%s'!", m_name.c_str(), spriteData.spriteName.c_str());
                continue;
            }

            // Several symbols can share a sprite
            auto it = eastl::find(sprites.begin(), sprites.end(), spriteData.sprite);
            spriteData.atlasEntryIndex = (Size)(it - sprites.begin());
            if (it == sprites.end())
                sprites.push_back(spriteData.sprite);
        }

        m_spriteAtlas.build(sprites);

        for (FontGlyphStorageData& glyphsData : m_glyphsData)
        {
            if (glyphsData.spriteData.sprite)
                glyphsData.spriteData.sprite->eventDataChanged.subscribe(this, &Font::notifySpriteDataChanged);
        }

        m_spriteAtlasDirty = false;
        notifyTexturesChanged();
    }

    //////////////////////////////////////////
    void Font::unsubscribeSprites()
    {
        for (FontGlyphStorageData& glyphsData : m_glyphsData)
        {
            if (glyphsData.spriteData.sprite)
                glyphsData.spriteData.sprite->eventDataChanged.unsubscribe(this, &Font::notifySpriteDataChanged);
        }
    }

    //////////////////////////////////////////
    void Font::notifySpriteDataChanged(Sprite* _sprite)
    {
        if (m_spriteAtlasDirty)
            return;

        m_spriteAtlasDirty = true;
        notifyTexturesChanged();
    }

    //////////////////////////////////////////
    void Font::notifyTexturesChanged()
    {
        eventTexturesChanged();
    }


    //////////////////////////////////////////
    // Class FontAssetRef
    //
    //////////////////////////////////////////
    bool FontAssetRef::loadFromDataBlock(DataBlock const& _dataBlock)
    {
        DataBlock::ParamIndex paramIndex = _dataBlock.findParamIndex(MAZE_HCS("value"));
        if (paramIndex >= 0)
        {
            DataBlockParamType paramType = _dataBlock.getParamType(paramIndex);
            switch (paramType)
            {
                // by AUID
            case DataBlockParamType::ParamU32:
            {
                AssetUnitId auid = _dataBlock.getU32(paramIndex);

                AssetUnitPtr const& assetUnit = AssetUnitManager::GetInstancePtr()->getAssetUnit(auid);
                if (assetUnit && assetUnit->getClassUID() == ClassInfo<AssetUnitFont>::UID())
                {
                    setFont(assetUnit->castRaw<AssetUnitFont>()->loadFont(true));
                    return true;
                }

                break;
            }
            // by name
            case DataBlockParamType::ParamString:
            {
                String const& name = _dataBlock.getString(paramIndex);
                FontPtr const& material = FontManager::GetInstancePtr()->getOrLoadFont(name);
                setFont(material);
                return true;
            }
            default:
            {
                MAZE_ERROR("No supported asset ref type: %s!", c_dataBlockParamTypeInfo[(U8)paramType].name.str);
                break;
            }
            }
        }

        setFont(FontPtr());
        return true;
    }

    //////////////////////////////////////////
    void FontAssetRef::toDataBlock(DataBlock& _dataBlock) const
    {
        if (!m_font)
        {
            _dataBlock.clearData();
            return;
        }

        // Save as AUID
        if (AssetUnitManager::GetInstancePtr())
        {
            AssetUnitPtr const& assetUnit = AssetUnitManager::GetInstancePtr()->getAssetUnit(m_font->getName());
            if (assetUnit && assetUnit->getClassUID() == ClassInfo<AssetUnitFont>::UID())
            {
                FontPtr const& assetUnitFont = assetUnit->castRaw<AssetUnitFont>()->getFont();
                if (assetUnitFont == m_font)
                {
                    ValueToDataBlock(assetUnit->getAssetUnitId(), _dataBlock);
                    return;
                }
            }
        }

        // Save as string
        ValueToDataBlock(m_font->getName().c_str(), _dataBlock);
    }



} // namespace Maze
//////////////////////////////////////////
