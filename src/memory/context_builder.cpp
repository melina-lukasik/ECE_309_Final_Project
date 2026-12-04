// src/memory/context_builder.cpp — YOU IMPLEMENT. Spec §4.4.

#include "memory/context_builder.h"
#include "util/min_heap.h"

ContextPlan select_context(const std::vector<ContextItem>& items,
                           std::size_t budget, std::size_t keep_recent) {
    // TODO: total the tokens; if they fit, keep everything. Otherwise push
    // every unprotected item onto a MinHeap keyed on (drop_rank(role), index)
    // and pop/drop until the total fits or the heap is empty.
    //
    // Clues:
    //  * Heap entries:  MinHeap<std::pair<int, std::size_t>> heap;
    //    std::pair compares .first, then .second, which is exactly
    //    "lowest rank first, then oldest first".
    //  * "The last keep_recent items" start at index items.size() - keep_recent,
    //    but these are unsigned: if keep_recent > items.size() that
    //    subtraction wraps around to a huge number. Handle that case first.
    //  * A vector<bool> keep(items.size(), true) makes the final pass easy:
    //    collect the indices still marked true, in ascending order.
    //  * total_tokens is the sum of the KEPT items; over_budget is
    //    total_tokens > budget.


    // Count tokens
    std::size_t total_tokens = 0;
    for(auto it : items){
        total_tokens += it.tokens;
    }

    std::vector<std::size_t> keep;
    // Items will be individually made false when they are cut out
    std::vector<bool> kept(items.size(), true);

    // If tokens overbudget...
    if(!(keep_recent >= items.size()) && (total_tokens > budget)){        

        MinHeap<std::pair<int, std::size_t>> heap;

        // Add what isn't pinned or Role::System to a min-heap
        for(std::size_t i = 0; i < items.size() - keep_recent; i++){
            if((drop_rank(items[i].role) < 3) && (!items[i].pinned)){
                heap.push({drop_rank(items[i].role), i});
            }
        }

        bool underbudget = false;
        while(!underbudget){
            // Can't remove things from an empty heap
            if(heap.empty()){break;}

            // Remove top from the heap and set its corresponding index in kept to false
            kept[heap.pop().second] = false;

            // Check if we're underbudget
            std::size_t fake_total = 0;
            for(std::size_t i = 0; i < items.size(); i++){
                if(kept[i]){fake_total += items[i].tokens;}
            }
            underbudget = fake_total <= budget;
        }

    }

    total_tokens = 0;
    for(std::size_t i = 0; i < items.size(); i++){
        if(kept[i]){
            total_tokens+= items[i].tokens;
            keep.emplace_back(i);    
        }
    }
    
    bool over_budget = total_tokens > budget;
    
    (void)items;
    (void)budget;
    (void)keep_recent;
    return {keep, total_tokens, over_budget};
}
