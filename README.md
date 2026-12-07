*This project has been created as part of the 42 curriculum by mrayamma, mnageeb.*

# push_swap

## Description

**push_swap** sorts a list of distinct 32-bit signed integers using two stacks (`a` and `b`) and a fixed set of 11 operations. The program does not print the sorted numbers; it prints the **sequence of operations** that sorts stack `a` in ascending order (smallest on top), trying to keep that sequence as short as possible.

The binary embeds four strategies that can be selected at runtime:

| Flag | Strategy | Algorithm | Class (in operations) |
|---|---|---|---|
| `--simple` | Simple | Min-extraction (selection sort) | `O(n²)` |
| `--medium` | Medium | √n chunk sort | `O(n√n)` |
| `--complex` | Complex | LSD binary radix sort | `O(n log n)` |
| `--adaptive` (default) | Adaptive | Picks one of the above from the measured disorder | see below |

An optional `--bench` flag prints metrics to **stderr** after sorting.

### Operations

| Op | Effect |
|---|---|
| `sa` / `sb` / `ss` | Swap the first two elements of `a` / `b` / both |
| `pa` / `pb` | Move the top of `b` to `a` / the top of `a` to `b` |
| `ra` / `rb` / `rr` | Rotate up (first becomes last) `a` / `b` / both |
| `rra` / `rrb` / `rrr` | Rotate down (last becomes first) `a` / `b` / both |

## Instructions

### Compilation

```bash
make        # builds libft, then push_swap
make clean  # removes object files
make fclean # removes object files, libft.a and push_swap
make re     # full rebuild
```

The Makefile compiles with `cc -Wall -Wextra -Werror` and does not relink.

### Execution

```bash
./push_swap 2 1 3 6 5 8                     # adaptive strategy (default)
./push_swap "2 1 3 6 5 8"                   # numbers in a single quoted string
./push_swap --simple 5 4 3 2 1              # force a strategy
./push_swap --bench --complex 4 67 3 87 23  # with bench & forcing a strategy 
```

Flags start with `--`, can be placed anywhere among the arguments and in any order. Giving two *different* strategy flags is an error. The first number is the top of stack `a`.

Errors (`Error\n` on stderr): non-integer argument, value outside `int`, duplicate value, empty argument, unknown `--flag`, conflicting strategy flags. With no numbers, nothing is printed.

### Benchmark mode

```bash
$> shuf -i 0-9999 -n 500 > args.txt ; ./push_swap --bench $(cat args.txt) 2> bench.txt | ./checker_linux $(cat args.txt)
OK
$> cat bench.txt
[bench] disorder: 50.89%
[bench] strategy: Adaptive / O(n log n)
[bench] total_ops: 6784
[bench] sa: 0 sb: 0 ss: 0 pa: 2284 pb: 2284
[bench] ra: 2216 rb: 0 rr: 0 rra: 0 rrb: 0 rrr: 0

```

The disorder is measured **before any move**. The strategy line shows the selected mode (`Adaptive`, `Simple`, `Medium` or `Complex`) and the complexity class of the method that actually ran.

### Testing

```bash
norminette *.c *.h                         # OK
./push_swap 1 2 3 2                        # Error (Edge case for duplicates)
./push_swap 1 2 three 4                    # Error (Edge case for non-integer)
./push_swap 2147483648 -2147483649         # Error (Edge case for int max & int min)
./push_swap 1 2 "" 3                       # Error (Edge case for empty number)
ARG=$(shuf -i 0-9999 -n 500 | tr '\n' ' ')
./push_swap $ARG | ./checker_linux $ARG   # OK
./push_swap $ARG | wc -l                  # 5308 number of operations
valgrind --leak-check=full ./push_swap $ARG > /dev/null # 0 memmory leaks
```

Measured results (random inputs, checker always `OK`):

| n | `--simple` | `--medium` | `--complex` | `--adaptive` |
|---|---|---|---|---|
| 100 | 1523 | 598 | 1084 | 598 |
| 500 | — | 5302 | 6784 | 5302 |

Both benchmark targets (< 700 for 100, < 5500 for 500) are met in adaptive mode for random input.

## Technical choices

### Data structures

- `t_node`: `value` (the original integer), `index` (its rank, 0 … n-1) and `next`.
- `t_stack`: `top`, `size` and a pointer to the shared `t_bench`.
- `t_bench`: selected and used strategy, inversion count, and one counter per operation. Both stacks point to it, so every operation can count itself **without a global variable**.

### Rank normalisation

`ft_assign_index` finds each value its rank (how many values are smaller). Example: `42 -5 100 0 17` → `3 0 4 1 2`. Algorithms only ever compare ranks, which removes gaps and overflow concerns and lets radix sort use exactly ⌈log₂ n⌉ bits.

### Disorder metric

```
disorder = inversions / (n(n-1)/2)
```
Disorder is a number between 0 and 1 that tells how far your initial stack a is from being sorted. 
0 means sorted, 1 means reversed. This is computed in `ft_compute_disorder` before any operation.


## Algorithms

### Simple: min-extraction (`sort_simple.c`)
**Repeatedly finds the smallest remaining element in stack `a`, rotates it to the top using the shortest direction (`ra` or `rra`), and pushes it to stack `b` (`pb`) until stack `a` is sorted, then pushes everything back (`pa`). Works best on small or nearly sorted stacks where rotation overhead stays low.

1. Find the position of the smallest rank in `a`.
2. Bring it to the top with `ra` if it is in the upper half, otherwise `rra` (shortest direction).
3. `pb` it.
4. Stop as soon as the rest of `a` is already sorted, or when 3 elements remain (sorted by `ft_sort_three` in ≤ 2 ops).
5. `pa` everything back. `b` holds the minima in decreasing order, so they land in order.

**Bound:** each extraction costs ≤ n/2 rotations + 1 push, plus n `pa` at the end → ≤ n²/2 + 2n operations = **O(n²)**. Space: the n nodes only, O(n).

### Medium: √n chunk sort (`sort_medium.c`)
** Groups normalized indices (`0` to `n - 1`) into chunks of size roughly $\sqrt{n}$, pushes elements belonging to the active chunk window into stack `b` (using `rb` to keep smaller items near the bottom), and then pulls the largest element from stack `b` back to stack `a` (`pa`) one by one. Balances scan cost and stack `b` organization on medium-sized stacks.

Chunk width `c = ⌊√n⌋`, counter `pushed` = elements already in `b`.

*Phase 1, distribute:* look at the top of `a`.
- rank ≤ `pushed` → `pb` then `rb` (small elements of the window go to the bottom of `b`)
- rank ≤ `pushed + c` → `pb` (kept on top of `b`)
- otherwise `ra`

The window `[0, pushed + c]` always contains elements still in `a`, so one full cycle over `a` pushes at least `c` elements. There are therefore at most n/c = √n cycles of ≤ n rotations → **O(n√n)**.

*Phase 2, rebuild:* repeatedly bring the maximum of `b` to the top through the shorter direction (`rb` / `rrb`) and `pa`. Because `b` is organised in rank bands of width ≈ √n, the current maximum is always within O(√n) positions of one end, so this phase costs O(n√n) as well.

**Bound:** O(n√n) operations. Measured on 500 random values: ~5300, below n√n ≈ 11 180. Space O(n).

### Complex: LSD binary radix (`sort_complex.c`)
** Uses Least Significant Digit (LSD) binary radix sort on normalized indices (`0` to `n - 1`). Across $\lceil \log_2(n) \rceil$ bit passes, elements with a `0` bit at the current position are pushed to stack `b` (`pb`) while elements with a `1` bit rotate in stack `a` (`ra`), followed by pushing elements back (`pa`). Guarantees predictable scaling on large, heavily scrambled stacks.

Ranks fit in `b = ⌈log₂ n⌉` bits. For each bit from least to most significant: go once through all n elements of `a`, `pb` those whose bit is 0 and `ra` those whose bit is 1, then `pa` everything back. Each pass is stable, so after the last bit `a` is sorted.

**Bound:** each pass costs n (`pb`/`ra`) + ≤ n (`pa`) ≤ 2n operations → ≤ 2n⌈log₂ n⌉ = **O(n log n)**. For n = 500: 9 bits → 6784 operations. Space O(n).

### Adaptive (`sort_controller.c`, our own design)

The controller measures the disorder `d` first, then picks a technique:

| Condition | Technique | Class |
|---|---|---|
| d < 0.2 | Simple (min-extraction) | O(n²) |
| 0.2 ≤ d < 0.5 | Medium (√n chunks) | O(n√n) |
| d ≥ 0.5 | Complex (radix) | O(n log n) |

**Threshold rationale**

- **d < 0.2, low disorder:** fewer than 1 pair in 5 is inverted, so most elements are already close to their final place. The next minimum is usually near the top of `a`, rotations are short, and the "rest is already sorted" check often ends the extraction early. Min-extraction is O(n²) in the worst case, which is the bound the subject sets for this regime.
- **0.2 ≤ d < 0.5, medium disorder:** partly ordered input. Chunking groups nearby ranks and avoids the global min-searches that make selection sort expensive once elements are far from home.
- **d ≥ 0.5, high disorder:** 0.5 is the expected disorder of a random permutation. Radix has a fixed, input-independent cost of 2n⌈log₂ n⌉, so it has no bad cases and gives the guaranteed O(n log n) bound the subject asks for in this regime.

**Complexity of the adaptive strategy:** disorder measurement costs O(n²) CPU comparisons but **zero operations**. The number of operations is that of the chosen technique, which matches the class required for its regime. Space: O(n) nodes plus an O(1) benchmark structure.

## Project structure

| File | Responsibility |
|---|---|
| `Makefile` | Builds libft then `push_swap` |
| `push_swap.h` | Types (`t_node`, `t_stack`, `t_bench`, enums) and prototypes |
| `push_swap.c` | Flag parsing (`--simple/--medium/--complex/--adaptive/--bench`), program flow |
| `parse_args.c` | Splits arguments, counts and stores the numbers |
| `parse_utils.c` | Number validation, overflow-safe `ft_atol`, duplicate check |
| `stack_init.c` | Builds stack `a`, assigns ranks, frees stacks |
| `op_*.c` | The 11 operations (each prints itself and counts itself) |
| `sort_controller.c` | Sorted check, disorder, adaptive choice, dispatch |
| `sort_simple.c` / `sort_medium.c` / `sort_complex.c` | The three algorithms |
| `bench.c` / `bench_utils.c` | Operation counters and `--bench` output |
| `libft/` | previous project files of libft |

## Contributions

| Learner | Contributions |
|---|---|
| mrayamma | `README.md`, `Makefile`, `push_swap.h`, `push_swap.c`, `parse_args.c`, `parse_utils.c`, `stack_init.c`, `sort_controller.c`, `sort_complex.c` |
| mnageeb | `bench`, `bench_utils.c`, `op_push.c`, `op_swap.c`, `op_rotate.c`, `op_rev_rotate.c`, `sort_simple.c`, `sort_medium.c` |

Both learners reviewed every file and can explain all algorithms.

## Resources

- [Selection sort](https://en.wikipedia.org/wiki/Selection_sort)
- [Radix sort](https://en.wikipedia.org/wiki/Radix_sort)
- [Inversion (discrete mathematics)](https://en.wikipedia.org/wiki/Inversion_(discrete_mathematics)), the basis of the disorder metric
- [Square-root decomposition](https://cp-algorithms.com/data_structures/sqrt_decomposition.html), the idea behind √n chunks
- [Big O notation](https://en.wikipedia.org/wiki/Big_O_notation)
- [GNU Make manual](https://www.gnu.org/software/make/manual/)
- [Valgrind manual](https://valgrind.org/docs/manual/manual.html)

### AI usage

AI was used as a learning aid, to explore topics and understand concepts better, for example:

- how sorting algorithms such as selection sort, chunk sort and radix sort work, and how their complexity is analysed;
- what inversions are and how they can be used to measure disorder;
- general C and tooling questions (Makefile behaviour, stdout vs stderr, using valgrind).

All design decisions and all code in this repository were written, tested with `checker_linux` and valgrind, and understood by both learners.
