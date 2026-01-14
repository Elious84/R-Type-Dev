/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Animation Components Implementation
*/

#include "graph_animation.hpp"

namespace rtype {
    namespace engine {
        namespace component {

            // ========== animated_sprite implementation ==========

            animated_sprite::animated_sprite(const std::string& texturePath,
                                           int frameW, int frameH,
                                           int numFrames, float fps)
                : frameCount(numFrames), frameTime(1.0f / fps) {
                texture = LoadTexture(texturePath.c_str());
                if (texture.id != 0) {
                    loaded = true;
                    frameSize = {0, 0, (float)frameW, (float)frameH};
                    framesPerRow = texture.width / frameW;
                }
            }

            animated_sprite::~animated_sprite() {
                // Only unload texture if window is still initialized (Raylib requires this)
                if (loaded && texture.id != 0 && IsWindowReady()) {
                    UnloadTexture(texture);
                }
            }

            animated_sprite::animated_sprite(animated_sprite&& other) noexcept
                : texture(other.texture), frameSize(other.frameSize),
                  frameCount(other.frameCount), currentFrameIndex(other.currentFrameIndex),
                  framesPerRow(other.framesPerRow), frameTime(other.frameTime),
                  timer(other.timer), loop(other.loop), playing(other.playing),
                  tint(other.tint), loaded(other.loaded) {
                other.loaded = false;
                other.texture.id = 0;
            }

            animated_sprite& animated_sprite::operator=(animated_sprite&& other) noexcept {
                if (this != &other) {
                    if (loaded && texture.id != 0 && IsWindowReady()) {
                        UnloadTexture(texture);
                    }
                    texture = other.texture;
                    frameSize = other.frameSize;
                    frameCount = other.frameCount;
                    currentFrameIndex = other.currentFrameIndex;
                    framesPerRow = other.framesPerRow;
                    frameTime = other.frameTime;
                    timer = other.timer;
                    loop = other.loop;
                    playing = other.playing;
                    tint = other.tint;
                    loaded = other.loaded;
                    other.loaded = false;
                    other.texture.id = 0;
                }
                return *this;
            }

            // ========== bobbing implementation ==========

            bobbing::bobbing(float amp, float freq)
                : amplitude(amp), frequency(freq) {}

            // ========== scrolling_background implementation ==========

            scrolling_background::scrolling_background(Vector2 speed)
                : scrollSpeed(speed) {}

        } // namespace component
    } // namespace engine
} // namespace rtype
