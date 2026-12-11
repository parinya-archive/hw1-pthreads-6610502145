/*
 * twins_block.c - HW1 Part A: STATIC BLOCK partition with POSIX threads
 *
 * Count the twin prime pairs (p, p+2) with p+2 <= N, and find the largest
 * pair, using T threads. The candidates are p = 2, 3, ..., N-2, which is the
 * range [2, N-1). Thread i checks ONE contiguous block of candidates:
 *
 *     [2 .......................................... N-2]
 *     | thread 0 | thread 1 | thread 2 | ... | thread T-1 |
 *
 * A thread checks p in its own block; p+2 may lie in the next block,
 * and that is fine: the pair belongs to the thread that owns p.
 *
 * Usage: ./bin/twins_block N T
 *
 * Rules
 *   - Use POSIX threads (pthread_create / pthread_join). No OpenMP.
 *   - Do not change common.h or the output line (print_result).
 *   - Each thread keeps its OWN count and largest. No shared counter.
 *   - Must work for any N >= 0 and any T >= 1, including T > N.
 *
 * Search for "TODO" - there are 4 places to fill in.
 */
#include <pthread.h>
#include "common.h"

typedef struct {
    int  id;       /* thread index 0 .. T-1                                  */
    long lo;       /* first candidate p this thread checks                   */
    long hi;       /* one past the last candidate (range [lo, hi))           */
    long count;    /* OUTPUT: twin pairs (p, p+2) with p in [lo, hi)         */
    long largest;  /* OUTPUT: largest such p found by this thread, 0 if none */
} block_arg_t;

static void *worker(void *p)
{
    block_arg_t *a = (block_arg_t *)p;

    /* TODO 1: for every p in [a->lo, a->hi), test whether p and p+2 are both
     *         prime (use is_prime()). Count the pairs and remember the
     *         largest p, in LOCAL variables. Store them in a->count and
     *         a->largest once, at the end.                                   */
    /*
    example input
    lo = 3
    hi = 10
    เราก็ตรวจสอบตั้งแต่ 3, 4, 5, 6, 7, 8, 9 ไม่เอา 10 เพราะวงเล็บเปิด

    3 กับ 3+2 เป็น twin prime ไหม คำตอบคือใช่ count = 1, largest =  3
    4 กับ 4+2 ไม่ใช่ twin prime ก็ skip เพราะว่าเลขคู่
    5 กับ 5+2 เป็น twin prime ก็ count += 1 -> count = 2, largest = 5
    6 กับ 6+2 ไม่ใช่
    7 กับ 7+2 , 7 เป็น แต่ 9 % 3 == 0, 9 ไม่ใช่จำนานเฉาพะ
    คำตอบคือ count = 2 largest = 5
    */

    long long count = 0;
    long long largest = 0;

    for (long long i = a->lo; i < a->hi; i++) {
        if (is_prime(i) && is_prime(i+2)) {
          count++;
          largest = i;
        }
    }
    a->count = count;
    a->largest = largest;

    return NULL;
}

int main(int argc, char **argv)
{
    long n = (argc > 1) ? parse_long(argv[1], "N", 0) : DEFAULT_N;
    int  t = (argc > 2) ? (int)parse_long(argv[2], "T", 1) : 4;

    pthread_t   *tid  = malloc(sizeof(pthread_t) * (size_t)t);
    block_arg_t *args = malloc(sizeof(block_arg_t) * (size_t)t);
    if (tid == NULL || args == NULL) {
        perror("malloc");
        return EXIT_FAILURE;
    }

    double t0 = now_sec();

    /* TODO 2: split the candidates [2, n-1) into t blocks of (almost) equal
     *         size and fill args[i].id, args[i].lo, args[i].hi.
     *         Hint: let len = number of candidates (it is 0 when n < 4).
     *         Each thread gets len / t candidates; the first (len % t)
     *         threads get one extra.                                        */
    /*
    แบ่ง candidate ให้แต่ละ threads
    n = 101 ก็จะมี เลข 2...100 แบ่งให้ 4 tread ก็ tread ละ  (100-2) >> 2 = 24 แต่ละเทรดที่ 24 ง่าน
    (100-2) % 4 = 2 อีก 2 งานอยู่ในเทรด 1
    */
    // edgecase
    long long len = 0;
    if (n >= 4) {
      len = n - 3; // 0, 1, 2 เราไม่เอา
    }
    long long base = len / t;  // เทรดแต่ละเทรดได้ง่าย
    long long extra = len % t;  // เทรด 1 ได้งาน
    long long cur = 2; // block  current

    // main case
    for (int i = 0; i < t; ++i) {
      long size = base;
      if (i < extra) {
        size++;
      }
      args[i].id = i;
      args[i].lo = cur;
      args[i].hi = cur + size;

      cur = cur + size; // forware to next เทรด
    }

      /* TODO 3: start t threads with pthread_create(), thread i runs
       *         worker(&args[i]). Check the return value (non-zero = error). */
    /*
    สร้างเทรดจริงๆเลยแล้วแบ่งงานไปใส่แต่ละเทรด
    */
    for (int i = 0; i < t; ++i) {
      int err = pthread_create(&tid[i], NULL, worker, &args[i]);

      if (err != 0) {
        fprintf(err, "ptread create file\n");
        free(tid);
        free(args);
        return EXIT_FAILURE;
      }
    }

      /* TODO 4: wait for every thread with pthread_join(). Then add up the
       *         counts into total, and take the MAXIMUM of args[i].largest
       *         into largest. */
    /*
    TODO 3 สร้างเทรดแล้วทำงาน
    TODO 4 เอา result มารวมกัน
    เอา count ทุกเทรดมารวมกัน
    man ptread_join บอกว่า
    RETURN VALUE
       On success, pthread_join() returns 0; on error, it returns an error
    number.
    สำหรับการ handle error handling
    */
    long total = 0;
    long largest = 0;

    for (int i = 0; i < t; ++i) {
      int err = pthread_join(tid[i], NULL);
      if (err != 0) {
        fprintf(stderr, "pthread_join failed\n");
        free(tid);
        free(args);
        return EXIT_FAILURE;
      }
      total += args[i].count;
      if (args[i].largest > largest) {
        largest = args[i].largest;
      }
    }

    double t1 = now_sec();

    print_result(total, largest, t1 - t0);

    free(tid);
    free(args);
    return 0;
}
