#include "Song.h"

namespace Musilizer {

Song::Song()
    : id(0), duration(0), priority(0), next(nullptr) {}

Song::Song(int id,
           const std::string& title,
           const std::string& artist,
           const std::string& genre,
           int duration,
           int priority)
    : id(id),
      title(title),
      artist(artist),
      genre(genre),
      duration(duration),
      priority(priority),
      next(nullptr) {}

} // namespace Musilizer
