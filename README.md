potential extensions: 
-when a freelist node is allocated and converted into a metadata header, its next pointer field is always set to NULL. This leaves 32 bits of storage that could, in principle, be repurposed to store other useful information about the allocation, for example, by packing information at the bit level

Three issues I come accross:  split condition permit  a new header wit h0 usabel bytes, 


Case 1: Results of first fit with merge disabled:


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



Case 2: Results of best fit with merge disabled:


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




Case 3: Results of best-fit with merge enabled:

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



Case 4: Stress test

Fails at 8 MB total memory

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


Choice for how I picked how I separate memory blocks:  Instead of picking one big block and dividing into 3 parts I choose get 3 memory blocks small tiny medium: multiple advantages if I want to allocate more meory when I run out, a lot easier to implement and also when initialising if no big memory allocation requests come in, I don't need to allocate a medium block.


Stress test for size class arenas:

Successful Requests: 76.26%
Requests: 428
Memory Allocated: 6.39 MB
Free Memory at Failure: 3.63 MB (3714.95 KB)
Request Size at Failure: 24.00 KB
Memory Utilization at Failure: 0.64
Bytes-to-Failure Turnover (BTF): 0.64 x MEM_SIZE
Freelist Length: 
        Final: 126
        Maximum: 131

TINY fragmentation: 0.0000
SMALL fragmentation: 0.0391
MEDIUM fragmentation: 0.9279

External Fragmentation (1 - L/F): 
        Final: 0.3826
        Maximum: 0.5759