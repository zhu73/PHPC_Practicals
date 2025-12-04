program hello
use mpi_f08
call mpi_init()
write(*,*) 'Hello F90 parallel world'
call mpi_finalize()
end program hello