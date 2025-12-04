# MPI Practical Session 1 - Summary of Findings

## Question 1: My First MPI Program

**Objective:** Create a basic MPI program in C that prints process rank and total number of processes.

**Code:** `HelloWorld.c`
```c
#include <stdio.h>
#include <mpi.h>

int main(int argc, char *argv[])
{
    int rank, nproc;

    MPI_Init(&argc,&argv);

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &nproc);

    printf("Hello C parallel world, I am process %d out of %d\n", 
           rank, nproc);
    
    MPI_Finalize(); 
    return(0);
}
```

**Compilation and Execution:**
```bash
mpicc HelloWorld.c -o HelloWorld
mpirun -np 4 ./HelloWorld
```

**Key Findings:**
- Used pure C (not C++) with `printf` instead of `std::cout`
- `MPI_Init()` initializes the MPI environment
- `MPI_Comm_rank()` gets the process's rank (ID number)
- `MPI_Comm_size()` gets the total number of processes
- `MPI_Finalize()` cleans up the MPI environment
- Process output order is non-deterministic (processes run independently)

---

## Question 2: Using Different MPI Implementations

**Objective:** Understand that multiple MPI implementations can exist and must be used consistently.

**System Configuration:**
- **MPI Implementation:** OpenMPI 5.0.8
- **Installation Location:** `/opt/homebrew/Cellar/open-mpi/5.0.8/`
- **Compiler:** Apple clang version 17.0.0

**Available Commands:**
```bash
mpicc    # C compiler wrapper
mpicxx   # C++ compiler wrapper
mpirun   # Runtime launcher
```

**Key Findings:**
- On this Mac, only OpenMPI is installed (no MPICH)
- On multi-implementation systems (like "apollo"), commands have suffixes:
  - `mpicc.openmpi` vs `mpicc.mpich`
  - `mpirun.openmpi` vs `mpirun.mpich`
- Default process count without `-np` = number of CPU cores (8 on this system)
- Can verify with: `sysctl -n hw.ncpu` → 8 cores

**Process Count Behavior:**
```bash
mpirun ./HelloWorld           # Uses 8 processes (all cores)
mpirun -np 4 ./HelloWorld     # Uses 4 processes
mpirun -np 16 ./HelloWorld    # Fails (exceeds available cores)
mpirun --oversubscribe -np 16 ./HelloWorld  # Works but slower
```

**Oversubscription Impact:**
- 8 processes (optimal): 0.160s
- 16 processes (2x oversubscribed): 0.201s
- 32 processes (4x oversubscribed): 0.325s
- More processes than cores = context switching overhead = slower performance

---

## Question 3: Mixing Different MPI Implementations

**Objective:** Understand the consequences of mixing MPI implementations.

**Experiment (theoretical, as only OpenMPI is installed):**
```bash
mpicxx.openmpi HelloWorld.c -o HelloWorld  # Compile with OpenMPI
mpirun.mpich -np 8 ./HelloWorld            # Run with MPICH - WILL FAIL!
```

**Key Findings:**
- **Cannot mix implementations** - compilation and execution must use the same MPI implementation
- Mixing causes:
  - Runtime errors
  - Symbol not found errors
  - Crashes
- Reason: Different ABIs (Application Binary Interfaces) between implementations
- Even different versions of the same implementation (e.g., OpenMPI 4.x vs 5.x) may have incompatible `mpirun` commands

**Best Practice:** Always use matching compile and run commands:
```bash
# CORRECT
mpicc.openmpi program.c -o program
mpirun.openmpi ./program

# WRONG - Will fail!
mpicc.openmpi program.c -o program
mpirun.mpich ./program
```

---

## Question 4: MPI Wrappers

**Objective:** Understand what MPI compiler wrappers actually do.

**Investigation:**
```bash
mpicxx --show HelloWorld.c -o HelloWorld
```

**Output:**
```
clang++ HelloWorld.c -o HelloWorld 
  -I/opt/homebrew/Cellar/open-mpi/5.0.8/include 
  -L/opt/homebrew/Cellar/open-mpi/5.0.8/lib 
  -lmpi
```

**Key Findings:**
- MPI wrappers (`mpicc`, `mpicxx`) are **not compilers** - they're wrapper scripts
- They call the actual compiler (clang/gcc/etc.) with specific flags:
  - `-I<path>` - Include directory for `mpi.h` header
  - `-L<path>` - Library directory for MPI libraries
  - `-lmpi` - Link against the MPI library

**Manual Compilation (equivalent to using mpicc):**
```bash
clang HelloWorld.c -o HelloWorld_manual \
  -I/opt/homebrew/Cellar/open-mpi/5.0.8/include \
  -L/opt/homebrew/Cellar/open-mpi/5.0.8/lib \
  -lmpi
```

**Wrapper Naming Convention:**
- `mpicc` = MPI + C compiler
- `mpicxx` / `mpic++` = MPI + C++ compiler
- `mpif90` / `mpifort` = MPI + Fortran compiler
- `.openmpi` / `.mpich` suffix = specific implementation (when multiple installed)

**Advantage of Wrappers:**
- Simplifies compilation command
- Automatically handles version-specific paths
- Portable across different MPI installations

---

## Question 5: Parametric Studies with Environment Variables

**Objective:** Explore MPI environment variables for parametric studies.

**OpenMPI Environment Variables:**
```bash
mpirun -np 1 env | grep OMPI
```

**Key Variables:**
- `OMPI_COMM_WORLD_RANK` - Process rank (0, 1, 2, ...)
- `OMPI_COMM_WORLD_SIZE` - Total number of processes
- `OMPI_VERSION` - OpenMPI version (5.0.8)
- `OMPI_UNIVERSE_SIZE` - Maximum processes available
- `OMPI_MCA_initial_wdir` - Working directory

**Example Usage:**
```bash
mpirun -np 4 /bin/bash -c 'echo "I am rank $OMPI_COMM_WORLD_RANK of $OMPI_COMM_WORLD_SIZE"'
```

**Output:**
```
I am rank 0 of 4
I am rank 1 of 4
I am rank 2 of 4
I am rank 3 of 4
```

**Practical Application - Parametric Study:**
Each MPI process can run with different parameters without writing MPI code:
```bash
mpirun -np 4 /bin/bash -c 'echo "Process $OMPI_COMM_WORLD_RANK running simulation with parameter=$OMPI_COMM_WORLD_RANK"'
```

**Key Findings:**
- Environment variables are **implementation-specific**:
  - OpenMPI: `OMPI_*` variables
  - MPICH: `PMI_RANK`, `PMI_SIZE`, etc.
- Useful for embarrassingly parallel workloads where each process is independent
- Can run serial programs in parallel without modifying them
- No need to spawn new shells - environment variables available to all processes

---

## General Lessons Learned

### C vs C++ for MPI
**Recommendation: Use C for MPI programming**
- Better portability across HPC systems
- Simpler debugging and stack traces
- Most MPI examples and documentation use C
- Lower overhead (though minimal difference)
- MPI is fundamentally a C library

### Compilation Workflow
```bash
# 1. Write/edit code
# 2. Compile
mpicc program.c -o program
# 3. Run
mpirun -np N ./program
# 4. If code changes, recompile (step 2) then run (step 3)
# 5. If only changing -np, just rerun (step 3)
```

### Best Practices
1. **Always match implementation** between compile and run
2. **Use wrappers** (`mpicc`) instead of manual compilation
3. **Specify -np explicitly** for clarity and reproducibility
4. **Don't oversubscribe** in production (use ≤ number of cores)
5. **Use pure C** for MPI unless you need C++ features
6. **Check MPI version** with `mpirun --version` when troubleshooting

### System Information
- **OS:** macOS (Apple Silicon - arm64)
- **CPU Cores:** 8 (physical and logical)
- **MPI Implementation:** OpenMPI 5.0.8
- **C Compiler:** Apple clang 17.0.0
- **Install Method:** Homebrew

---

## Commands Reference

```bash
# Compilation
mpicc file.c -o executable          # Compile C
mpicxx file.cpp -o executable       # Compile C++

# Execution
mpirun ./executable                 # Run with default processes (= cores)
mpirun -np N ./executable           # Run with N processes
mpirun --oversubscribe -np N ./exe  # Run with more than available cores

# Information
mpirun --version                    # Check MPI version
mpicc --show file.c -o exe          # Show actual compile command
sysctl -n hw.ncpu                   # Check CPU core count (macOS)
env | grep OMPI                     # List OpenMPI environment variables
```

---

*Date: December 4, 2025*  
*System: MacBook Pro (8-core Apple Silicon)*
