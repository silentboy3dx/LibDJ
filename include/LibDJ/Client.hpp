#pragma once

#include "LibDJ/Events/Dispatcher.hpp"
#include "LibDJ/Events/Event.hpp"

#include <functional>
#include <string>

#include "Playlist.hpp"

using namespace LibDJ::Events;

namespace LibDJ {
    class Client {
    public:
        using TaskCallback = std::function<void(const Event&)>;

        Client();

        void LoadPlaylist(std::string name) const;
        void OnPlaylistLoaded(TaskCallback cb);



    private:
        Dispatcher* dispatcher;

        TaskCallback playlistLoadedCallback;

    };
}