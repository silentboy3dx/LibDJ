#pragma once

#include <algorithm>
#include <functional>
#include <vector>

namespace LibDJ::Events {
    class Dispatcher {
    public:
        template<typename EventType>
        void subscribe(std::function<void(const EventType &)> fn, int priority = 0) {
            auto &vec = handlers<EventType>();
            vec.emplace_back(priority, fn);
            std::sort(vec.begin(), vec.end(),
                      [](auto &a, auto &b) { return a.first > b.first; });
        }

        template<typename EventType, typename Fn>
        void subscribe(Fn &&fn, int priority = 0) {
            subscribe<EventType>(std::function<void(const EventType &)>(std::forward<Fn>(fn)), priority);
        }

        template<typename EventType>
        void fire(const EventType &evt) {
            auto &vec = handlers<EventType>();
            for (auto &[prio, fn]: vec) {
                fn(evt);
            }
        }

    private:
        template<typename EventType>
        static std::vector<std::pair<int, std::function<void(const EventType &)> > > &handlers() {
            static std::vector<std::pair<int, std::function<void(const EventType &)> > > vec;
            return vec;
        }
    };
}
