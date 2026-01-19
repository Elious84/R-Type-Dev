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
                rtype::utils::hybrid_array<rtype::engine::component::audio_source>& sources,
                rtype::utils::hybrid_array<rtype::engine::component::music_stream>& music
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
                rtype::utils::hybrid_array<rtype::engine::component::audio_source>& sources
            ) {
                for (size_t i = 0; i < sources.size(); i++) {
                    auto& source = sources[i];
                    if (!source || source->isLoaded || source->soundPath.empty()) continue;

                    source->sound = LoadSound(source->soundPath.c_str());
                    // Check if sound loaded (ID > 0 for valid sounds)
                    if (source->sound.frameCount > 0) {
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
                rtype::utils::hybrid_array<rtype::engine::component::music_stream>& music
            ) {
                for (size_t i = 0; i < music.size(); i++) {
                    auto& stream = music[i];
                    if (!stream || stream->isLoaded || stream->musicPath.empty()) continue;

                    stream->music = LoadMusicStream(stream->musicPath.c_str());
                    // Check if music loaded (frameCount > 0 for valid music)
                    if (stream->music.frameCount > 0) {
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
                rtype::utils::hybrid_array<rtype::engine::component::audio_source>& sources,
                rtype::utils::hybrid_array<rtype::engine::component::audio_category>& categories,
                rtype::utils::hybrid_array<rtype::engine::component::audio_mixer>& mixers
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
                    if (i < categories.size() && categories[i]) {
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
                rtype::utils::hybrid_array<rtype::engine::component::music_stream>& music,
                rtype::utils::hybrid_array<rtype::engine::component::audio_mixer>& mixers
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
                rtype::utils::hybrid_array<rtype::engine::component::audio_mixer>&,
                rtype::utils::hybrid_array<rtype::engine::component::audio_source>&,
                rtype::utils::hybrid_array<rtype::engine::component::music_stream>&
            ) {
                // Mixer logic is handled in playback systems
                // This system can be used for real-time mixer updates
            }

            void audio_trigger_system(
                rtype::engine::Registry&,
                rtype::utils::hybrid_array<rtype::engine::component::audio_trigger>& triggers,
                rtype::utils::hybrid_array<rtype::engine::component::audio_source>& sources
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
                rtype::utils::hybrid_array<rtype::engine::component::audio_emitter>& emitters,
                rtype::utils::hybrid_array<rtype::engine::component::audio_listener>& listeners,
                rtype::utils::hybrid_array<rtype::engine::component::audio_source>& sources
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
                    if (i >= sources.size() || !sources[i] || !sources[i]->isLoaded) continue;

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

            void audio_pool_system(
                rtype::engine::Registry&,
                rtype::utils::hybrid_array<rtype::engine::component::audio_pool>& pools,
                rtype::utils::hybrid_array<rtype::engine::component::audio_source>& sources
            ) {
                float currentTime = GetTime();

                for (size_t i = 0; i < pools.size(); i++) {
                    auto& pool = pools[i];
                    if (!pool || i >= sources.size() || !sources[i] || !sources[i]->isLoaded) continue;

                    // Update playing count
                    if (IsSoundPlaying(sources[i]->sound)) {
                        pool->currentPlaying = 1; // Simplified for single sound
                    } else {
                        pool->currentPlaying = 0;
                    }

                    // Check if we can play (respect interval and max concurrent)
                    float timeSinceLastPlay = currentTime - pool->lastPlayTime;
                    if (timeSinceLastPlay < pool->minInterval) {
                        continue; // Too soon to play again
                    }

                    if (pool->currentPlaying >= pool->maxConcurrent) {
                        continue; // Too many playing
                    }

                    // Update last play time when sound starts
                    if (IsSoundPlaying(sources[i]->sound) && pool->lastPlayTime == 0.0f) {
                        pool->lastPlayTime = currentTime;
                    }
                }
            }

            void audio_fade_system(
                rtype::engine::Registry&,
                rtype::utils::hybrid_array<rtype::engine::component::audio_fade>& fades,
                rtype::utils::hybrid_array<rtype::engine::component::audio_source>& sources,
                rtype::utils::hybrid_array<rtype::engine::component::music_stream>& music
            ) {
                float deltaTime = GetFrameTime();

                for (size_t i = 0; i < fades.size(); i++) {
                    auto& fade = fades[i];
                    if (!fade || !fade->active) continue;

                    // Handle audio source fade
                    if (i < sources.size() && sources[i] && sources[i]->isLoaded) {
                        float currentVolume = sources[i]->volume;
                        float diff = fade->targetVolume - currentVolume;

                        if (std::abs(diff) < 0.01f) {
                            // Fade complete
                            sources[i]->volume = fade->targetVolume;
                            fade->active = false;
                            
                            if (fade->stopOnComplete) {
                                StopSound(sources[i]->sound);
                            }
                        } else {
                            // Continue fading
                            float step = fade->fadeSpeed * deltaTime;
                            if (diff > 0) {
                                sources[i]->volume = std::min(currentVolume + step, fade->targetVolume);
                            } else {
                                sources[i]->volume = std::max(currentVolume - step, fade->targetVolume);
                            }
                            SetSoundVolume(sources[i]->sound, sources[i]->volume);
                        }
                    }

                    // Handle music stream fade
                    if (i < music.size() && music[i] && music[i]->isLoaded) {
                        float currentVolume = music[i]->volume;
                        float diff = fade->targetVolume - currentVolume;

                        if (std::abs(diff) < 0.01f) {
                            // Fade complete
                            music[i]->volume = fade->targetVolume;
                            fade->active = false;
                            
                            if (fade->stopOnComplete) {
                                StopMusicStream(music[i]->music);
                                music[i]->isPlaying = false;
                            }
                        } else {
                            // Continue fading
                            float step = fade->fadeSpeed * deltaTime;
                            if (diff > 0) {
                                music[i]->volume = std::min(currentVolume + step, fade->targetVolume);
                            } else {
                                music[i]->volume = std::max(currentVolume - step, fade->targetVolume);
                            }
                            SetMusicVolume(music[i]->music, music[i]->volume);
                        }
                    }
                }
            }

            void audio_variation_system(
                rtype::engine::Registry&,
                rtype::utils::hybrid_array<rtype::engine::component::audio_variation>& variations,
                rtype::utils::hybrid_array<rtype::engine::component::audio_source>& sources
            ) {
                for (size_t i = 0; i < variations.size(); i++) {
                    auto& variation = variations[i];
                    if (!variation || i >= sources.size() || !sources[i] || !sources[i]->isLoaded) continue;

                    // Apply random pitch variation
                    float pitchRange = variation->pitchMax - variation->pitchMin;
                    float randomPitch = variation->pitchMin + (GetRandomValue(0, 100) / 100.0f) * pitchRange;
                    sources[i]->pitch = randomPitch;
                    SetSoundPitch(sources[i]->sound, randomPitch);

                    // Apply random volume variation
                    float volumeRange = variation->volumeMax - variation->volumeMin;
                    float randomVolume = variation->volumeMin + (GetRandomValue(0, 100) / 100.0f) * volumeRange;
                    sources[i]->volume *= randomVolume;
                    SetSoundVolume(sources[i]->sound, sources[i]->volume);
                }
            }

            void audio_loop_points_system(
                rtype::engine::Registry&,
                rtype::utils::hybrid_array<rtype::engine::component::audio_loop_points>& loopPoints,
                rtype::utils::hybrid_array<rtype::engine::component::music_stream>& music
            ) {
                for (size_t i = 0; i < loopPoints.size(); i++) {
                    auto& loop = loopPoints[i];
                    if (!loop || !loop->useLoopPoints) continue;
                    if (i >= music.size() || !music[i] || !music[i]->isLoaded) continue;

                    // Get current playback time
                    float timePlayed = GetMusicTimePlayed(music[i]->music);

                    // Check if we've reached the loop end point
                    if (loop->loopEnd > 0 && timePlayed >= loop->loopEnd) {
                        // Seek back to loop start
                        SeekMusicStream(music[i]->music, loop->loopStart);
                    }
                }
            }

        } // namespace system
    } // namespace engine
} // namespace rtype
