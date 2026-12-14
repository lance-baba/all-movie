// CPU-time sampler for this Linux executable. Collect PCs only in the handler.
#include <csignal>
#include <sys/time.h>
#include <ucontext.h>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <dlfcn.h>
static unsigned counts[1<<16];
static uintptr_t base;
static void sample(int, siginfo_t*, void *ctx) {
 uintptr_t pc=((ucontext_t*)ctx)->uc_mcontext.gregs[REG_RIP];
 auto idx=(pc-base)/16;
 __atomic_fetch_add(counts+(idx<65535?idx:65535),1,__ATOMIC_RELAXED);
}
static void finish(){
 itimerval t{};setitimer(ITIMER_PROF,&t,nullptr);
 for(unsigned i=0;i<65536;i++)if(counts[i])printf("%x %u\n",i*16,counts[i]);
}
__attribute__((constructor)) static void init(){
 Dl_info info{};
 dladdr((void*)init,&info);
 base=(uintptr_t)info.dli_fbase;
 struct sigaction s{};
 s.sa_sigaction=sample;s.sa_flags=SA_SIGINFO|SA_RESTART;
 sigaction(SIGPROF,&s,nullptr);
 atexit(finish);
 itimerval t{{0,1000},{0,1000}};
 setitimer(ITIMER_PROF,&t,nullptr);
}
