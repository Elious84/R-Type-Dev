/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ResourceManager - Centralized resource management for ECS
**
** ECS ARCHITECTURE NOTES:
** =======================
** The ResourceManager is a singleton that owns all GPU resources (textures, fonts, sounds).
** This follows key ECS/data-oriented design principles:
**
** 1. SINGLE OWNERSHIP
**    - All GPU resources live here, nowhere else
**    - Components only hold lightweight handles
**    - Clear ownership = easy cleanup, no leaks
**
** 2. RESOURCE SHARING
**    - Multiple entities can reference the same texture via handles
**    - Loading "enemy.png" twice returns the same handle
**    - Reference counting tracks usage
**
** 3. DEFERRED UNLOADING
**    - Resources aren't unloaded when entities die
**    - collectGarbage() cleans up unused resources
**    - Prevents load/unload thrashing during gameplay
**
** 4. HOT RELOADING (future)
**    - Can swap textures at runtime
**    - All entities using that handle see the new texture
**
** 5. THREAD SAFETY CONSIDERATIONS
**    - Current implementation is single-threaded
**    - For multi-threaded loading, add mutex protection
*/

#ifndef RESOURCE_MANAGER_HPP_
#define RESOURCE_MANAGER_HPP_

#include "ResourceHandles.hpp"
#include <raylib.h>
#include <string>
#include <unordered_map>
#include <vector>
#include <optional>

namespace rtype {
    namespace engine {
        namespace resource {

            /**
             * @brief Metadata stored alongside each texture
             */
            struct TextureInfo {
                Texture2D texture;          ///< The actual raylib texture
                std::string path;           ///< Original file path
                uint32_t refCount{0};       ///< Number of active references
                int width{0};               ///< Texture width (cached for convenience)
                int height{0};              ///< Texture height (cached for convenience)
            };

            /**
             * @brief Metadata stored alongside each font
             */
            struct FontInfo {
                Font font;                  ///< The actual raylib font
                std::string path;           ///< Original file path
                uint32_t refCount{0};       ///< Number of active references
                int baseSize{0};            ///< Base font size
            };

            /**
             * @brief Metadata stored alongside each sound
             */
            struct SoundInfo {
                Sound sound;                ///< The actual raylib sound
                std::string path;           ///< Original file path
                uint32_t refCount{0};       ///< Number of active references
            };

            /**
             * @brief Metadata stored alongside each music stream
             */
            struct MusicInfo {
                Music music;                ///< The actual raylib music
                std::string path;           ///< Original file path
                uint32_t refCount{0};       ///< Number of active references
                bool isPlaying{false};      ///< Current playback state
            };

            /**
             * @brief Centralized manager for all GPU and audio resources
             *
             * Usage:
             * @code
             * // Get singleton instance
             * auto& rm = ResourceManager::instance();
             *
             * // Load a texture (returns existing if already loaded)
             * TextureHandle handle = rm.loadTexture("assets/player.png");
             *
             * // Use in rendering system
             * if (const Texture2D* tex = rm.getTexture(handle)) {
             *     DrawTexture(*tex, x, y, WHITE);
             * }
             *
             * // Release when entity is destroyed
             * rm.releaseTexture(handle);
             *
             * // Periodic cleanup of unused resources
             * rm.collectGarbage();
             * @endcode
             */
            class ResourceManager {
            public:
                /**
                 * @brief Get the singleton instance
                 * @return Reference to the global ResourceManager
                 *
                 * Thread-safe initialization (C++11 magic statics).
                 * The instance is created on first call and destroyed at program exit.
                 */
                static ResourceManager& instance();

                // Prevent copying (singleton)
                ResourceManager(const ResourceManager&) = delete;
                ResourceManager& operator=(const ResourceManager&) = delete;

                // ==================== TEXTURE MANAGEMENT ====================

                /**
                 * @brief Load a texture from file or return existing handle
                 * @param path Path to the texture file
                 * @return Valid handle on success, invalid handle on failure
                 *
                 * If the texture is already loaded, increments ref count and returns
                 * the existing handle. Otherwise loads from disk.
                 *
                 * @note Supports PNG, BMP, TGA, JPG, GIF, PSD, HDR, PIC formats
                 */
                TextureHandle loadTexture(const std::string& path);

                /**
                 * @brief Get the raw texture for rendering
                 * @param handle Handle obtained from loadTexture
                 * @return Pointer to Texture2D, or nullptr if invalid handle
                 *
                 * @note The pointer is valid until the texture is unloaded
                 */
                [[nodiscard]] const Texture2D* getTexture(TextureHandle handle) const;

                /**
                 * @brief Get texture metadata
                 * @param handle Handle to query
                 * @return Optional containing TextureInfo if valid
                 */
                [[nodiscard]] std::optional<TextureInfo> getTextureInfo(TextureHandle handle) const;

                /**
                 * @brief Get texture dimensions
                 * @param handle Handle to query
                 * @return Pair of (width, height), or (0,0) if invalid
                 */
                [[nodiscard]] std::pair<int, int> getTextureSize(TextureHandle handle) const;

                /**
                 * @brief Increment reference count for a texture
                 * @param handle Handle to the texture
                 *
                 * Call this when creating a new component that uses this texture.
                 */
                void addTextureRef(TextureHandle handle);

                /**
                 * @brief Decrement reference count for a texture
                 * @param handle Handle to release
                 *
                 * Call this when destroying a component that used this texture.
                 * The texture is NOT immediately unloaded - use collectGarbage() for that.
                 */
                void releaseTexture(TextureHandle handle);

                /**
                 * @brief Force unload a texture regardless of ref count
                 * @param handle Handle to unload
                 *
                 * Use with caution - entities may still reference this texture.
                 */
                void forceUnloadTexture(TextureHandle handle);

                // ==================== FONT MANAGEMENT ====================

                /**
                 * @brief Load a font from file or return existing handle
                 * @param path Path to the font file
                 * @param fontSize Base size for the font
                 * @return Valid handle on success, invalid handle on failure
                 */
                FontHandle loadFont(const std::string& path, int fontSize = 32);

                /**
                 * @brief Get the default font handle
                 * @return Handle to raylib's default font
                 */
                [[nodiscard]] FontHandle getDefaultFont();

                /**
                 * @brief Get the raw font for rendering
                 * @param handle Handle obtained from loadFont
                 * @return Pointer to Font, or nullptr if invalid handle
                 */
                [[nodiscard]] const Font* getFont(FontHandle handle) const;

                /**
                 * @brief Increment reference count for a font
                 */
                void addFontRef(FontHandle handle);

                /**
                 * @brief Decrement reference count for a font
                 */
                void releaseFont(FontHandle handle);

                // ==================== SOUND MANAGEMENT ====================

                /**
                 * @brief Load a sound effect from file
                 * @param path Path to the sound file
                 * @return Valid handle on success, invalid handle on failure
                 */
                SoundHandle loadSound(const std::string& path);

                /**
                 * @brief Get the raw sound for playback
                 * @param handle Handle obtained from loadSound
                 * @return Pointer to Sound, or nullptr if invalid handle
                 */
                [[nodiscard]] const Sound* getSound(SoundHandle handle) const;

                /**
                 * @brief Play a sound effect
                 * @param handle Sound to play
                 */
                void playSound(SoundHandle handle);

                /**
                 * @brief Increment reference count for a sound
                 */
                void addSoundRef(SoundHandle handle);

                /**
                 * @brief Decrement reference count for a sound
                 */
                void releaseSound(SoundHandle handle);

                // ==================== MUSIC MANAGEMENT ====================

                /**
                 * @brief Load a music stream from file
                 * @param path Path to the music file
                 * @return Valid handle on success, invalid handle on failure
                 */
                MusicHandle loadMusic(const std::string& path);

                /**
                 * @brief Get the raw music for playback control
                 * @param handle Handle obtained from loadMusic
                 * @return Pointer to Music, or nullptr if invalid handle
                 */
                [[nodiscard]] Music* getMusic(MusicHandle handle);

                /**
                 * @brief Play/resume music
                 */
                void playMusic(MusicHandle handle);

                /**
                 * @brief Pause music
                 */
                void pauseMusic(MusicHandle handle);

                /**
                 * @brief Stop music
                 */
                void stopMusic(MusicHandle handle);

                /**
                 * @brief Update music stream (call every frame for playing music)
                 */
                void updateMusicStreams();

                /**
                 * @brief Increment reference count for music
                 */
                void addMusicRef(MusicHandle handle);

                /**
                 * @brief Decrement reference count for music
                 */
                void releaseMusic(MusicHandle handle);

                // ==================== RESOURCE MANAGEMENT ====================

                /**
                 * @brief Unload all resources with zero references
                 * @return Number of resources unloaded
                 *
                 * Call this periodically (e.g., during level transitions) to free
                 * unused GPU memory.
                 */
                size_t collectGarbage();

                /**
                 * @brief Preload a list of textures
                 * @param paths List of texture file paths
                 * @return Number of textures successfully loaded
                 *
                 * Useful for loading all resources at level start to avoid
                 * hitching during gameplay.
                 */
                size_t preloadTextures(const std::vector<std::string>& paths);

                /**
                 * @brief Unload ALL resources (for shutdown or complete reload)
                 */
                void unloadAll();

                // ==================== STATISTICS ====================

                /**
                 * @brief Get total number of loaded textures
                 */
                [[nodiscard]] size_t getTextureCount() const;

                /**
                 * @brief Get total number of loaded fonts
                 */
                [[nodiscard]] size_t getFontCount() const;

                /**
                 * @brief Get total number of loaded sounds
                 */
                [[nodiscard]] size_t getSoundCount() const;

                /**
                 * @brief Get total number of loaded music streams
                 */
                [[nodiscard]] size_t getMusicCount() const;

                /**
                 * @brief Estimate total GPU memory used by textures (bytes)
                 */
                [[nodiscard]] size_t estimateTextureMemory() const;

                /**
                 * @brief Print debug information about loaded resources
                 */
                void debugPrintStats() const;

            private:
                /**
                 * @brief Private constructor (singleton pattern)
                 */
                ResourceManager();

                /**
                 * @brief Destructor - unloads all resources
                 */
                ~ResourceManager();

                // ==================== TEXTURE DATA ====================
                uint32_t _nextTextureId{1};
                std::unordered_map<uint32_t, TextureInfo> _textures;
                std::unordered_map<std::string, TextureHandle> _texturePathToHandle;

                // ==================== FONT DATA ====================
                uint32_t _nextFontId{1};
                std::unordered_map<uint32_t, FontInfo> _fonts;
                std::unordered_map<std::string, FontHandle> _fontPathToHandle;
                FontHandle _defaultFontHandle{0};

                // ==================== SOUND DATA ====================
                uint32_t _nextSoundId{1};
                std::unordered_map<uint32_t, SoundInfo> _sounds;
                std::unordered_map<std::string, SoundHandle> _soundPathToHandle;

                // ==================== MUSIC DATA ====================
                uint32_t _nextMusicId{1};
                std::unordered_map<uint32_t, MusicInfo> _musicStreams;
                std::unordered_map<std::string, MusicHandle> _musicPathToHandle;
            };

        } // namespace resource
    } // namespace engine
} // namespace rtype

#endif /* !RESOURCE_MANAGER_HPP_ */
