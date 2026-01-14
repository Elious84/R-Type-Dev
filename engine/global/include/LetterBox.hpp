#ifndef LETTERBOX_HPP_
#define LETTERBOX_HPP_

#include <unordered_map>
#include <vector>
#include <memory>
#include <typeindex>
#include "Events.hpp"

#include "Exceptions.hpp"

namespace rtype::engine {
    /**
     * @brief Interface for event channels.
     * Provides a type-erased interface to allow the LetterBox to manage
     * multiple EventChannels of different types in a single collection.
     */
    struct IChannel {
        virtual ~IChannel() = default;

        /**
         * @brief Swaps the internal read and write buffers.
         */
        virtual void swapBuffers() = 0;
    };

    /**
     * @brief A double-buffered container for a specific Event type.
     * @tparam Event The type of event stored in this channel.
     */
    template<typename Event>
    struct EventChannel : IChannel {
        std::vector<Event> write; ///< Buffer where new events are published.
        std::vector<Event> read;  ///< Buffer where events are consumed from.

        /**
         * @brief Moves write events to the read buffer and clears the write buffer.
         */
        void swapBuffers() override {
            std::swap(read, write);
            write.clear();
        }
    };

    /**
     * @brief A thread-local or global event bus using a double-buffering strategy.
     * The LetterBox manages multiple EventChannels mapped by type. It allows
     * systems to publish events during a frame without affecting the events
     * currently being read by other systems.
     */
    class LetterBox {
        public:
            /** @brief Type alias for the internal channel storage. */
            using channels_map = std::unordered_map<std::type_index, std::unique_ptr<IChannel>>;

            LetterBox() = default;
            LetterBox(const LetterBox&) = delete;
            LetterBox& operator=(const LetterBox&) = delete;
            LetterBox(LetterBox&&) = default;
            LetterBox& operator=(LetterBox&&) = default;

            /**
             * @brief Registers a new event type and creates its associated channel.
             * @tparam Event The event type to support.
             */
            template<typename Event>
            void registerChannel() {
                this->_channels.try_emplace(typeid(Event), std::make_unique<EventChannel<Event>>());
            }

            /**
             * @brief Retrieves the channel associated with an event type.
             * @tparam Event The event type.
             * @return EventChannel<Event>& Reference to the internal channel.
             * @throws rtype::engine::KeyException If the channel has not been registered.
             */
            template<typename Event>
            EventChannel<Event>& getChannel() {
                channels_map::iterator it = this->_channels.find(typeid(Event));

                if (it == this->_channels.end())
                    throw rtype::engine::KeyException("Channel not registered");
                return *static_cast<EventChannel<Event>*>(it->second.get());
            }

            /**
             * @brief Retrieves the channel associated with an event type (const version).
             * @tparam Event The event type.
             * @return const EventChannel<Event>& Const reference to the internal channel.
             * @throws rtype::engine::KeyException If the channel has not been registered.
             */
            template<typename Event>
            const EventChannel<Event>& getChannel() const {
                channels_map::const_iterator it = this->_channels.find(typeid(Event));

                if (it == this->_channels.end())
                    throw rtype::engine::KeyException("Channel not registered");
                return *static_cast<const EventChannel<Event>*>(it->second.get());
            }

            /**
             * @brief Pushes an event into the write buffer.
             * @tparam Event The event type.
             * @param e The event instance to publish.
             */
            template<typename Event>
            void publish(const Event& e) {
                this->getChannel<Event>().write.push_back(e);
            }

            /**
             * @brief Accesses the events currently in the read buffer.
             * @tparam Event The event type.
             * @return const std::vector<Event>& List of events available for processing.
             */
            template<typename Event>
            const std::vector<Event>& read() const {
                return this->getChannel<Event>().read;
            }

            /**
             * @brief Manually clears the read buffer for a specific event type.
             * @tparam Event The event type.
             */
            template<typename Event>
            void clear() {
                this->getChannel<Event>().read.clear();
            }

            /**
             * @brief Swaps buffers for all registered channels.
             * Typically called at the end of a frame or system cycle to make
             * published events available for reading in the next cycle.
             */
            void swapBuffers() {
                for (auto& [key, channel] : this->_channels) {
                    channel->swapBuffers();
                }
            }

        private:
            channels_map _channels; ///< Map of event types to their respective channels.
    };
}

#endif /* !LETTERBOX_HPP_ */
