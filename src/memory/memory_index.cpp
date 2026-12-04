// src/memory/memory_index.cpp — YOU IMPLEMENT. Spec §4.3.

#include "memory/memory_index.h"

MemoryIndex::~MemoryIndex() {
    // TODO: free every node (post-order: both children before the node).

    clear();
    (void)root_;
}

bool MemoryIndex::insert(MemoryRecord rec) {
    // TODO: walk down from root_ (smaller ids left, larger right). Equal id:
    // return false and change nothing. Otherwise attach a new Node where the
    // walk fell off the tree, ++count_, return true.
    // Clue: memory ids arrive as 1, 2, 3, ..., so the tree is one long right
    // spine. A loop handles 5,000 nodes easily; so does recursion.

    // TODO: Add balancing on insertion and removal later.

    // If empty BST
    if(root_ == nullptr){
        root_ = new Node{rec};
        ++count_;
        (void)rec;
        return true;
    }

    Node *tmp = root_;
    while(true){
        if(rec.id == tmp->rec.id){
            // ID already exists.
            (void)rec;
            return false;
        }
        // Leftwards bound
        if(rec.id < tmp->rec.id){
            // Place in blank spot, otherwise continue searching
            if(tmp->left == nullptr){
                tmp->left = new Node{rec};
                ++count_;
                (void)rec;
                return true;
            }
            tmp = tmp->left;
        }
        // Rightwards bound
        else{
            // Place in blank spot, otherwise continue searching
            if(tmp->right == nullptr){
                tmp->right = new Node{rec};
                ++count_;
                (void)rec;
                return true;
            }
            tmp = tmp->right;
        }
    }
}

const MemoryRecord* MemoryIndex::find(std::uint64_t id) const {
    // TODO

    Node *tmp = root_;

    // Search tree
    while(tmp != nullptr){
        if(tmp->rec.id == id){
            // Return record if found
            return &tmp->rec;
        }
        else if(id < tmp->rec.id){
            tmp = tmp->left;
        }
        else{
            tmp = tmp->right;
        }
    }
    
    (void)id;
    return nullptr;
}

bool MemoryIndex::remove(std::uint64_t id) {
    // TODO: leaf, one child, two children (use the in-order successor or
    // predecessor). Spec Appendix C draws all three.
    // Clue: the successor (leftmost node of the right subtree) has no left
    // child but MAY have a right child: that child takes its place.
    // Clue: --count_ exactly once per successful remove. Counting inside
    // the helper AND here double-counts the two-children case.
    // Clue: when the removed node is the root, root_ itself must change.

    Node *tmp = root_;
    Node *parent = nullptr;

    // This is also mostly drawn from the logic of ZyBooks HW 10, with modifications

    // Locate node in tree (not using locate(): it doesn't output a parent and we need a parent for all cases)
    while(tmp != nullptr){
        if(tmp->rec.id == id){
            // One of these cases will successfully remove the node
            if(!Case1(tmp, parent)){
                if (!Case2(tmp, parent)){
                    Case3(tmp, parent);
                }
            }
            // Clear space and return success
            delete tmp;
            (void)id;
            --count_;
            return true;
        }
        else if(id < tmp->rec.id){
            parent = tmp;
            tmp = tmp->left;
        }
        else{
            parent = tmp;
            tmp = tmp->right;
        }
    }

    // If it was never found, return failure
    (void)id;
    return false;
}

std::size_t MemoryIndex::size() const noexcept { return count_; }

std::size_t MemoryIndex::height() const {
    // TODO: empty tree = 0, one node = 1, otherwise 1 + the taller child.

    return height_of(root_);
}

void MemoryIndex::for_each_in_order(const std::function<void(const MemoryRecord&)>& fn) const {
    // TODO: left subtree, then fn(node->rec), then right subtree.

    cast_on_subtree(root_, fn);
    (void)fn;
}

void MemoryIndex::clear() {
    // TODO
    // Clue: after freeing the nodes, set root_ = nullptr and count_ = 0, or
    // the destructor frees them a second time.

    // IDs start at 1, so no -1 after count_
    // TODO: Make this go from the highest ID to the lowest.
    while(root_ != nullptr){
        remove(root_->rec.id);
    }
    root_ = nullptr;
    count_ = 0;
}


// HELPERS

std::size_t MemoryIndex::height_of(const Node* n){
    std::size_t left;
    std::size_t right;

    // if nullptr, 0
    if(n == nullptr){
        return 0;
    }

    // run on left
    left = height_of(n->left);
    // run on right
    right = height_of(n->right);

    // the child with greater height is the only one relevant to this node's height
    std::size_t larger = left;
    if(right > left){ larger = right; }

    return larger + 1;
}

void MemoryIndex::cast_on_subtree(const Node* n, const std::function<void(const MemoryRecord&)>& fn) const {
    if(n == nullptr){ return; }

    // cast on left
    cast_on_subtree(n->left, fn);

    // Call function
    fn(n->rec);

    //cast on right
    cast_on_subtree(n->right, fn);
}

// Just kind of doing the exact same thing here that I did for ZyBooks HW10. It's nice and simple, what can I say...
// There's probably a more concise way to write some of these conditionals but it isn't too burgeoning...

bool MemoryIndex::Case1(Node *node, Node *parent){
    if((node->right == nullptr) && (node->left == nullptr)){
        if(parent == nullptr){
            root_ = nullptr;
            return true;
        }
        if(parent->right == node){
            parent->right = nullptr;
        }
        if(parent->left == node){
            parent->left = nullptr;
        }
        return true;
    }
    return false; // not Case 1, try Case 2
}

bool MemoryIndex::Case2(Node *node, Node *parent){
    if(((node->right != nullptr) && (node->left != nullptr))){
        return false; // not Case 1 or 2, must use Case 3
    }
    if(parent != nullptr){
    // This in particular could almost certainly be more terse
    if(node->right != nullptr){
        if(parent->right == node){
            parent->right = node->right;
        }
        else{
            parent->left = node->right;
        }
    }
    else{
        if(parent->right == node){
            parent->right = node->left;
        }
        else{
            parent->left = node->left;
        }
    }
    }
    else{
        if(node->right != nullptr){
            root_ = node->right;
        }
        else{
            root_ = node->left;
        }
    }

    return true;
}

bool MemoryIndex::Case3(Node *node, Node *parent){
    Node *successor = node->right;
    Node *parent_of_successor = node;
    
    // Look for the successor
    while(true){
        if(successor->left == nullptr){
            break;
        }
        parent_of_successor = successor;
        successor = parent_of_successor->left;
    }
    if(parent != nullptr){
    if(parent->left == node){
        parent->left = successor;
    }
    else{
        parent->right = successor;
    }
    }
    else{
        root_ = successor;
    }

    // Give the node's children to its successor
    successor->left = node->left;
    if(successor != node->right){
        parent_of_successor->left = successor->right;
        successor->right = node->right;
    }
    
    return true; // There would be much to panic about if this ever managed not to work
}
/*
void MemoryIndex::rotate_right(Node *n, Node *p){ 
    // TODO:   ( didn't end up having time )
}
*/