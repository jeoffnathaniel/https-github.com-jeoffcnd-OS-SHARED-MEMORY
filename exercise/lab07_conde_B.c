/*
	Jeoff Nathaniel M. Conde
	CMSC125 2nd Semester 2015-2016
*/



// Create a shared memory for matA, matB, and matResult separately
// Create another shared memory for matrix_sizes = [a_row, b_row, a_col, b_col]
// Convert everything in 1D array (matA, matB, and matResult)
// Create algorithm and computation for matrix multiplication (indexing, depends on size of array)
// Use sleep (before clearing)
// 4 shared memory locations: matA, matB, matResult (resulting matrix), and matrix_sizes
// 4 keys need to define


#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include<sys/types.h>	//for new types declared
#include<sys/ipc.h>		//for interprocess communication
#include<sys/shm.h>		//for shared memory

#define KEY_MAT_A    0xC0FFE1
#define KEY_MAT_B    0xC0FFE2
#define KEY_RESULT   0xC0FFE3
#define KEY_SIZES    0xC0FFE4




void print_matrix(int *mat, int row, int col) {
    int i, j;
    for (i = 0; i < row; i++) {
        for (j = 0; j < col; j++) {
            printf("%5d ", mat[i * col + j]);
        }
        printf("\n");
    }
}

int main() {
    int shmidA, shmidB, shmidR, shmidS;
    int *matA, *matB, *matResult, *sizes;

    int rowA, colA, rowB, colB;
    int sizeA, sizeB, sizeR;

    

    //ARGUMENTS   	1st: is the key of this shared memory
				//	2nd: is the size of the shared memory
   				//	3rd: is the mode of the memory (in Octal)
				//  	where 0666 means the owner of the file, the group it belongs to,
				//		and the other users can read and write.




    shmidS = shmget(KEY_SIZES, 4 * sizeof(int), 0666);


    if (shmidS < 0) { 
        printf("Error: shmget Sizes\n"); exit(1); 
    
    }

    sizes = shmat(shmidS, NULL, 0);
    if (sizes == (int *) -1) { 
        printf("Error: shmat Sizes\n"); exit(1); 
    }

    rowA = sizes[0];
    colA = sizes[1];
    rowB = sizes[2];
    colB = sizes[3];

    sizeA = rowA * colA;
    sizeB = rowB * colB;
    sizeR = rowA * colB;
    



    shmidA = shmget(KEY_MAT_A, sizeA * sizeof(int), 0666);
    shmidB = shmget(KEY_MAT_B, sizeB * sizeof(int), 0666);
    shmidR = shmget(KEY_RESULT, sizeR * sizeof(int), 0666);

    matA = shmat(shmidA, NULL, 0);
    matB = shmat(shmidB, NULL, 0);
    matResult = shmat(shmidR, NULL, 0);

    if (matA == (int *) -1 || matB == (int *) -1 || matResult == (int *) -1) {
        printf("Error: shmat one of the matrices\n");
        exit(1);
    }

    


    int mid = colB / 2;
    if (colB % 2 != 0) {
        mid = mid + 1; 
    }

    int i, j, k, sum;
    for (i = 0; i < rowA; i++) {
        for (j = mid; j < colB; j++) {
            sum = 0;
            for (k = 0; k < colA; k++) {
                sum = sum + (matA[i * colA + k] * matB[k * colB + j]);
            }
            matResult[i * colB + j] = sum;
        }
    }

    


    printf("Final Result Matrix:\n");
    print_matrix(matResult, rowA, colB);

    sleep(5); 

    


//     // ...
// //	sleep(20);
//    puts("Run the client now.");
//    puts("Press [Enter] key after running client to clean up shared mem.");
//    getchar();

// 	shmdt(shared_memory);
// 	shmctl(shmid, IPC_RMID, NULL);
   
//    puts("Cleanup Done. Press [Enter] key to exit.");
//    getchar();


// puts("Please [Enter] to clean up shared mem.");
// getchar();

//  shmdt(shared_memory);

// puts("Cleanup Done. Please [Enter] to exit.");
// getchar();


    shmdt(matA);
    shmdt(matB);
    shmdt(matResult);
    shmdt(sizes);

    shmctl(shmidA, IPC_RMID, NULL);
    shmctl(shmidB, IPC_RMID, NULL);
    shmctl(shmidR, IPC_RMID, NULL);
    shmctl(shmidS, IPC_RMID, NULL);

    return 0;
}
