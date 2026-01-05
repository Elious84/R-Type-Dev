/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ResourceManager implementation
*/

#include "ResourceManager.hpp"
#include <iostream>
#include <algorithm>

namespace rtype {
    namespace engine {
        namespace resource {

            // ==================== SINGLETON ====================

            ResourceManager& ResourceManager::instance() {
                static ResourceManager instance;
                return instance;
            }

            ResourceManager::ResourceManager() {
                // Initialize default font handle
                // Note: GetFontDefault() requires raylib to be initialized
                // We'll set this up lazily on first request
            }

            ResourceManager::~ResourceManager() {
                unloadAll();
            }

            // ==================== TEXTURE MANAGEMENT ====================

            TextureHandle ResourceManager::loadTexture(const std::string& path) {
                // Check if already loaded
                auto it = _texturePathToHandle.find(path);
                if (it != _texturePathToHandle.end()) {
                    // Increment reference count and return existing handle
                    _textures[it->second.id].refCount++;
                    return it->second;
                }

                // Load new texture
                Texture2D tex = LoadTexture(path.c_str());
                if (tex.id == 0) {
                    std::cerr << "[ResourceManager] Failed to load texture: " << path << std::endl;
                    return TextureHandle::invalid();
                }

                // Create handle and store texture info
                TextureHandle handle{_nextTextureId++};
                TextureInfo info;
                info.texture = tex;
                info.path = path;
                info.refCount = 1;
                info.width = tex.width;
                info.height = tex.height;

                _textures[handle.id] = info;
                _texturePathToHandle[path] = handle;

                return handle;
            }

            const Texture2D* ResourceManager::getTexture(TextureHandle handle) const {
                if (!handle.isValid()) {
                    return nullptr;
                }

                auto it = _textures.find(handle.id);
                if (it == _textures.end()) {
                    return nullptr;
                }

                return &it->second.texture;
            }

            std::optional<TextureInfo> ResourceManager::getTextureInfo(TextureHandle handle) const {
                if (!handle.isValid()) {
                    return std::nullopt;
                }

                auto it = _textures.find(handle.id);
                if (it == _textures.end()) {
                    return std::nullopt;
                }

                return it->second;
            }

            std::pair<int, int> ResourceManager::getTextureSize(TextureHandle handle) const {
                if (!handle.isValid()) {
                    return {0, 0};
                }

                auto it = _textures.find(handle.id);
                if (it == _textures.end()) {
                    return {0, 0};
                }

                return {it->second.width, it->second.height};
            }

            void ResourceManager::addTextureRef(TextureHandle handle) {
                if (!handle.isValid()) {
                    return;
                }

                auto it = _textures.find(handle.id);
                if (it != _textures.end()) {
                    it->second.refCount++;
                }
            }

            void ResourceManager::releaseTexture(TextureHandle handle) {
                if (!handle.isValid()) {
                    return;
                }

                auto it = _textures.find(handle.id);
                if (it != _textures.end() && it->second.refCount > 0) {
                    it->second.refCount--;
                }
            }

            void ResourceManager::forceUnloadTexture(TextureHandle handle) {
                if (!handle.isValid()) {
                    return;
                }

                auto it = _textures.find(handle.id);
                if (it != _textures.end()) {
                    UnloadTexture(it->second.texture);
                    _texturePathToHandle.erase(it->second.path);
                    _textures.erase(it);
                }
            }

            // ==================== FONT MANAGEMENT ====================

            FontHandle ResourceManager::loadFont(const std::string& path, int fontSize) {
                // Create a unique key combining path and size
                std::string key = path + ":" + std::to_string(fontSize);

                // Check if already loaded
                auto it = _fontPathToHandle.find(key);
                if (it != _fontPathToHandle.end()) {
                    _fonts[it->second.id].refCount++;
                    return it->second;
                }

                // Load new font
                Font font = LoadFontEx(path.c_str(), fontSize, nullptr, 0);
                if (font.texture.id == 0) {
                    std::cerr << "[ResourceManager] Failed to load font: " << path << std::endl;
                    return FontHandle::invalid();
                }

                // Create handle and store font info
                FontHandle handle{_nextFontId++};
                FontInfo info;
                info.font = font;
                info.path = path;
                info.refCount = 1;
                info.baseSize = fontSize;

                _fonts[handle.id] = info;
                _fontPathToHandle[key] = handle;

                return handle;
            }

            FontHandle ResourceManager::getDefaultFont() {
                if (!_defaultFontHandle.isValid()) {
                    // Create a special entry for the default font
                    _defaultFontHandle = FontHandle{_nextFontId++};
                    FontInfo info;
                    info.font = GetFontDefault();
                    info.path = "__default__";
                    info.refCount = 1; // Default font is always referenced
                    info.baseSize = 10;

                    _fonts[_defaultFontHandle.id] = info;
                }
                return _defaultFontHandle;
            }

            const Font* ResourceManager::getFont(FontHandle handle) const {
                if (!handle.isValid()) {
                    return nullptr;
                }

                auto it = _fonts.find(handle.id);
                if (it == _fonts.end()) {
                    return nullptr;
                }

                return &it->second.font;
            }

            void ResourceManager::addFontRef(FontHandle handle) {
                if (!handle.isValid()) {
                    return;
                }

                auto it = _fonts.find(handle.id);
                if (it != _fonts.end()) {
                    it->second.refCount++;
                }
            }

            void ResourceManager::releaseFont(FontHandle handle) {
                if (!handle.isValid()) {
                    return;
                }

                // Don't decrement default font
                if (handle == _defaultFontHandle) {
                    return;
                }

                auto it = _fonts.find(handle.id);
                if (it != _fonts.end() && it->second.refCount > 0) {
                    it->second.refCount--;
                }
            }

            // ==================== SOUND MANAGEMENT ====================

            SoundHandle ResourceManager::loadSound(const std::string& path) {
                // Check if already loaded
                auto it = _soundPathToHandle.find(path);
                if (it != _soundPathToHandle.end()) {
                    _sounds[it->second.id].refCount++;
                    return it->second;
                }

                // Load new sound
                Sound sound = LoadSound(path.c_str());
                if (sound.frameCount == 0) {
                    std::cerr << "[ResourceManager] Failed to load sound: " << path << std::endl;
                    return SoundHandle::invalid();
                }

                // Create handle and store sound info
                SoundHandle handle{_nextSoundId++};
                SoundInfo info;
                info.sound = sound;
                info.path = path;
                info.refCount = 1;

                _sounds[handle.id] = info;
                _soundPathToHandle[path] = handle;

                return handle;
            }

            const Sound* ResourceManager::getSound(SoundHandle handle) const {
                if (!handle.isValid()) {
                    return nullptr;
                }

                auto it = _sounds.find(handle.id);
                if (it == _sounds.end()) {
                    return nullptr;
                }

                return &it->second.sound;
            }

            void ResourceManager::playSound(SoundHandle handle) {
                if (const Sound* sound = getSound(handle)) {
                    PlaySound(*sound);
                }
            }

            void ResourceManager::addSoundRef(SoundHandle handle) {
                if (!handle.isValid()) {
                    return;
                }

                auto it = _sounds.find(handle.id);
                if (it != _sounds.end()) {
                    it->second.refCount++;
                }
            }

            void ResourceManager::releaseSound(SoundHandle handle) {
                if (!handle.isValid()) {
                    return;
                }

                auto it = _sounds.find(handle.id);
                if (it != _sounds.end() && it->second.refCount > 0) {
                    it->second.refCount--;
                }
            }

            // ==================== MUSIC MANAGEMENT ====================

            MusicHandle ResourceManager::loadMusic(const std::string& path) {
                // Check if already loaded
                auto it = _musicPathToHandle.find(path);
                if (it != _musicPathToHandle.end()) {
                    _musicStreams[it->second.id].refCount++;
                    return it->second;
                }

                // Load new music
                Music music = LoadMusicStream(path.c_str());
                if (music.frameCount == 0) {
                    std::cerr << "[ResourceManager] Failed to load music: " << path << std::endl;
                    return MusicHandle::invalid();
                }

                // Create handle and store music info
                MusicHandle handle{_nextMusicId++};
                MusicInfo info;
                info.music = music;
                info.path = path;
                info.refCount = 1;
                info.isPlaying = false;

                _musicStreams[handle.id] = info;
                _musicPathToHandle[path] = handle;

                return handle;
            }

            Music* ResourceManager::getMusic(MusicHandle handle) {
                if (!handle.isValid()) {
                    return nullptr;
                }

                auto it = _musicStreams.find(handle.id);
                if (it == _musicStreams.end()) {
                    return nullptr;
                }

                return &it->second.music;
            }

            void ResourceManager::playMusic(MusicHandle handle) {
                auto it = _musicStreams.find(handle.id);
                if (it != _musicStreams.end()) {
                    PlayMusicStream(it->second.music);
                    it->second.isPlaying = true;
                }
            }

            void ResourceManager::pauseMusic(MusicHandle handle) {
                auto it = _musicStreams.find(handle.id);
                if (it != _musicStreams.end()) {
                    PauseMusicStream(it->second.music);
                    it->second.isPlaying = false;
                }
            }

            void ResourceManager::stopMusic(MusicHandle handle) {
                auto it = _musicStreams.find(handle.id);
                if (it != _musicStreams.end()) {
                    StopMusicStream(it->second.music);
                    it->second.isPlaying = false;
                }
            }

            void ResourceManager::updateMusicStreams() {
                for (auto& [id, info] : _musicStreams) {
                    if (info.isPlaying) {
                        UpdateMusicStream(info.music);
                    }
                }
            }

            void ResourceManager::addMusicRef(MusicHandle handle) {
                if (!handle.isValid()) {
                    return;
                }

                auto it = _musicStreams.find(handle.id);
                if (it != _musicStreams.end()) {
                    it->second.refCount++;
                }
            }

            void ResourceManager::releaseMusic(MusicHandle handle) {
                if (!handle.isValid()) {
                    return;
                }

                auto it = _musicStreams.find(handle.id);
                if (it != _musicStreams.end() && it->second.refCount > 0) {
                    it->second.refCount--;
                }
            }

            // ==================== RESOURCE MANAGEMENT ====================

            size_t ResourceManager::collectGarbage() {
                size_t unloadedCount = 0;

                // Collect textures with zero refs
                std::vector<uint32_t> texturesToRemove;
                for (const auto& [id, info] : _textures) {
                    if (info.refCount == 0) {
                        texturesToRemove.push_back(id);
                    }
                }
                for (uint32_t id : texturesToRemove) {
                    forceUnloadTexture(TextureHandle{id});
                    unloadedCount++;
                }

                // Collect fonts with zero refs (except default)
                std::vector<uint32_t> fontsToRemove;
                for (const auto& [id, info] : _fonts) {
                    if (info.refCount == 0 && FontHandle{id} != _defaultFontHandle) {
                        fontsToRemove.push_back(id);
                    }
                }
                for (uint32_t id : fontsToRemove) {
                    auto it = _fonts.find(id);
                    if (it != _fonts.end()) {
                        UnloadFont(it->second.font);
                        _fontPathToHandle.erase(it->second.path + ":" + std::to_string(it->second.baseSize));
                        _fonts.erase(it);
                        unloadedCount++;
                    }
                }

                // Collect sounds with zero refs
                std::vector<uint32_t> soundsToRemove;
                for (const auto& [id, info] : _sounds) {
                    if (info.refCount == 0) {
                        soundsToRemove.push_back(id);
                    }
                }
                for (uint32_t id : soundsToRemove) {
                    auto it = _sounds.find(id);
                    if (it != _sounds.end()) {
                        UnloadSound(it->second.sound);
                        _soundPathToHandle.erase(it->second.path);
                        _sounds.erase(it);
                        unloadedCount++;
                    }
                }

                // Collect music with zero refs
                std::vector<uint32_t> musicToRemove;
                for (const auto& [id, info] : _musicStreams) {
                    if (info.refCount == 0) {
                        musicToRemove.push_back(id);
                    }
                }
                for (uint32_t id : musicToRemove) {
                    auto it = _musicStreams.find(id);
                    if (it != _musicStreams.end()) {
                        UnloadMusicStream(it->second.music);
                        _musicPathToHandle.erase(it->second.path);
                        _musicStreams.erase(it);
                        unloadedCount++;
                    }
                }

                return unloadedCount;
            }

            size_t ResourceManager::preloadTextures(const std::vector<std::string>& paths) {
                size_t loaded = 0;
                for (const auto& path : paths) {
                    if (loadTexture(path).isValid()) {
                        loaded++;
                    }
                }
                return loaded;
            }

            void ResourceManager::unloadAll() {
                // Unload all textures
                for (auto& [id, info] : _textures) {
                    UnloadTexture(info.texture);
                }
                _textures.clear();
                _texturePathToHandle.clear();

                // Unload all fonts (except default which is managed by raylib)
                for (auto& [id, info] : _fonts) {
                    if (FontHandle{id} != _defaultFontHandle) {
                        UnloadFont(info.font);
                    }
                }
                _fonts.clear();
                _fontPathToHandle.clear();
                _defaultFontHandle = FontHandle::invalid();

                // Unload all sounds
                for (auto& [id, info] : _sounds) {
                    UnloadSound(info.sound);
                }
                _sounds.clear();
                _soundPathToHandle.clear();

                // Unload all music
                for (auto& [id, info] : _musicStreams) {
                    UnloadMusicStream(info.music);
                }
                _musicStreams.clear();
                _musicPathToHandle.clear();
            }

            // ==================== STATISTICS ====================

            size_t ResourceManager::getTextureCount() const {
                return _textures.size();
            }

            size_t ResourceManager::getFontCount() const {
                return _fonts.size();
            }

            size_t ResourceManager::getSoundCount() const {
                return _sounds.size();
            }

            size_t ResourceManager::getMusicCount() const {
                return _musicStreams.size();
            }

            size_t ResourceManager::estimateTextureMemory() const {
                size_t total = 0;
                for (const auto& [id, info] : _textures) {
                    // Estimate: width * height * 4 bytes (RGBA)
                    total += static_cast<size_t>(info.width) * info.height * 4;
                }
                return total;
            }

            void ResourceManager::debugPrintStats() const {
                std::cout << "=== ResourceManager Statistics ===" << std::endl;
                std::cout << "Textures loaded: " << getTextureCount() << std::endl;
                std::cout << "Fonts loaded: " << getFontCount() << std::endl;
                std::cout << "Sounds loaded: " << getSoundCount() << std::endl;
                std::cout << "Music streams loaded: " << getMusicCount() << std::endl;
                std::cout << "Estimated texture memory: " << (estimateTextureMemory() / 1024) << " KB" << std::endl;

                std::cout << "\nTexture details:" << std::endl;
                for (const auto& [id, info] : _textures) {
                    std::cout << "  [" << id << "] " << info.path
                              << " (" << info.width << "x" << info.height << ")"
                              << " refs=" << info.refCount << std::endl;
                }

                std::cout << "\nFont details:" << std::endl;
                for (const auto& [id, info] : _fonts) {
                    std::cout << "  [" << id << "] " << info.path
                              << " size=" << info.baseSize
                              << " refs=" << info.refCount << std::endl;
                }
                std::cout << "=================================" << std::endl;
            }

        } // namespace resource
    } // namespace engine
} // namespace rtype
