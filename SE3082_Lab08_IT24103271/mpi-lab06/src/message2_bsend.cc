#include <mpi.h>
#include <iostream>
#include <vector>
int main(int argc,char** argv){MPI_Init(&argc,&argv);int rank,size;MPI_Comm_rank(MPI_COMM_WORLD,&rank);MPI_Comm_size(MPI_COMM_WORLD,&size);if(size<2){if(rank==0)std::cerr<<"Run with 2 processes\n";MPI_Finalize();return 1;}int values[3]={0,10,20};std::vector<char> buffer(3*(MPI_BSEND_OVERHEAD+sizeof(int)));if(rank==0){MPI_Buffer_attach(buffer.data(),buffer.size());for(int i=0;i<3;++i){MPI_Bsend(&values[i],1,MPI_INT,1,0,MPI_COMM_WORLD);std::cout<<"sent "<<values[i]<<'\n';}void* detached;int bytes;MPI_Buffer_detach(&detached,&bytes);}else if(rank==1)for(int i=0;i<3;++i){int received;MPI_Recv(&received,1,MPI_INT,0,0,MPI_COMM_WORLD,MPI_STATUS_IGNORE);std::cout<<"received "<<received<<'\n';}MPI_Finalize();}
