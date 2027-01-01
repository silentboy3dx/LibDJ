#pragma once
#include "LibDJ/Events/Event.hpp"

namespace LibDJ::Events {
    class NewSongEvent: public Event {
    public:
        ~NewSongEvent() override = default;
    };
}