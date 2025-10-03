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


#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<sys/types.h>	//for new types declared
#include<sys/ipc.h>		//for interprocess communication
#include<sys/shm.h>		//for shared memory


#define KEY_MAT_A    0xC0FFE1
#define KEY_MAT_B    0xC0FFE2
#define KEY_RESULT   0xC0FFE3
#define KEY_SIZES    0xC0FFE4


int main() {
    key_t keyA = KEY_MAT_A;
    key_t keyB = KEY_MAT_B;
    key_t keyR = KEY_RESULT;
    key_t keyS = KEY_SIZES;

    // share men ID of the shared-memory

    int shmidA, shmidB, shmidR, shmidS;
    int *matA, *matB, *matResult, *sizes;


    int rowA, colA;
    int rowB, colB;
    int sizeA, sizeB, sizeR;
    int i, j, k;



    FILE *fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error: input.txt not found\n");
        exit(1);
    }

    

    fscanf(fp, "%d %d", &rowA, &colA);
    sizeA = rowA * colA;


    //ARGUMENTS   	1st: is the key of this shared memory
				//	2nd: is the size of the shared memory
   				//	3rd: is the mode of the memory (in Octal)
				//  	where 0666 means the owner of the file, the group it belongs to,
				//		and the other users can read and write.

    shmidA = shmget(keyA, sizeA * sizeof(int), IPC_CREAT | 0666);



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




	//check for errors

    if (shmidA < 0) { 
        printf("shmget error for Matrix A\n"); exit(1); 
    }



    //ARGUMENTS		1st: is the segment_id of the shared memory
				//	2nd: is the address of the shared memory
				//	3rd: is the shared memory permissions
				//		possible values: 0 -> for read and write, and 1 -> for read-only




    matA = shmat(shmidA, NULL, 0);

    if (matA == (int *) -1) { 
        rintf("shmat error for Matrix A\n"); exit(1);
    }

    for (i = 0; i < sizeA; i++) {
        fscanf(fp, "%d", &matA[i]);
    }



    fscanf(fp, "%d %d", &rowB, &colB);
    sizeB = rowB * colB;

    shmidB = shmget(keyB, sizeB * sizeof(int), IPC_CREAT | 0666);



    if (shmidB < 0) { 
        printf("shmget error for Matrix B\n"); exit(1); 
    }



    matB = shmat(shmidB, NULL, 0);
    if (matB == (int *) -1) { 
        printf("shmat error for Matrix B\n"); exit(1); 
    
    }

    for (i = 0; i < sizeB; i++) {
        fscanf(fp, "%d", &matB[i]);
    }

    fclose(fp);

    

    if (colA != rowB) {
        printf("Matrix multiplication hindi possible.\n");
        exit(1);
    }

    
    shmidS = shmget(KEY_SIZES, 4 * sizeof(int), IPC_CREAT | 0666);
    if (shmidS < 0) { 
        
        printf("Error: shmget Sizes\n"); exit(1); 
    
    }

    sizes = shmat(shmidS, NULL, 0);
    if (sizes == (int *) -1) { 
        
        printf("Error: shmat Sizes\n"); exit(1); 
    }



    sizes[0] = rowA;
    sizes[1] = colA;
    sizes[2] = rowB;
    sizes[3] = colB;

    

    sizeR = rowA * colB;

    shmidR = shmget(KEY_RESULT, sizeR * sizeof(int), IPC_CREAT | 0666);


    if (shmidR < 0) { 
        
        printf("Error: shmget Result\n"); exit(1); 
    
    }

    matResult = shmat(shmidR, NULL, 0);
    if (matResult == (int *) -1) { 
        printf("Error: shmat Result\n"); exit(1); 
    
    }
    

    

    int mid = colB / 2;
    if (colB % 2 != 0) {
        mid = mid + 1;
    }

    int sum;
    for (i = 0; i < rowA; i++) {
        for (j = 0; j < mid; j++) {
            sum = 0;
            for (k = 0; k < colA; k++) {

                sum = sum + (matA[i * colA + k] * matB[k * colB + j]);
            }
            matResult[i * colB + j] = sum;
        }
    }

    


    sleep(5); 

    shmdt(matA);
    shmdt(matB);
    shmdt(matResult);
    shmdt(sizes);

    return 0;
}