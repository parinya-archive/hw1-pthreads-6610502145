# HW1 Report: Counting Twin Primes with POSIX Threads

- **Name:** Parinya Aobaun
- **Student ID:** 6610502145
- **GitHub username:** `parinya-ao`
- **Final commit hash** (`git rev-parse HEAD`): e964c689cde746b6708154f56f246efd242e2153

---

## 1. Machine

Copy these lines from `results/machine.txt`:

```
Model name: INTEL 13th Gen Intel(R) Core(TM) i5-13500H
CPU(s): 16
Thread(s) per core: 2
Core(s) per socket: 12
```

How many **physical** cores does your machine have? (Hint: CPU(s) ÷ Thread(s) per core.)

> Your answer: 8

---

## 2. Results

Paste the table printed by `make plot`:

| Threads | Block time (s) | Block speedup | Block eff. | Dynamic time (s) | Dynamic speedup | Dynamic eff. |
|---:|---:|---:|---:|---:|---:|---:|
| 1 | 2.039 | 1.00x | 1.00 | 2.060 | 0.99x | 0.99 |
| 2 | 1.282 | 1.59x | 0.80 | 1.048 | 1.95x | 0.97 |
| 4 | 0.715 | 2.85x | 0.71 | 0.539 | 3.79x | 0.95 |
| 8 | 0.403 | 5.06x | 0.63 | 0.299 | 6.84x | 0.85 |
| 16 | 0.249 | 8.21x | 0.51 | 0.217 | 9.40x | 0.59 |

Sequential time (median): 2.04 s

![Speedup plot](../results/speedup.png)

---

## 3. Questions

Answer in your own words. 3–6 sentences each is enough. Use your numbers.

### Q1. Block partition
Your block version does **not** reach the ideal speedup, even though every
thread checks the same *number of candidates* p. Why? Which thread finishes last,
and why? (Hint: look at how long `is_prime()` takes for a small `n` compared with a large `n`.)

> Your answer: ทุกเทรดได้รับจำนวนตัวเลขเท่านกันแต่ คอขวดจะอยู่ที่ function `is_prime` เพราะว่าใช้การหารเรื่อยๆโดยเทรดท้ายๆจะมีภาระการำงานถ้าใช้เป็น block ไม่ใช่ dynamic

### Q2. Dynamic partition
Why does the dynamic version get closer to the ideal speedup?
A thread in the dynamic version gets chunks from all over the range, not one block.
How does your code make sure the final `largest` is still correct?

> Your answer: ใน version dyanmic จะดัง chunk ทีละก้อนแต่เล็กๆ ทันที่ที่งานเสร็จ ก็จะไปเอางานใหม่ทำให้คำนวณได้ไวกว่ารวมถึงติดข้อจำกัดของตัว function `is_prime` ดังนั้นดีกว่า block โดย block จะรวมตัวใหญ่ๆในเทรดท้าย

### Q3. Chunk size
Run the dynamic version with your largest thread count `T` and three chunk sizes:

```bash
for c in 1 1000 1000000; do ./bin/twins_dynamic 10000000 T $c; done
```

| CHUNK | Time (s) |
|---:|---:|
| 1 | 1.155 |
| 1000 | .208|
| 1000000 | .327 |

Explain why a very small chunk and a very large chunk are both slower than 1000.

> Your answer: ระบบการจองงานและการทำให้ภาระงานมันไม่เท่ากัน เพราะระบบบนี้มีการ sync ต่างๆด้วย

### Q4. More threads than cores
Run the benchmark with more threads than you have physical cores, for example
`THREADS="1 2 4 8 16" make bench && make plot` (keep this plot separate, or
describe the numbers). What happens to the speedup, and why?

> Your answer: speedup ไม่มีหน่วยประมวลผลจริงเพิ่ม hardware limit คอมผมมีแค่ 12 core สร้าง 16 เทรดทำแบบ 16 งาน 100% ไม่ได้

### Q5. Data race
Run `./bin/race_demo 4` and paste the output:

```
4 threads x 2000000 increments
1. no lock             result=4386154    expected=8000000    WRONG  (0.006 s)
2. mutex every time    result=8000000    expected=8000000    OK     (0.429 s)
3. local + combine     result=8000000    expected=8000000    OK     (0.000 s)
```

Why is version 1 wrong? Why is version 3 much faster than version 2?
How did you use this idea in your HW1 code, for **both** the count and the largest pair?

> Your answer: version 3 เร็วกว่า version 2 เพราะว่า version จะทำการรวม local vairable ทำเป็น stage แต่ version 2 ทำเป็นคล้ายๆ atomic จะมีการรอแต่ version 1 ไม่ lock จะเห็นความจริงไม่ตรงกัน

---

## 4. (Optional bonus) Anything else you tried

For example: timing each thread separately to show the load imbalance,
a cyclic partition (thread i checks i, i+T, i+2T, ...), or running on your own laptop.

---

## 5. Declaration (required)

Change `[ ]` to `[x]` to confirm:

- [ ] I wrote the code and the answers in this report myself, without AI tools and without code from other students.

**Help I received** (classmates you discussed ideas with, TA or instructor help, websites or books other than the course materials; write "None" if none):

>1.ใช้ ai สำหรับการเขียนโค้ดเท่านั้นไม่ได้ใช้ในการ design เลย,
2. ใช้ muanal page ของ linux
3. ใช้ website trhead management https://www.geeksforgeeks.org/c/thread-functions-in-c-c/


**Name:** Parinya Aobaun
**Date:** 11/12/2026
