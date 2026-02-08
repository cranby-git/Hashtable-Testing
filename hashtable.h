/*
 * hashtable.h
 *
 * A basic hashtable implementation.  This hashtable uses vectors,
 * rather than linked lists, to implement chaining.
 * 
 * Author: <your name here>
 */

#ifndef _HASHTABLE_PROJECT_H
#define _HASHTABLE_PROJECT_H

#include <cstddef>      // for size_t
#include <functional>   // for std::hash
#include <vector>

/***
 * DO NOT put unscoped 'using namespace std;' in header files!
 * Instead put them at the beginning of class or function definitions
 * (as demonstrated below).
 */

template <class T, class H = std::hash<T>>
class hashtable {
public:
    // constructor
    hashtable();

    // basic hashset operations
    void insert(const T& key);
    void remove(const T& key);
    int count_comparisons(const T& key);
    size_t size();

    // diagnostic functions
    double load_factor();

    // convenience method, invokes the "hash" template parameter
    // function object to get a hash code
    static size_t hash(const T &key) {
        H h;
        return h(key);
    }

private:
    std::vector<std::vector<T>> data;
    size_t key_count;
};

#endif

// ----------------

template<class T, class H>
hashtable<T, H>::hashtable() {
    using namespace std;

    data = vector<vector<T>>(4);
    key_count = 0;
}

template<class T, class H>
void hashtable<T, H>::insert(const T& key) {
    using namespace std;

    // find if key is already contained
    vector<T>& index = data[hash(key) % data.size()];
    for(size_t i = 0; i < index.size(); i++) {
        if (index[i] == key) return; 
    }

    //if load factor would exceeds 0.75
    if ((double(key_count + 1) / double(data.size())) > 0.75) {
        //make temp vector
        vector<vector<T>> temp_vec(data.size()*2);
        //rehash all
        for(size_t i = 0; i < data.size(); i++) {
            for(size_t j = 0; j < data[i].size(); j++) {
                temp_vec[hash(data[i][j]) % temp_vec.size()].push_back(data[i][j]);
            }
        }
        
        //swap vectors
        data.swap(temp_vec);
    }
    
    // add new element 
    data[hash(key) % data.size()].push_back(key);

    // increment size
    key_count++;
}

template<class T, class H>
void hashtable<T, H>::remove(const T& key) {
    using namespace std;

    vector<T>& index = data[hash(key) % data.size()];
    for(size_t i = 0; i < index.size(); i++) {
        if(key == index[i]) {
            index.erase(index.begin() + i);
            key_count--;
            return;
        }
    }
}

template<class T, class H>
int hashtable<T, H>::count_comparisons(const T& key) {
    using namespace std;
    
    int comparisons = 0;

    vector<T>& index = data[hash(key) % data.size()];
    for(size_t i = 0; i < index.size(); i++) {
        comparisons++;
        if(key == index[i]) return comparisons;        
    }

    return comparisons;
}

template<class T, class H>
size_t hashtable<T, H>::size() {
    return key_count;
}

template<class T, class H>
double hashtable<T, H>::load_factor() {
    return double(key_count) / double(data.size());
}