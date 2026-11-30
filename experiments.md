# Threaded Merge Sort Experiments

## Host 1: Windows PC (Ubuntu on WSL2)

- CPU: AMD Ryzen 9 9950X3D
- Cores: 16 physical cores, 32 logical processors
- Cache size (if known): L1d: 768 KiB, L1i: 512 KiB, L2: 16 MiB, L3: 96 MiB
- RAM: 16 GB
- Storage (if known): 931 GB total, 398 GB available
- OS: Ubuntu on Windows Subsystem for Linux 2 (WSL2), Linux kernel 6.18.33.2

### Input data

I generated 100,000,000 random integers using `./numbers 1 100000000 > input100m.txt`. The single-threaded `msort` took approximately 11.49 seconds to sort the data, which meets the required minimum of 10 seconds.

### Experiments

#### 1 Thread

Command used to run experiment: `MSORT_THREADS=1 ./tmsort input100m.txt > /dev/null`

Sorting portion timings:

1. 11.603818 seconds
2. 11.594922 seconds
3. 11.655288 seconds
4. 11.588928 seconds

#### 2 Threads

Command used to run experiment: `MSORT_THREADS=2 ./tmsort input100m.txt > /dev/null`

Sorting portion timings:

1. 6.314929 seconds
2. 6.310329 seconds
3. 6.289898 seconds
4. 6.331604 seconds

#### 16 Threads

Command used to run experiment: `MSORT_THREADS=16 ./tmsort input100m.txt > /dev/null`

Sorting portion timings:

1. 1.972799 seconds
2. 1.961478 seconds
3. 1.963424 seconds
4. 2.078059 seconds

#### 32 Threads

Command used to run experiment: `MSORT_THREADS=32 ./tmsort input100m.txt > /dev/null`

Sorting portion timings:

1. 1.787974 seconds
2. 1.824652 seconds
3. 2.084860 seconds
4. 2.128870 seconds

## Host 2: Second Windows Laptop (Ubuntu on WSL2)

- CPU: 13th Gen Intel Core i9-13980HX
- Cores: 24 physical cores (8 P-cores + 16 E-cores), 32 logical processors (Intel specifications)
- Cache size (if known): L1d: 768 KiB, L1i: 512 KiB, L2: 32 MiB, L3: 36 MiB
- RAM: 16 GB
- Storage (if known): 1 TB virtual disk, approximately 952 GB available
- OS: Ubuntu on Windows Subsystem for Linux 2 (WSL2), Linux kernel 6.18.33.2

### Input data

I generated 100,000,000 random integers using `./numbers 1 100000000 > input100m.txt`. The single-threaded `msort` took approximately 15.17 seconds to sort the data.

### Experiments

#### 1 Thread

Command used to run experiment: `MSORT_THREADS=1 ./tmsort input100m.txt > /dev/null`

Sorting portion timings:

1. 14.466873 seconds
2. 14.633197 seconds
3. 14.889886 seconds
4. 14.614713 seconds

#### 2 Threads

Command used to run experiment: `MSORT_THREADS=2 ./tmsort input100m.txt > /dev/null`

Sorting portion timings:

1. 8.577878 seconds
2. 8.230156 seconds
3. 8.644633 seconds
4. 8.230360 seconds

#### 16 Threads

Command used to run experiment: `MSORT_THREADS=16 ./tmsort input100m.txt > /dev/null`

Sorting portion timings:

1. 2.790554 seconds
2. 2.713076 seconds
3. 2.689894 seconds
4. 2.604334 seconds

#### 32 Threads

Command used to run experiment: `MSORT_THREADS=32 ./tmsort input100m.txt > /dev/null`

Sorting portion timings:

1. 2.621305 seconds
2. 2.351507 seconds
3. 2.488008 seconds
4. 2.641697 seconds

## Observations and Conclusions

On both hosts, increasing the number of threads made the sorting process much faster. On Host 1, the average sorting time went from around 11.61 seconds with 1 thread to 6.31 seconds with 2 threads. With 16 threads, it dropped to around 1.99 seconds. Host 2 showed a similar result, going from around 14.65 seconds with 1 thread to 8.42 seconds with 2 threads, and 2.70 seconds with 16 threads.

The 32-thread configuration had the fastest average time on both hosts. It took around 1.96 seconds on Host 1 and 2.53 seconds on Host 2. However, the difference between 16 and 32 threads was quite small on both machines. I think this is because adding more threads does not always make the program faster. There may be some overhead from managing threads and sharing system resources.

Overall, 16 and 32 threads performed much better than 1 or 2 threads on both hosts. The 32-thread configuration was the fastest in my experiments, but the improvement over 16 threads was relatively small.