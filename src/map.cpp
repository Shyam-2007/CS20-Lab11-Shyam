#include "project/map.h"

#include <algorithm>
#include <stdexcept>

Map::Map() = default;

bool Map::empty() const noexcept {
    return entries_.empty();
}

std::size_t Map::size() const noexcept {
    return entries_.size();
}

// Entries are kept sorted by key, so lookup is a binary search: O(log n).
// Returns the index of the matching entry, or entries_.size() if not found.
std::size_t Map::findIndex(const std::string& key) const {
    auto it = std::lower_bound(entries_.begin(), entries_.end(), key,
                               [](const KeyValuePair& entry, const std::string& k) {
                                   return entry.key < k;
                               });
    if (it != entries_.end() && it->key == key) {
        return static_cast<std::size_t>(it - entries_.begin());
    }
    return entries_.size();
}

// Restores sorted order by key. insert() keeps the vector sorted already,
// so this is only a safety net if entries are ever added out of order.
void Map::sortEntries() {
    std::sort(entries_.begin(), entries_.end(),
              [](const KeyValuePair& a, const KeyValuePair& b) {
                  return a.key < b.key;
              });
}

// O(log n): binary search.
bool Map::contains(const std::string& key) const {
    return findIndex(key) != entries_.size();
}

// O(n): O(log n) to find the position, O(n) to shift later entries.
// Rejects duplicate keys and leaves the existing value unchanged.
bool Map::insert(const std::string& key, int value) {
    auto it = std::lower_bound(entries_.begin(), entries_.end(), key,
                               [](const KeyValuePair& entry, const std::string& k) {
                                   return entry.key < k;
                               });
    if (it != entries_.end() && it->key == key) {
        return false;
    }
    entries_.insert(it, KeyValuePair{key, value});
    return true;
}

// O(log n): find the key, then overwrite its value in place.
bool Map::update(const std::string& key, int newValue) {
    std::size_t index = findIndex(key);
    if (index == entries_.size()) {
        return false;
    }
    entries_[index].value = newValue;
    return true;
}

// O(n): O(log n) to find the key, O(n) to shift later entries left.
bool Map::erase(const std::string& key) {
    std::size_t index = findIndex(key);
    if (index == entries_.size()) {
        return false;
    }
    entries_.erase(entries_.begin() + static_cast<std::ptrdiff_t>(index));
    return true;
}

// O(log n). Throws std::out_of_range (a std::logic_error) for a missing key.
int Map::at(const std::string& key) const {
    std::size_t index = findIndex(key);
    if (index == entries_.size()) {
        throw std::out_of_range("Map::at: key not found: " + key);
    }
    return entries_[index].value;
}

// O(log n). Returns a reference so the caller can modify the value.
int& Map::at(const std::string& key) {
    std::size_t index = findIndex(key);
    if (index == entries_.size()) {
        throw std::out_of_range("Map::at: key not found: " + key);
    }
    return entries_[index].value;
}

std::vector<std::string> Map::keys() const {
    std::vector<std::string> result;
    for (const auto& entry : entries_) {
        result.push_back(entry.key);
    }
    return result;
}

std::vector<int> Map::values() const {
    std::vector<int> result;
    for (const auto& entry : entries_) {
        result.push_back(entry.value);
    }
    return result;
}

bool Map::isSorted() const noexcept {
    for (std::size_t i = 1; i < entries_.size(); ++i) {
        if (entries_[i - 1].key > entries_[i].key) {
            return false;
        }
    }
    return true;
}
