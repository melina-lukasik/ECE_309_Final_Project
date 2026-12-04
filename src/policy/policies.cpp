// src/policy/policies.cpp — YOU IMPLEMENT. Spec §5.2.

#include "policy/policies.h"

#include <utility>

AllowlistPolicy::AllowlistPolicy(const std::vector<std::string>& programs) : programs_(programs.begin(), programs.end()) {}

Decision AllowlistPolicy::evaluate(const CommandRequest& req) {
    // Clue: test membership with  programs_.count(x) > 0  or
    // programs_.find(x) != programs_.end().  (contains() is C++20; this
    // project is C++17.)  Build results with Decision::allow(reason, name())
    // and Decision::deny(reason, name()). Any non-empty reason is fine;
    // naming the program ("'rm' is not on the allowlist") helps the user.

    std::string x = req.program;
    std::string y;

    // If it's on the allowlist, allow it, else deny
    if(programs_.count(x) > 0){
        y = "'" + x + "' is on the allowlist";
        return Decision::allow(y, name());
    }

    y = "'" + x + "' is not on the allowlist";
    return Decision::deny(y, name());
}

ArgumentPatternPolicy::ArgumentPatternPolicy(std::vector<std::string> patterns) : patterns_(std::move(patterns)) {}

Decision ArgumentPatternPolicy::evaluate(const CommandRequest& req) {
    // Clue: std::string::find returns std::string::npos when it finds
    // nothing, NOT 0 or false. "if (line.find(p))" is true for almost
    // everything. Compare with npos.
    // Clue: skip empty patterns: every string "contains" the empty string.
    
    std::string x = req.command_line();

    // check the request's command line for all patterns in patterns_
    for(auto it : patterns_){
        if((!it.empty()) && (x.find(it) != std::string::npos)){
            return Decision::deny("invalid command line", name());
        }
    }

    return Decision::allow("command line clean", name());
}

ConfirmPolicy::ConfirmPolicy(const std::vector<std::string>& programs) : programs_(programs.begin(), programs.end()){}

Decision ConfirmPolicy::evaluate(const CommandRequest& req) {

    if(programs_.count(req.program) > 0){
        return Decision::ask(req.program + " in confirmlist",name());
    }

    return Decision::allow(req.program + " not in confirmlist", name());
}

RateLimitPolicy::RateLimitPolicy(std::size_t max_commands, double window_seconds, const Clock& clock)
    : max_(max_commands), window_(window_seconds), clock_(clock) {}

Decision RateLimitPolicy::evaluate(const CommandRequest& req) {
    // Clues, in order:
    //  1. now = clock_.now_seconds().
    //  2. While the queue is NOT empty and its front timestamp has left the
    //     window, pop it. A timestamp s is still INSIDE when now - s < window_,
    //     so it has left when now - s >= window_ (exactly window_ seconds old
    //     counts as gone). Calling front() on an empty queue is undefined
    //     behavior (UBSan says "misaligned address"): check empty() first.
    //  3. If the queue already holds max_ timestamps: Deny, and do NOT push.
    //  4. Otherwise push(now) and Allow. Only allowed requests are recorded.

    auto now = clock_.now_seconds();

    // Dequeue any events not in time window
    while(!(times_.empty()) && (now - times_.front() >= window_)){
        times_.pop();
    }

    // If it's still at or above the maximum, deny as the rate limit has been reached
    if(times_.size() >= max_){
        return Decision::deny("rate limit reached. try again later", name());
    }

    // this evaluation also counts as an event so push it
    times_.push(now);

    (void)req;
    (void)max_;
    (void)window_;
    (void)clock_;
    return Decision::allow("rate limit not exceeded", name());
}

std::size_t RateLimitPolicy::tracked() const noexcept { return times_.size(); }
