#include <mpi.h>
#include <iostream>
#include <iomanip>
#include <cstdint>
#include <cstdlib>
static uint64_t mix(uint64_t x){x+=0x9e3779b97f4a7c15ULL;x=(x^(x>>30))*0xbf58476d1ce4e5b9ULL;x=(x^(x>>27))*0x94d049bb133111ebULL;return x^(x>>31);}
int main(int argc,char** argv){MPI_Init(&argc,&argv);int rank,size;MPI_Comm_rank(MPI_COMM_WORLD,&rank);MPI_Comm_size(MPI_COMM_WORLD,&size);long long n=10000000;if(argc>1)n=atoll(argv[1]);if(n<=0){if(rank==0)std::cerr<<"sample count must be positive\n";MPI_Finalize();return 1;}MPI_Barrier(MPI_COMM_WORLD);double t=MPI_Wtime();long long inside=0;for(long long i=n*rank/size;i<n*(rank+1)/size;++i){double x=(mix(2ULL*i)>>11)*0x1.0p-53,y=(mix(2ULL*i+1)>>11)*0x1.0p-53;if(x*x+y*y<=1)++inside;}long long total=0;MPI_Reduce(&inside,&total,1,MPI_LONG_LONG,MPI_SUM,0,MPI_COMM_WORLD);double elapsed=MPI_Wtime()-t,max_elapsed=0;MPI_Reduce(&elapsed,&max_elapsed,1,MPI_DOUBLE,MPI_MAX,0,MPI_COMM_WORLD);if(rank==0)std::cout<<std::setprecision(12)<<"pi="<<4.0*total/n<<" inside="<<total<<" samples="<<n<<" processes="<<size<<" seconds="<<max_elapsed<<'\n';MPI_Finalize();}
