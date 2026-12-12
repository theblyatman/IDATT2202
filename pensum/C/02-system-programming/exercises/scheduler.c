
#include <sys/types.h>
#include <pthread.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

enum State {
    NEW,
    READY,
    RUNNING,
    WAITING,
    FINISHED
};

typedef struct {
    int id;
    pthread_t thread;
    int arrival_time;
    int run_time;
    int remaining_run_time;
    enum State state;
    int first_response_time;
    int completion_time;
} Task;

//Oppdaterer inngang-tidpunktet
void update_ready_tasks(Task *workload, int num_tasks, int current_time){
    for (int i = 0; i < num_tasks; i++){
        Task *job = (workload+i);

        if (job->state == NEW && (job->arrival_time <= current_time)){
            job->state = READY;
        }   
    }
}

void * worker(void *args){
    //Henter ut args
    Task *job = (Task *)args;

    //Kjøringen starter
    job->state = RUNNING;

    //Printer ut info om Tasken
    printf("\nTask %d | Arrival %d | Run time: %d\n", job->id, job->arrival_time, job->run_time);

    //Kjører execution, arbeider gjennom run_time.
    while (job->remaining_run_time != 0){
        job->remaining_run_time--;
        printf("Remaining time(Task %d) : %d\n",job->id, job->remaining_run_time);
    }

    job->state = FINISHED;

    return NULL;
}

Task *fifo_scheduler(Task *workload, int num_tasks){
    Task *first_job = NULL;

    for (int i = 0; i < num_tasks ; i++){
        Task *job = workload + i;

        if (job->state != READY){
            continue;
        }

        if (first_job == NULL || first_job->arrival_time > job->arrival_time){
            first_job = job;
        }
    }

    return first_job;
}

Task *sjf_scheduler(Task *workload, int num_tasks){

    Task *chosen_task = NULL;

    for (int i = 0; i < num_tasks; i++){
        Task *candidate = workload+i;

        if (candidate->state != READY){
            continue;
        }

        if (chosen_task == NULL){
            chosen_task = candidate;
            continue;
        }
        

        if (candidate->run_time < chosen_task->run_time) {
            chosen_task = candidate;
        }

        if (candidate->run_time == chosen_task->run_time && candidate->arrival_time < chosen_task->arrival_time){
            chosen_task = candidate;
        }
    }

    return chosen_task;
}

void print_metrics(Task *workload, int num_tasks){

    if (num_tasks <= 0){
        return;
    }

    double total_response = 0;
    double total_turnaround = 0;
    double total_waiting = 0;

    printf("\n--- Scheduling metrics ---\n\n");

    for (int i = 0; i < num_tasks; i++){
        Task *job = workload + i;

        // Beregn metrics for den aktuelle tasken
        int response = job->first_response_time - job->arrival_time;
        int turnaround = job->completion_time - job->arrival_time;
        int waiting = turnaround - job->run_time;

        // Akkumuler verdiene
        total_response += response;
        total_turnaround += turnaround;
        total_waiting += waiting;

        printf("Task %d | Response: %d | Turnaround: %d | Waiting: %d\n",
               job->id, response, turnaround, waiting);
    }

    // Beregn og skriv ut gjennomsnitt
    printf("\nAverage response time:   %.2f\n", total_response / num_tasks);
    printf("Average turnaround time: %.2f\n", total_turnaround / num_tasks);
    printf("Average waiting time:    %.2f\n", total_waiting / num_tasks);
}

void print_timeline(Task *workload, int num_tasks, int total_time){

    printf("\n--- CPU Scheduling Timeline ---\n\n");

    // Printer tidsaksen
    printf("Time: ");

    for (int t = 0; t <= total_time; t++){
        printf("%-4d", t);
    }

    printf("\nCPU:  ");

    // Undersøker hvilken task som kjørte ved hver tick
    for (int t = 0; t < total_time; t++){

        Task *running_job = NULL;

        for (int i = 0; i < num_tasks; i++){
            Task *job = workload + i;

            if (job->first_response_time <= t &&
                t < job->completion_time){

                running_job = job;
                break;
            }
        }

        if (running_job == NULL){
            printf("%-4s", "IDLE");
        } else {
            printf("T%-3d", running_job->id);
        }
    }

    printf("\n");
}

int main(void){

    int num_thread = 4;
    int current_time = 0;
    int completed_tasks = 0;

    Task workload[4] = {
        {
            .id = 1,
            .arrival_time = 0,
            .run_time = 8,
            .remaining_run_time = 8,
            .state = NEW,
            .first_response_time = -1,
            .completion_time = -1
        },
        {
            .id = 2,
            .arrival_time = 1,
            .run_time = 4,
            .remaining_run_time = 4,
            .state = NEW,
            .first_response_time = -1,
            .completion_time = -1
        },
        {
            .id = 3,
            .arrival_time = 2,
            .run_time = 2,
            .remaining_run_time = 2,
            .state = NEW,
            .first_response_time = -1,
            .completion_time = -1
        },
        {
            .id = 4,
            .arrival_time = 3,
            .run_time = 1,
            .remaining_run_time = 1,
            .state = NEW,
            .first_response_time = -1,
            .completion_time = -1
        }
    };

    while (completed_tasks < num_thread){
        update_ready_tasks(workload, num_thread, current_time);

        Task *(*scheduler)(Task *, int);

        scheduler = sjf_scheduler;
        
        Task *chosen_job = scheduler(workload, num_thread);

        if (chosen_job == NULL){
            current_time++;
            continue;
        }

        chosen_job->first_response_time = current_time;

        if (pthread_create(&chosen_job->thread, NULL, &worker, chosen_job) != 0){
            fprintf(stderr, "Couldnt create threads\n");
            return 1;
        }

        pthread_join(chosen_job->thread, NULL);
        completed_tasks++;
        current_time += chosen_job->run_time;

        chosen_job->completion_time = current_time;
    }

    printf("\nAll tasks finished\n\n\n");

    print_timeline(workload, num_thread, current_time);
    print_metrics(workload, num_thread);




    return 0;
}
