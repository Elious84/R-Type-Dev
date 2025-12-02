/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Audio Components
*/

#ifndef AUD_AUDIO_HPP_
#define AUD_AUDIO_HPP_

#include <raylib.h>
#include <string>

namespace rtype {
    namespace engine {
        namespace component {

            /**
             * @brief Audio Source - plays sound effects
             */
            struct audio_source {
                Sound sound;                ///< Raylib sound
                std::string soundPath;      ///< Path to sound file
                float volume;               ///< Volume (0.0 to 1.0)
                float pitch;                ///< Pitch (0.5 to 2.0)
                bool isLoaded;              ///< Is sound loaded
                bool playOnce;              ///< Play once then stop
                bool autoPlay;              ///< Play automatically when loaded

                audio_source(std::string path = "", float vol = 1.0f, float p = 1.0f)
                    : soundPath(path), volume(vol), pitch(p),
                      isLoaded(false), playOnce(true), autoPlay(false) {}
            };

            /**
             * @brief Music Stream - plays background music
             */
            struct music_stream {
                Music music;                ///< Raylib music stream
                std::string musicPath;      ///< Path to music file
                float volume;               ///< Volume (0.0 to 1.0)
                bool isLoaded;              ///< Is music loaded
                bool isPlaying;             ///< Is currently playing
                bool loop;                  ///< Loop the music

                music_stream(std::string path = "", float vol = 1.0f, bool looping = true)
                    : musicPath(path), volume(vol),
                      isLoaded(false), isPlaying(false), loop(looping) {}
            };

            /**
             * @brief Audio Listener - represents the "ear" in 3D audio
             */
            struct audio_listener {
                float masterVolume;         ///< Master volume multiplier
                bool muted;                 ///< Is audio muted

                audio_listener(float vol = 1.0f)
                    : masterVolume(vol), muted(false) {}
            };

            /**
             * @brief Audio Emitter - 3D positional audio
             */
            struct audio_emitter {
                float x, y, z;              ///< 3D position
                float maxDistance;          ///< Max hearing distance
                float rolloff;              ///< Volume falloff rate
                bool is3D;                  ///< Use 3D positioning

                audio_emitter(float px = 0, float py = 0, float pz = 0)
                    : x(px), y(py), z(pz),
                      maxDistance(100.0f), rolloff(1.0f), is3D(true) {}
            };

            /**
             * @brief Audio Trigger - plays sound on event
             */
            struct audio_trigger {
                enum class TriggerType {
                    ON_COLLISION,
                    ON_SPAWN,
                    ON_DESTROY,
                    ON_BUTTON_CLICK,
                    ON_HOVER,
                    MANUAL
                };

                TriggerType triggerType;    ///< When to trigger
                bool triggered;             ///< Has been triggered
                bool oneShot;               ///< Only trigger once

                audio_trigger(TriggerType type = TriggerType::MANUAL)
                    : triggerType(type), triggered(false), oneShot(false) {}
            };

            /**
             * @brief Audio Mixer - controls audio categories
             */
            struct audio_mixer {
                float masterVolume;         ///< Master volume (0-1)
                float musicVolume;          ///< Music volume (0-1)
                float sfxVolume;            ///< SFX volume (0-1)
                float voiceVolume;          ///< Voice volume (0-1)
                float ambientVolume;        ///< Ambient volume (0-1)
                bool masterMuted;           ///< Master mute
                bool musicMuted;            ///< Music mute
                bool sfxMuted;              ///< SFX mute

                audio_mixer()
                    : masterVolume(1.0f), musicVolume(0.7f), sfxVolume(0.8f),
                      voiceVolume(1.0f), ambientVolume(0.5f),
                      masterMuted(false), musicMuted(false), sfxMuted(false) {}
            };

            /**
             * @brief Audio Category - tags audio by type
             */
            struct audio_category {
                enum class Category {
                    MASTER,
                    MUSIC,
                    SFX,
                    VOICE,
                    AMBIENT,
                    UI
                };

                Category category;          ///< Audio category

                audio_category(Category cat = Category::SFX)
                    : category(cat) {}
            };

        } // namespace component
    } // namespace engine
} // namespace rtype

#endif /* !AUD_AUDIO_HPP_ */
