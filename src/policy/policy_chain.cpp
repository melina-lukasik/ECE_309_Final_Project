// src/policy/policy_chain.cpp — YOU IMPLEMENT. Spec §5.3.

#include "policy/policy_chain.h"

#include <utility>

bool PolicyChain::add(std::unique_ptr<Policy> child) {
    // Clue: a unique_ptr cannot be copied. Check for nullptr first, then
    // children_.push_back(std::move(child)). Plain push_back(child) gives a
    // long error mentioning "use of deleted function unique_ptr(const unique_ptr&)".

    // null children cannot be added
    if(child == nullptr){return false;}

    // moves the child (since it's a unique_ptr)
    children_.push_back(std::move(child));
    
    (void)child;
    return true;
}

std::size_t PolicyChain::size() const noexcept { return children_.size(); }

Decision PolicyChain::evaluate(const CommandRequest& req) {
    // Clues:
    //  * Handle the empty chain before the loop (Deny, policy "chain").
    //  * Loop with  for (const auto& child : children_)  (the & matters:
    //    unique_ptr can't be copied) and call child->evaluate(req).
    //  * Don't keep a "most restrictive so far" maximum: that returns the
    //    LAST Ask. Instead: return a Deny the moment you see one; remember
    //    only the FIRST Ask; after the loop return that Ask if there was one.
    //  * The enum is nested: write Decision::Kind::Deny, not Deny or
    //    Decision::Deny.

    Decision decision;
    Decision asks;
    bool ask_exists = false;

    // You cannot evaluate children that don't exist.
    if(children_.empty()){
        return Decision::deny("childless", "chain");
    }

    // Go through all children and evaluate each
    for(const auto& it : children_){
        decision = it->evaluate(req);

        // Return the first deny if any eval is denied
        if(decision.kind == Decision::Kind::Deny){
            return decision;
        }
        if((!ask_exists) && (decision.kind == Decision::Kind::Ask)){
            asks = decision;
            ask_exists = true;
        }
    }

    // Return ask if one existsm otherwise return allow
    if(ask_exists){
        return asks;
    }
    
    return Decision::allow("all children evaluated", "chain");
}
