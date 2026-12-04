// src/skills/skill_index.cpp — YOU IMPLEMENT. Spec §6.3.

#include "skills/skill_index.h"
#include "util/min_heap.h"
#include "util/text.h"
#include <algorithm>

void SkillIndex::add(std::size_t doc_id, std::string_view text) {
    // Clue: use unique_tokens(text), not tokenize(text): a word that appears
    // twice in one document must post its doc_id only once.
    for(auto it : unique_tokens(text)){
        postings_[it].push_back(doc_id);
    }
}

const std::vector<std::size_t>* SkillIndex::postings(std::string_view word) const {
    // Clue: the map's keys are std::string, so find(word) with a
    // string_view does not compile in C++17: use find(std::string(word)).
    // Return the address of the vector inside the map (&it->second).

    auto found = postings_.find(std::string(word));
    if(found == postings_.end()){
        // If word not found.
        return nullptr;
    }
    return &found->second;
}

std::size_t SkillIndex::word_count() const noexcept {
    return postings_.size();
}

std::vector<std::size_t> SkillIndex::search(std::string_view query, std::size_t k) const {
    // TODO: score documents using only the posting lists of the query's
    // words, then rank with top_k().
    // Clues:
    //  * Count with  std::unordered_map<std::size_t, std::size_t> score;
    //    walking the posting list of each word of unique_tokens(query)
    //    (a repeated query word counts once).
    //  * Put (score, doc_id) pairs in a vector and call top_k with a
    //    comparator meaning "a is WORSE than b": lower score is worse; with
    //    equal scores the LARGER doc_id is worse.
    //  * Don't copy the lambda in skill_index_linear.cpp: that one is a
    //    std::sort order ("a comes first"), the opposite direction.

    // For every document that has this token
    std::unordered_map<std::size_t, std::size_t> score;
    for(auto it : unique_tokens(query)){
        
        auto document_list = postings(it);
        if(document_list != nullptr){

            // Raise score for each document containing it
            for(auto that : *document_list){
                score[that] += 1;
            }
        }
    }

    // Fill vector with documents and scores
    std::vector<std::pair<std::size_t, std::size_t>> score_v;
    for(auto it : score){
        // Reversing the order of score and doc_id to make sorting easier
        score_v.emplace_back(it.second, it.first);
    }

    auto messed_up_comparator = [](auto& comp1, auto& comp2){
        // If they're equal then compare doc ID, higher being worse
        if(comp1.first == comp2.first){
            return comp1.second > comp2.second;
        }
        return comp1.first < comp2.first;
    };

    auto the_top_k = top_k(score_v, k, messed_up_comparator);

    // Just an absurd amount of new vectors and lists and whatnot being made this function.
    // Surely there is a more concise way, but I am not finding it any time soon.
    std::vector<std::size_t> output;
    for(auto it : the_top_k){
        output.emplace_back(it.second);
    }
    
    return output;
}
