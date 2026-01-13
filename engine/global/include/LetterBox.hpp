#ifndef LETTERBOX_HPP_
#define LETTERBOX_HPP_

#include <unordered_map>
#include <vector>
#include <memory>
#include <typeindex>
#include "Events.hpp"

#include "Exceptions.hpp"

namespace rtype::engine {
    struct IChannel {
        virtual ~IChannel() = default;
        virtual void swapBuffers() = 0;
    };

    template<typename Event>
    struct EventChannel : IChannel {
        std::vector<Event> write;
        std::vector<Event> read;

        void swapBuffers() override {
            // if (!write.empty() || !read.empty()) {
            // std::cout << "swapBuffers(): write=" << write.size()
            //   << " read=" << read.size() << std::endl;
            // }
            std::swap(read, write);
            write.clear();
        }
    };

    class LetterBox {
        public:
            using channels_map = std::unordered_map<std::type_index, std::unique_ptr<IChannel>>;

            LetterBox() = default;
            LetterBox(const LetterBox&) = delete;
            LetterBox& operator=(const LetterBox&) = delete;
            LetterBox(LetterBox&&) = default;
            LetterBox& operator=(LetterBox&&) = default;

            template<typename Event>
            void registerChannel() {
                this->_channels.try_emplace(typeid(Event), std::make_unique<EventChannel<Event>>());
            }

            template<typename Event>
            EventChannel<Event>& getChannel() {
                channels_map::iterator it = this->_channels.find(typeid(Event));

                if (it == this->_channels.end())
                    throw rtype::engine::KeyException("Channel not registered");
                return *static_cast<EventChannel<Event>*>(it->second.get());
            }

            template<typename Event>
            const EventChannel<Event>& getChannel() const {
                channels_map::const_iterator it = this->_channels.find(typeid(Event));

                if (it == this->_channels.end())
                    throw rtype::engine::KeyException("Channel not registered");
                return *static_cast<const EventChannel<Event>*>(it->second.get());
            }

            template<typename Event>
            void publish(const Event& e) {
                this->getChannel<Event>().write.push_back(e);
            }

            template<typename Event>
            const std::vector<Event>& read() const {
                return this->getChannel<Event>().read;
            }

            template<typename Event>
            void clear() {
                this->getChannel<Event>().read.clear();
            }

            void swapBuffers() {
                for (auto& [key, channel] : this->_channels) {
                    channel->swapBuffers();
                }
            }

        private:
            channels_map _channels;
    };
}

#endif /* !LETTERBOX_HPP_ */
