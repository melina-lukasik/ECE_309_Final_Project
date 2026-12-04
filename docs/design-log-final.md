# Final Project Design Log
**Author:** <Melina Lukasik> · **P2 code used:** <instructor reference> · **P3 code used:** <my own>
**Tools used:** <I used cppreference.com and checked stackoverflow, as well as consulted GPT-6 Luna, to help explain how some of the types work and how their functions work (std::unordered_map for example). My tests, however, were mostly written by GPT-6 Luna by my specification and verification.>

## 1. LRU cache: why get and put are O(1)
	
	Every pointer change for a...
	
	(a) get() hit on a middle node
		in move_to_front(it->second)...
			in unlink(n)...
				1. n->prev->next = n->next;
				2. n->next->prev = n->prev;
			in push_front(n)...
				3. n->next = head_;
				4. n->prev = nullptr;
				5. head_->prev = n;
	
	(b) a put() that evicts
		in unlink(tail_)...
			1. n->prev->next = n->next;
			2. n->next->prev = n->prev;
		in push_front(the_node_one)...
			3. n->next = head_;
			4. n->prev = nullptr;
			5. head_->prev = n;

	Both of these cases cause a constant number of computations to be done (and the functions overall experience a near-constant number of these given the minor variations such as when the node is at the beginning or end of the cache), and the unordered_map functions they rely on are expected O(1), making get() and put() generally O(1).
	
## 2. Heap and top_k

	top_k is O(n log k). That is, the amount of computations involved grows at a rate of n times log k.
	For the n...
		The function goes over every individual entry in the given vector, which is by definition n.
	For the log k...
		Each of the n entries from the original vector are compared against at most log k entries (as the heap's height grows at log k, k being its number of elements)
	The other called functions (std::reverse, less, std::vector.push()) run in times less than or equal to n log k without surpassing that growth rate, so they "disappear" into the overall time complexity.
	
			top_k k=10 average: 8432.34 us
			std::sort average: 72592.9 us
			
	top_k has to make fewer comparisons than a full sort overall, a benefit inherited from min_heaps (basically, half the sorting is done and the rest can easily be done later by deconstructing the heap, like top_k does).

## 3. BST height
	 
			BST height, sorted 1..1000: 1000
			BST height, shuffled 1..1000: 22
	 
	 When items are inserted into a BST, they're placed relative to items that already exist based on value comparisons (ID comparisons in this case), so when the relationship between the currently-being-inserted node and the previously-inserted node is always former>latter, the tree will only be able to grow in one direction, essentially becoming a singly-linked list with N null pointers attached to it for fun. find() has to compare each of these null pointers at every single layer of its search, making a lot of wasted computations without reaping any of the efficiency benefits of a BST. Fixing this would require frequent rebalancing of the tree.

## 4. Three colors in DFS
	 
	 Black nodes have had all their requirements checked already and certainly don't form any cycles.
	 Gray nodes have already been visited *on the way to* the current node and thus would lead back to the current node in a cycle if checked.
	 
	In the case of (a req. b), (a req. c), (b req. d), (c req. d); something without grey nodes would return:
		a -> b -> d -> c -> d
	Though all the dependencies of d had been checked when it was first visited (it has none), simply coloring it black and considering it a cycle if a black node is run into again makes the program blind to the fact this case doesn't form a cycle at all.
	Also note how despite d not requiring c, "d -> c" is written as if there were such a dependency. Having grey nodes and a current traversal list would make things much simpler.
	 

## 5. Inverted index vs. linear scan
<!-- Your timing table at 100 / 1,000 / 5,000 documents, and what the trend
     shows. -->

| documents | index (ms/query) | linear (ms/query) |
|---|---|---|
| 100 | | |
| 1,000 | | |
| 5,000 | | |

## 6. Threat model
	 The default policy chain defends against unauthorized programs and dangerous command-line strings. It does not defend against allowed programs that have their security compromised. Allowing python3, for instance, greenlights dangerous python commands that don't themselves end up passing through any sort of authorization.

## 7. What I would design differently
	I would probably have changed a lot of long, sloppy, and possibly reduntant pieces of code by finding a more concise way to go about them. There are a lot of if() statements in some of the files I worked on, and those would probably be the primary target of such a refactoring.