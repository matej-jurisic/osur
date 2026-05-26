#include <stdio.h>
#include <pthread.h>
#include <time.h>

#define N 5
#define PARTIAL 3

static sem_t sem;
static timespec_t pause = {1, 0};

static void *worker(void *param)
{
	printf("Thread %d waiting\n", (int)param);
	sem_wait(&sem);
	printf("Thread %d unblocked\n", (int)param);
	return NULL;
}

int semaphores_x(char *args[])
{
	pthread_t thread[N];
	int i;

	sem_init(&sem, FALSE, 0);
	for (i = 0; i < N; i++)
		pthread_create(&thread[i], NULL, worker, (void *)(i + 1));

	nanosleep(&pause, NULL);
	printf("sem_post_x(&sem, %d)\n", PARTIAL);
	sem_post_x(&sem, PARTIAL);

	nanosleep(&pause, NULL);
	printf("sem_post_x(&sem, %d)\n", N - PARTIAL + 1);
	sem_post_x(&sem, N - PARTIAL + 1);

	for (i = 0; i < N; i++)
		pthread_join(thread[i], NULL);
	sem_destroy(&sem);

	return 0;
}
