#pragma once

#include <thread>
#include <atomic>
#include <barrier>
#include <vector>



class FaultyBarrier
{
public:

    std::atomic_bool running;

    FaultyBarrier(int threadCount = -1)
    {
        maxThreads = std::thread::hardware_concurrency();
        threadCount = (threadCount <= maxThreads) ? threadCount : maxThreads;


        if (threadCount < 0) activeThreads = (maxThreads / 2);
        else activeThreads = (threadCount == 0) ? maxThreads : threadCount;

        for (int i = 0; i < activeThreads; i++) threads.emplace_back();

        running = true;
     }

    ~FaultyBarrier()
    {
        for (int i = 0; i < activeThreads; i++) threads[i].join();
        running = false;
    }

    void Do()
    {
        std::barrier sync();
    }

    int getThreadsMax() { return maxThreads; }
    int getThreadsActive() { return activeThreads; }


private:
    int maxThreads;
    int activeThreads;

    std::vector<std::thread> threads;


};
