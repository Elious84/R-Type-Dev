/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Resource Handles - Lightweight references to managed resources
**
** ECS ARCHITECTURE NOTES:
** =======================
** Handles are the core of our resource management strategy. They solve several
** ECS architecture problems:
**
** 1. SEPARATION OF CONCERNS
**    - Components store handles (pure data)
**    - ResourceManager stores actual GPU resources
**    - This follows the ECS principle: components = data, systems = logic
**
** 2. CACHE LOCALITY
**    - A TextureHandle is 4 bytes vs Texture2D's 20 bytes
**    - When iterating sprites, we load less data into CPU cache
**
** 3. TYPE SAFETY
**    - TextureHandle can't be confused with FontHandle or entity IDs
**
** 4. TRIVIAL COPYABILITY
**    - Handles can be freely copied, serialized, sent over network
**    - No RAII complexity, no move semantics needed
*/

#ifndef RESOURCE_HANDLES_HPP_
#define RESOURCE_HANDLES_HPP_

#include <cstdint>
#include <functional>

namespace rtype {
    namespace engine {
        namespace resource {

            /**
             * @brief Handle to a texture resource managed by ResourceManager
             *
             * Memory layout: exactly 4 bytes (same as uint32_t)
             * ID 0 is reserved as the "invalid/null" handle
             */
            struct TextureHandle {
                uint32_t id{0};

                [[nodiscard]] constexpr bool isValid() const noexcept {
                    return id != 0;
                }

                [[nodiscard]] static constexpr TextureHandle invalid() noexcept {
                    return TextureHandle{0};
                }

                [[nodiscard]] constexpr bool operator==(const TextureHandle& other) const noexcept {
                    return id == other.id;
                }

                [[nodiscard]] constexpr bool operator!=(const TextureHandle& other) const noexcept {
                    return id != other.id;
                }

                [[nodiscard]] constexpr bool operator<(const TextureHandle& other) const noexcept {
                    return id < other.id;
                }
            };

            /**
             * @brief Handle to a font resource managed by ResourceManager
             */
            struct FontHandle {
                uint32_t id{0};

                [[nodiscard]] constexpr bool isValid() const noexcept {
                    return id != 0;
                }

                [[nodiscard]] static constexpr FontHandle invalid() noexcept {
                    return FontHandle{0};
                }

                [[nodiscard]] constexpr bool operator==(const FontHandle& other) const noexcept {
                    return id == other.id;
                }

                [[nodiscard]] constexpr bool operator!=(const FontHandle& other) const noexcept {
                    return id != other.id;
                }

                [[nodiscard]] constexpr bool operator<(const FontHandle& other) const noexcept {
                    return id < other.id;
                }
            };

            /**
             * @brief Handle to a sound effect resource
             */
            struct SoundHandle {
                uint32_t id{0};

                [[nodiscard]] constexpr bool isValid() const noexcept {
                    return id != 0;
                }

                [[nodiscard]] static constexpr SoundHandle invalid() noexcept {
                    return SoundHandle{0};
                }

                [[nodiscard]] constexpr bool operator==(const SoundHandle& other) const noexcept {
                    return id == other.id;
                }

                [[nodiscard]] constexpr bool operator!=(const SoundHandle& other) const noexcept {
                    return id != other.id;
                }

                [[nodiscard]] constexpr bool operator<(const SoundHandle& other) const noexcept {
                    return id < other.id;
                }
            };

            /**
             * @brief Handle to a music stream resource
             */
            struct MusicHandle {
                uint32_t id{0};

                [[nodiscard]] constexpr bool isValid() const noexcept {
                    return id != 0;
                }

                [[nodiscard]] static constexpr MusicHandle invalid() noexcept {
                    return MusicHandle{0};
                }

                [[nodiscard]] constexpr bool operator==(const MusicHandle& other) const noexcept {
                    return id == other.id;
                }

                [[nodiscard]] constexpr bool operator!=(const MusicHandle& other) const noexcept {
                    return id != other.id;
                }

                [[nodiscard]] constexpr bool operator<(const MusicHandle& other) const noexcept {
                    return id < other.id;
                }
            };

        } // namespace resource
    } // namespace engine
} // namespace rtype

// Hash specializations for use in std::unordered_map/set
namespace std {
    template<>
    struct hash<rtype::engine::resource::TextureHandle> {
        size_t operator()(const rtype::engine::resource::TextureHandle& h) const noexcept {
            return hash<uint32_t>{}(h.id);
        }
    };

    template<>
    struct hash<rtype::engine::resource::FontHandle> {
        size_t operator()(const rtype::engine::resource::FontHandle& h) const noexcept {
            return hash<uint32_t>{}(h.id);
        }
    };

    template<>
    struct hash<rtype::engine::resource::SoundHandle> {
        size_t operator()(const rtype::engine::resource::SoundHandle& h) const noexcept {
            return hash<uint32_t>{}(h.id);
        }
    };

    template<>
    struct hash<rtype::engine::resource::MusicHandle> {
        size_t operator()(const rtype::engine::resource::MusicHandle& h) const noexcept {
            return hash<uint32_t>{}(h.id);
        }
    };
}

#endif /* !RESOURCE_HANDLES_HPP_ */
