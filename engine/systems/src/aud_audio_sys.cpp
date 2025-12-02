/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Audio Systems Implementation
*/

#include "aud_audio_sys.hpp"
#include <cmath>
#include <iostream>

namespace rtype {
    namespace engine {
        namespace system {

            void audio_init_system() {
                InitAudioDevice();
                std::cout << "Audio device initialized" << std::endl;
            }

            void audio_cleanup_system(
                rtype::engine::Registry&,
                containers::hybrid_array<rtype::engine::component::audio_source>& sources,
                containers::hybrid_array<rtype::engine::component::music_stream>& music
            ) {
                // Unload all sounds
                for (size_t i = 0; i < sources.size(); i++) {
                    if (sources[i] && sources[i]->isLoaded) {
                        UnloadSound(sources[i]->sound);
                    }
                }

                // Unload all music
                for (size_t i = 0; i < music.size(); i++) {
                    if (music[i] && music[i]->isLoaded) {
                        UnloadMusicStream(music[i]->music);
                    }
                }

                CloseAudioDevice();
                std::cout << "Audio device closed" << std::endl;
            }

            void audio_source_load_system(
                rtype::engine::Registry&,
                containers::hybrid_array<rtype::engine::component::audio_source>& sources
            ) {
                for (size_t i = 0; i < sources.size(); i++) {
                    auto& source = sources[i];
                    if (!source || source->isLoaded || source->soundPath.empty()) continue;

                    source->sound = LoadSound(source->soundPath.c_str());
                    if (IsSoundReady(source->sound)) {
                        source->isLoaded = true;
                        SetSoundVolume(source->sound, source->volume);
                        SetSoundPitch(source->sound, source->pitch);
                        
                        if (source->autoPlay) {
                            PlaySound(source->sound);
                        }
                        
                        std::cout << "Loaded sound: " << source->soundPath << std::endl;
                    } else {
                        std::cerr << "Failed to load sound: " << source->soundPath << std::endl;
                    }
                }
            }

            void music_stream_load_system(
                rtype::engine::Registry&,
                containers::hybrid_array<rtype::engine::component::music_stream>& music
            ) {
                for (size_t i = 0; i < music.size(); i++) {
                    auto& stream = music[i];
                    if (!stream || stream->isLoaded || stream->musicPath.empty()) continue;

                    stream->music = LoadMusicStream(stream->musicPath.c_str());
                    if (IsMusicReady(stream->music)) {
                        stream->isLoaded = true;
                        stream->music.looping = stream->loop;
                        SetMusicVolume(stream->music, stream->volume);
                        std::cout << "Loaded music: " << stream->musicPath << std::endl;
                    } else {
                        std::cerr << "Failed to load music: " << stream->musicPath << std::endl;
                    }
                }
            }

            void audio_source_playback_system(
                rtype::engine::Registry&,
                containers::hybrid_array<rtype::engine::component::audio_source>& sources,
                containers::hybrid_array<rtype::engine::component::audio_category>& categories,
                containers::hybrid_array<rtype::engine::component::audio_mixer>& mixers
            ) {
                // Get mixer if available
                float sfxVolume = 1.0f;
                float masterVolume = 1.0f;
                bool sfxMuted = false;
                bool masterMuted = false;

                for (size_t i = 0; i < mixers.size(); i++) {
                    if (mixers[i]) {
                        masterVolume = mixers[i]->masterVolume;
                        sfxVolume = mixers[i]->sfxVolume;
                        masterMuted = mixers[i]->masterMuted;
                        sfxMuted = mixers[i]->sfxMuted;
                        break;
                    }
                }

                for (size_t i = 0; i < sources.size(); i++) {
                    auto& source = sources[i];
                    if (!source || !source->isLoaded) continue;

                    // Apply category volume
                    float categoryVolume = sfxVolume;
                    if (categories[i]) {
                        switch (categories[i]->category) {
                            case component::audio_category::Category::SFX:
                                categoryVolume = sfxVolume;
                                break;
                            case component::audio_category::Category::UI:
                                categoryVolume = sfxVolume;
                                break;
                            default:
                                categoryVolume = 1.0f;
                                break;
                        }
                    }

                    // Calculate final volume
                    float finalVolume = source->volume * categoryVolume * masterVolume;
                    if (masterMuted || sfxMuted) finalVolume = 0.0f;

                    SetSoundVolume(source->sound, finalVolume);
                }
            }

            void music_stream_playback_system(
                rtype::engine::Registry&,
                containers::hybrid_array<rtype::engine::component::music_stream>& music,
                containers::hybrid_array<rtype::engine::component::audio_mixer>& mixers
            ) {
                // Get mixer if available
                float musicVolume = 1.0f;
                float masterVolume = 1.0f;
                bool musicMuted = false;
                bool masterMuted = false;

                for (size_t i = 0; i < mixers.size(); i++) {
                    if (mixers[i]) {
                        masterVolume = mixers[i]->masterVolume;
                        musicVolume = mixers[i]->musicVolume;
                        masterMuted = mixers[i]->masterMuted;
                        musicMuted = mixers[i]->musicMuted;
                        break;
                    }
                }

                for (size_t i = 0; i < music.size(); i++) {
                    auto& stream = music[i];
                    if (!stream || !stream->isLoaded) continue;

                    // Update music stream
                    UpdateMusicStream(stream->music);

                    // Calculate final volume
                    float finalVolume = stream->volume * musicVolume * masterVolume;
                    if (masterMuted || musicMuted) finalVolume = 0.0f;

                    SetMusicVolume(stream->music, finalVolume);

                    // Handle playback
                    if (stream->isPlaying && !IsMusicStreamPlaying(stream->music)) {
                        PlayMusicStream(stream->music);
                    } else if (!stream->isPlaying && IsMusicStreamPlaying(stream->music)) {
                        StopMusicStream(stream->music);
                    }
                }
            }

            void audio_mixer_system(
                rtype::engine::Registry&,
                containers::hybrid_array<rtype::engine::component::audio_mixer>&,
                containers::hybrid_array<rtype::engine::component::audio_source>&,
                containers::hybrid_array<rtype::engine::component::music_stream>&
            ) {
                // Mixer logic is handled in playback systems
                // This system can be used for real-time mixer updates
            }

            void audio_trigger_system(
                rtype::engine::Registry&,
                containers::hybrid_array<rtype::engine::component::audio_trigger>& triggers,
                containers::hybrid_array<rtype::engine::component::audio_source>& sources
            ) {
                for (size_t i = 0; i < triggers.size(); i++) {
                    auto& trigger = triggers[i];
                    if (!trigger || !trigger->triggered) continue;
                    if (trigger->oneShot && trigger->triggered) continue;

                    // Play associated sound
                    if (sources[i] && sources[i]->isLoaded) {
                        PlaySound(sources[i]->sound);
                    }

                    if (trigger->oneShot) {
                        trigger->triggered = false;
                    }
                }
            }

            void audio_3d_system(
                rtype::engine::Registry&,
                containers::hybrid_array<rtype::engine::component::audio_emitter>& emitters,
                containers::hybrid_array<rtype::engine::component::audio_listener>& listeners,
                containers::hybrid_array<rtype::engine::component::audio_source>& sources
            ) {
                // Get listener position (assume first listener)
                float listenerX = 0, listenerY = 0, listenerZ = 0;
                for (size_t i = 0; i < listeners.size(); i++) {
                    if (listeners[i]) {
                        // Listener position would come from transform component
                        break;
                    }
                }

                // Calculate distance-based volume for each emitter
                for (size_t i = 0; i < emitters.size(); i++) {
                    auto& emitter = emitters[i];
                    if (!emitter || !emitter->is3D) continue;
                    if (!sources[i] || !sources[i]->isLoaded) continue;

                    // Calculate distance
                    float dx = emitter->x - listenerX;
                    float dy = emitter->y - listenerY;
                    float dz = emitter->z - listenerZ;
                    float distance = std::sqrt(dx*dx + dy*dy + dz*dz);

                    // Calculate volume based on distance
                    float volumeMultiplier = 1.0f;
                    if (distance > emitter->maxDistance) {
                        volumeMultiplier = 0.0f;
                    } else if (distance > 0) {
                        volumeMultiplier = 1.0f - (distance / emitter->maxDistance);
                        volumeMultiplier = std::pow(volumeMultiplier, emitter->rolloff);
                    }

                    // Apply 3D volume
                    float finalVolume = sources[i]->volume * volumeMultiplier;
                    SetSoundVolume(sources[i]->sound, finalVolume);
                }
            }

        } // namespace system
    } // namespace engine
} // namespace rtype
