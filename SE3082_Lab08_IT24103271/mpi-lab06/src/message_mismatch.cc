#include <mpi.h>
#include <iostream>
int main(int argc,char** argv){MPI_Init(&argc,&argv);int rank,size;MPI_Comm_rank(MPI_COMM_WORLD,&rank);MPI_Comm_size(MPI_COMM_WORLD,&size);if(size<3){if(rank==0)std::cerr<<"Run with at least 3 processes\n";MPI_Finalize();return 1;}int value=42; if(rank==0)MPI_Send(&value,1,MPI_INT,1,7,MPI_COMM_WORLD);if(rank==2)MPI_Recv(&value,1,MPI_INT,0,7,MPI_COMM_WORLD,MPI_STATUS_IGNORE);MPI_Finalize();}
