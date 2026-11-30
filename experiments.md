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

## Host 2: [NAME]

*use Host 1 template to fill this section*

## Observations and Conclusions

On my first host, increasing the number of threads made the sorting process much faster. The average sorting time went from around 11.61 seconds with 1 thread to 6.31 seconds with 2 threads. With 16 threads, it dropped to around 1.99 seconds.

The 32-thread configuration had the fastest average time at around 1.96 seconds. However, the difference between 16 and 32 threads was very small. I think this is because my CPU has 16 physical cores and 32 logical processors, so using more threads does not necessarily double the performance. There may also be some overhead from managing threads and sharing system resources.