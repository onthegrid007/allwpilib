/**
Copyright John Schember <john@nachtimwald.com>

Permission is hereby granted, free of charge, to any person obtaining a copy of
this software and associated documentation files (the "Software"), to deal in
the Software without restriction, including without limitation the rights to
use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies
of the Software, and to permit persons to whom the Software is furnished to do
so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
*/

#ifndef __CPTHREAD_H__
#define __CPTHREAD_H__

#ifdef _WIN32
#include <stdbool.h>
#include <windows.h>
#else
#include <pthread.h>
#include <sched.h>
#endif
#include <time.h>

#ifdef _WIN32

typedef CRITICAL_SECTION apriltag_pthread_mutex_t;
typedef void apriltag_pthread_mutexattr_t;
typedef void apriltag_pthread_attr_t;
typedef void apriltag_pthread_condattr_t;
typedef void apriltag_pthread_rwlockattr_t;
typedef HANDLE apriltag_pthread_t;
typedef CONDITION_VARIABLE apriltag_pthread_cond_t;

#ifdef __cplusplus
extern "C" {
#endif
int apriltag_pthread_create(apriltag_pthread_t *thread, apriltag_pthread_attr_t *attr, void *(*start_routine)(void *), void *arg);
int apriltag_pthread_join(apriltag_pthread_t thread, void **value_ptr);
int apriltag_pthread_detach(apriltag_pthread_t);

int apriltag_pthread_mutex_init(apriltag_pthread_mutex_t *mutex, apriltag_pthread_mutexattr_t *attr);
int apriltag_pthread_mutex_destroy(apriltag_pthread_mutex_t *mutex);
int apriltag_pthread_mutex_lock(apriltag_pthread_mutex_t *mutex);
int apriltag_pthread_mutex_unlock(apriltag_pthread_mutex_t *mutex);

int apriltag_pthread_cond_init(apriltag_pthread_cond_t *cond, apriltag_pthread_condattr_t *attr);
int apriltag_pthread_cond_destroy(apriltag_pthread_cond_t *cond);
int apriltag_pthread_cond_wait(apriltag_pthread_cond_t *cond, apriltag_pthread_mutex_t *mutex);
int apriltag_pthread_cond_timedwait(apriltag_pthread_cond_t *cond, apriltag_pthread_mutex_t *mutex, const struct timespec *abstime);
int apriltag_pthread_cond_signal(apriltag_pthread_cond_t *cond);
int apriltag_pthread_cond_broadcast(apriltag_pthread_cond_t *cond);

int sched_yield(void);
#ifdef __cplusplus
}
#endif
#endif


#ifdef __cplusplus
extern "C" {
#endif
unsigned int pcthread_get_num_procs(void);

void ms_to_timespec(struct timespec *ts, unsigned int ms);
unsigned int timespec_to_ms(const struct timespec *abstime);
#ifdef __cplusplus
}
#endif

#endif /* __CPTHREAD_H__ */
