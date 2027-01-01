#include <utility>

#include "LibDJ/Playlist.hpp"

namespace LibDJ {

    Playlist::Playlist(std::string name): _name(std::move(name)) {
    }

    std::string Playlist::GetName() const {
        return _name;
    }
}
