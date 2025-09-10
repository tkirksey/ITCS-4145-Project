#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <stddef.h>

#include <omp.h>

#include "queue.h"

#define MAX_LINE_SIZE 2048
#define MAX_THREADS 64

static inline void usage(){
    printf("Usage: omp_pc files...\n\n");
}

int main(int argc, char* argv[]){

    if(argc == 1){
        usage();
        exit(0);
    }

    queue_t shared_queue;
    q_init_queue(&shared_queue);
    bool producers_finished = false;
    unsigned long int total_tokens = 0;
    unsigned long int total_files = 0;
    node_t* my_node;

    #pragma omp parallel num_threads(64) private(my_node)
    {

        // producing threads
        #pragma omp for nowait schedule(static, 1)
        for(int i = 1; i < argc; i++){

            FILE* opened_file = fopen(argv[i], "r");

            if(opened_file == NULL){
                #pragma omp critical(stdout_lock)
                printf("Failed to open '%s'! Aborting Execution of All Threads!\n", argv[i]);
                exit(EXIT_FAILURE);
            }

            char buffer[MAX_LINE_SIZE];
            
            while(fgets(buffer, MAX_LINE_SIZE, opened_file) != NULL){

                my_node = malloc(sizeof(node_t));

                if(my_node == NULL){
                    #pragma omp critical(stdout_lock)
                    printf("Memory Allocation Failed! Aborting Execution of All Threads!\n");
                    exit(EXIT_FAILURE);
                }

                q_init_node(my_node);

                my_node->size = strlen(buffer) + 1;
                my_node->data = malloc(my_node->size);

                if(my_node->data == NULL){
                    #pragma omp critical(stdout_lock)
                    printf("Memory Allocation Failed! Aborting Execution of All Threads!\n");
                    exit(EXIT_FAILURE);
                }

                memcpy(my_node->data, buffer, my_node->size);

                #pragma omp critical(queue_lock)
                q_enqueue(&shared_queue, my_node);

            }

            fclose(opened_file);

            #pragma omp critical(file_lock)
            {
                total_files += 1;
            
                if(total_files == argc - 1){
                    producers_finished = true;
                }
            }

        }

        // consuming threads
        {

            /*
            
                while dequeueing the queue doesn't result in a
                NULL,

                tokenize the node popped off,

                otherwise, check if the producing threads
                are finished,

                if they are, exit thread,

                otherwise try dequeuing the queue again

            */

            while(1){

                /*

                    The queue dequeue appears twice in this while
                    block because of the requirement of locking
                    the queue. 

                */

                // lock the queue to dequeue
                #pragma omp critical(queue_lock)
                my_node = q_dequeue(&shared_queue);

                while(my_node != NULL){

                    /*
                        After consulting the MAN page for
                        strtok() and learning it is not
                        thread safe, I used its reentrent
                        varitaion of strtok_r().

                        This saved me a headache and a half

                    */

                    char* str_to_tok = (char *) my_node->data;

                    char* token;
                    while((token = __strtok_r(str_to_tok, " \t\n", &str_to_tok)) != NULL){

                        #pragma omp critical(stdout_lock)
                        printf("Token: '%s' Found!\n", token);

                        #pragma omp critical(token_lock)
                        total_tokens += 1;

                    }

                    free(my_node->data);
                    free(my_node);

                    #pragma omp critical(queue_lock)
                    my_node = q_dequeue(&shared_queue);

                }

                if(producers_finished){
                    break;
                }

            }

        }

    }
    
    printf("\nA total of %lu tokens were counted when tokenizing %lu file(s).\n", total_tokens, total_files);
        
    return 0;

}