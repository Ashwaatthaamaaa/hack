#include "../include/SortingModule.h"
#include <algorithm>
#include <cctype>

void SortingModule::mergeSort(std::vector<Song>& songs, SortCriteria criteria, SortOrder order) {
    if (songs.size() <= 1) return;
    
    auto comparator = getComparator(criteria, order);
    mergeSortHelper(songs, 0, static_cast<int>(songs.size()) - 1, comparator);
}

void SortingModule::mergeSort(std::vector<Song>& songs, const std::string& key, SortOrder order) {
    SortCriteria criteria = stringToCriteria(key);
    mergeSort(songs, criteria, order);
}

void SortingModule::mergeSortByTitle(std::vector<Song>& songs, SortOrder order) {
    mergeSort(songs, SortCriteria::TITLE, order);
}

void SortingModule::mergeSortByArtist(std::vector<Song>& songs, SortOrder order) {
    mergeSort(songs, SortCriteria::ARTIST, order);
}

void SortingModule::mergeSortByDuration(std::vector<Song>& songs, SortOrder order) {
    mergeSort(songs, SortCriteria::DURATION, order);
}

void SortingModule::mergeSortByRating(std::vector<Song>& songs, SortOrder order) {
    mergeSort(songs, SortCriteria::RATING, order);
}

void SortingModule::mergeSortByTimestamp(std::vector<Song>& songs, SortOrder order) {
    mergeSort(songs, SortCriteria::ADDED_TIMESTAMP, order);
}

void SortingModule::quickSort(std::vector<Song>& songs, SortCriteria criteria, SortOrder order) {
    if (songs.size() <= 1) return;
    
    auto comparator = getComparator(criteria, order);
    quickSortHelper(songs, 0, static_cast<int>(songs.size()) - 1, comparator);
}

// Private implementation methods
void SortingModule::mergeSortHelper(std::vector<Song>& songs, int left, int right,
                                   std::function<bool(const Song&, const Song&)> comparator) {
    if (left >= right) return;
    
    int mid = left + (right - left) / 2;
    
    // Recursively sort both halves
    mergeSortHelper(songs, left, mid, comparator);
    mergeSortHelper(songs, mid + 1, right, comparator);
    
    // Merge the sorted halves
    merge(songs, left, mid, right, comparator);
}

void SortingModule::merge(std::vector<Song>& songs, int left, int mid, int right,
                         std::function<bool(const Song&, const Song&)> comparator) {
    // Create temporary arrays for left and right subarrays
    std::vector<Song> leftArray(songs.begin() + left, songs.begin() + mid + 1);
    std::vector<Song> rightArray(songs.begin() + mid + 1, songs.begin() + right + 1);
    
    int i = 0, j = 0, k = left;
    
    // Merge the temp arrays back into songs[left..right]
    while (i < static_cast<int>(leftArray.size()) && j < static_cast<int>(rightArray.size())) {
        if (comparator(leftArray[i], rightArray[j])) {
            songs[k] = leftArray[i];
            i++;
        } else {
            songs[k] = rightArray[j];
            j++;
        }
        k++;
    }
    
    // Copy remaining elements of leftArray[], if any
    while (i < static_cast<int>(leftArray.size())) {
        songs[k] = leftArray[i];
        i++;
        k++;
    }
    
    // Copy remaining elements of rightArray[], if any
    while (j < static_cast<int>(rightArray.size())) {
        songs[k] = rightArray[j];
        j++;
        k++;
    }
}

void SortingModule::quickSortHelper(std::vector<Song>& songs, int low, int high,
                                   std::function<bool(const Song&, const Song&)> comparator) {
    if (low < high) {
        int pi = partition(songs, low, high, comparator);
        
        quickSortHelper(songs, low, pi - 1, comparator);
        quickSortHelper(songs, pi + 1, high, comparator);
    }
}

int SortingModule::partition(std::vector<Song>& songs, int low, int high,
                            std::function<bool(const Song&, const Song&)> comparator) {
    Song pivot = songs[high];
    int i = low - 1;
    
    for (int j = low; j <= high - 1; j++) {
        if (comparator(songs[j], pivot)) {
            i++;
            std::swap(songs[i], songs[j]);
        }
    }
    std::swap(songs[i + 1], songs[high]);
    return i + 1;
}

// Comparator generators
std::function<bool(const Song&, const Song&)> SortingModule::getComparator(SortCriteria criteria, SortOrder order) {
    switch (criteria) {
        case SortCriteria::TITLE:
            return getTitleComparator(order);
        case SortCriteria::ARTIST:
            return getArtistComparator(order);
        case SortCriteria::DURATION:
            return getDurationComparator(order);
        case SortCriteria::RATING:
            return getRatingComparator(order);
        case SortCriteria::ADDED_TIMESTAMP:
            return getTimestampComparator(order);
        default:
            return getTitleComparator(order);
    }
}

std::function<bool(const Song&, const Song&)> SortingModule::getTitleComparator(SortOrder order) {
    return [order](const Song& a, const Song& b) {
        std::string titleA = a.getTitle();
        std::string titleB = b.getTitle();
        
        // Convert to lowercase for case-insensitive comparison
        std::transform(titleA.begin(), titleA.end(), titleA.begin(), ::tolower);
        std::transform(titleB.begin(), titleB.end(), titleB.begin(), ::tolower);
        
        return (order == SortOrder::ASCENDING) ? (titleA < titleB) : (titleA > titleB);
    };
}

std::function<bool(const Song&, const Song&)> SortingModule::getArtistComparator(SortOrder order) {
    return [order](const Song& a, const Song& b) {
        std::string artistA = a.getArtist();
        std::string artistB = b.getArtist();
        
        // Convert to lowercase for case-insensitive comparison
        std::transform(artistA.begin(), artistA.end(), artistA.begin(), ::tolower);
        std::transform(artistB.begin(), artistB.end(), artistB.begin(), ::tolower);
        
        return (order == SortOrder::ASCENDING) ? (artistA < artistB) : (artistA > artistB);
    };
}

std::function<bool(const Song&, const Song&)> SortingModule::getDurationComparator(SortOrder order) {
    return [order](const Song& a, const Song& b) {
        return (order == SortOrder::ASCENDING) ? 
               (a.getDuration() < b.getDuration()) : 
               (a.getDuration() > b.getDuration());
    };
}

std::function<bool(const Song&, const Song&)> SortingModule::getRatingComparator(SortOrder order) {
    return [order](const Song& a, const Song& b) {
        return (order == SortOrder::ASCENDING) ? 
               (a.getRating() < b.getRating()) : 
               (a.getRating() > b.getRating());
    };
}

std::function<bool(const Song&, const Song&)> SortingModule::getTimestampComparator(SortOrder order) {
    return [order](const Song& a, const Song& b) {
        return (order == SortOrder::ASCENDING) ? 
               (a.getAddedTimestamp() < b.getAddedTimestamp()) : 
               (a.getAddedTimestamp() > b.getAddedTimestamp());
    };
}

SortingModule::SortCriteria SortingModule::stringToCriteria(const std::string& key) {
    std::string lowerKey = key;
    std::transform(lowerKey.begin(), lowerKey.end(), lowerKey.begin(), ::tolower);
    
    if (lowerKey == "title") {
        return SortCriteria::TITLE;
    } else if (lowerKey == "artist") {
        return SortCriteria::ARTIST;
    } else if (lowerKey == "duration") {
        return SortCriteria::DURATION;
    } else if (lowerKey == "rating") {
        return SortCriteria::RATING;
    } else if (lowerKey == "added_timestamp" || lowerKey == "timestamp") {
        return SortCriteria::ADDED_TIMESTAMP;
    } else {
        return SortCriteria::TITLE; // Default
    }
}
