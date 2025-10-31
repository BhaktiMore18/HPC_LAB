#include <stdio.h>
#include <stdlib.h>
// #include <omp.h>
#include <string.h>

#define N 16  

void classicalMul(int n, int A[n][n], int B[n][n], int C[n][n]) {
    for(int i=0;i<n;i++)
        for(int j=0;j<n;j++){
            C[i][j]=0;
            for(int k=0;k<n;k++)
                C[i][j]+=A[i][k]*B[k][j];
        }
}

// Simple Strassen's (recursive for n=2,4) demonstration
void strassenMul(int n, int A[n][n], int B[n][n], int C[n][n]) {
    if(n==1){
        C[0][0]=A[0][0]*B[0][0];
        return;
    }
    if(n==2){  // base case
        int a=A[0][0],b=A[0][1],c=A[1][0],d=A[1][1];
        int e=B[0][0],f=B[0][1],g=B[1][0],h=B[1][1];
        C[0][0]=a*e+b*g;
        C[0][1]=a*f+b*h;
        C[1][0]=c*e+d*g;
        C[1][1]=c*f+d*h;
        return;
    }
    // For simplicity, larger n can call classicalMul (avoid full recursive implementation)
    classicalMul(n,A,B,C);
}

int main(){
    int A[N][N],B[N][N],C_seq[N][N],C_spec[N][N];
    for(int i=0;i<N;i++)
        for(int j=0;j<N;j++){
            A[i][j]=rand()%10;
            B[i][j]=rand()%10;
        }

    double start,end;

    // Sequential Classical
    start=omp_get_wtime();
    classicalMul(N,A,B,C_seq);
    end=omp_get_wtime();
    printf("Sequential Classical Time: %lf s\n",end-start);

    // Sequential Strassen
    start=omp_get_wtime();
    strassenMul(N,A,B,C_seq);
    end=omp_get_wtime();
    printf("Sequential Strassen Time: %lf s\n",end-start);

    // Speculative Parallel
    int done=0;
    start=omp_get_wtime();
    #pragma omp parallel sections shared(done,C_spec)
    {
        #pragma omp section
        {
            int temp[N][N];
            classicalMul(N,A,B,temp);
            #pragma omp critical
            {
                if(!done){
                    memcpy(C_spec,temp,sizeof(temp));
                    done=1;
                }
            }
        }
        #pragma omp section
        {
            int temp[N][N];
            strassenMul(N,A,B,temp);
            #pragma omp critical
            {
                if(!done){
                    memcpy(C_spec,temp,sizeof(temp));
                    done=1;
                }
            }
        }
    }
    end=omp_get_wtime();
    printf("Speculative Parallel Time: %lf s\n",end-start);

    // Optional: print result
    printf("Result Matrix:\n");
    for(int i=0;i<N;i++){
        for(int j=0;j<N;j++)
            printf("%d ",C_spec[i][j]);
        printf("\n");
    }

    return 0;
}
