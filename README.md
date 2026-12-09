Alistair Joubert, CID: 02613197
Isam Ilyas, CID 02626436

The main branch contains our arena-based allocator implementation. We also implemented a buddy allocator as an extra extension, which is available on the buddy-allocator branch along with its tests. The README includes explanations and results for both implementations.

## First-fit allocation

We started by implementing a first-fit allocator using a linked list of free memory blocks. The memory is initially requested from the operating system using mmap().

When smalloc() is called, the allocator searches the free list until it finds the first block large enough for the request. If the block is bigger than needed, it can be split to leave the remaining memory available for future allocations. When sfree() is called, the allocated block is returned to the free list.


## Best-Fit allocation

We then changed the allocation strategy from first-fit to best-fit. Instead of selecting the first block large enough, best-fit searches the entire free list to find the smallest block that can satisfy the allocation. The idea was to reduce wasted memory by avoiding the use of unnecessarily large free blocks. This improved the allocation success rate in our stress test, although best-fit requires searching through the free list, which can increase execution time.

## Merging Free blocks

We also implemented merging of adjacent free blocks. When memory is freed, the block is inserted back into the free list in address order. The merge() function checks whether two consecutive free blocks are also adjacent in memory. If they are adjacent, they are merged into one larger free block. This made a significant difference to the results because, without merging, many small free blocks accumulated and larger requests could fail even when a considerable amount of free memory was still available.

## Arena based allocation

We implemented an allocator with three separate memory arenas, depending on the size of the allocation. We divided the 10 MiB memory budget into a 1 MiB tiny arena, a 3 MiB small arena and a 6 MiB medium arena. Each arena manages its own free blocks, with splitting and merging used to reuse available memory.


Finally we used the stress test provided, which makes 50,000 allocation requests using random sizes up to 32 KiB. It keeps up to 512 live allocations and periodically frees blocks to create holes in memory.

The test also calculates external fragmentation using 1 - L/F, where L is the largest free block and F is the total free memory.

Case 1: Results of first fit with merge disabled:

```text
Overall: 
        Total Memory: 10.00 MB
        Requests: 50000
        Memory Requested: 757.77 MB
        Memory Allocated: 202.59 MB

Success Ratios: 
        Successful Allocations: 25427
        Successful Requests: 50.85%
        Successful Allocation (bytes): 26.74%

Before Heap Overflow (First Failure): 
        Requests: 1387
        Memory Allocated: 21.15 MB
        Free Memory at Failure: 2.31 MB (2369.55 KB)
        Request Size at Failure: 27.00 KB
        Memory Utilization at Failure: 0.77
        Bytes-to-Failure Turnover (BTF): 2.12 x MEM_SIZE

Freelist Length: 
        Final: 3607
        Maximum: 3608

External Fragmentation (1 - L/F): 
        Final: 0.9981
        Maximum: 0.9983
```
The first-fit allocator without merging had a relatively low success rate and very high external fragmentation. The free-list length was also very large, showing that memory had been divided into many separate blocks.


Case 2: Results of best fit with merge disabled:

```text
Overall: 
        Total Memory: 10.00 MB
        Requests: 50000
        Memory Requested: 754.79 MB
        Memory Allocated: 442.73 MB

Success Ratios: 
        Successful Allocations: 38125
        Successful Requests: 76.25%
        Successful Allocation (bytes): 58.66%

Before Heap Overflow (First Failure): 
        Requests: 2061
        Memory Allocated: 31.28 MB
        Free Memory at Failure: 1.83 MB (1874.74 KB)
        Request Size at Failure: 31.00 KB
        Memory Utilization at Failure: 0.82
        Bytes-to-Failure Turnover (BTF): 3.13 x MEM_SIZE

Freelist Length: 
        Final: 2776
        Maximum: 2776

External Fragmentation (1 - L/F): 
        Final: 0.9959
        Maximum: 0.9965
```
Best-fit performed better than first-fit, increasing the success rate from 50.85% to 76.25%. However, the external fragmentation was still very high because after multiple cycles of blocks getting freed and allocated lots of small "gaps" are created.


Case 3: Results of best-fit with merge enabled:
```text
Overall: 
        Total Memory: 10.00 MB
        Requests: 50000
        Memory Requested: 755.31 MB
        Memory Allocated: 755.31 MB

Success Ratios: 
        Successful Allocations: 50000
        Successful Requests: 100.00%
        Successful Allocation (bytes): 100.00%

Before Heap Overflow (First Failure): 
        Requests: 50000
        Memory Allocated: 755.31 MB
        (No failure occurred)

Freelist Length: 
        Final: 71
        Maximum: 95

External Fragmentation (1 - L/F): 
        Final: 0.2750
        Maximum: 0.4913
```
Enabling merging greatly improved the results. All 50,000 requests succeeded and the external fragmentation was much lower. The free-list length also decreased significantly, which shows that merging prevented the accumulation of large numbers of small free blocks. This was the best-performing version of our original allocator in terms of memory usage.

Case 4: Stress test

Fails at 8 MB total memory
```text
Overall: 
        Total Memory: 8.00 MB
        Requests: 50000
        Memory Requested: 760.36 MB
        Memory Allocated: 714.36 MB

Success Ratios: 
        Successful Allocations: 48259
        Successful Requests: 96.52%
        Successful Allocation (bytes): 93.95%

Before Heap Overflow (First Failure): 
        Requests: 2473
        Memory Allocated: 37.20 MB
        Free Memory at Failure: 0.05 MB (49.27 KB)
        Request Size at Failure: 28.00 KB
        Memory Utilization at Failure: 0.99
        Bytes-to-Failure Turnover (BTF): 4.65 x MEM_SIZE

Freelist Length: 
        Final: 91
        Maximum: 101

External Fragmentation (1 - L/F): 
        Final: 0.9054
        Maximum: 0.9663
```

When we reduced the heap to 8 MiB, the success rate dropped to 96.52%. Memory utilisation at the first failure was 0.99, showing that the heap was almost full when the request failed.

Arena stress test results:
```text
Overall: 
        Total Memory: 10.00 MB
        Requests: 50000
        Memory Requested: 757.05 MB
        Memory Allocated: 469.04 MB

Success Ratios: 
        Successful Allocations: 37686
        Successful Requests: 75.37%
        Successful Allocation (bytes): 61.96%

Before Heap Overflow (First Failure): 
        Requests: 414
        Memory Allocated: 6.32 MB
        Free Memory at Failure: 3.69 MB (3774.27 KB)
        Request Size at Failure: 10.00 KB
        Memory Utilization at Failure: 0.63
        Bytes-to-Failure Turnover (BTF): 0.63 x MEM_SIZE

Freelist Length: 
        Final: 117
        Maximum: 130

External Fragmentation (1 - L/F): 
        Final: 0.3566
        Maximum: 0.5758

TINY fragmentation: 0.0001
SMALL fragmentation: 0.0161
MEDIUM fragmentation: 0.9224

```
The arena allocator only achieved a 75.37% success rate, compared with 100% for best-fit with merging on a single heap. This is because most requests in the stress test were larger than 8 KiB, meaning the medium arena handled most of the allocations. The medium arena had much higher external fragmentation (0.9224) than the tiny (0.0001) and small (0.0161) arenas. Overall external fragmentation was 0.3566, compared with 0.2585 for the single-heap best-fit allocator.

## EXTENSION:

For the extra extension, we decided to implement a buddy memory allocator. A buddy allocator divides memory into blocks whose sizes are powers of two, splitting larger blocks when smaller allocations are needed. By organising free blocks into separate lists based on their sizes, it can find a suitable block more quickly than an allocator that searches through one long free list. This can make allocation faster, although rounding block sizes up to powers of two can also waste memory.

Reference used: https://read.seas.harvard.edu/cs161/2024/lectures/lecture5/

Our buddy allocator uses one mmap() call to allocate 10 MiB of memory. Since buddy allocation works with powers of two, we divided this memory into two independent regions, one of 8 MiB and one of 2 MiB. (We used 10Mib of memory to be able to compare with the previous tests)

The minimum block size is 32 bytes, and each block size corresponds to an order. For example, order 0 corresponds to 32 bytes, order 1 to 64 bytes, order 2 to 128 bytes, and so on. We store the free blocks in an array called free_lists, with one linked list for each order. 

When smalloc() is called, we first calculate the required size, including the allocation header. We then find the smallest order that can fit the request. If there is no free block at that order, we search the higher orders until we find a larger block. We then split it repeatedly into two equal halves until we reach the required order. For example, if the user requests 200 bytes, the header adds another 16 bytes, so we need 216 bytes in total. The allocator therefore uses a 256-byte block. We also store the block order and requested size in the allocation header so that we can retrieve the information when freeing the block.

When sfree() is called, we first retrieve the header to find the order of the allocated block. 

We then calculate its buddy using XOR: buddy_offset = offset ^ block_size_for_order(order)

This gives the address of the other half of the block that was originally split. We check whether this buddy is present in the free list for the corresponding order. If it is free, we remove it from the free list and merge the two blocks. The merged block has double the original size, so we increase the order and repeat the process. If the buddy is not free, we stop merging and add the block to its free list. We also made sure that merging stops at the maximum order of the corresponding 8 MiB or 2 MiB region, so blocks cannot be merged across the boundary between the two regions.


To be able to accurately compare our results from the buddy allocator to the best fit with merging enabled we set the seed to 12345 for both.


Results for the buddy allocator:
```text
Overall: 
        Total Memory: 10.00 MB
        Requests: 50000
        Memory Requested: 757.05 MB
        Memory Allocated: 594.11 MB

Success Ratios: 
        Successful Allocations: 42639
        Successful Requests: 85.28%
        Successful Allocation (bytes): 78.48%

Before Heap Overflow (First Failure): 
        Requests: 476
        Memory Allocated: 7.25 MB
        Free Memory at Failure: 0.00 MB (3.66 KB)
        Request Size at Failure: 20.00 KB
        Memory Utilization at Failure: 1.00
        Wasted Padding at First Failure: 2.76 MiB
        Bytes-to-Failure Turnover (BTF): 0.72 x MEM_SIZE

Freelist Length: 
        Final: 22
        Maximum: 34

External Fragmentation (1 - L/F): 
        Final: 0.8971
        Maximum: 0.9514
```
And for best fit with merging:

```text
Overall: 
        Total Memory: 10.00 MB
        Requests: 50000
        Memory Requested: 757.05 MB
        Memory Allocated: 757.05 MB

Success Ratios: 
        Successful Allocations: 50000
        Successful Requests: 100.00%
        Successful Allocation (bytes): 100.00%

Before Heap Overflow (First Failure): 
        Requests: 50000
        Memory Allocated: 757.05 MB
        (No failure occurred)

Freelist Length: 
        Final: 73
        Maximum: 98

External Fragmentation (1 - L/F): 
        Final: 0.2585
        Maximum: 0.5625
```

These results are expected as buddy allocation increases internal fragmentation because of the fixed block sizes. At the first allocation failure, we measured 2.76 MiB of wasted padding inside allocated buddy blocks. This explains why the reported memory utilisation was almost 100%, even though some of the allocated memory was not actually being used. We also observed higher external fragmentation. However, one advantage of buddy allocation is that it can be faster, so we compared the execution times using the time command.

time ./buddy_stress_test:
```text
real    0m0.023s
user    0m0.011s
sys     0m0.005s
```
and time ./stress_test
```text
real    0m0.047s
user    0m0.038s
sys     0m0.004s
```
Under the same 50,000-request stress test, the buddy allocator completed the workload in 23 ms compared with 47 ms for best-fit. However, best-fit achieved a 100% allocation success rate, compared with 85.28% for buddy allocation. These results illustrate a trade-off between execution speed and memory utilisation. These timings measure the whole stress test, including the calls to allocator_stats(), rather than just smalloc() and sfree(). This means they are not a direct measurement of allocation speed alone, although the buddy allocator was faster overall in our test.


The main branch contains the arena-based allocator. The single-heap best-fit allocator and buddy allocator are on the buddy-allocator branch.

Arena allocator (main branch):
```text
gcc -O2 -std=gnu11 allocator.c freelist.c c_allocation_stress_test.c -o stress_test
./stress_test
```
Single-heap best-fit allocator (buddy-allocator branch):
```text
gcc -O2 -std=gnu11 allocator.c freelist.c c_allocation_stress_test.c -o stress_test
./stress_test
```
Buddy allocator (buddy-allocator branch):
```text
gcc -O2 -std=gnu11 buddy.c buddy_stress_test.c -o buddy_stress_test
./buddy_stress_test
```