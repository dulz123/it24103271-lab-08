# MPI Lab 06

Student ID: IT24103271. Based on the attached SE4060 2021 lab sheet and the supplied `message1.cc` and `message2.cc` examples. The sheet says Exercise 4 refers to Exercises 1 and 2, although Exercise 1 describes repository setup; this project plots the two numerical exercises, sum and Pi.

## Exercises

- Exercise 0/1: Start from the [faculty MPI Part 1 examples](https://github.com/SLIIT-FacultyOfComputing/SE4060-MPI-Part1); original supplied message examples are in `src/`.
- Exercise 2: `sum.cc` sums 1–10,000,000. Expected answer: **50,000,005,000,000**.
- Exercise 3: `pi.cc` uses 10,000,000 deterministic Monte Carlo samples, partitioned among MPI processes. Each sample depends only on its index, allowing reproducible results across process counts.
- Exercise 4: `benchmark.py` measures 1, 2, 4, 8 processes and writes two CSVs and four plots into `results/`. Results must be generated on a machine with MPI and Python matplotlib; no fabricated measurements are included.
- Exercise 5.1: `message_mismatch.cc` deliberately sends rank 0 → rank 1 while rank 2 receives from rank 0. The receive cannot match and the program hangs. Run with `timeout 5s mpirun -np 3 ./build/message_mismatch` and expect exit code 124; never run without a timeout.
- Exercise 5.2: `message2_bsend.cc` attaches a buffer and uses `MPI_Bsend`; independent `values[]` storage keeps send variables intact.
- Exercise 6: `pi_any_source.cc` receives partial counts using `MPI_ANY_SOURCE` and sums them regardless of arrival order. Its final count matches `pi.cc` for the same sample count.
- Exercise 7: `pi_bsend.cc` sends those counts with `MPI_Bsend` and retains the wildcard receives. Each worker attaches enough buffer for one long long plus `MPI_BSEND_OVERHEAD`.

## Run

Install an MPI C++ development package and runtime (for example Open MPI), plus Python matplotlib.

```bash
make
mpirun -np 4 ./build/sum
mpirun -np 4 ./build/pi
mpirun -np 4 ./build/pi_any_source
mpirun -np 4 ./build/pi_bsend
mpirun -np 2 ./build/message1
mpirun -np 2 ./build/message2
mpirun -np 2 ./build/message2_bsend
python3 benchmark.py
```

Time graphs include process startup and MPI timing within each program as indicated by `seconds`. Benchmarks depend on CPU capacity and environment; running 8 MPI processes on fewer than 8 cores may oversubscribe.
