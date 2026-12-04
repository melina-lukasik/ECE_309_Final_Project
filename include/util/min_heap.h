// include/util/min_heap.h
//
// YOU IMPLEMENT (this whole file; it is a template, so the code lives in the
// header). Spec §4.1.
//
// A binary MIN-heap stored in an array (a std::vector), plus top_k(), which
// uses a size-k min-heap to pick the k largest items in O(n log k).
//
// Rules for this file:
//   * Write sift-up and sift-down yourself.
//   * Do NOT use std::priority_queue, std::make_heap / push_heap / pop_heap /
//     sort_heap, std::sort / stable_sort / partial_sort / nth_element, or
//     std::set / multiset / map / multimap (full list: spec §7.3).
//   * std::vector is fine as the storage array; std::swap, std::reverse and
//     std::pair are fine too.
//
// `Less` is a "less-than" function object, exactly like the one std::sort
// takes: less(a, b) is true when a should come before b. The heap keeps the
// SMALLEST element (by less) at the top.

#pragma once
#include <algorithm>
#include <cstddef>
#include <functional>
#include <stdexcept>
#include <utility>
#include <vector>

template <typename T, typename Less = std::less<T>>
class MinHeap {
public:
    explicit MinHeap(Less less = Less()) : less_(std::move(less)) {}

    // Adds value. O(log n).
    void push(T value) {

        // Push value
        data_.push_back(value);

        // Sift up
        sift_up(size() - 1);

    }

    // The smallest element. Throws std::out_of_range if empty. O(1).
    const T& top() const {
        if(empty()){
            throw std::out_of_range("ERROR: Empty Heap");
        }
        return data_[0];
    }

    // Removes and returns the smallest element. Throws std::out_of_range if
    // empty. O(log n).
    T pop() {

        // Empty case
        if(empty()){
            throw std::out_of_range("ERROR: Empty Heap");
        }
        // Grab the root
        T popped = std::move(data_[0]);
        
        // 1 Element Case
        if(size() == 1){
            data_.pop_back();
            return popped;
        }

        // Swaps the root and last element
        // (I can't lie I only learned about std::swap() in between writing the sifts and now.)
        std::swap(data_[0], data_[size() - 1]);
        // Removes last element
        data_.pop_back();

        // Sift down
        sift_down(0);

        return popped;
    }

    std::size_t size() const noexcept { return data_.size(); }
    bool        empty() const noexcept { return data_.empty(); }
    void        clear() noexcept { data_.clear(); }

private:
    // ===== YOUR HELPERS AND MEMBERS =====
    // Children of index i are 2i+1 and 2i+2; its parent is (i-1)/2.
    // Suggested: void sift_up(std::size_t i);  void sift_down(std::size_t i);
    // Clue: use std::size_t (not int) for indices, or -Wsign-compare warns
    // every time you compare with data_.size(). Careful: (i-1)/2 with i == 0
    // underflows, so sift_up must stop at i == 0.
    // Clue: in sift_down, the right child may not exist: check
    // 2*i+2 < data_.size() before reading it. Swap with the SMALLER child.

    std::vector<T> data_;
    Less           less_;

    // Swap with parent until greater than parent
    void sift_up(std::size_t i){
        auto j = i;
        // swap until greater than parent, avoiding the j == 0 case. 
        while((j != 0) && less_(data_[j], data_[(j-1)/2])){
            
            // I hope this is how std::move() works.
            T k = std::move(data_[(j-1)/2]);
            
            data_[(j-1)/2] = std::move(data_[j]);
            data_[j] = std::move(k);

            
            j = (j-1)/2;
        }
    }

    // Swap with smallest child until smaller than both
    void sift_down(std::size_t i){
        auto j = i;

        // swap until smaller than children, unless of course it has no children. 
        while((j * 2) + 1 < size()){
            auto next_j = j;
            std::size_t k = 0;

            // If larger than left child, h will point to left child
            if(less_(data_[(j*2) + 1], data_[j])){
                
                k = (j*2) + 1;
                next_j = (j*2) + 1;
            }

            // Only check the right child if there is one
            if(((j*2) + 2) < size()){
                // If larger than right child, and right child is smaller than left child, h will point to right child.
                if(less_(data_[(j*2) + 2], data_[j]) && less_(data_[(j*2) + 2], data_[(j*2) + 1])){

                        k = (j*2) + 2;
                        next_j = (j*2) + 2;
                }
            }
            if(k == 0){return;}

            // I hope this is how std::swap() works
            std::swap(data_[j], data_[k]);
            
            j = next_j;
        }
    }
};

// Returns the k LARGEST items of `items` (by `less`), largest first.
//   * k == 0 or items empty -> empty result
//   * k >= items.size()     -> every item, largest first
// Must keep a MinHeap of at most k items (the k largest seen so far, with
// the smallest of them on top), so it runs in O(n log k) time and O(k) extra
// space. Items that compare equal may come out in any order.
template <typename T, typename Less = std::less<T>>
std::vector<T> top_k(const std::vector<T>& items, std::size_t k, Less less = Less()) {
    
    if(k == 0){return {};}

    MinHeap<T, Less> mass(less);
    std::vector<T> the_list = {}; 
    

    for(auto i : items){
        // Only push something if it's bigger than the smallest member of the top-k heap
        // In which case, pop the lowest member of the heap before inserting the new value
        if(mass.size() < k){
            mass.push(i);
        }
        else if(less(mass.top(), i)){
            mass.pop();
            mass.push(i);
        }
    }

    // This automatically sorts it as the smallest will always end up on top
    while(!mass.empty()){
        the_list.push_back(mass.pop());
    }

    std::reverse(the_list.begin(), the_list.end());

    // Clues:
    //  * k == 0: return {} BEFORE the loop (top() on an empty heap throws).
    //  * Build the heap WITH the comparator:  MinHeap<T, Less> heap(less);
    //    Writing  MinHeap<T, Less> heap;  fails for lambdas ("use of deleted
    //    function ... lambda") because a lambda can't be default-constructed.
    //  * "top is less than the item" means  less(heap.top(), item),  not
    //    heap.top() < item.  Read less(a, b) as "a is WORSE than b": the heap
    //    keeps the k best items with the worst of them on top.
    //  * std::reverse (from <algorithm>) flips a vector.
    (void)items;
    (void)k;
    (void)less;
    return the_list;
}
