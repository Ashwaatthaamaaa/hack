#ifndef SORTINGMODULE_H
#define SORTINGMODULE_H

#include "Song.h"
#include <vector>
#include <string>
#include <functional>

class SortingModule {
public:
    // Sorting criteria enum
    enum class SortCriteria {
        TITLE,
        ARTIST,
        DURATION,
        RATING,
        ADDED_TIMESTAMP
    };
    
    // Sort order enum
    enum class SortOrder {
        ASCENDING,
        DESCENDING
    };

    // Main merge sort function
    static void mergeSort(std::vector<Song>& songs, SortCriteria criteria, SortOrder order = SortOrder::ASCENDING);
    
    // Overloaded version that takes a string key for backward compatibility
    static void mergeSort(std::vector<Song>& songs, const std::string& key, SortOrder order = SortOrder::ASCENDING);
    
    // Helper functions for different sorting criteria
    static void mergeSortByTitle(std::vector<Song>& songs, SortOrder order = SortOrder::ASCENDING);
    static void mergeSortByArtist(std::vector<Song>& songs, SortOrder order = SortOrder::ASCENDING);
    static void mergeSortByDuration(std::vector<Song>& songs, SortOrder order = SortOrder::ASCENDING);
    static void mergeSortByRating(std::vector<Song>& songs, SortOrder order = SortOrder::ASCENDING);
    static void mergeSortByTimestamp(std::vector<Song>& songs, SortOrder order = SortOrder::ASCENDING);
    
    // Quick sort implementation (alternative sorting algorithm)
    static void quickSort(std::vector<Song>& songs, SortCriteria criteria, SortOrder order = SortOrder::ASCENDING);

private:
    // Core merge sort implementation
    static void mergeSortHelper(std::vector<Song>& songs, int left, int right, 
                               std::function<bool(const Song&, const Song&)> comparator);
    static void merge(std::vector<Song>& songs, int left, int mid, int right,
                     std::function<bool(const Song&, const Song&)> comparator);
    
    // Quick sort helpers
    static void quickSortHelper(std::vector<Song>& songs, int low, int high,
                               std::function<bool(const Song&, const Song&)> comparator);
    static int partition(std::vector<Song>& songs, int low, int high,
                        std::function<bool(const Song&, const Song&)> comparator);
    
    // Comparator generators
    static std::function<bool(const Song&, const Song&)> getComparator(SortCriteria criteria, SortOrder order);
    static std::function<bool(const Song&, const Song&)> getTitleComparator(SortOrder order);
    static std::function<bool(const Song&, const Song&)> getArtistComparator(SortOrder order);
    static std::function<bool(const Song&, const Song&)> getDurationComparator(SortOrder order);
    static std::function<bool(const Song&, const Song&)> getRatingComparator(SortOrder order);
    static std::function<bool(const Song&, const Song&)> getTimestampComparator(SortOrder order);
    
    // Utility functions
    static SortCriteria stringToCriteria(const std::string& key);
};

#endif // SORTINGMODULE_H
