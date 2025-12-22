/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Audio Systems
*/

#ifndef AUD_AUDIO_SYS_HPP_
#define AUD_AUDIO_SYS_HPP_

#include "Registry.hpp"
#include "aud_audio.hpp"
#include <raylib.h>

namespace rtype {
    namespace engine {
        namespace system {

            /**
             * @brief Audio Initialization System
             * 
             * Initializes Raylib audio device and loads audio files.
             * Call once at startup.
             */
            void audio_init_system();

            /**
             * @brief Audio Cleanup System
             * 
             * Unloads all audio and closes audio device.
             * Call once at shutdown.
             */
            void audio_cleanup_system(
                rtype::engine::Registry &registry,
                containers::hybrid_array<rtype::engine::component::audio_source>& sources,
                containers::hybrid_array<rtype::engine::component::music_stream>& music
            );

            /**
             * @brief Audio Source Loading System
             * 
             * Loads sound files for audio_source components.
             */
            void audio_source_load_system(
                rtype::engine::Registry &registry,
                containers::hybrid_array<rtype::engine::component::audio_source>& sources
            );

            /**
             * @brief Music Stream Loading System
             * 
             * Loads music files for music_stream components.
             */
            void music_stream_load_system(
                rtype::engine::Registry &registry,
                containers::hybrid_array<rtype::engine::component::music_stream>& music
            );

            /**
             * @brief Audio Source Playback System
             * 
             * Plays sounds based on audio_source components.
             */
            void audio_source_playback_system(
                rtype::engine::Registry &registry,
                containers::hybrid_array<rtype::engine::component::audio_source>& sources,
                containers::hybrid_array<rtype::engine::component::audio_category>& categories,
                containers::hybrid_array<rtype::engine::component::audio_mixer>& mixers
            );

            /**
             * @brief Music Stream Playback System
             * 
             * Updates and plays music streams.
             */
            void music_stream_playback_system(
                rtype::engine::Registry &registry,
                containers::hybrid_array<rtype::engine::component::music_stream>& music,
                containers::hybrid_array<rtype::engine::component::audio_mixer>& mixers
            );

            /**
             * @brief Audio Mixer System
             * 
             * Applies volume settings from mixer to all audio.
             */
            void audio_mixer_system(
                rtype::engine::Registry &registry,
                containers::hybrid_array<rtype::engine::component::audio_mixer>& mixers,
                containers::hybrid_array<rtype::engine::component::audio_source>& sources,
                containers::hybrid_array<rtype::engine::component::music_stream>& music
            );

            /**
             * @brief Audio Trigger System
             * 
             * Triggers audio playback based on events.
             */
            void audio_trigger_system(
                rtype::engine::Registry &registry,
                containers::hybrid_array<rtype::engine::component::audio_trigger>& triggers,
                containers::hybrid_array<rtype::engine::component::audio_source>& sources
            );

            /**
             * @brief 3D Audio System
             * 
             * Calculates volume based on distance from listener.
             */
            void audio_3d_system(
                rtype::engine::Registry &registry,
                containers::hybrid_array<rtype::engine::component::audio_emitter>& emitters,
                containers::hybrid_array<rtype::engine::component::audio_listener>& listeners,
                containers::hybrid_array<rtype::engine::component::audio_source>& sources
            );

            /**
             * @brief Audio Pool System
             * 
             * Manages sound pooling to prevent audio clipping.
             */
            void audio_pool_system(
                rtype::engine::Registry &registry,
                containers::hybrid_array<rtype::engine::component::audio_pool>& pools,
                containers::hybrid_array<rtype::engine::component::audio_source>& sources
            );

            /**
             * @brief Audio Fade System
             * 
             * Handles smooth volume transitions.
             */
            void audio_fade_system(
                rtype::engine::Registry &registry,
                containers::hybrid_array<rtype::engine::component::audio_fade>& fades,
                containers::hybrid_array<rtype::engine::component::audio_source>& sources,
                containers::hybrid_array<rtype::engine::component::music_stream>& music
            );

            /**
             * @brief Audio Variation System
             * 
             * Applies random variations to sound properties.
             */
            void audio_variation_system(
                rtype::engine::Registry &registry,
                containers::hybrid_array<rtype::engine::component::audio_variation>& variations,
                containers::hybrid_array<rtype::engine::component::audio_source>& sources
            );

            /**
             * @brief Audio Loop Points System
             * 
             * Manages custom loop regions for music.
             */
            void audio_loop_points_system(
                rtype::engine::Registry &registry,
                containers::hybrid_array<rtype::engine::component::audio_loop_points>& loopPoints,
                containers::hybrid_array<rtype::engine::component::music_stream>& music
            );

        } // namespace system
    } // namespace engine
} // namespace rtype

#endif /* !AUD_AUDIO_SYS_HPP_ */
