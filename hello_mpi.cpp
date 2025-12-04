#include <iostream>
#include <mpi.h>
int main(int argc, char *argv[])
{
MPI_Init(&argc,&argv);
std::cout << "Hello C++ parallel world.\n";
MPI_Finalize();
return 0;
}