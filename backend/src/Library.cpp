#include "Library.h"

#include <algorithm>
#include <cctype>
#include <stdexcept>

namespace Musilizer {

namespace {

std::string toLower(std::string value) {
    std::transform(value.begin(), value.end(), value.begin(), [](unsigned char ch) {
        return static_cast<char>(std::tolower(ch));
    });
    return value;
}

bool containsCaseInsensitive(const std::string& text, const std::string& keyword) {
    return toLower(text).find(toLower(keyword)) != std::string::npos;
}

} // namespace

Library::Library() : head(nullptr) {}

Library::~Library() {
    clear();
}

void Library::addSong(const Song& song) {
    if (song.id <= 0) {
        throw std::invalid_argument("Song id must be positive");
    }
    if (song.title.empty() || song.artist.empty()) {
        throw std::invalid_argument("Song title and artist are required");
    }
    if (song.duration < 0 || song.priority < 0) {
        throw std::invalid_argument("Song duration and priority cannot be negative");
    }
    if (containsId(song.id)) {
        throw std::invalid_argument("Song id already exists");
    }

    Song* newSong = new Song(song.id, song.title, song.artist, song.genre, song.duration, song.priority);

    if (head == nullptr) {
        head = newSong;
        return;
    }

    Song* current = head;
    while (current->next != nullptr) {
        current = current->next;
    }
    current->next = newSong;
}

bool Library::deleteSong(int id) {
    if (id <= 0) {
        throw std::invalid_argument("Song id must be positive");
    }

    Song* current = head;
    Song* previous = nullptr;

    while (current != nullptr) {
        if (current->id == id) {
            if (previous == nullptr) {
                head = current->next;
            } else {
                previous->next = current->next;
            }
            delete current;
            return true;
        }

        previous = current;
        current = current->next;
    }

    return false;
}

Song* Library::searchSong(const std::string& keyword) const {
    if (keyword.empty()) {
        throw std::invalid_argument("Search keyword is required");
    }

    Song* current = head;
    while (current != nullptr) {
        if (containsCaseInsensitive(current->title, keyword) ||
            containsCaseInsensitive(current->artist, keyword) ||
            containsCaseInsensitive(current->genre, keyword)) {
            return current;
        }
        current = current->next;
    }

    return nullptr;
}

std::vector<Song> Library::listSongs() const {
    std::vector<Song> songs;
    Song* current = head;

    while (current != nullptr) {
        Song copy(current->id, current->title, current->artist, current->genre, current->duration, current->priority);
        songs.push_back(copy);
        current = current->next;
    }

    return songs;
}

void Library::clear() {
    Song* current = head;
    while (current != nullptr) {
        Song* next = current->next;
        delete current;
        current = next;
    }
    head = nullptr;
}

bool Library::isEmpty() const {
    return head == nullptr;
}

bool Library::containsId(int id) const {
    Song* current = head;
    while (current != nullptr) {
        if (current->id == id) {
            return true;
        }
        current = current->next;
    }
    return false;
}

} // namespace Musilizer
