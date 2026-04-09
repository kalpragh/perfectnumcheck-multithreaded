#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <math.h>

int N;
long long sum = 0;
pthread_mutex_t mutex;

typedef struct
{
    int start;
    int end;
} ThreadData;

void *find_factors(void *arg)
{
    ThreadData *data = (ThreadData *)arg;
    for (int i = data->start; i <= data->end; i++)
    {
        if (N % i == 0)
        {
            int pair = N / i;
            long long localsum = 0;

            if (i != N)
            {
                localsum += i;
            }
            if (pair != i && pair != N)
            {
                localsum += pair;
            }
            pthread_mutex_lock(&mutex);
            sum += localsum;
            pthread_mutex_unlock(&mutex);
        }
    }
    return NULL;
}

int main(int argc, char *argv[])
{
    if (argc != 3)
    {
        printf("usage: %s <N> <P>\n", argv[0]);
        return 1;
    }
    N = atoi(argv[1]);
    int P = atoi(argv[2]);
    if (N <= 1 || P <= 0)
    {
        printf("false\n");
        return 0;
    }
    int limit = (int)sqrt(N);

    pthread_t threads[P];
    ThreadData thread_data[P];

    pthread_mutex_init(&mutex, NULL);
    int chunk = limit / P;
    int remainder = limit % P;
    int current = 1;

    for (int i = 0; i < P; i++)
    {
        thread_data[i].start = current;
        thread_data[i].end = current + chunk - 1;

        if (remainder > 0)
        {
            thread_data[i].end++;
            remainder--;
        }
        current = thread_data[i].end + 1;
        pthread_create(&threads[i], NULL, find_factors, &thread_data[i]);
    }
    for (int i = 0; i < P; i++)
    {
        pthread_join(threads[i], NULL);
    }
    pthread_mutex_destroy(&mutex);
    if (sum == N)
    {
        printf("true\n");
    }
    else
    {
        printf("false\n");
    }
    return 0;
}
