#include <mpi.h>
#include <iostream>
#include <algorithm>
int main(int argc,char** argv){MPI_Init(&argc,&argv);int rank,size;MPI_Comm_rank(MPI_COMM_WORLD,&rank);MPI_Comm_size(MPI_COMM_WORLD,&size);constexpr long long N=10000000; long long start=N*rank/size+1,end=N*(rank+1)/size;MPI_Barrier(MPI_COMM_WORLD);double t=MPI_Wtime();long long local=0;for(long long i=start;i<=end;++i)local+=i;long long total=0;MPI_Reduce(&local,&total,1,MPI_LONG_LONG,MPI_SUM,0,MPI_COMM_WORLD);double elapsed=MPI_Wtime()-t,max_elapsed=0;MPI_Reduce(&elapsed,&max_elapsed,1,MPI_DOUBLE,MPI_MAX,0,MPI_COMM_WORLD);if(rank==0)std::cout<<"sum="<<total<<" expected="<<N*(N+1)/2<<" processes="<<size<<" seconds="<<max_elapsed<<'\n';MPI_Finalize();}
