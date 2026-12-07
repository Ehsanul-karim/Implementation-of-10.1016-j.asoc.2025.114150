# UCSP Solve

A CSE 6465 Soft Computing term project by Ehsanul Karim at KUET. It reimplements GA_RG_HH, a genetic and greedy hyper-heuristic for university course scheduling. Greedy construction creates feasible timetables, and genetic search evolves sequences of moves to improve seven soft constraints.

## Build and run

From the repository root, use a compiler with C++17 support:

```bash
cd "UCSP Solve"
g++ -std=c++17 -O2 ./*.cpp -o ucsp
./ucsp
```

You can also open `UCSP Solve.slnx` in Visual Studio and run with the source folder as the working directory. `Day6.cpp` runs instances 1–20 with one seed by default and writes scores, convergence logs, and timetables to `results/`. Settings are in `Day6.cpp` and `Config.h`.

## Data, results, and report

- [data/](data/) contains the prepared benchmark inputs. [tools/](tools/) contains preparation and analysis scripts.
- [results/none/](results/none/) contains the archived runs for all 20 instances. Each instance has one project run, while the paper reports ten-run means.
- Final report in [PDF](CSE%206465%20-%20UCSP%20Project%20Report%20-%202607505.pdf) and [Word](CSE%206465%20-%20UCSP%20Project%20Report%20-%202607505.docx).

## References

- Zhu, Zhou, and Luo, *A hyper-heuristic algorithm based on genetic and greedy strategy for university course scheduling problem* (2026). [Paper](https://doi.org/10.1016/j.asoc.2025.114150) · [Reference code and data](https://github.com/zzzharden/UCSP_GA_RG_HH)
- Xiang et al., *Exact and heuristic methods for a university course scheduling problem* (2024). [Paper](https://doi.org/10.1016/j.eswa.2024.123383)
