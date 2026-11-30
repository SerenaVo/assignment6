
/**
 * Threaded Merge Sort
 *
 * Concurrent implementation using POSIX threads.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <assert.h>
#include <pthread.h>

#include "timing.h"

#define tty_printf(...) (isatty(1) && isatty(0) ? printf(__VA_ARGS__) : 0)

#ifndef SHUSH
#define log(...) (fprintf(stderr, __VA_ARGS__))
#else
#define log(...)
#endif

/** The number of threads to be used for sorting. Default: 1 */
int thread_count = 1;

/**
 * Print the given array of longs, one element per line.
 */
void print_long_array(const long *array, int count) {
  for (int i = 0; i < count; ++i) {
    printf("%ld\n", array[i]);
  }
}

/**
 * Merge two sorted slices of nums into target.
 */
void merge(long nums[], int from, int mid, int to, long target[]) {
  int left = from;
  int right = mid;
  int i = from;

  for (; i < to && left < mid && right < to; i++) {
    if (nums[left] <= nums[right]) {
      target[i] = nums[left];
      left++;
    } else {
      target[i] = nums[right];
      right++;
    }
  }

  if (left < mid) {
    memmove(&target[i], &nums[left],
            (mid - left) * sizeof(long));
  } else if (right < to) {
    memmove(&target[i], &nums[right],
            (to - right) * sizeof(long));
  }
}

void merge_sort_aux(long nums[], int from, int to,
                    long target[], int threads);

/** Arguments passed to a worker thread. */
typedef struct {
  long *nums;
  int from;
  int to;
  long *target;
  int threads;
} sort_args_t;

/**
 * Worker function that sorts one half of the array.
 */
void *merge_sort_worker(void *arg) {
  sort_args_t *args = arg;

  merge_sort_aux(args->nums, args->from, args->to,
                 args->target, args->threads);

  return NULL;
}

/**
 * Sort the given slice using at most the specified
 * number of threads.
 */
void merge_sort_aux(long nums[], int from, int to,
                    long target[], int threads) {
  if (to - from <= 1) {
    return;
  }

  int length = to - from;

  if (threads > length) {
    threads = length;
  }

  int mid = from + length / 2;

  if (threads <= 1) {
    merge_sort_aux(target, from, mid, nums, 1);
    merge_sort_aux(target, mid, to, nums, 1);
  } else {
    int left_threads = threads / 2;
    int right_threads = threads - left_threads;

    pthread_t worker;

    sort_args_t args = {
      target, from, mid, nums, left_threads
    };

    int status = pthread_create(
        &worker, NULL, merge_sort_worker, &args
    );

    if (status == 0) {
      merge_sort_aux(target, mid, to, nums, right_threads);

      status = pthread_join(worker, NULL);
      assert(status == 0);
    } else {
      /* If thread creation fails, sort both halves here. */
      merge_sort_aux(target, from, mid, nums, 1);
      merge_sort_aux(target, mid, to, nums, 1);
    }
  }

  merge(nums, from, mid, to, target);
}

/**
 * Sort the entire array and return the result.
 *
 * The returned array is allocated with calloc.
 * The caller is responsible for freeing it.
 */
long *merge_sort(long nums[], int count) {
  long *result = calloc(count, sizeof(long));
  assert(result != NULL);

  memmove(result, nums, count * sizeof(long));

  int workers = thread_count;

  if (workers < 1) {
    workers = 1;
  }

  if (workers > count) {
    workers = count;
  }

  merge_sort_aux(nums, 0, count, result, workers);

  return result;
}

/**
 * Read input values into an allocated array.
 *
 * Returns the number of elements read.
 */
int allocate_load_array(int argc, char **argv, long **array) {
  const char *path = argc > 1 ? argv[1] : "-";

  FILE *input = NULL;

  if (strcmp(path, "-") == 0) {
    input = stdin;
  } else {
    input = fopen(path, "r");
  }

  if (input == NULL) {
    fprintf(stderr, "Error opening file %s: %s\n",
            path, strerror(errno));
    exit(1);
  }

  size_t count;
  assert(1 == fscanf(input, "%zu", &count));

  *array = calloc(count, sizeof(long));
  assert(*array != NULL);

  long element;
  size_t i = 0;

  while (i < count &&
         fscanf(input, "%ld", &element) != EOF) {
    (*array)[i++] = element;
  }

  log("Read %zu items\n", i);

  if (input != stdin) {
    fclose(input);
  }

  return count;
}

int main(int argc, char **argv) {
  stopwatch_t timer;

  if (argc > 1 && strcmp(argv[1], "--help") == 0) {
    fprintf(
        stderr,
        "Usage: %s <filename>\n\n"
        "The first line of the file should be a count followed by "
        "that many lines containing a single decimal integer.\n",
        argv[0]
    );

    return 1;
  }

  /* Get the requested number of threads. */
  if (getenv("MSORT_THREADS") != NULL) {
    thread_count = atoi(getenv("MSORT_THREADS"));
  }

  if (thread_count < 1) {
    thread_count = 1;
  }

  log("Running with %d thread(s). Reading input.\n",
      thread_count);

  /* Read input. */
  start_timer(&timer);

  long *array = NULL;
  int count = allocate_load_array(argc, argv, &array);

  stop_timer(&timer);

  log("Array read in %f seconds, beginning sort.\n",
      time_in_secs(&timer));

  /* Sort the array. */
  start_timer(&timer);

  long *result = merge_sort(array, count);

  stop_timer(&timer);

  log("Sorting completed in %f seconds.\n",
      time_in_secs(&timer));

  /* Print the result. */
  start_timer(&timer);

  print_long_array(result, count);

  stop_timer(&timer);

  log("Array printed in %f seconds.\n",
      time_in_secs(&timer));

  free(array);
  free(result);

  return 0;
}
