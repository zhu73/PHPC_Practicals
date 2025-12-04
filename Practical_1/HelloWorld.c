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
    
    MPI_Finalize(); return(0);
}