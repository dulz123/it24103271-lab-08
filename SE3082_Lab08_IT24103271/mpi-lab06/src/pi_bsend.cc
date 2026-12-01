#include <mpi.h>
#include <iostream>
#include <iomanip>
#include <cstdint>
#include <cstdlib>
#include <vector>
static uint64_t mix(uint64_t x){x+=0x9e3779b97f4a7c15ULL;x=(x^(x>>30))*0xbf58476d1ce4e5b9ULL;x=(x^(x>>27))*0x94d049bb133111ebULL;return x^(x>>31);}
int main(int argc,char** argv){MPI_Init(&argc,&argv);int rank,size;MPI_Comm_rank(MPI_COMM_WORLD,&rank);MPI_Comm_size(MPI_COMM_WORLD,&size);long long n=argc>1?atoll(argv[1]):10000000;if(n<=0){MPI_Finalize();return 1;}MPI_Barrier(MPI_COMM_WORLD);double t=MPI_Wtime();long long local=0;for(long long i=n*rank/size;i<n*(rank+1)/size;++i){double x=(mix(2ULL*i)>>11)*0x1.0p-53,y=(mix(2ULL*i+1)>>11)*0x1.0p-53;if(x*x+y*y<=1)++local;}if(rank==0){long long total=local;for(int i=1;i<size;++i){long long part;MPI_Status status;MPI_Recv(&part,1,MPI_LONG_LONG,MPI_ANY_SOURCE,7,MPI_COMM_WORLD,&status);total+=part;}double elapsed=MPI_Wtime()-t;std::cout<<std::setprecision(12)<<"pi="<<4.0*total/n<<" inside="<<total<<" samples="<<n<<" processes="<<size<<" seconds="<<elapsed<<'\n';}else {std::vector<char> buffer(MPI_BSEND_OVERHEAD+sizeof(long long));MPI_Buffer_attach(buffer.data(),buffer.size());MPI_Bsend(&local,1,MPI_LONG_LONG,0,7,MPI_COMM_WORLD);void* detached;int bytes;MPI_Buffer_detach(&detached,&bytes);}MPI_Finalize();}
