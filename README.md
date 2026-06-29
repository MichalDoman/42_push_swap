*This project has been created as part of the 42 curriculum by mdomansk.*

# Description

### Push_swap
The learning objectives of this project are rigor, proficiency in C, and the application of
basic algorithms, with a particular focus on their complexity. The project is about sorting
any sequence of numbers, without duplicates in an efficient way. The grade of the project 
depends on the number of operations that were required by the algorithm to sort the list.

There are only several operations allowed in the project, and only two lists can be used.
List A or "stack A" is the main stack that the sorted result has to be at. Stack B is just a
helper for sorting, but at the end has to remain empty. Allowed operations are:

1. **ra** -> puts first node of stack A, at the end of that stack
2. **rb** -> puts first node of stack B, at the end of that stack
3. **rr** -> does ra and rb at the same time
4. **rra** -> puts last node of stack A, at the beginning of that stack
5. **rrb** -> puts last node of stack B, at the beginning of that stack
6. **rrr** -> does rra and rrb at the same time
7. **sa** -> swaps first and second node of stack A, if they exist
8. **sb** -> swaps first and second node of stack B, if they exist
9. **ss** -> does sa and sb at the same time
10. **pa** -> pushes first node of stack A to the beginning of stack B
11. **pb** -> pushes first node of stack B to the beginning of stack A

### Algorithm chosen
For sorting the list I chose the Turk algorithm and modified it slightly. I added a member for
the main struct (see push_swap.h), 'aim_id' on which all the sorting was based on. It made comparing nodes easier
since indexes are always positive, and also min and max could be identified immediately.
Steps of Turk:
1. Push 2 first nodes to stack B
2. Find targets in stack B (closest smaller nodes), for each node in stack A
3. Calculate how many operations it would take to push a node and its target
to the top of the lists.
4. Align them paying attention to rr and rrr, and push A node to stack B.
5. Do it until there are four numbers left in stack A.
6. Optimally sort 4 numbers.
7. Find targets in stack A (closest bigger nodes), for each node in stack B.
8. Push them one by one until stack B is empty
9. Get the smallest node at the top of stack A.

### Optimal sort for 4 numbers
To optimally sort a sequence of four different numbers, I developed my own algorithm.
Maximum number of operations needed to sort 4 numbers is 5.
I started by dividing all 24 permutations into 4 categories. First one I called loopy.
A permutation is loopy when it is either sorted or requires only ra or rra to sort.
Another permutation category is swappy. A sequence is swappy when it requires one sa operation
at the start, to become loopy. The broadest category is swarotty. Swarotty sequences require ra or rra to
become swappy. In order to find them I incorporated a function that simulates ra and rra moves.
The last category is antiloopy. These are the hardest permutations, that require the most moves.
They are basically reverse loopies.

- **Loopy:** 
    1234, 2341, 3412, 4123
- **Swappy:** 
    1423, 2134, 3241, 4312
- **Swarotty:** 
    1243, 1324, 1342,
    2314, 2413, 2431,
    3124, 3142, 3421,
    4132, 4213, 4231
- **Antiloopy:**
    1432, 2143, 3214, 4321

However there are a few exceptions, that are optimally sorted only when Stack B is used.
These are: 1243, 1432 and 2143. For all of them I start with pushing the smallest node to stack B,
sort 3 remaining nodes and push back. Steps of algorithm:
1. While loop until is_sorted.
2. Check if permutation is loopy or swarotty.
3. If loopy, check if the first node is max, then ra, else rra.
If swarotty, do ra if is_swarotty returns 'r' (meaning it requires ra to become swappy),
else do rra.
4. Else if, check if permutation is swappy. If so, do sa.
5. Else if, when non of the above were true, check if the first number is the minimum. If so,
do pa, sort_three and pb.
6. Else, handle remaining permutations, which are antiloopies. 1432 is handled in step 5.
I check if the first number is second smallest (checking for 2143), and do ra if true. Then it
becomes 1432 and the loop sorts it. If the first number is not second smallest, 
(which leaves us with 3214 and 4321), I do sa, and they become swarotty, and the loop sorts them.

### Checker - Bonus

Checker is a program required by the bonus part of the project. Its aim is to validate if operations used by push_swap, actually sort the list.
Checker takes as an argument the stack A, formatted as a list of integers. It then waits and reads instructions from the standard input.
Every instruction is executed on the list. When all instructions are read, checker prints "OK" if the final result is sorted or "KO" otherwise.
"Error" is printed if either the input or instructions are not valid. This program works with every version of push_swap. 

### Possible improvements to Turk

For possible improvements of the algorithm, I think several things could be done. Simplest modification would be to calculate push cost while 
pushing back from stack B to stack A, and choosing the cheapest node to push, instead of the first one. My other idea is to, instead of
pushing two random nodes to stack B at the very beginning, check whether the node is among 4 biggest nodes in the list (aim_id >= lst_len - 4).
In such case, for very long sequences, it might save a lot of operations to leave them in stack A. However, to avoid situation, where
an expensive push would be chosen, instead of skipping the node, a penalty to push cost could be applied. To make it more dynamic I would
make the penalty a percentage of the cost of pushing the target node to the top. Moreover, when stack A gets smaller e.g. ~10 nodes, adding
penalty would stop. Also, the first stage of the algorithm could be entirely replaced by e.g. Chunk sorting, and Turk could be used only when pushing back to A. 

# Instructions

To run the program, first compile it using ```make```. The program is compile with the use of ```-Wextra -Werror -Wall``` flags.
To clean all object files run ```make clean``` or ```make fclean``` to clean executable file as well. Checker program is compiled
using ```make bonus```. 

Both programs need to take a arguments. It can be a list of non repeating integers, or a string of integers delimited with space.
Below are a few examples of how to run them.
```
$ ./push_swap 4 3 2 1
sa
rra
rra
sa
```
```
$ ./push_swap R 3 2 1
Error
```
```
$ ./push_swap 4 3 2 1 | ./checker 4 3 2 1
OK
```
```
$ ./checker 4 3 2 1
rra
sa
sa
rra
KO
```
# Resources
- [Turk algorithm description](https://www.youtube.com/watch?v=wRvipSG4Mmk)
- other students - general knowledge.
- [Markdown syntax](https://www.markdownguide.org/cheat-sheet/)
- No AI substantially contributed to this project. I used ChatGPT for giving me ideas
on how to better name my functions and variables. 
