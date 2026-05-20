/*! Spinlock example (threads) */

#include <stdio.h>
#include <pthread.h>
#include <time.h>
#include <errno.h>

#define THR_NUM 2
#define ITERS 3

static timespec_t work_time;
static pthread_spinlock_t spin;
static int shared_counter;

static void *worker(void *param)
{
	int id, i;

	id = (int)param;

	for (i = 0; i < ITERS; i++)
	{
		pthread_spin_lock(&spin);

		printf("Thread %d entered critical section, counter=%d\n",
			   id, shared_counter);
		shared_counter++;
		nanosleep(&work_time, NULL);
		printf("Thread %d leaving, counter=%d\n", id, shared_counter);

		pthread_spin_unlock(&spin);
	}

	return NULL;
}

int spinlock(char *args[])
{
	pthread_t thread[THR_NUM];
	int i;

	work_time.tv_sec = 1;
	work_time.tv_nsec = 0;

	shared_counter = 0;
	pthread_spin_init(&spin, 0);

	for (i = 0; i < THR_NUM; i++)
		pthread_create(&thread[i], NULL, worker, (void *)i);

	for (i = 0; i < THR_NUM; i++)
		pthread_join(thread[i], NULL);

	printf("Final counter value: %d (expected %d)\n",
		   shared_counter, THR_NUM * ITERS);

	/* Demo pthread_spin_trylock */
	pthread_spin_lock(&spin);
	if (pthread_spin_trylock(&spin) == 0)
		printf("trylock uspio, ne bi smio\n");
	else
		printf("trylock ispravno nije uspio\n");
	pthread_spin_unlock(&spin);

	if (pthread_spin_trylock(&spin) == 0)
	{
		printf("trylock uspio\n");
		pthread_spin_unlock(&spin);
	}

	pthread_spin_destroy(&spin);

	return 0;
}
